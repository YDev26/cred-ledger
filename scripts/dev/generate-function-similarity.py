"""人工职责对照与结构检索分开生成；同一职责不自动等于可合并。"""
import argparse
from collections import Counter, defaultdict
import difflib
import hashlib
import html
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
REGISTRY = "scripts/dev/function-similarity.json"
INVENTORY = "docs/guide/function-index.json"
DOCUMENT = "docs/design/engineering/CRED-FUNCTION-SIMILARITY.md"
OUTPUT = "docs/guide/function-similarity"
EXCLUDED = {"declaration", "callable-type", "embedded-declaration"}
KEYWORDS = set("if else for while do return switch case break continue try catch throw const static constexpr auto void bool int char wchar_t string std true false null nullptr new delete sizeof await async function let var typeof in of this class public private protected yield def lambda and or not".split())
TOKENS = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_$][\w$]*|\d+(?:\.\d+)?|[^\s]', re.M)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def words(name):
    return {part.lower() for part in re.sub(r"([a-z])([A-Z])", r"\1 \2", name).replace("_", " ").replace("-", " ").split() if len(part) > 2}


def normalized_shape(source):
    """仅作检索：按首次出现次序重命名标识符，保留关键字、常量与运算符。"""
    identities, shape = {}, []
    for token in TOKENS.findall(source):
        if token.startswith("//") or token.startswith("/*"):
            continue
        if re.fullmatch(r"[A-Za-z_$][\w$]*", token) and token not in KEYWORDS:
            token = identities.setdefault(token, "ID" + str(len(identities)))
        shape.append(token)
    return shape


def retrieve(symbols, sources, explicit_pairs):
    """结构近似加名称／调用交集补漏；每函数前三个，分数不是语义概率。"""
    values = []
    for symbol in symbols:
        if not symbol.get("bodyHash") or symbol.get("tokens", 0) < 24:
            continue
        source = sources[symbol["file"]][symbol["start"]:symbol["end"]].decode("utf-8")
        shape = normalized_shape(source)
        calls = {re.split(r"::|->|\.", call)[-1] for call in symbol["calls"]} - {"empty", "size", "begin", "end", "find", "get", "value", "data", "string", "move"}
        name = words(symbol["name"].split("::")[-1]) - {"proc", "get", "set"}
        values.append((symbol, shape, calls, name))
    buckets = defaultdict(list)
    for index, (symbol, _, _, _) in enumerate(values):
        extension = Path(symbol["file"]).suffix
        buckets["cpp" if extension in {".cpp", ".h"} else extension].append(index)
    all_pairs, best = {}, defaultdict(list)
    for bucket in buckets.values():
        for position, a in enumerate(bucket):
            left, lshape, lcalls, lname = values[a]
            for b in bucket[position + 1:]:
                right, rshape, rcalls, rname = values[b]
                key = tuple(sorted((left["id"], right["id"])))
                if key in explicit_pairs or min(len(lshape), len(rshape)) / max(len(lshape), len(rshape)) < 0.72:
                    continue
                if not (lcalls & rcalls or lname & rname):
                    continue
                # 先廉价比较多重token交集，避免对明显不同函数做长序列匹配。
                left_counts, right_counts = Counter(lshape), Counter(rshape)
                upper = 2 * sum((left_counts & right_counts).values()) / (len(lshape) + len(rshape))
                if upper < 0.78:
                    continue
                ratio = difflib.SequenceMatcher(None, lshape, rshape, autojunk=False).ratio()
                if ratio < 0.78:
                    continue
                pair = {"left": key[0], "right": key[1], "shapeScore": round(ratio, 4), "sharedCalls": sorted(lcalls & rcalls), "sharedNameWords": sorted(lname & rname), "status": "检索候选／待语义审阅"}
                all_pairs[key] = pair
                best[key[0]].append(key)
                best[key[1]].append(key)
    selected = set()
    for keys in best.values():
        selected.update(sorted(keys, key=lambda key: (-all_pairs[key]["shapeScore"], key))[:3])
    return sorted((all_pairs[key] for key in selected), key=lambda pair: (-pair["shapeScore"], pair["left"], pair["right"])), len(all_pairs)


def build(root, registry=None, inventory=None, include_retrieval=True):
    registry = registry or json.loads((root / REGISTRY).read_text(encoding="utf-8"))
    inventory = inventory or json.loads((root / INVENTORY).read_text(encoding="utf-8"))
    symbols = [symbol for symbol in inventory["symbols"] if symbol["kind"] not in EXCLUDED]
    files = {file["file"]: file for file in inventory["files"]}
    sources = {file: (root / file).read_bytes().replace(b"\r\n", b"\n") for file in files}
    for file, entry in files.items():
        if Path(file).suffix in {".cpp", ".h", ".mjs", ".js", ".ps1", ".jsonl", ".json", ".svg", ".manifest", ".rc", ".txt"} and sha(sources[file]) != entry["sha256"]:
            raise ValueError("先更新逐函数索引: " + file)
    groups, covered, explicit_pairs, ids = [], set(), set(), set()
    for entry in registry["groups"]:
        if entry["id"] in ids:
            raise ValueError("duplicate group: " + entry["id"])
        ids.add(entry["id"])
        members, seen = [], set()
        for file, requested, role in entry["members"]:
            for name in requested.split(","):
                matches = [symbol for symbol in symbols if Path(symbol["file"]).name == file and symbol["name"].split("::")[-1] == name]
                if not matches:
                    raise ValueError(entry["id"] + " 未匹配具体函数: " + file + ":" + name)
                for symbol in matches:
                    if symbol["id"] in seen:
                        raise ValueError(entry["id"] + " 重复成员: " + symbol["id"])
                    seen.add(symbol["id"])
                    item = dict(symbol)
                    item.update(role=role, specs=files[symbol["file"]]["specs"], bodyFingerprint=sha(sources[symbol["file"]][symbol["start"]:symbol["end"]]))
                    members.append(item)
                    covered.add(symbol["id"])
        if len(members) < 2:
            raise ValueError(entry["id"] + " 职责对照至少需要两个成员")
        members.sort(key=lambda symbol: (symbol["file"], symbol["line"]))
        for i, left in enumerate(members):
            for right in members[i + 1:]:
                explicit_pairs.add(tuple(sorted((left["id"], right["id"]))))
        groups.append({**entry, "members": members})
    pairs, raw_count = retrieve(symbols, sources, explicit_pairs) if include_retrieval else ([], 0)
    layers = defaultdict(lambda: {"definitions": 0, "grouped": 0, "ungrouped": 0})
    for symbol in symbols:
        layer = symbol["file"].split("/")[2]
        layers[layer]["definitions"] += 1
        layers[layer]["grouped" if symbol["id"] in covered else "ungrouped"] += 1
    return {"version": 1, "inputs": {REGISTRY: sha((root / REGISTRY).read_bytes().replace(b"\r\n", b"\n")), INVENTORY: sha((root / INVENTORY).read_bytes().replace(b"\r\n", b"\n")), "scripts/dev/generate-function-similarity.py": sha((root / "scripts/dev/generate-function-similarity.py").read_bytes().replace(b"\r\n", b"\n"))}, "groups": groups, "retrievalPairs": pairs,
            "ungrouped": [{"id": s["id"], "name": s["name"], "file": s["file"], "line": s["line"], "kind": s["kind"], "group": s["group"], "status": "尚未进入人工职责组，不等于无相似实现"} for s in symbols if s["id"] not in covered],
            "symbols": {s["id"]: {"name": s["name"], "file": s["file"], "line": s["line"], "kind": s["kind"]} for s in symbols},
            "layerCoverage": dict(sorted(layers.items())),
            "counts": {"responsibilityGroups": len(groups), "uniqueGroupedFunctions": len(covered), "memberships": sum(len(g["members"]) for g in groups), "allFunctionDefinitions": len(symbols), "definitionKinds": dict(Counter(s["kind"] for s in symbols)), "ungroupedFunctions": len(symbols) - len(covered), "retrievalPairsBeforeLimit": raw_count, "retrievalPairs": len(pairs), "decisions": dict(Counter(g["decision"] for g in groups))}}


def markdown(data):
    safe = lambda text: html.escape(str(text)).replace("|", "&#124;").replace("\n", " ")
    c = data["counts"]
    lines = ["# 函数职责相似性与复用清单", "", "> 文件版号：v1 · 状态：职责对照与检索候选分开登记 · 来源：人工职责规则、当前源码语法索引及调用位置；由scripts/dev/generate-function-similarity.py生成，修改规则文件后重新生成。", "", "## 1. 当前覆盖与判据", "",
             "这份清单比较职责、输入、输出和副作用，不把函数体相同当作唯一依据。每组是职责相关集合，**不代表组内所有函数两两重复**；上下游步骤、调用者与共享实现也可能在一组中。决策只适用于表内描述的公共部分，不是自动批准合并。", "",
             f"当前有 **{c['responsibilityGroups']}组**，覆盖 **{c['uniqueGroupedFunctions']}个不同函数/匿名块**，共{c['memberships']}个组内条目；同一函数可参与多个职责组。全部源级函数定义共{c['allFunctionDefinitions']}个。另有{c['ungroupedFunctions']}个未进入人工职责组，列于机器清单，不将其视为没有相似实现。声明不计入本次函数数。", "",
             f"结构检索额外留下{c['retrievalPairs']}对待审候选（阈值筛出{c['retrievalPairsBeforeLimit']}对，每函数选前三个后取并集去重；被另一函数选中可使一函数最终出现超过三次）。采用同语言标识符重命名后的token序列、名称词和调用交集，C++头文件与实现一起比较，阈值0.78、长度比至少0.72、至少24个函数体token。**分数不是语义概率，候选数不是重复函数总数。** 正则token化仅用于检索，不是语法解析器；跨语言职责由人工组对照，检索不覆盖所有近似实现。", "",
             "[全部函数](../../../Index_1-All.md) · [交互对照](../../guide/function-similarity.html) · [完整JSON及未分组函数](../../guide/function-similarity.json) · [复用原则](CRED-FUNCTION-AUDIT.md) · [当前验证](../../log/STATUS.md)", "",
             "### 分层覆盖", "", "先看公共基础，再向领域和装配层核对。分组数量只表示进入职责对照，不能作为函数已经逐行审阅的比例；匿名回调也单独计数。", "", "| 层／领域 | 全部定义及匿名块 | 已进入职责组 | 未进入职责组 |", "|---|---:|---:|---:|"]
    for layer, counts in data["layerCoverage"].items():
        lines.append(f"| {layer} | {counts['definitions']} | {counts['grouped']} | {counts['ungrouped']} |")
    lines.extend(["", "## 2. 按职责的具体对照", ""])
    for group in data["groups"]:
        lines.extend([f"### {group['id']} {group['title']}", "", f"**决策：{group['decision']}**。共同职责：{group['shared']}", "", f"差异与禁止误合并：{group['differences']}", "", f"复用位置／下一步：{group['target']} 验收关注：{group['verify']}", "", "| 具体函数／位置 | 本组角色 | 契约／规范 |", "|---|---|---|"])
        for member in group["members"]:
            specs = " / ".join(f"[{spec['label']}](../../../{spec['path']})" for spec in member["specs"])
            lines.append(f"| <code>{safe(member['name'])}</code><br>[{safe(Path(member['file']).name)}](../../../{member['file']})：{member['line']} | {safe(member['role'])}；{member['kind']} | {specs} |")
        lines.append("")
    lines.extend(["## 3. 结构检索候选（尚未逐对语义审阅）", "", "以下列表用于补漏，不计入上述职责组的人工判断。匿名块与外层函数可能结构相近但副作用不同，不能按分数自动合并。", "", "| 函数A | 函数B | 结构分数 | 共同调用／名称词 |", "|---|---|---:|---|"])
    for pair in data["retrievalPairs"]:
        a, b = data["symbols"][pair["left"]], data["symbols"][pair["right"]]
        linked = lambda s: f"[{safe(s['name'])}](../../../{s['file']})：{s['line']}"
        evidence = ", ".join(pair["sharedCalls"] + pair["sharedNameWords"])
        lines.append(f"| {linked(a)} | {linked(b)} | {pair['shapeScore']:.4f} | {safe(evidence)} |")
    lines.extend(["", "## 4. 后续顺序与维护", "", "S02严格布尔读取及首批字段初始化已共享，实际状态见替换设计与实施回执。后续优先核对S11有限文件读取、S13唯一定位、S36其余字段定义和S42引用选择；修改前逐个确认类型、缺省、错误和调用者。S18/19/26/27/31/33涉及并发、授权及生命周期，不因结构分数高直接合并。", "",
                  "规则文件逐项指定文件与函数；删除／改名会使生成失败。输出记录源码指纹、调用者候选、规范、角色及未分组名单。执行CTest或只读检查时会拒绝源码／规则漂移后的旧报告，但自动重生成仍不等于人工审阅通过。", "",
                  "复现：先运行逐函数生成器，再运行`python scripts/dev/generate-function-similarity.py`；`--check`只读比较。检索是补漏工具，未分组函数和低于阈值的不同写法仍需后续审阅。没有全部语义相似函数已经找齐的保证。", ""])
    return "\n".join(lines)


def viewer(data):
    payload = json.dumps(data, ensure_ascii=False, separators=(",", ":")).replace("<", "\\u003c")
    return '''<!doctype html><html lang="zh-CN"><meta charset="utf-8"><title>函数职责相似性</title><style>body{font:15px system-ui;margin:24px;background:#f7faf9;color:#173a36}input,select{padding:9px;margin:5px}section{background:white;padding:18px;margin:18px 0;border:1px solid #d6e5df}td{padding:8px;border-bottom:1px solid #ddd;vertical-align:top}table{width:100%;border-collapse:collapse}code{overflow-wrap:anywhere}p{line-height:1.65}</style><h1>函数职责相似性</h1><p>职责相关不等于两两重复。人工职责组与结构候选分开；没有全量语义审阅完成的声明。</p><p id="summary"></p><input id="query" placeholder="搜索函数、职责或文件" size="44"><select id="mode"><option value="groups">职责对照</option><option value="pairs">结构检索候选</option><option value="ungrouped">尚未分组</option></select><div id="content"></div><script type="application/json" id="data">''' + payload + r'''</script><script>
const data=JSON.parse(document.getElementById('data').textContent),query=document.getElementById('query'),mode=document.getElementById('mode'),content=document.getElementById('content');
const esc=value=>String(value).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
document.getElementById('summary').textContent=data.counts.responsibilityGroups+'个职责组 · '+data.counts.uniqueGroupedFunctions+'个不同函数/匿名块进入对照 · '+data.counts.retrievalPairs+'对额外候选 · '+data.counts.ungroupedFunctions+'项尚未分组。搜索可查看全部未分组记录。';
const link=s=>'<a href="../../'+esc(s.file)+'">'+esc(s.name)+' — '+esc(s.file)+':'+s.line+'</a>';
function render(){const q=query.value.toLowerCase(),match=x=>!q||JSON.stringify(x).toLowerCase().includes(q);if(mode.value==='groups'){content.innerHTML=data.groups.filter(match).map(g=>'<section><h2>'+g.id+' '+esc(g.title)+'</h2><b>'+esc(g.decision)+'</b><p>'+esc(g.shared)+'</p><p>差异：'+esc(g.differences)+'</p><p>复用：'+esc(g.target)+'<br>验收：'+esc(g.verify)+'</p><table>'+g.members.map(m=>'<tr><td>'+link(m)+'</td><td>'+esc(m.role)+'</td><td><details><summary>签名与调用者候选</summary><code>'+esc(m.signature)+'</code><p>'+esc(m.candidateCallers.join(', '))+'</p></details></td></tr>').join('')+'</table></section>').join('');}else if(mode.value==='pairs'){content.innerHTML=data.retrievalPairs.filter(p=>match([p,data.symbols[p.left],data.symbols[p.right]])).map(p=>'<section><b>待语义审阅 · 结构分数 '+p.shapeScore+'</b><p>'+link(data.symbols[p.left])+'</p><p>'+link(data.symbols[p.right])+'</p><p>共同调用：'+esc(p.sharedCalls.join(', '))+'</p></section>').join('');}else{const values=data.ungrouped.filter(match);content.innerHTML='<p>'+values.length+'项；显示前300项，搜索可定位全部记录。</p>'+values.slice(0,300).map(s=>'<p>'+link(s)+' · 尚未语义分组</p>').join('');}}query.oninput=mode.onchange=render;render();
</script></html>'''


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, default=ROOT)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    result = build(args.root)
    for path, value in {DOCUMENT: markdown(result), OUTPUT + ".json": json.dumps(result, ensure_ascii=False, indent=2) + "\n", OUTPUT + ".html": viewer(result)}.items():
        target = args.root / path
        if args.check:
            if not target.exists() or target.read_text(encoding="utf-8") != value:
                raise SystemExit("Stale semantic report: " + path)
        else:
            target.write_text(value, encoding="utf-8", newline="\n")
    print(("PASS" if args.check else "Generated") + " semantic report: " + json.dumps(result["counts"], ensure_ascii=False))


if __name__ == "__main__":
    main()
