"""全量粗筛计数、零命中、无截断和证据边界反例。"""
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('reuse_candidates', ROOT / 'scripts/dev/generate-reuse-candidates.py')
scan = importlib.util.module_from_spec(spec)
spec.loader.exec_module(scan)


class CandidateTests(unittest.TestCase):
    def build_fixture(self, names):
        with tempfile.TemporaryDirectory(prefix='cred-reuse-scan-') as temporary:
            root = Path(temporary)
            files, symbols = [], []
            for i, name in enumerate(names):
                relative = f'src/pipeline/L1-Core/file{i}.cpp'
                path = root / relative
                path.parent.mkdir(parents=True, exist_ok=True)
                data = f'int {name}(){{ return {i}; }}'.encode()
                path.write_bytes(data)
                files.append({'file': relative, 'language': 'cpp', 'sha256': scan.digest(path)})
                symbols.append({'id': relative, 'file': relative, 'name': name, 'kind': 'definition',
                                'line': 1, 'endLine': 1, 'start': 0, 'end': len(data), 'calls': [], 'signature': f'int {name}()'})
            for relative, data in [(scan.INVENTORY, {'files': files, 'symbols': symbols}), (scan.SEMANTIC, {'inputs': {}, 'groups': []})]:
                path = root / relative
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(json.dumps(data), encoding='utf-8')
            path = root / scan.SCRIPT
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text('# synthetic generator', encoding='utf-8')
            return scan.build(root)

    def test_zero_hits_remain_zero_after_listing(self):
        data = self.build_fixture(['shared', 'shared', 'isolated'])
        self.assertEqual(data['counts']['comparedPairs'], 3)
        self.assertEqual(data['counts']['candidatePairs'], 1)
        self.assertEqual(data['counts']['functionsWithCandidates'], 2)
        self.assertEqual(data['counts']['functionsWithoutCandidates'], 1)
        self.assertFalse(data['functions'][-1]['pairIds'])

    def test_no_top_three_truncation(self):
        data = self.build_fixture(['shared'] * 6)
        self.assertEqual(data['counts']['comparedPairs'], 15)
        self.assertEqual(data['counts']['candidatePairs'], 15)
        self.assertTrue(all(len(s['pairIds']) == 5 for s in data['functions']))
        self.assertEqual(len({p['id'] for p in data['pairs']}), 15)

    def test_cross_language_name_is_only_candidate(self):
        a = {'name': 'read_config', 'kind': 'definition', 'file': 'a.cpp', 'calls': []}
        b = {**a, 'file': 'b.ps1'}
        left = scan.features(a, 'int read_config(){ return 1; }')
        right = scan.features(b, 'function read_config { return 2 }')
        evidence, score, _, _ = scan.evidence(a, b, left, right)
        self.assertIn('same_name', evidence)
        self.assertIsNone(score)

    def test_generic_name_is_weak_and_constants_preserved(self):
        a = {'name': 'Text', 'kind': 'definition', 'file': 'a.cpp', 'calls': []}
        b = {**a, 'file': 'b.cpp'}
        left = scan.features(a, 'int Text(){return 1;}')
        right = scan.features(b, 'int Text(){return 2;}')
        evidence, _, _, _ = scan.evidence(a, b, left, right)
        self.assertIn('same_name_weak', evidence)
        self.assertNotEqual(left['shape'], right['shape'])


if __name__ == '__main__':
    unittest.main()
