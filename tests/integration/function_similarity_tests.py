"""职责清单反例：拒绝失效成员；结构相似只是候选，不执行产品代码。"""
import copy
import importlib.util
import json
from pathlib import Path
import sys
import unittest

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("similarity", ROOT / "scripts/dev/generate-function-similarity.py")
similarity = importlib.util.module_from_spec(spec)
spec.loader.exec_module(similarity)


class SimilarityTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.registry = json.loads((ROOT / similarity.REGISTRY).read_text(encoding="utf-8"))
        cls.inventory = json.loads((ROOT / similarity.INVENTORY).read_text(encoding="utf-8"))
        cls.data = similarity.build(ROOT, cls.registry, cls.inventory, include_retrieval=False)

    def test_renamed_structure_and_comment(self):
        self.assertEqual(similarity.normalized_shape('int foo(int a){ /* 注释 */ return a + 7; }'),
                         similarity.normalized_shape('int bar(int b){ return b + 7; }'))

    def test_constants_and_operators_not_erased(self):
        shape = similarity.normalized_shape('bool x(){return 7 > 2 && y == "allow";}')
        for changed in ['bool x(){return 8 > 2 && y == "allow";}',
                        'bool x(){return 7 < 2 && y == "allow";}',
                        'bool x(){return 7 > 2 && y == "deny";}']:
            self.assertNotEqual(shape, similarity.normalized_shape(changed))

    def test_stale_member_rejected(self):
        registry = copy.deepcopy(self.registry)
        registry['groups'][0]['members'][0][1] = 'MissingFunctionSynthetic'
        with self.assertRaisesRegex(ValueError, '未匹配具体函数'):
            similarity.build(ROOT, registry, self.inventory, include_retrieval=False)

    def test_duplicate_group_rejected(self):
        registry = copy.deepcopy(self.registry)
        registry['groups'].append(copy.deepcopy(registry['groups'][0]))
        with self.assertRaisesRegex(ValueError, 'duplicate group'):
            similarity.build(ROOT, registry, self.inventory, include_retrieval=False)

    def test_duplicate_member_rejected(self):
        registry = copy.deepcopy(self.registry)
        registry['groups'][0]['members'].append(registry['groups'][0]['members'][0])
        with self.assertRaisesRegex(ValueError, '重复成员'):
            similarity.build(ROOT, registry, self.inventory, include_retrieval=False)

    def test_coverage_is_partition_not_membership_sum(self):
        grouped = {m['id'] for g in self.data['groups'] for m in g['members']}
        ungrouped = {m['id'] for m in self.data['ungrouped']}
        definitions = {s['id'] for s in self.inventory['symbols'] if s['kind'] not in similarity.EXCLUDED}
        self.assertFalse(grouped & ungrouped)
        self.assertEqual(grouped | ungrouped, definitions)
        self.assertEqual(len(definitions), sum(v['definitions'] for v in self.data['layerCoverage'].values()))
        self.assertEqual(len(grouped), self.data['counts']['uniqueGroupedFunctions'])
        self.assertGreater(self.data['counts']['memberships'], len(grouped))

    def test_header_and_implementation_candidates_and_exclusion(self):
        left = 'int Alpha(int a){return helper(a)+helper(a+1)+helper(a+2)+helper(a+3);}'
        right = 'int Beta(int b){return helper(b)+helper(b+1)+helper(b+2)+helper(b+3);}'
        symbols = [dict(id='a', name='Alpha', file='a.h', start=0, end=len(left), bodyHash='x', tokens=40, calls=['helper']),
                   dict(id='b', name='Beta', file='b.cpp', start=0, end=len(right), bodyHash='y', tokens=40, calls=['helper'])]
        sources = {'a.h': left.encode(), 'b.cpp': right.encode()}
        pairs, total = similarity.retrieve(symbols, sources, set())
        self.assertEqual(total, 1)
        self.assertEqual(pairs[0]['status'], '检索候选／待语义审阅')
        self.assertEqual(similarity.retrieve(symbols, sources, {('a', 'b')}), ([], 0))


if __name__ == '__main__':
    unittest.main()
