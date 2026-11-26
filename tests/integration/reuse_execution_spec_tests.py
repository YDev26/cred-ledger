"""实施规格必须覆盖既有工作组，并拒绝循环依赖、源码漂移及模糊变更类型。"""
import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode=True
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'scripts/dev'))
spec=importlib.util.spec_from_file_location('execution_spec',ROOT/'scripts/dev/generate-reuse-execution-spec.py')
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
import reuse_snapshot


class ExecutionSpecTests(unittest.TestCase):
    def setUp(self):
        temporary=tempfile.TemporaryDirectory(prefix='cred-spec-test-');self.addCleanup(temporary.cleanup);self.root=Path(temporary.name)
        p=self.root/'src/pipeline/test.cpp';p.parent.mkdir(parents=True);p.write_text('void test() {}',encoding='utf-8')
        source='src/pipeline/test.cpp'
        group=lambda id:{'id':id,'decision':'合成规格','interfaces':[{'name':'test','signature':'void test();','owner':source,'contract':'只读'}],
            'migrations':[{'file':source,'functions':['test'],'replacement':'共享入口','behavior':'equivalent','dependsOn':[]}],
            'vectors':[{'input':'空输入','expected':'不改变数据'}],'deferred':[],'risks':[]}
        for file,ids in zip(module.SPECS,['AC','BE','D']):
            self.write(file,{'groups':[group(id) for id in ids],'sources':{source:module.digest(self.root/source)}})
        self.write(module.WORKLIST,{'workstreams':[{'id':'U01'},{'id':'U02'}]})
        self.write(module.ORDER,{'stages':[
            {'id':'R01','dependsOn':[],'groups':['A','C'],'workstreams':['U01'],'scope':'读','checks':['反例'],'exitCriteria':'通过'},
            {'id':'R02','dependsOn':['R01'],'groups':['B','D','E'],'workstreams':['U02'],'scope':'写','checks':['反例'],'exitCriteria':'通过'}]})

    def write(self,path,data):
        p=self.root/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(data,ensure_ascii=False),encoding='utf-8')

    def edit(self,path,fn):
        data=json.loads((self.root/path).read_text(encoding='utf-8'));fn(data);self.write(path,data)

    def test_complete(self):
        self.assertEqual(len(module.collect(self.root)['groups']),5)

    def test_forward_or_cyclic_dependency_rejected(self):
        self.edit(module.ORDER,lambda d:d['stages'][0].update(dependsOn=['R02']))
        with self.assertRaisesRegex(ValueError,'无环'):module.collect(self.root)

    def test_workstream_omission_rejected(self):
        self.edit(module.ORDER,lambda d:d['stages'][1].update(workstreams=[]))
        with self.assertRaisesRegex(ValueError,'工作流'):module.collect(self.root)

    def test_source_drift_rejected(self):
        (self.root/'src/pipeline/test.cpp').write_text('changed',encoding='utf-8')
        with self.assertRaisesRegex(ValueError,'源码指纹已变化'):module.collect(self.root)

    def test_unclear_change_type_rejected(self):
        self.edit(module.SPECS[0],lambda d:d['groups'][0]['migrations'][0].update(behavior='cleanup'))
        with self.assertRaisesRegex(ValueError,'区分等价'):module.collect(self.root)


class ReviewSnapshotTests(unittest.TestCase):
    """历史审阅只能通过有证据的源码迁移连接到当前实现。"""
    def setUp(self):
        temporary=tempfile.TemporaryDirectory(prefix='cred-snapshot-test-')
        self.addCleanup(temporary.cleanup)
        self.addCleanup(reuse_snapshot.load_baseline.cache_clear)
        self.root=Path(temporary.name)
        self.source='src/pipeline/test.cpp'
        self.before=self.digest('before\n');self.after=self.digest('after\n')
        self.write(self.source,'after\n')
        self.baseline={'artifacts':{'inventory.json':'{"old":true}\n'},
            'sourceHashes':{self.source:self.before},'sourceLineCounts':{self.source:1}}
        raw=json.dumps(self.baseline,ensure_ascii=False)
        self.write(reuse_snapshot.BASELINE,raw)
        self.ledger={'analysisBaselineSha256':self.digest(raw),'entries':[
            {'id':'R01','status':'verified','sources':{self.source:self.after}}],
            'sourceTransitions':[{'stage':'R01','file':self.source,'before':self.before,'after':self.after}]}
        self.save_ledger()

    @staticmethod
    def digest(value):return hashlib.sha256(value.encode('utf-8')).hexdigest()

    def write(self,path,value):
        target=self.root/path;target.parent.mkdir(parents=True,exist_ok=True)
        target.write_text(value,encoding='utf-8')

    def save_ledger(self):self.write(reuse_snapshot.LEDGER,json.dumps(self.ledger))

    def test_verified_transition_preserves_review(self):
        reuse_snapshot.verify_source(self.root,self.source,self.before)
        self.assertEqual(reuse_snapshot.sha(self.root,self.source),self.before)
        self.assertEqual(reuse_snapshot.read(self.root,'inventory.json'),{'old':True})
        self.assertEqual(reuse_snapshot.source_lines(self.root,self.source),1)

    def test_unregistered_change_rejected(self):
        self.ledger['sourceTransitions']=[];self.save_ledger()
        with self.assertRaisesRegex(ValueError,'未被实施回执解释'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)

    def test_unverified_stage_rejected(self):
        self.ledger['entries'][0]['status']='pending';self.save_ledger()
        with self.assertRaisesRegex(ValueError,'未验证'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)

    def test_wrong_current_source_rejected(self):
        self.write(self.source,'unexpected\n')
        with self.assertRaisesRegex(ValueError,'未被实施回执解释'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)

    def test_baseline_tamper_rejected(self):
        self.write(reuse_snapshot.BASELINE,'{}')
        with self.assertRaisesRegex(ValueError,'基线摘要不匹配'):
            reuse_snapshot.load_baseline(self.root)

    def test_stage_evidence_mismatch_rejected(self):
        self.ledger['entries'][0]['sources'][self.source]=self.before;self.save_ledger()
        with self.assertRaisesRegex(ValueError,'实施证据不匹配'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)

    def add_second_stage(self):
        final=self.digest('final\n')
        self.write(self.source,'final\n')
        self.ledger['entries'].append({'id':'R02','status':'verified','sources':{self.source:final}})
        self.ledger['sourceTransitions'].append({'stage':'R02','file':self.source,'before':self.after,'after':final})
        self.save_ledger()

    def test_multiple_stages_preserve_earlier_evidence(self):
        self.add_second_stage()
        reuse_snapshot.verify_source(self.root,self.source,self.before)
        reuse_snapshot.verify_source(self.root,self.source,self.after)

    def test_missing_intermediate_stage_rejected(self):
        self.add_second_stage()
        self.ledger['sourceTransitions'].pop(0);self.save_ledger()
        with self.assertRaisesRegex(ValueError,'未被实施回执解释'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)

    def test_test_maintenance_transition(self):
        source='tests/ui/synthetic.cpp';self.write(source,'after\n')
        entry={'id':'REL07','kind':'test-harness','status':'verified','sources':{source:self.after}}
        self.ledger['maintenance']=[entry]
        self.ledger['sourceTransitions'].append({'stage':'REL07','file':source,'before':self.before,'after':self.after})
        self.save_ledger();reuse_snapshot.verify_source(self.root,source,self.before)
        entry['status']='pending';self.save_ledger()
        with self.assertRaisesRegex(ValueError,'未验证'):
            reuse_snapshot.verify_source(self.root,source,self.before)

    def test_test_maintenance_cannot_authorize_product(self):
        self.ledger['entries']=[]
        self.ledger['maintenance']=[{'id':'R01','kind':'test-harness','status':'verified','sources':{self.source:self.after}}]
        self.save_ledger()
        with self.assertRaisesRegex(ValueError,'未验证'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)

    def test_verified_correction_preserves_prior_review(self):
        self.ledger['entries']=[]
        entry={'id':'R01','kind':'bug-fix','status':'verified','reason':'synthetic defect','verification':['focused check'],'sources':{self.source:self.after}}
        self.ledger['corrections']=[entry];self.save_ledger()
        reuse_snapshot.verify_source(self.root,self.source,self.before)
        entry['verification']=[];self.save_ledger()
        with self.assertRaisesRegex(ValueError,'未验证'):
            reuse_snapshot.verify_source(self.root,self.source,self.before)


if __name__=='__main__':unittest.main()
