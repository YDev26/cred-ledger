"""深审覆盖与证据矩阵反例，不执行产品或真实账户操作。"""
import copy
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode=True
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'scripts/dev'))
spec=importlib.util.spec_from_file_location('deep',ROOT/'scripts/dev/generate-reuse-deep-review.py')
deep=importlib.util.module_from_spec(spec)
spec.loader.exec_module(deep)


class DeepReviewTests(unittest.TestCase):
    def write(self,path,data):
        p=self.root/path;p.parent.mkdir(parents=True,exist_ok=True)
        p.write_text(json.dumps(data,ensure_ascii=False),encoding='utf-8')

    def setUp(self):
        temp=tempfile.TemporaryDirectory(prefix='cred-deep-review-');self.addCleanup(temp.cleanup);self.root=Path(temp.name)
        source='src/pipeline/L1-Core/test.h';p=self.root/source;p.parent.mkdir(parents=True);p.write_text('void a() {}\n',encoding='utf-8')
        self.write(deep.INVENTORY,{'files':[{'file':source,'language':'cpp','sha256':deep.sha(self.root,source)}],
            'symbols':[{'id':id,'name':id,'file':source,'line':1,'kind':'definition'} for id in ['a','b','z']]})
        self.write(deep.INITIAL,{'pairReviews':[{'id':'p','left':'a','right':'b','verdict':'uncertain'}],
            'zeroHitReviews':[{'id':'z','status':'needs-deeper-review'}]})
        inputs={p:deep.sha(self.root,p) for p in [deep.INVENTORY,deep.INITIAL]}
        self.write(deep.ASSIGNMENT,{'inputs':inputs,'pairs':{'events':['p'],'data':[],'runtime':[]},
            'functions':{'events':['z'],'data':[],'runtime':[]}})
        branch={field:'明确合成内容' for field in ['trigger','reads','writes','lifetime','error','common','separate']}
        for area,path in deep.REVIEWS.items():
            value={'reviewer':area,'inputs':inputs,'method':'合成矩阵反例','matrices':[],'resolutions':[],'designQuestions':[],'limits':[]}
            if area=='events':
                value['matrices']=[{'id':'m','title':'合成范围','symbolIds':['a','b','z'],'branches':[branch],
                    'evidence':[{'file':source,'line':1,'detail':'合成函数'}]}]
                value['resolutions']=[{'kind':kind,'id':id,'decision':'shared-core','matrixIds':['m'],'reason':'同义合成片段',
                    'proposal':'只共享合成片段','remainingEvidence':[]} for kind,id in [('pair','p'),('function','z')]]
            self.write(path,value)
        self.write(deep.SCRIPT,{})

    def change(self,update):
        path=deep.REVIEWS['events'];value=deep.read(self.root,path);update(value);self.write(path,value)

    def test_complete(self):
        data=deep.build(self.root);self.assertEqual(data['counts']['records'],2);self.assertEqual(data['counts']['matrices'],1)

    def test_missing_record(self):
        self.change(lambda d:d['resolutions'].pop())
        with self.assertRaisesRegex(ValueError,'遗漏或重复'):deep.build(self.root)

    def test_unrelated_matrix(self):
        self.change(lambda d:d['matrices'][0].update(symbolIds=['a','z']))
        with self.assertRaisesRegex(ValueError,'未覆盖'):deep.build(self.root)

    def test_runtime_gap_must_be_explicit(self):
        self.change(lambda d:d['resolutions'][0].update(decision='runtime-evidence'))
        with self.assertRaisesRegex(ValueError,'缺少什么验证'):deep.build(self.root)

    def test_design_decision_needs_question(self):
        self.change(lambda d:d['resolutions'][0].update(decision='design-choice'))
        with self.assertRaisesRegex(ValueError,'具体设计选择'):deep.build(self.root)

    def test_failure_branch_required(self):
        self.change(lambda d:d['matrices'][0]['branches'][0].pop('error'))
        with self.assertRaisesRegex(ValueError,'分支缺少error'):deep.build(self.root)

    def test_invalid_source_line(self):
        self.change(lambda d:d['matrices'][0]['evidence'][0].update(line=100))
        with self.assertRaisesRegex(ValueError,'无效证据位置'):deep.build(self.root)


if __name__=='__main__':unittest.main()
