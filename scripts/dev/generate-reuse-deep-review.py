"""保留初审快照，把深审矩阵与原未决ID逐项对应，不用改状态凑完成度。"""
import argparse
from collections import Counter
import hashlib
import html
import json
from pathlib import Path
import reuse_snapshot

ROOT = Path(__file__).resolve().parents[2]
ASSIGNMENT = 'docs/guide/reuse-deep-assignment.json'
INITIAL = 'docs/guide/reuse-complete-review.json'
INVENTORY = 'docs/guide/function-index.json'
SCRIPT = 'scripts/dev/generate-reuse-deep-review.py'
AREAS = ['events', 'data', 'runtime']
REVIEWS = {a: f'docs/design/engineering/CRED-REUSE-DEEP-{a.upper()}.json' for a in AREAS}
JSON_OUTPUT = 'docs/guide/reuse-deep-review.json'
DOCUMENT = 'docs/design/engineering/CRED-REUSE-DEEP-REVIEW.md'
DECISIONS = {'shared-core': '可共享明确片段', 'keep-domain': '保留领域分支', 'design-choice': '统一设计需选择', 'runtime-evidence': '仍需具体验证'}


def read(root, path):
    return reuse_snapshot.read(root,path)


def sha(root, path):
    return reuse_snapshot.sha(root,path)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def build(root):
    assignment, initial, inventory = (read(root, p) for p in [ASSIGNMENT, INITIAL, INVENTORY])
    for p, expected in assignment['inputs'].items():
        require(sha(root, p) == expected, '深审基线过期: '+p)
    symbols = {s['id']: s for s in inventory['symbols']}
    for f in inventory['files']:
        if f['language'] != 'resource':
            reuse_snapshot.verify_source(root,f['file'],f['sha256'])
    pending_pairs = {r['id']: r for r in initial['pairReviews'] if r['verdict']=='uncertain'}
    pending_functions = {r['id']: r for r in initial['zeroHitReviews'] if r['status']=='needs-deeper-review'}
    expected = {('pair', id) for id in pending_pairs} | {('function', id) for id in pending_functions}
    assigned = [('pair', id) for a in AREAS for id in assignment['pairs'][a]] + [('function', id) for a in AREAS for id in assignment['functions'][a]]
    require(len(assigned)==len(set(assigned)) and set(assigned)==expected, '深审分工遗漏或重复')
    resolutions, matrices, questions, summaries, findings = [], [], [], [], []
    evidence_paths = set()
    for area, path in REVIEWS.items():
        review = read(root, path)
        require(review['inputs']==assignment['inputs'], '深审输入不匹配: '+path)
        require(bool(review['method']), '缺少深审方法: '+path)
        local_matrices = {m['id']: m for m in review['matrices']}
        require(len(local_matrices)==len(review['matrices']), '矩阵ID重复: '+path)
        for m in local_matrices.values():
            require(m['title'] and m['branches'] and m['evidence'], '空矩阵: '+m['id'])
            require(all(id in symbols for id in m['symbolIds']), '矩阵引用未知函数: '+m['id'])
            for b in m['branches']:
                for field in ['trigger', 'reads', 'writes', 'lifetime', 'error', 'common', 'separate']:
                    require(field in b and str(b[field]).strip(), '分支缺少'+field+': '+m['id'])
            for e in m['evidence']:
                relative = Path(e['file'])
                require(not relative.is_absolute() and '..' not in relative.parts, '无效证据路径')
                target = root/relative
                require(target.is_file() and 0<e['line']<=reuse_snapshot.source_lines(root,e['file']) and e['detail'], '无效证据位置: '+str(relative))
                evidence_paths.add(e['file'])
            matrices.append({**m, 'id': area+'/'+m['id'], 'reviewer': area})
        local_questions = review.get('designQuestions', [])
        require(len({q['id'] for q in local_questions})==len(local_questions), '设计问题重复')
        for q in local_questions:
            require(q['question'] and len(q['alternatives'])>=2, '设计问题缺少具体选项')
            questions.append({**q, 'id': area+'/'+q['id'], 'reviewer': area})
        local_expected = {('pair', id) for id in assignment['pairs'][area]} | {('function', id) for id in assignment['functions'][area]}
        actual = [(r['kind'],r['id']) for r in review['resolutions']]
        require(len(actual)==len(set(actual)) and set(actual)==local_expected, '深审条目遗漏或重复: '+path)
        for r in review['resolutions']:
            require(r['decision'] in DECISIONS and r['reason'] and r['proposal'], '缺少深审结论: '+r['id'])
            require(r['matrixIds'] and all(id in local_matrices for id in r['matrixIds']), '未引用有效矩阵: '+r['id'])
            ids = {id for matrix in r['matrixIds'] for id in local_matrices[matrix]['symbolIds']}
            needed = {r['id']} if r['kind']=='function' else {pending_pairs[r['id']]['left'], pending_pairs[r['id']]['right']}
            require(needed.issubset(ids), '矩阵未覆盖被审函数: '+r['id'])
            if r['decision']=='runtime-evidence':
                require(bool(r['remainingEvidence']), '未说明缺少什么验证: '+r['id'])
            if r['decision']=='design-choice':
                require(any(r['id'] in q['affectedIds'] for q in local_questions), '未给具体设计选择: '+r['id'])
            resolutions.append({**r, 'matrixIds':[area+'/'+id for id in r['matrixIds']], 'reviewer':area})
        summaries.append({'reviewer':area, 'file':path, 'method':review['method'], 'limits':review.get('limits', []), 'records':len(actual)})
        for finding in review.get('findings', []):
            require(finding['file'] and finding['line']>0 and finding['detail'], '缺少静态差异证据')
            findings.append({**finding, 'id':area+'/'+finding['id']})
    counts = {'initialPendingPairs':len(pending_pairs), 'initialPendingFunctions':len(pending_functions),
              'records':len(resolutions), 'matrices':len(matrices), 'designQuestions':len(questions),
              'decisions':dict(Counter(r['decision'] for r in resolutions)),
              'withRemainingEvidence':sum(bool(r['remainingEvidence']) for r in resolutions), 'staticFindings':len(findings)}
    return {'version':1, 'inputs':{p:sha(root,p) for p in [ASSIGNMENT,INITIAL,INVENTORY,SCRIPT,*REVIEWS.values(),*sorted(evidence_paths),*reuse_snapshot.inputs(root)]},
            'counts':counts, 'reviews':summaries, 'resolutions':resolutions, 'matrices':matrices, 'designQuestions':questions,
            'findings':findings, 'pairs':pending_pairs, 'symbols':{id:{key:s[key] for key in ['name','file','line','kind']} for id,s in symbols.items()}}


def markdown(data):
    esc=lambda value:html.escape(str(value)).replace('|','&#124;').replace('\n',' ')
    def ref(id):
        s=data['symbols'][id]
        return f"[{esc(s['name'])}](../../../{s['file']})：{s['line']}"
    c=data['counts']
    lines=['# 未决复用项的分支与生命周期深审','',
           '> 文件版号：v2 · 状态：保留R01实施前静态深审基线 · 来源：三份深审矩阵、完整初审快照及冻结源码摘要；由generate-reuse-deep-review.py汇总。当前替换另见实施回执。','',
           f"原未决{c['initialPendingPairs']}对候选＋{c['initialPendingFunctions']}个函数，共{c['records']}条，均有具体矩阵。记录完成不表示运行行为已全部验证。",'',
           '结论：'+'、'.join(f"{DECISIONS[k]}{v}条" for k,v in sorted(c['decisions'].items()))+'。','',
           f"其中{c['withRemainingEvidence']}条仍列具体验证要求；另有{c['designQuestions']}个分片设计问题，可能同属一项产品取舍，不按问题条数逐个打断用户。共享的是明确片段，不能把整函数或整领域流程都替换。",'',
           '[全量初审](CRED-REUSE-COMPLETE-REVIEW.md) · [统一接口提案](CRED-REUSE-UNIFIED-DESIGN.md) · [统一工作组](CRED-REUSE-UNIFIED-WORKLIST.json) · [集中用户设计](CRED-REUSE-DESIGN-DISCUSSION.md) · [完整深审JSON](../../guide/reuse-deep-review.json)','',
           '## 1. 每条未决项的处理','', '| 原项 | 结论 | 理由／拟共享边界 | 矩阵 |', '|---|---|---|---|']
    for r in data['resolutions']:
        refs=ref(r['id']) if r['kind']=='function' else ref(data['pairs'][r['id']]['left'])+'<br>'+ref(data['pairs'][r['id']]['right'])
        lines.append(f"| {refs} | {DECISIONS[r['decision']]} | {esc(r['reason'])}<br>方案：{esc(r['proposal'])}<br>余证据：{esc(r['remainingEvidence'])} | {', '.join(r['matrixIds'])} |")
    lines+=['','## 2. 分支、失败与所有权矩阵','']
    for m in data['matrices']:
        lines += [f"### {m['id']} {m['title']}",'','对应：'+'；'.join(ref(id) for id in m['symbolIds']),'',
                  '| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |', '|---|---|---|---|---|---|---|']
        for b in m['branches']:
            lines.append('| '+' | '.join(esc(b[k]) for k in ['trigger','reads','writes','lifetime','error','common','separate'])+' |')
        lines += ['','证据：'+'；'.join(f"[{esc(e['file'])}](../../../{e['file']})：{e['line']} {esc(e['detail'])}" for e in m['evidence']),'']
    lines += ['## 3. 单列的静态行为差异','', '以下是代码中可定位的差异，不等于完成故障注入或运行复现；不把改变错误处理伪装成等价复用。', '']
    for f in data['findings']:
        lines += [f"- **{f['id']}** [{esc(f['file'])}](../../../{f['file']})：{f['line']} — {f['detail']}"]
    lines += ['', '## 4. 待集中归并的设计选择','']
    for q in data['designQuestions']:
        lines += [f"### {q['id']}",'',q['question'],'']+['- '+str(a) for a in q['alternatives']]+['']
    lines += ['## 5. 方法与局限','']
    for review in data['reviews']:
        lines += [f"**{review['reviewer']}**：{review['method']}",'']+['- '+str(v) for v in review['limits']]+['']
    return '\n'.join(lines)


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--check',action='store_true')
    args=parser.parse_args()
    data=build(ROOT)
    for relative,text in [(JSON_OUTPUT,json.dumps(data,ensure_ascii=False,indent=2)+'\n'),(DOCUMENT,markdown(data))]:
        path=ROOT/relative
        if args.check:require(path.exists() and path.read_text(encoding='utf-8')==text,'Stale deep review: '+relative)
        else:path.write_text(text,encoding='utf-8',newline='\n')
    print(json.dumps(data['counts'],ensure_ascii=False))


if __name__=='__main__':
    main()
