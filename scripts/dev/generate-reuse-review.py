"""汇总代码核对、交叉审查和未实施的替换设计；严格区分粗筛与确认。"""
import argparse
from collections import Counter
import hashlib
import html
import json
from pathlib import Path
import reuse_snapshot

ROOT = Path(__file__).resolve().parents[2]
REVIEWS = [f'docs/design/engineering/CRED-REUSE-{area}-REVIEW.json' for area in ['FOUNDATION', 'UI', 'RUNTIME']]
SCAN = 'docs/guide/reuse-candidates.json'
BASELINE = 'docs/guide/reuse-review-baseline.json'
IMPLEMENTATION = 'docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json'
OUTPUT = 'docs/design/engineering/CRED-REUSE-REPLACEMENT-PLAN.md'
VERDICTS = {'direct': '可直接替换', 'partial': '只复用公共部分', 'retain': '保留现实现', 'uncertain': '证据／契约待明确'}


def sha(path):
    return hashlib.sha256(path.read_bytes().replace(b'\r\n', b'\n')).hexdigest()


def load(root):
    scan = json.loads((root / BASELINE).read_text(encoding='utf-8'))
    implementation = json.loads((root / IMPLEMENTATION).read_text(encoding='utf-8'))
    if sha(root / BASELINE) != implementation['baselineSha256']:
        raise ValueError('冻结审阅基线发生变化')
    reviews = [(name, json.loads((root / name).read_text(encoding='utf-8'))) for name in REVIEWS]
    groups, pairs, proposals, crosses = {}, {}, {}, {}
    valid_pairs = {p['id'] for p in scan['pairs']}
    for name, review in reviews:
        for relative, expected in review['reviewSnapshot'].items():
            if scan['reviewSnapshot'].get(relative) != expected:
                raise ValueError('审阅引用的历史快照不匹配: '+name+' -> '+relative)
        for item in review['reviewedGroups']:
            if item['id'] in groups:
                raise ValueError('重复职责组: '+item['id'])
            groups[item['id']] = (name, item)
        for item in review['reviewedPairs']:
            if item['id'] not in valid_pairs or item['id'] in pairs:
                raise ValueError('无效或重复候选: '+item['id'])
            pairs[item['id']] = (name, item)
        for item in review['proposals']:
            if item['id'] in proposals or item['status'] != 'proposed-not-implemented':
                raise ValueError('重复方案或不明确的实施状态: '+item['id'])
            proposals[item['id']] = (name, item)
        for item in review.get('crossReviews', []):
            crosses.setdefault(item.get('proposal', item.get('proposalId')), []).append((name, item))
    for proposal, reviews_for in crosses.items():
        if proposal not in proposals or any(n == proposals[proposal][0] for n, _ in reviews_for):
            raise ValueError('无效交叉审查: '+str(proposal))
    if set(groups) != {f'S{i:02}' for i in range(1, 51)}:
        raise ValueError('职责组没有完整覆盖S01–S50')
    return scan, reviews, groups, pairs, proposals, crosses


def render(root):
    scan, reviews, groups, pairs, proposals, crosses = load(root)
    c = scan['counts']
    decisions = Counter(p['verdict'] for _, p in proposals.values())
    pair_decisions = Counter(p['verdict'] for _, p in pairs.values())
    implementation = json.loads((root / IMPLEMENTATION).read_text(encoding='utf-8'))
    applied = {e['id']: e for e in implementation['entries'] if e['id'] in proposals}
    verified = sum(e['status']=='verified' for e in applied.values())
    current = json.loads((root / SCAN).read_text(encoding='utf-8'))['counts']
    complete_path = root / 'docs/guide/reuse-complete-review.json'
    complete = json.loads(complete_path.read_text(encoding='utf-8')) if complete_path.exists() else None
    if complete:
        for path, expected in complete['inputs'].items():
            if reuse_snapshot.sha(root,path) != expected:
                raise ValueError('全量核对摘要已过期: '+path)
    deep_path = root / 'docs/guide/reuse-deep-review.json'
    deep = json.loads(deep_path.read_text(encoding='utf-8')) if deep_path.exists() else None
    if deep:
        for path, expected in deep['inputs'].items():
            if reuse_snapshot.sha(root,path) != expected:
                raise ValueError('深审摘要已过期: '+path)
    safe = lambda x: html.escape(str(x)).replace('|', '&#124;')
    link = lambda name: f'[{Path(name).name}]({Path(name).name})'
    lines = ['# 复用核对与函数替换设计', '', '> 文件版号：v2 · 状态：保留原始核对基线，实施状态逐项更新 · 来源：三份专项源码审阅、冻结候选基线与独立实施回执；不代表用户批准全部方案。', '',
             '## 1. 三阶段结果与边界', '',
             f"1. **首次全量粗筛基线**：{c['definitions']}个定义／匿名块参加{c['comparedPairs']:,}次两两比较，列出{c['candidatePairs']}对候选，涉及{c['functionsWithCandidates']}个函数；{c['functionsWithoutCandidates']}个未命中仍完整保留。没有top3截断。", 
             f"2. **专项核对**：三位子代理分别核对基础、UI、运行／授权，覆盖旧清单的{len(groups)}个职责组，以及新粗筛中的{len(pairs)}个具体候选对；具体对判定："+'、'.join(f'{VERDICTS[k]}{v}对' for k,v in sorted(pair_decisions.items()))+'。',
             f"3. **替换设计与实施**：基线形成{len(proposals)}项设计，其中"+'、'.join(f'{VERDICTS[k]}{v}项' for k,v in sorted(decisions.items()))+f'。现已实施并验证{verified}项，尚未验证完成{len(proposals)-verified}项；原始审阅JSON保持当时的未实施状态，当前状态以本页与实施回执为准。', '',
             f"**首次专项当时留下{c['candidatePairs']-len(pairs)}对未逐对核对。** 后续全量初审和深审见下文，历史计数不代表当前积压量。已核对职责组不等于其中所有组合两两等价；{c['functionsWithoutCandidates']}个零命中函数也不能判定没有相似项。粗筛对数、职责组数和替换方案数不可相加。", '',
             f"当前源码重新粗筛：{current['definitions']}个定义／匿名块，{current['candidatePairs']}对候选。行号和成员随实现变化，不能把旧核对结论自动覆盖新候选；历史证据保存在冻结基线，避免为了检查通过重写旧审阅。", '',
             '[全量粗筛及零命中名单](CRED-REUSE-CANDIDATES.md) · [完整候选JSON](../../guide/reuse-candidates.json) · [逐函数总索引](../../../Index_1-All.md)', '',
             '## 2. 替换顺序', '',
             'FR01/FR02/FR03/FR04与UI-01为已完成的首批小范围同义替换，状态见下文。后续已完成全量核对、深审与统一设计，按R01–R08推进，不再照原9项顺序直接执行。UI-02、FR06、FR07、RT01、RT02已与跨模块机会归并；FR05读上限、FR08秘密生命周期、UI-03展示规则按已记录差异矩阵执行。RT03环境块属于行为改进，不能混入无行为变化的复用提交。', '',
             '暂保留的相似实现累积在[设计讨论清单](CRED-REUSE-DESIGN-DISCUSSION.md)，包含具体阻碍、设计方向和待集中讨论的问题；暂保留不等于永久不能复用。', '',
             '实现时遵守：共享接口应有现有消费者；删除被替换副本；保留错误码、缺省、时序、锁、返回值和资源所有权；按影响选择合成测试。只有实际代码改动与验证完成后，方案才可改记已实施。', '',
             '## 3. 专业替换方案', '']
    if complete:
        n = complete['counts']
        lines[lines.index('## 2. 替换顺序'):lines.index('## 2. 替换顺序')] = [
            '### 当前全量初审', '',
            f"[全量核对表](CRED-REUSE-COMPLETE-REVIEW.md)覆盖R01前基线的{n['pairReviews']}对候选与{n['zeroHitReviews']}个零命中函数；原1058待审是历史统计。初审留下{n['needsDeeperReview']}条深入核对项，已由下述深审接续；静态结论不能记为已证明运行时等价。", '']
    if deep:
        n=deep['counts'];v=n['decisions']
        lines[lines.index('## 2. 替换顺序'):lines.index('## 2. 替换顺序')] = [
            '### 当前分支深审与统一设计', '',
            f"初审的{n['records']}条未决项现已有{n['matrices']}份[分支/生命周期矩阵](CRED-REUSE-DEEP-REVIEW.md)：{v.get('shared-core',0)}条能共享明确片段、{v.get('keep-domain',0)}条保留领域分支、{v.get('design-choice',0)}条需设计取舍。静态边界核对完成不表示运行时等价已验证。11个分片问题归并为[五组接口提案](CRED-REUSE-UNIFIED-DESIGN.md)，实施进度由阶段回执单独记录。", '']
    if (root/'docs/design/engineering/CRED-REUSE-EXECUTION-SPEC.md').exists():
        lines[lines.index('## 2. 替换顺序'):lines.index('## 2. 替换顺序')]=[
            '### 当前实施规格', '',
            '[五组接口实施规格](CRED-REUSE-EXECUTION-SPEC.md)已将10工作组排为8个阶段，列出明确消费者和等价/修正边界。旧9项未完方案并入该顺序，不再按原次序机械执行；阶段R编号与首批FR/UI方案分开计量，当前结果见实施回执。', '']
    for id, (name, p) in proposals.items():
        entry = applied.get(id)
        status = '已实施并验证' if entry and entry['status']=='verified' else ('已实施待验证' if entry else '未实施')
        lines += [f"### {id} {p['title']}", '', f"**{VERDICTS[p['verdict']]} · {status}**。原始设计：{link(name)}", '',
                  '**公共接口／落点**', '', p['interface'], '', '归属：'+p['owner'], '',
                  '| 替换对象／消费者（审阅时基线） | 基线行 |', '|---|---:|']
        for m in p['members']:
            lines.append(f"| [{safe(m['name'])}](../../../{m['file']}) | {m['line']} |")
        for title, field in [('设计迁移顺序', 'migration'), ('必须保留', 'preserve'), ('设计验证要求（实际结果见实施回执）', 'tests'), ('前置条件', 'dependencies')]:
            lines += ['', '**'+title+'**', ''] + [f'- {item}' for item in p[field]]
        lines += ['', '**交叉审查**', '']
        for n, x in crosses.get(id, []):
            lines.append(f"- {link(n)}：{VERDICTS[x['verdict']]}。{x.get('reason', '')}")
        if not crosses.get(id):
            lines.append('- 尚无第二位代理审查，不能仅凭本方案认定可实施。')
        if entry:
            lines += ['', '**实施回执**', ''] + ['- '+v for v in entry['verification']]
        lines.append('')
    lines += ['## 4. 职责组核对', '', '| 组 | 判定 | 依据／边界 | 详细证据 |', '|---|---|---|---|']
    for id, (name, g) in sorted(groups.items()):
        lines.append(f"| {id} | {VERDICTS[g['verdict']]} | {safe(g['reason'])} | {link(name)} |")
    lines += ['', '## 5. 已核对的具体候选', '', '| 候选ID | 判定 | 原因 | 详细证据 |', '|---|---|---|---|']
    for id, (name, p) in sorted(pairs.items()):
        lines.append(f"| {id} | {VERDICTS[p['verdict']]} | {safe(p['reason'])} | {link(name)} |")
    lines += ['', '## 6. 单独行为问题与后续核对', '']
    for name, r in reviews:
        for issue in r.get('behaviorIssues', []):
            lines += [f"- **{issue['id']} {issue['title']}**：{issue['reason']} 证据见{link(name)}。"]
    lines += ['', '引用昵称秘密／隐藏保护、Node/C++模型解析以及RT03环境策略差异属于行为问题，不能为了统一函数而悄悄扩大或收紧原契约。相关改变单独设计和验证。', '',
              '报告保留三份独立审阅JSON、原始候选和源码摘要以及交叉意见。`generate-reuse-review.py --check`检查汇总漂移；旧审阅引用冻结基线，实施回执单独校验当前源码摘要。自动检查不证明语义正确，也不把零命中项当作已审核。', '']
    return '\n'.join(lines)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    result = render(ROOT)
    path = ROOT / OUTPUT
    if args.check:
        if path.read_text(encoding='utf-8') != result:
            raise SystemExit('Stale replacement design')
    else:
        path.write_text(result, encoding='utf-8', newline='\n')
    print('PASS replacement review' if args.check else 'Generated replacement review')


if __name__ == '__main__':
    main()
