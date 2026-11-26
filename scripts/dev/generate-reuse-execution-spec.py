"""从最终接口决策生成实施规格，保留尚未执行和行为修正边界。"""
import argparse
import hashlib
import json
from pathlib import Path
import reuse_snapshot

ROOT=Path(__file__).resolve().parents[2]
SPECS=[f'docs/design/engineering/CRED-REUSE-SPEC-{s}.json' for s in ['DATA','UI','RUNTIME']]
ORDER='docs/design/engineering/CRED-REUSE-DELIVERY-ORDER.json'
WORKLIST='docs/design/engineering/CRED-REUSE-UNIFIED-WORKLIST.json'
DOCUMENT='docs/design/engineering/CRED-REUSE-EXECUTION-SPEC.md'


def digest(path):
    return hashlib.sha256(path.read_bytes().replace(b'\r\n',b'\n')).hexdigest()


def require(condition,message):
    if not condition:raise ValueError(message)


def collect(root):
    reuse_snapshot.load_baseline(root)
    groups={};sources={};inputs={}
    for name in SPECS:
        value=json.loads((root/name).read_text(encoding='utf-8'))
        require(value['sources'],'缺少定稿源码依据: '+name)
        for path,sha in value['sources'].items():
            reuse_snapshot.verify_source(root,path,sha)
            sources[path]=sha
        for group in value['groups']:
            require(group['id'] not in groups,'重复接口组')
            require(group['decision'] and group['interfaces'] and group['migrations'] and group['vectors'],'接口规格为空')
            for interface in group['interfaces']:
                require(all(interface.get(f) for f in ['name','signature','owner','contract']),'接口缺少契约/归属')
            for migration in group['migrations']:
                require((root/migration['file']).is_file(),'迁移文件不存在: '+migration['file'])
                require(migration['functions'] and migration['replacement'],'迁移缺少消费者')
                require(migration['behavior'] in ['equivalent','correction'],'必须区分等价与行为修正')
            groups[group['id']]=group
        inputs[name]=digest(root/name)
    require(set(groups)==set('ABCDE'),'接口组未覆盖A-E')
    order=json.loads((root/ORDER).read_text(encoding='utf-8'))
    ledger_path=root/'docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json'
    ledger=json.loads(ledger_path.read_text(encoding='utf-8')) if ledger_path.exists() else {'entries':[]}
    worklist=json.loads((root/WORKLIST).read_text(encoding='utf-8'))
    seen=set();covered=set()
    for stage in order['stages']:
        require(stage['id'] not in seen and set(stage['dependsOn'])<=seen,'阶段依赖必须存在且无环')
        require(set(stage['groups'])<=set(groups),'阶段引用未知接口组')
        require(stage['scope'] and stage['checks'] and stage['exitCriteria'],'阶段缺少验收')
        seen.add(stage['id']);covered.update(stage['workstreams'])
    require(covered=={w['id'] for w in worklist['workstreams']},'10组工作流必须全部安排或明确保留')
    inputs[ORDER]=digest(root/ORDER);inputs[WORKLIST]=digest(root/WORKLIST)
    return {'groups':groups,'order':order,'inputs':inputs,'sources':sources,'implementations':{e['id']:e for e in ledger['entries']}}


def render(data):
    def prose(value):
        return '；'.join(str(x) for x in value) if isinstance(value,list) else str(value)
    lines=['# 统一复用实施规格','',
      '> 文件版号：v2 · 状态：接口已定稿，阶段结果单独记录 · 来源：三份冻结接口规格、已验证源码迁移、10组工作清单和深审矩阵；本页由generate-reuse-execution-spec.py生成。','',
      '本规格完成从“相似候选”到“具体共享接口与消费者迁移”的设计收敛。用户要求先全审后优化，当前沿此顺序完成静态深审；原5项已验证改动不重做。本文中的测试向量是后续验收要求，不是测试已通过。','',
      '## 1. 实施顺序','',
      '8个阶段覆盖10个工作组；阶段包含等价替换和另列的行为修正。每阶段按实际范围拆小批次验证，不把静态设计当成产品完成或减行成果。','']
    for stage in data['order']['stages']:
        entry=data['implementations'].get(stage['id'])
        lines += [f"### {stage['id']} {stage['title']}",'',
          '状态：'+('已实施并验证' if entry and entry['status']=='verified' else '未执行')+'。','',
          '前置：'+(', '.join(stage['dependsOn']) or '无')+'；工作组：'+', '.join(stage['workstreams'])+'。','',
          stage['scope'],'','等价边界：'+stage['equivalent'],'',
          '独立行为修正：'+('；'.join(stage['corrections']) or '无，不借重构改变行为。'),'']
        lines+=['- '+x for x in stage['checks']]+['','退出条件：'+stage['exitCriteria'],'']
        if stage.get('coordination'):lines+=['协作约束：'+stage['coordination'],'']
        if entry:lines+=['实际验证：'+'；'.join(entry['verification']),'']
    lines+=['## 2. 五组接口与迁移契约','']
    for id,group in sorted(data['groups'].items()):
        lines += [f'### {id} 接口组','',group['decision'],'']
        for i in group['interfaces']:
            lines += [f"**{i['name']}**",'','```text',i['signature'],'```','','归属：'+i['owner'],'','契约：'+prose(i['contract']),'']
        lines+=['**消费者迁移**','']
        for m in group['migrations']:
            label='等价替换' if m['behavior']=='equivalent' else '行为修正，单独验证'
            lines += [f"- [{Path(m['file']).name}](../../../{m['file']})：{', '.join(m['functions'])}。{m['replacement']}（{label}）"]
        lines+=['','**验收向量（定稿要求；实际执行结果见阶段记录）**','']
        for v in group['vectors']:lines.append('- '+str(v['input'])+' → '+str(v['expected']))
        lines+=['','**保留／延期设计**','']
        for d in group['deferred']:lines.append('- '+d['item']+'：'+d['reason'])
        lines+=['','**实施约束**','']+['- '+str(v) for v in group['risks']]+['']
    lines+=['## 3. 跟踪与证据','',
      '实现后更新实际实施回执、规模统计和相关源索引；保留本轮定稿所依据的静态审阅。新增相似或当前保留项继续积累在[设计讨论清单](CRED-REUSE-DESIGN-DISCUSSION.md)，不推导为永久不可复用。','',
      '[深审矩阵](CRED-REUSE-DEEP-REVIEW.md) · [五组设计理由](CRED-REUSE-UNIFIED-DESIGN.md) · [实施回执](CRED-REUSE-IMPLEMENTATION.json)','']
    return '\n'.join(lines)


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--check',action='store_true');args=parser.parse_args()
    data=collect(ROOT);text=render(data);path=ROOT/DOCUMENT
    if args.check:require(path.exists() and path.read_text(encoding='utf-8')==text,'实施规格输出过期')
    else:path.write_text(text,encoding='utf-8',newline='\n')
    print('PASS execution specification: 5 groups, '+str(len(data['order']['stages']))+' stages, source fingerprints current')


if __name__=='__main__':main()
