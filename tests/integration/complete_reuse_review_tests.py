"""全量核对的覆盖反例：不能少项、重复或把证据不足偷偷计作结论。"""
import copy
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'scripts/dev'))
spec = importlib.util.spec_from_file_location('complete_review', ROOT / 'scripts/dev/generate-complete-reuse-review.py')
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class FullReviewTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='cred-full-review-')
        self.root = Path(self.temp.name)
        self.addCleanup(self.temp.cleanup)
        definitions = [{'id': id, 'name': id, 'file': 'src/pipeline/L1-Core/'+id+'.h', 'line': 1, 'kind': 'definition'} for id in ['a', 'b', 'z']]
        files = []
        for s in definitions:
            p = self.root/s['file']
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text('int '+s['name']+'(){return 1;}\n', encoding='utf-8')
            files.append({'file': s['file'], 'language': 'cpp', 'sha256': module.sha(self.root, s['file'])})
        self.write(module.INVENTORY, {'files': files, 'symbols': definitions})
        self.write(module.SCAN, {'pairs': [{'id': 'pair-ab', 'left': 'a', 'right': 'b'}], 'functions': [{'id': s['id'], 'pairIds': [] if s['id']=='z' else ['pair-ab']} for s in definitions]})
        inputs = {p: module.sha(self.root, p) for p in [module.INVENTORY, module.SCAN]}
        self.write(module.ASSIGNMENT, {'inputs': inputs, 'pairs': {'foundation': ['pair-ab'], 'presentation': [], 'runtime': []}, 'zeroHitFunctions': {'foundation': [], 'presentation': ['z'], 'runtime': []}})
        for area, file in module.REVIEWS.items():
            review = {'reviewer': area, 'inputs': inputs, 'method': '合成证据覆盖验证', 'pairReviews': [], 'zeroHitReviews': [], 'opportunities': [], 'limits': []}
            if area=='foundation':
                review['pairReviews']=[{'id': 'pair-ab', 'verdict': 'uncertain', 'reason': '此处明确保留证据不足，不能认为已经确认等价。', 'evidenceIds': ['a', 'b']}]
            if area=='presentation':
                review['zeroHitReviews']=[{'id': 'z', 'status': 'needs-deeper-review', 'reason': '合成复杂流程保留为待核对项。', 'relatedIds': []}]
            self.write(file, review)
        self.write(module.SCRIPT, {})
        self.write(module.WORKLIST, {'workstreams': []})

    def write(self, path, value):
        p = self.root/path
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(json.dumps(value, ensure_ascii=False), encoding='utf-8')

    def update(self, area, change):
        p = module.REVIEWS[area]
        data = module.read(self.root, p)
        change(data)
        self.write(p, data)

    def test_full_coverage_preserves_uncertainty(self):
        result = module.build(self.root)
        self.assertEqual(result['counts']['pairReviews'], 1)
        self.assertEqual(result['counts']['zeroHitReviews'], 1)
        self.assertEqual(result['counts']['needsDeeperReview'], 2)

    def test_missing_pair_rejected(self):
        self.update('foundation', lambda d: d['pairReviews'].clear())
        with self.assertRaisesRegex(ValueError, '候选缺1'):
            module.build(self.root)

    def test_duplicate_pair_rejected(self):
        self.update('foundation', lambda d: d['pairReviews'].append(copy.deepcopy(d['pairReviews'][0])))
        with self.assertRaisesRegex(ValueError, '重复候选'):
            module.build(self.root)

    def test_wrong_evidence_rejected(self):
        self.update('foundation', lambda d: d['pairReviews'][0].update(evidenceIds=['a']))
        with self.assertRaisesRegex(ValueError, '候选证据错误'):
            module.build(self.root)

    def test_possible_reuse_requires_known_counterpart(self):
        self.update('presentation', lambda d: d['zeroHitReviews'][0].update(status='possible-reuse'))
        with self.assertRaisesRegex(ValueError, '缺少对照对象'):
            module.build(self.root)

    def test_source_drift_rejected(self):
        (self.root/'src/pipeline/L1-Core/a.h').write_text('changed', encoding='utf-8')
        with self.assertRaisesRegex(ValueError, '源码指纹'):
            module.build(self.root)

    def test_interface_reference_does_not_increase_definition_count(self):
        inventory = module.read(self.root, module.INVENTORY)
        inventory['symbols'].append({'id': 'decl-a', 'name': 'a', 'file': 'src/pipeline/L1-Core/a.h', 'line': 1, 'kind': 'declaration'})
        self.write(module.INVENTORY, inventory)
        assignment = module.read(self.root, module.ASSIGNMENT)
        assignment['inputs'][module.INVENTORY] = module.sha(self.root, module.INVENTORY)
        self.write(module.ASSIGNMENT, assignment)
        for area in module.AREAS:
            self.update(area, lambda d: d.update(inputs=assignment['inputs']))
        self.update('presentation', lambda d: d['zeroHitReviews'][0].update(status='possible-reuse', relatedIds=['decl-a']))
        result = module.build(self.root)
        self.assertEqual(result['counts']['sourceDefinitions'], 3)
        self.assertEqual(result['symbols']['decl-a']['kind'], 'declaration')


if __name__=='__main__':
    unittest.main()
