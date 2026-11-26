"""核对全量分工与逐项审阅，不能用缺失项或自动匹配代替人工结论。"""
import argparse
from collections import Counter
import hashlib
import html
import json
from pathlib import Path
import reuse_snapshot

ROOT = Path(__file__).resolve().parents[2]
ASSIGNMENT = 'docs/guide/reuse-complete-assignment.json'
SCAN = 'docs/guide/reuse-candidates.json'
INVENTORY = 'docs/guide/function-index.json'
SCRIPT = 'scripts/dev/generate-complete-reuse-review.py'
WORKLIST = 'docs/design/engineering/CRED-REUSE-UNIFIED-WORKLIST.json'
AREAS = ['foundation', 'presentation', 'runtime']
REVIEWS = {area: f'docs/design/engineering/CRED-REUSE-COMPLETE-{area.upper()}.json' for area in AREAS}
OUTPUT = 'docs/guide/reuse-complete-review.json'
DOCUMENT = 'docs/design/engineering/CRED-REUSE-COMPLETE-REVIEW.md'
VERDICTS = {'direct': '可直接复用候选', 'partial': '只共享公共部分', 'retain': '当前保留差异', 'uncertain': '需继续核对'}
ZERO_STATUS = {'possible-reuse': '发现可比对象', 'distinct-role': '本轮未确认替换对象', 'needs-deeper-review': '需继续核对'}


def read(root, path):
    return reuse_snapshot.read(root,path)


def sha(root, path):
    return reuse_snapshot.sha(root,path)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def unique(items, key, message):
    values = [item[key] for item in items]
    require(len(values) == len(set(values)), message)
    return set(values)


def build(root):
    assignment, scan, inventory = (read(root, p) for p in [ASSIGNMENT, SCAN, INVENTORY])
    for path, expected in assignment['inputs'].items():
        require(sha(root, path) == expected, '分工对应的源码／候选已变化: '+path)
    for file in inventory['files']:
        if file['language'] != 'resource':
            reuse_snapshot.verify_source(root,file['file'],file['sha256'])
    # 对照可引用公共接口声明，但覆盖分母只包含实际定义／匿名块。
    symbols = {s['id']: s for s in inventory['symbols']}
    definitions = {s['id'] for s in scan['functions']}
    pairs = {p['id']: p for p in scan['pairs']}
    zero = {s['id'] for s in scan['functions'] if not s['pairIds']}
    all_pairs, all_zero = [], []
    for area in AREAS:
        all_pairs.extend(assignment['pairs'][area])
        all_zero.extend(assignment['zeroHitFunctions'][area])
    require(len(all_pairs) == len(set(all_pairs)) and set(all_pairs) == set(pairs), '候选分工有重复或缺漏')
    require(len(all_zero) == len(set(all_zero)) and set(all_zero) == zero, '零命中分工有重复或缺漏')
    reviewed, zero_reviews, opportunities, reviews = [], [], [], []
    for area, path in REVIEWS.items():
        review = read(root, path)
        require(review['inputs'] == assignment['inputs'], '审阅快照不匹配: '+path)
        require(bool(review.get('method')), '缺少审阅方法: '+path)
        pair_rows, zero_rows = review['pairReviews'], review['zeroHitReviews']
        actual = unique(pair_rows, 'id', '重复候选记录: '+path)
        expected = set(assignment['pairs'][area])
        require(actual == expected, f'{path}: 候选缺{len(expected-actual)}，多{len(actual-expected)}')
        actual_zero = unique(zero_rows, 'id', '重复零命中记录: '+path)
        expected_zero = set(assignment['zeroHitFunctions'][area])
        require(actual_zero == expected_zero, f'{path}: 零命中缺{len(expected_zero-actual_zero)}，多{len(actual_zero-expected_zero)}')
        for row in pair_rows:
            pair = pairs[row['id']]
            require(row['verdict'] in VERDICTS and len(row['reason']) >= 12, '候选无明确判据: '+row['id'])
            require({pair['left'], pair['right']}.issubset(row['evidenceIds']) and all(i in symbols for i in row['evidenceIds']), '候选证据错误: '+row['id'])
            reviewed.append({**row, 'reviewer': area, 'left': pair['left'], 'right': pair['right']})
        for row in zero_rows:
            require(row['status'] in ZERO_STATUS and len(row['reason']) >= 8, '零命中无明确记录: '+row['id'])
            require(all(i in symbols and i != row['id'] for i in row.get('relatedIds', [])), '对照对象无效: '+row['id'])
            if row['status'] == 'possible-reuse':
                require(bool(row.get('relatedIds')), '可能复用缺少对照对象: '+row['id'])
            zero_reviews.append({**row, 'reviewer': area})
        for opportunity in review.get('opportunities', []):
            ids = opportunity['memberIds']
            require(len(set(ids)) >= 2 and all(i in definitions for i in ids), '机会必须指向至少两个当前函数定义: '+opportunity['id'])
            for field in ['title', 'shared', 'keepDifferent', 'nextStep']:
                require(bool(opportunity[field]), '机会缺少边界: '+opportunity['id'])
            opportunities.append({**opportunity, 'reviewer': area, 'status': 'design-candidate-not-implemented'})
        reviews.append({'reviewer': area, 'file': path, 'method': review['method'], 'limits': review.get('limits', []),
                        'pairCount': len(pair_rows), 'zeroHitCount': len(zero_rows)})
    unique(opportunities, 'id', '机会ID重复')
    worklist = read(root, WORKLIST)
    workstreams = worklist['workstreams']
    unique(workstreams, 'id', '工作组ID重复')
    grouped_ids = [id for w in workstreams for id in w['opportunityIds']]
    require(len(grouped_ids) == len(set(grouped_ids)) and set(grouped_ids) == {p['id'] for p in opportunities}, '统一工作组必须无重漏归并每个设计方向')
    unresolved = sum(r['verdict'] == 'uncertain' for r in reviewed) + sum(r['status'] == 'needs-deeper-review' for r in zero_reviews)
    return {'version': 1, 'inputs': {p: sha(root, p) for p in [ASSIGNMENT, SCAN, INVENTORY, SCRIPT, WORKLIST, *REVIEWS.values(), *reuse_snapshot.inputs(root)]},
            'counts': {'sourceDefinitions': len(definitions), 'candidatePairs': len(pairs), 'pairReviews': len(reviewed),
                       'zeroHitFunctions': len(zero), 'zeroHitReviews': len(zero_reviews),
                       'pairVerdicts': dict(Counter(r['verdict'] for r in reviewed)), 'zeroHitStatuses': dict(Counter(r['status'] for r in zero_reviews)),
                       'opportunityProposals': len(opportunities), 'workstreams': len(workstreams), 'needsDeeperReview': unresolved},
            'reviews': reviews, 'pairReviews': sorted(reviewed, key=lambda r: r['id']),
            'zeroHitReviews': sorted(zero_reviews, key=lambda r: r['id']), 'opportunities': opportunities, 'workstreams': workstreams,
            'symbols': {id: {k: s[k] for k in ['name', 'file', 'line', 'kind']} for id, s in symbols.items()}}


def render(data):
    c = data['counts']
    safe = lambda x: html.escape(str(x)).replace('|', '&#124;').replace('\n', ' ')
    def ref(id):
        s = data['symbols'][id]
        return f"[{safe(s['name'])}](../../../{s['file']})：{s['line']}"
    lines = ['# 全量复用核对与后续统一设计', '', '> 文件版号：v2 · 状态：保留R01实施前的初审基线 · 来源：三份分片源码核对、冻结语法索引与完整粗筛；由generate-complete-reuse-review.py汇总。最新实现看实施回执，不把旧行号当作当前源码行号。', '',
             '## 1. 范围与结论边界', '',
             f"初审基线{c['sourceDefinitions']}个源级定义／匿名块：{c['candidatePairs']}对粗筛候选已有{c['pairReviews']}条明确核对记录；{c['zeroHitFunctions']}个零命中函数已有{c['zeroHitReviews']}条职责初审记录。分工无遗漏或重复不等于语义证明。", '',
             '候选判定：'+ '、'.join(f'{VERDICTS[k]}{v}对' for k,v in sorted(c['pairVerdicts'].items()))+'。', '',
             '零命中初审：'+ '、'.join(f'{ZERO_STATUS[k]}{v}项' for k,v in sorted(c['zeroHitStatuses'].items()))+'。', '',
             f"仍有{c['needsDeeperReview']}条明确标记需深入核对；不能声称全部语义审计完成。汇总{c['opportunityProposals']}个分片提出的设计方向，方向之间可能重叠，尚不是去重后的最终实施项；不将同一方向的多对函数当成独立收益，也不将现有复用再次算作新完成。", '',
             '暂保留表示当前语义／所有权／构建边界不宜直接互换，不表示未来不可统一设计。候选原始分数仅用于检索；相似度不能预测删行量。对照链接可引用公共接口声明，但声明不计入定义审阅分母。先汇总跨层机会和依赖，再安排下一批替换。', '',
             '[原始候选表](CRED-REUSE-CANDIDATES.md) · [完整机器核对表](../../guide/reuse-complete-review.json) · [已有方案与实施](CRED-REUSE-REPLACEMENT-PLAN.md) · [待用户集中设计](CRED-REUSE-DESIGN-DISCUSSION.md)', '',
             '## 2. 分工与检查方法', '']
    for review in data['reviews']:
        lines += [f"### {review['reviewer']}", '', f"{review['pairCount']}对候选、{review['zeroHitCount']}项零命中；[原始核对记录]({Path(review['file']).name})。", '', str(review['method']), '']
        lines += ['- '+str(x) for x in review['limits']]
    lines += ['', '## 3. 统一工作组与先后约束', '',
              f"{c['opportunityProposals']}个分片方向已无重漏归并为{c['workstreams']}组；这是下一阶段的范围管理，不表示已有{c['workstreams']}个可直接合并任务。", '',
              '先补复杂生命周期、权限/协议和写入路径的深审；冻结每组可复用部分及不能变化的行为；再为有歧义的组集中征求用户设计，最后按依赖安排小批替换。已实施5项不重做、不重复计算收益。', '']
    for w in data['workstreams']:
        lines += [f"### {w['id']} {w['title']}", '', '合并方向：'+', '.join(w['opportunityIds'])+'；关联旧方案：'+(', '.join(w['previousProposals']) or '无')+'。', '',
                  '下一轮核对：'+w['nextReview'], '', '暂不实施原因：'+w['holdReason'], '', '验证重点：'+w['verificationFocus'], '']
    lines += ['## 4. 原始设计方向（尚未实施）', '']
    for p in data['opportunities']:
        lines += [f"### {p['id']} {p['title']}", '', '对照：'+'；'.join(ref(id) for id in p['memberIds']), '',
                  '共同部分：'+p['shared'], '', '保留／设计约束：'+p['keepDifferent'], '', '下一步：'+p['nextStep'], '']
    lines += ['## 5. 每对候选的初审', '', '| ID | 函数A／B | 初审判定 | 具体理由 |', '|---|---|---|---|']
    for r in data['pairReviews']:
        lines.append(f"| {r['id']} | {ref(r['left'])}<br>{ref(r['right'])} | {VERDICTS[r['verdict']]} | {safe(r['reason'])} |")
    lines += ['', '## 6. 零命中函数的职责初审', '', '| 函数 | 初审状态 | 理由／进一步对照 |', '|---|---|---|']
    for r in data['zeroHitReviews']:
        related = '；'.join(ref(id) for id in r.get('relatedIds', []))
        lines.append(f"| {ref(r['id'])} | {ZERO_STATUS[r['status']]} | {safe(r['reason'])}<br>{related} |")
    return '\n'.join(lines)+'\n'


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    data = build(ROOT)
    for path, text in [(OUTPUT, json.dumps(data, ensure_ascii=False, indent=2)+'\n'), (DOCUMENT, render(data))]:
        target = ROOT/path
        if args.check:
            require(target.exists() and target.read_text(encoding='utf-8') == text, 'Stale full reuse review: '+path)
        else:
            target.write_text(text, encoding='utf-8', newline='\n')
    print(json.dumps(data['counts'], ensure_ascii=False))


if __name__ == '__main__':
    main()
