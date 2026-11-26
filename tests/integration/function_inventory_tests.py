"""语法索引反例：嵌套／重载／默认函数／匿名回调，不执行被解析产品代码。"""
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.dont_write_bytecode = True
sys.path.insert(0, str(ROOT / "build/function-inventory-deps"))
from tree_sitter import Language, Parser
import tree_sitter_cpp
import tree_sitter_javascript
import tree_sitter_c_sharp

spec = importlib.util.spec_from_file_location("function_inventory", ROOT / "scripts/dev/generate-function-inventory.py")
inventory = importlib.util.module_from_spec(spec)
spec.loader.exec_module(inventory)


class InventoryTests(unittest.TestCase):
    def parse(self, source, language="cpp"):
        module = {"cpp": tree_sitter_cpp, "js": tree_sitter_javascript, "csharp": tree_sitter_c_sharp}[language]
        return inventory.parse_source("synthetic", source.encode("utf-8"), Parser(Language(module.language())), language)

    def test_cpp_definitions_declarations_and_lambdas(self):
        source = r'''
        namespace demo {
        struct Value {
            Value() = default;
            Value(const Value&) = delete;
            ~Value() {};
            int get() const { return 1; }
            int get(int n) const { return n; }
            explicit operator bool() const { return true; }
            int operator()(int n) { return n; }
        };
        template<class T> T twice(T n) { return n+n; }
        int declared(int n);
        void (*callback)(int);
        void outer() { auto work=[](int n){ return twice(n); }; work(1); }
        // int invented() { return 0; }
        const char* text=R"(void another() { })";
        }
        '''
        symbols, errors, _ = self.parse(source)
        self.assertEqual(errors, [])
        definitions = [s for s in symbols if s["kind"] == "definition"]
        self.assertEqual(len(definitions), 9)
        self.assertEqual(sum(s["kind"] == "lambda" for s in symbols), 1)
        self.assertTrue(any(s["name"] == "demo::declared" and s["kind"] == "declaration" for s in symbols))
        self.assertTrue(any(s["kind"] == "callable-type" for s in symbols))
        self.assertFalse(any("invented" in s["name"] or "another" in s["name"] for s in symbols))

    def test_cpp_known_grammar_and_real_error(self):
        symbols, errors, notes = self.parse('int WINAPI Entry(){return 0;} void declared(int x = {});')
        self.assertEqual(errors, [])
        self.assertTrue(notes)
        self.assertEqual(len(symbols), 2)
        _, errors, _ = self.parse('int broken( {')
        self.assertTrue(errors)

    def test_javascript_functions_methods_and_callbacks(self):
        symbols, errors, _ = self.parse('export function outer(){return () => 1;} const nested=function inner(){}; class C { get item(){return 1;} async run(){return 2;} }', "js")
        self.assertEqual(errors, [])
        self.assertEqual(len(symbols), 5)
        self.assertTrue(any(s["name"] == "C::run" for s in symbols))
        arrows, errors, _ = self.parse('const next=()=>advance();', "js")
        self.assertEqual(errors, [])
        self.assertEqual(arrows[0]["calls"], ["advance"])

    def test_embedded_csharp_native_declaration(self):
        symbols, errors, _ = self.parse('class Native { public static extern int Ping(int value); int Read(){return 1;} }', "csharp")
        self.assertEqual(errors, [])
        self.assertEqual({s["kind"] for s in symbols}, {"embedded-declaration", "embedded-definition"})

    @unittest.skipUnless(os.name == "nt", "PowerShell AST adapter requires Windows")
    def test_powershell_nested_and_anonymous(self):
        with tempfile.TemporaryDirectory(prefix="cred-symbol-test-") as temp:
            root = Path(temp)
            source = root / "src/pipeline/Test"
            source.mkdir(parents=True)
            contents = '# 中文😀前缀\nfunction Outer { function Inner { 1 } }; $callback={ 2 }; # function Fake {}\nAdd-Type -TypeDefinition @\'\nclass Native { public static extern int Ping(int value); }\n\'@\n'
            (source / "sample.ps1").write_text(contents, encoding="utf-8-sig")
            result = subprocess.run(["powershell.exe", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", str(ROOT / "scripts/dev/function-inventory.ps1"), "-Root", str(root)], capture_output=True, encoding="utf-8-sig", check=True)
            parsed = json.loads(result.stdout)
            self.assertEqual(parsed["errors"], [])
            self.assertEqual({s["name"] for s in parsed["symbols"]}, {"Outer", "Inner", "<scriptblock>"})
            self.assertEqual(len(parsed["embedded"]), 1)
            data = (source / 'sample.ps1').read_bytes().replace(b'\r\n', b'\n')
            for symbol in parsed['symbols']:
                body = data[symbol['start']:symbol['end']].decode('utf-8')
                self.assertTrue(body.startswith('function '+symbol['name']) if symbol['kind']=='definition' else body.startswith('{'))
                self.assertTrue(body.endswith('}'))
            embedded = parsed['embedded'][0]
            body = embedded['source'].encode('utf-8')
            self.assertEqual(data[embedded['start']:embedded['start']+len(body)], body)


if __name__ == "__main__":
    unittest.main()
