"""按语法树枚举自有函数、声明和匿名回调；仅分析源码，不执行产品代码。"""
import argparse
from collections import Counter, defaultdict
import fnmatch
import hashlib
import html
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
SOURCE = "docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md"
OUTPUT = "docs/guide/function-index"
CPP_FUNCTIONS = {"function_definition", "lambda_expression"}
JS_FUNCTIONS = {"function_declaration", "generator_function_declaration", "function_expression", "generator_function", "arrow_function", "method_definition"}


def nodes(node):
    yield node
    for child in node.children:
        yield from nodes(child)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def compact(data):
    return re.sub(r"\s+", " ", data.decode("utf-8")).strip()


def name_of(node, data):
    if node is None:
        return "<anonymous>"
    # 声明器可带指针、引用和括号；保留重载操作符及限定名。
    if node.type in {"identifier", "field_identifier", "property_identifier", "private_property_identifier", "qualified_identifier", "destructor_name", "operator_name", "operator_cast"}:
        return compact(data[node.start_byte:node.end_byte])
    child = node.child_by_field_name("declarator") or node.child_by_field_name("name")
    if child:
        return name_of(child, data)
    for child in node.named_children:
        if child.type not in {"parameter_list", "type_qualifier", "attribute_specifier"}:
            found = name_of(child, data)
            if found != "<anonymous>":
                return found
    return "<anonymous>"


def scope_of(node, data):
    scopes = []
    parent = node.parent
    while parent:
        if parent.type in {"namespace_definition", "class_specifier", "struct_specifier", "class_declaration"}:
            child = parent.child_by_field_name("name")
            scopes.append(compact(data[child.start_byte:child.end_byte]) if child else "<anonymous-namespace>")
        parent = parent.parent
    return "::".join(reversed(scopes))


def direct_body_nodes(body):
    # 外层函数不吞入匿名回调自己的调用集合，回调单列。
    yield body
    for child in body.children:
        if child.type in CPP_FUNCTIONS | JS_FUNCTIONS:
            continue
        yield from direct_body_nodes(child)


def parse_source(file, data, parser, language):
    cleaned = re.sub(rb"\b(?:WINAPI|CALLBACK|APIENTRY)\b", lambda m: b" " * len(m[0]), data) if language == "cpp" else data
    tree = parser.parse(cleaned)
    symbols, errors, accommodations = [], [], []
    for node in nodes(tree.root_node):
        if node.type == "ERROR" or node.is_missing:
            # 当前grammar把默认空初始化{}表示成缺失类型的compound literal；只接受这个已知形态。
            if node.is_missing and node.type == "type_identifier" and node.parent.type == "compound_literal_expression" and node.parent.text.strip() == b"{}":
                accommodations.append(node.start_point.row + 1)
            else:
                errors.append({"line": node.start_point.row + 1, "kind": node.type})
        if language == "cpp":
            if node.type not in CPP_FUNCTIONS | {"function_declarator"}:
                continue
            if node.type == "function_declarator":
                ancestor = node.parent
                while ancestor and ancestor.type not in {"function_definition", "declaration", "field_declaration", "parameter_declaration", "optional_parameter_declaration", "type_definition", "alias_declaration", "type_descriptor"}:
                    ancestor = ancestor.parent
                if ancestor and ancestor.type == "function_definition":
                    continue
                kind = "declaration"
                target = node.child_by_field_name("declarator")
                if target and any(c.type in {"pointer_declarator", "reference_declarator"} for c in nodes(target)):
                    kind = "callable-type"
                name = name_of(target, data)
                body = None
            else:
                kind = "lambda" if node.type == "lambda_expression" else "definition"
                name = "<lambda>" if kind == "lambda" else name_of(node.child_by_field_name("declarator"), data)
                body = node.child_by_field_name("body")
        elif language == "csharp":
            if node.type not in {"method_declaration", "constructor_declaration", "destructor_declaration", "local_function_statement", "lambda_expression", "anonymous_method_expression", "accessor_declaration"}:
                continue
            body = node.child_by_field_name("body")
            kind = "embedded-lambda" if node.type in {"lambda_expression", "anonymous_method_expression"} else "embedded-definition" if body else "embedded-declaration"
            name = name_of(node.child_by_field_name("name"), data)
        else:
            if node.type not in JS_FUNCTIONS:
                continue
            kind = "lambda" if node.type == "arrow_function" else "definition"
            target = node.child_by_field_name("name")
            if target is None and node.parent and node.parent.type in {"variable_declarator", "pair", "assignment_expression"}:
                target = node.parent.child_by_field_name("name") or node.parent.child_by_field_name("key") or node.parent.child_by_field_name("left")
            name = name_of(target, data)
            body = node.child_by_field_name("body")
        scope = scope_of(node, data)
        qualified = scope + "::" + name if scope else name
        signature_end = body.start_byte if body else node.end_byte
        calls = sorted({compact(data[c.child_by_field_name("function").start_byte:c.child_by_field_name("function").end_byte]) for c in direct_body_nodes(body) if c.type == "call_expression" and c.child_by_field_name("function")}) if body else []
        # token哈希仅发现相同实现候选，不把同文代码自动判为应合并；保留标识符和常量。
        leaves = [data[n.start_byte:n.end_byte] for n in nodes(body) if not n.children and n.type != "comment"] if body else []
        symbols.append({"file": file, "name": qualified, "kind": kind, "line": node.start_point.row + 1,
                        "endLine": node.end_point.row + 1, "start": node.start_byte, "end": node.end_byte,
                        "signature": compact(data[node.start_byte:signature_end]), "calls": calls,
                        "bodyHash": digest(b"\0".join(leaves)) if leaves else None, "tokens": len(leaves)})
    return symbols, errors, accommodations


def ownership(root):
    document = (root / SOURCE).read_text(encoding="utf-8")
    references = dict(re.findall(r"^\[([^\]]+)\]:\s+(\S+)", document, re.M))
    base, rules = "", []
    for line in document.split("<!-- inventory:start -->")[1].split("<!-- inventory:end -->")[0].splitlines():
        marker = re.match(r"<!-- source-root: (.+) -->", line)
        if marker:
            base = marker[1]
        if re.match(r"\| F\d+ \|", line):
            cells = [c.strip() for c in line.split("|")[1:-1]]
            specs = [{"label": label, "path": str((Path(SOURCE).parent / references[label]).as_posix())} for label in re.findall(r"\[([^\]]+)\]", cells[2])]
            for pattern in re.findall(r"`([^`]+)`", cells[3]):
                rules.append((base + "/" + pattern, cells[0], cells[1], specs))
    return rules


def build(root, parsers):
    rules = ownership(root)
    symbols, files, failures = [], [], []
    for path in sorted((root / "src/pipeline").rglob("*")):
        if not path.is_file() or re.match(r"INDEX_\d+\.md$", path.name):
            continue
        file = path.relative_to(root).as_posix()
        owners = [(group, title, specs) for pattern, group, title, specs in rules if fnmatch.fnmatchcase(file, pattern)]
        if len(owners) != 1:
            failures.append({"file": file, "kind": "ownership", "matches": len(owners)})
            continue
        group, title, specs = owners[0]
        data = path.read_bytes()
        if path.suffix.lower() in {".cpp", ".h", ".mjs", ".js", ".ps1", ".jsonl", ".json", ".svg", ".manifest", ".rc", ".txt"}:
            data = data.replace(b"\r\n", b"\n")
        language = "cpp" if path.suffix in {".cpp", ".h"} else "javascript" if path.suffix in {".mjs", ".js"} else "powershell" if path.suffix == ".ps1" else "resource"
        entry = {"file": file, "sha256": digest(data), "language": language, "group": group, "purpose": title, "specs": specs, "symbols": 0}
        if language in parsers:
            found, issues, notes = parse_source(file, data, parsers[language], "cpp" if language == "cpp" else "js")
            symbols.extend(found)
            failures.extend({"file": file, **issue} for issue in issues)
            entry["emptyInitializerGrammarNotes"] = notes
        files.append(entry)
    # PowerShell自己的Parser支持函数／类方法和匿名scriptblock，不执行源码。
    command = ["powershell.exe", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", str(root / "scripts/dev/function-inventory.ps1"), "-Root", str(root)]
    process = subprocess.run(command, capture_output=True, encoding="utf-8-sig", errors="strict")
    if process.returncode:
        raise RuntimeError("PowerShell AST parsing failed: " + process.stderr[:300])
    parsed = json.loads(process.stdout)
    failures.extend(parsed["errors"] or [])
    symbols.extend(parsed["symbols"] or [])
    for embedded in parsed["embedded"] or []:
        found, issues, _ = parse_source(embedded["file"], embedded["source"].encode("utf-8"), parsers["csharp"], "csharp")
        for symbol in found:
            symbol["line"] += embedded["line"] - 1
            symbol["endLine"] += embedded["line"] - 1
            symbol["start"] += embedded["start"]
            symbol["end"] += embedded["start"]
        symbols.extend(found)
        failures.extend({"file": embedded["file"], "embedded": "csharp", **issue} for issue in issues)
    by_file = {f["file"]: f for f in files}
    for symbol in symbols:
        symbol["group"] = by_file[symbol["file"]]["group"]
        symbol["id"] = f"{symbol['file']}:{symbol['line']}:{symbol['kind']}:{symbol['start']}"
        symbol["review"] = "未逐项人工审阅"
        by_file[symbol["file"]]["symbols"] += 1
    symbols.sort(key=lambda s: (s["file"], s["line"], s["start"]))
    # 只列名称候选，不把重载／虚调用／同名局部函数自动当成精确调用图。
    names = defaultdict(list)
    for symbol in symbols:
        if symbol["kind"] == "definition":
            names[symbol["name"].split("::")[-1]].append(symbol["id"])
    for symbol in symbols:
        symbol["candidateCallees"] = sorted({target for call in symbol["calls"] for target in names.get(re.split(r"::|->|\.", call)[-1], []) if target != symbol["id"]})
    callers = defaultdict(list)
    for symbol in symbols:
        for target in symbol["candidateCallees"]:
            callers[target].append(symbol["id"])
    for symbol in symbols:
        symbol["candidateCallers"] = sorted(callers[symbol["id"]])
    hashes = defaultdict(list)
    for symbol in symbols:
        if symbol.get("bodyHash") and symbol.get("tokens", 0) >= 12:
            hashes[symbol["bodyHash"]].append(symbol["id"])
    duplicates = [members for members in hashes.values() if len(members) > 1]
    extractor = {str(path): digest((root / path).read_bytes().replace(b"\r\n", b"\n")) for path in (
        "scripts/dev/generate-function-inventory.py", "scripts/dev/function-inventory.ps1", "scripts/dev/function-inventory-requirements.txt")}
    return {"version": 1, "extractor": extractor, "files": files, "symbols": symbols, "errors": failures, "duplicateBodyCandidates": duplicates,
            "counts": {"files": len(files), "symbols": len(symbols), "kinds": dict(Counter(s["kind"] for s in symbols)), "languages": dict(Counter(f["language"] for f in files))}}


def render(data):
    # 内嵌受控JSON，不读localStorage，不联网；script闭合转义防止源码文本变成HTML。
    payload = json.dumps(data, ensure_ascii=False, separators=(",", ":")).replace("<", "\\u003c")
    return '''<!doctype html><html lang="zh-CN"><meta charset="utf-8"><title>CredLedger 逐函数索引</title>
<style>body{font:15px system-ui;margin:24px;color:#173a36;background:#f8fbfa}input,select{padding:9px;margin:5px}table{border-collapse:collapse;width:100%;background:white}td,th{padding:9px;border-bottom:1px solid #dae5e1;text-align:left;vertical-align:top}code{overflow-wrap:anywhere}summary{cursor:pointer}a{color:#087366}.hint{max-width:1100px;line-height:1.7}</style>
<h1>逐函数索引</h1><p class="hint">语法树枚举函数定义、声明、方法与匿名回调。每个条目归属功能规范，但未逐项人工审阅；调用关系只是名称候选，不能据此合并。C++保留预处理分支，源码生成器／编译器隐式函数不在枚举范围。PowerShell源码仅解析，不执行。</p>
<p id="counts"></p><input id="query" placeholder="搜索函数、文件或调用名称" size="48"><select id="kind"><option value="">全部类型</option></select><select id="group"><option value="">全部功能组</option></select><p id="status"></p><table><thead><tr><th>函数／位置</th><th>类型／规范</th><th>签名／依赖候选</th></tr></thead><tbody id="rows"></tbody></table>
<script type="application/json" id="data">''' + payload + r'''</script><script>
const data=JSON.parse(document.getElementById('data').textContent),files=new Map(data.files.map(f=>[f.file,f]));
const counts=document.getElementById('counts'),query=document.getElementById('query'),kind=document.getElementById('kind'),group=document.getElementById('group'),status=document.getElementById('status'),rows=document.getElementById('rows');
const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
counts.textContent=JSON.stringify(data.counts)+'；解析错误 '+data.errors.length+'；相同函数体候选 '+data.duplicateBodyCandidates.length;
for(const k of [...new Set(data.symbols.map(s=>s.kind))].sort())kind.add(new Option(k,k));for(const g of [...new Set(data.symbols.map(s=>s.group))].sort())group.add(new Option(g,g));
function draw(){const q=query.value.toLowerCase(),found=data.symbols.filter(s=>(!kind.value||s.kind===kind.value)&&(!group.value||s.group===group.value)&&(!q||[s.name,s.file,s.signature,...s.calls].join(' ').toLowerCase().includes(q)));status.textContent=found.length+' 个条目；显示前300条，请用搜索或功能组缩小范围';rows.innerHTML=found.slice(0,300).map(s=>{const f=files.get(s.file);return '<tr><td><b>'+esc(s.name)+'</b><br><a href="../../'+esc(s.file)+'">'+esc(s.file)+':'+s.line+'</a><br>'+esc(s.review)+'</td><td>'+esc(s.kind)+' · '+s.group+'<br>'+f.specs.map(p=>'<a href="../../'+esc(p.path)+'">'+p.label+'</a>').join(' ')+'</td><td><code>'+esc(s.signature)+'</code><details><summary>调用 '+s.calls.length+'；被调用候选 '+(s.candidateCallers||[]).length+'</summary>'+esc(s.calls.join(', '))+'<hr>下游候选：'+esc((s.candidateCallees||[]).join('\n'))+'<hr>调用者候选：'+esc((s.candidateCallers||[]).join('\n'))+'</details></td></tr>'}).join('')};query.oninput=kind.onchange=group.onchange=draw;draw();
</script></html>'''


def render_markdown(data):
    by_file = defaultdict(list)
    for symbol in data["symbols"]:
        by_file[symbol["file"]].append(symbol)
    rows = ["# 全部源函数索引", "", "> 本文件由语法树生成，不手工复制维护。文件归属和规范来自功能对照；调用候选、完整元数据和人工审阅边界见下列入口。", "",
            "[逐函数审阅](docs/design/engineering/CRED-FUNCTION-AUDIT.md) · [功能规范对照](docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md) · [搜索视图](docs/guide/function-index.html) · [完整JSON](docs/guide/function-index.json)", "",
            f"覆盖 {data['counts']['files']} 个产品文件、{data['counts']['symbols']} 条定义／声明／匿名回调记录。编译器隐式生成代码与动态生成代码不在枚举范围；已枚举不等于人工审阅通过。", ""]
    for file in data["files"]:
        rows.extend([f"## {file['file']}", "", f"[源文件]({file['file']}) · {file['group']} · " + " / ".join(f"[{spec['label']}]({spec['path']})" for spec in file["specs"]), ""])
        if not by_file[file["file"]]:
            rows.extend(["本文件没有可枚举函数（资源、声明容器或脚本顶层）。", ""])
            continue
        rows.extend(["| 函数／回调 | 类型 | 起止行 | 签名 |", "|---|---|---|---|"])
        for symbol in by_file[file["file"]]:
            safe = lambda value: html.escape(str(value)).replace("|", "&#124;").replace("\n", " ")
            rows.append(f"| <code>{safe(symbol['name'])}</code> | {symbol['kind']} | {symbol['line']}–{symbol['endLine']} | <code>{safe(symbol['signature'])}</code> |<!-- symbol:{symbol['id']} -->")
        rows.append("")
    return "\n".join(rows) + "\n"


def main():
    arguments = argparse.ArgumentParser()
    arguments.add_argument("--root", type=Path, default=ROOT)
    arguments.add_argument("--deps", type=Path, default=ROOT / "build/function-inventory-deps")
    arguments.add_argument("--check", action="store_true")
    args = arguments.parse_args()
    sys.path.insert(0, str(args.deps.resolve()))
    from tree_sitter import Language, Parser
    import tree_sitter_cpp
    import tree_sitter_javascript
    import tree_sitter_c_sharp
    parsers = {"cpp": Parser(Language(tree_sitter_cpp.language())), "javascript": Parser(Language(tree_sitter_javascript.language())), "csharp": Parser(Language(tree_sitter_c_sharp.language()))}
    data = build(args.root.resolve(), parsers)
    if data["errors"]:
        for issue in data["errors"]:
            print(json.dumps(issue, ensure_ascii=False))
        raise SystemExit("Function inventory has unresolved parse/ownership errors")
    outputs = {OUTPUT + ".json": json.dumps(data, ensure_ascii=False, indent=2) + "\n", OUTPUT + ".html": render(data), "Index_1-All.md": render_markdown(data)}
    for file, content in outputs.items():
        path = args.root / file
        if args.check:
            if not path.exists() or path.read_text(encoding="utf-8") != content:
                raise SystemExit("Stale function inventory: " + file)
        else:
            path.write_text(content, encoding="utf-8", newline="\n")
    print(("PASS" if args.check else "Generated") + " function inventory: " + json.dumps(data["counts"], ensure_ascii=False))


if __name__ == "__main__":
    main()
