"""全量逐对粗筛，输出所有命中与零命中定义；不把命中或零命中当作语义结论。"""
import argparse
from collections import Counter, defaultdict
import difflib
import hashlib
import html
import importlib.util
import json
from pathlib import Path
import re
import sys

sys.dont_write_bytecode = True
ROOT = Path(__file__).resolve().parents[2]
INVENTORY = 'docs/guide/function-index.json'
SEMANTIC = 'docs/guide/function-similarity.json'
SCRIPT = 'scripts/dev/generate-reuse-candidates.py'
OUTPUT = 'docs/guide/reuse-candidates.json'
DOCUMENT = 'docs/design/engineering/CRED-REUSE-CANDIDATES.md'
spec = importlib.util.spec_from_file_location('similarity', ROOT / 'scripts/dev/generate-function-similarity.py')
similarity = importlib.util.module_from_spec(spec)
spec.loader.exec_module(similarity)
GENERIC = {'get', 'set', 'size', 'empty', 'begin', 'end', 'find', 'data', 'move', 'string', 'push_back', 'emplace_back', 'c_str', 'dump', 'value', 'contains', 'to_string', 'std', 'at', 'clear', 'back', 'front'}
GENERIC_NAMES = {'proc', 'text', 'time', 'string', 'number', 'join', 'find', 'get', 'set', 'quote', 'read', 'write', 'operator', 'operator=', 'operator*', 'operator->', 'operator[]'}


def digest(path):
    return hashlib.sha256(path.read_bytes().replace(b'\r\n', b'\n')).hexdigest()


def features(symbol, source):
    short = symbol['name'].split('::')[-1]
    anonymous = symbol['kind'] in {'lambda', 'scriptblock'}
    name = set() if anonymous else similarity.words(short)
    calls = {re.split(r'::|->|\.', call)[-1].lower() for call in symbol['calls']} - GENERIC
    # 正则形状只用于检索；定义/匿名块的位置仍来自原语法索引。
    shape = similarity.normalized_shape(source)
    return {'short': short.lower(), 'anonymous': anonymous, 'name': name, 'calls': calls,
            'shape': shape, 'counts': Counter(shape), 'language': 'cpp' if Path(symbol['file']).suffix in {'.h', '.cpp'} else Path(symbol['file']).suffix}


def evidence(a, b, left, right):
    """廉价证据先过滤，再比形状；跨语言仍比较名称/调用，不比较token结构。"""
    reasons = []
    shared_calls = left['calls'] & right['calls']
    shared_words = left['name'] & right['name']
    if (a.get('bodyHash') and a['bodyHash'] == b.get('bodyHash') and a.get('tokens', 0) >= 12):
        reasons.append('exact_body')
    if (a['file'] != b['file'] and not left['anonymous'] and not right['anonymous']
            and left['short'] == right['short'] and len(left['short']) > 2):
        reasons.append('same_name_weak' if left['short'] in GENERIC_NAMES else 'same_name')
    if len(shared_words) >= 2 and len(shared_words) / len(left['name'] | right['name']) >= .5:
        reasons.append('name_words')
    if len(shared_calls) >= 3 and len(shared_calls) / len(left['calls'] | right['calls']) >= .5:
        reasons.append('call_pattern')
    score = None
    sizes = (len(left['shape']), len(right['shape']))
    if left['language'] == right['language'] and left['language'] in {'cpp', '.js', '.mjs'} and min(sizes) >= 20 and min(sizes) / max(sizes) >= .55:
        # 有名称/调用佐证采用较宽阈值；无佐证只收高度结构近似。
        threshold = .66 if shared_calls or shared_words else .90
        upper = 2 * sum((left['counts'] & right['counts']).values()) / sum(sizes)
        if upper >= threshold:
            score = difflib.SequenceMatcher(None, left['shape'], right['shape'], autojunk=False).ratio()
            if score >= threshold:
                reasons.append('shape_supported' if threshold == .66 else 'shape_only_weak')
    return reasons, score, sorted(shared_calls), sorted(shared_words)


def build(root):
    inventory = json.loads((root / INVENTORY).read_text(encoding='utf-8'))
    semantic = json.loads((root / SEMANTIC).read_text(encoding='utf-8'))
    for relative, expected in semantic['inputs'].items():
        if digest(root / relative) != expected:
            raise ValueError('职责清单输入已变化: ' + relative)
    symbols = [s for s in inventory['symbols'] if s['kind'] not in similarity.EXCLUDED]
    sources = {}
    for file in inventory['files']:
        if file['language'] == 'resource':
            continue
        source = (root / file['file']).read_bytes().replace(b'\r\n', b'\n')
        if hashlib.sha256(source).hexdigest() != file['sha256']:
            raise ValueError('源码已变化: ' + file['file'])
        sources[file['file']] = source
    values = [features(s, sources[s['file']][s['start']:s['end']].decode('utf-8')) for s in symbols]
    group_ids = defaultdict(list)
    for group in semantic['groups']:
        for member in group['members']:
            group_ids[member['id']].append(group['id'])
    pairs, hits, channels = [], defaultdict(list), Counter()
    compared = 0
    for i, left in enumerate(symbols):
        for j in range(i + 1, len(symbols)):
            right = symbols[j]
            compared += 1
            reasons, score, calls, names = evidence(left, right, values[i], values[j])
            if not reasons:
                continue
            common_groups = sorted(set(group_ids[left['id']]) & set(group_ids[right['id']]))
            pair_id = 'P-' + hashlib.sha256(('\0'.join(sorted([left['id'], right['id']]))).encode()).hexdigest()[:16]
            pair = {'id': pair_id, 'left': left['id'], 'right': right['id'], 'evidence': reasons,
                    'shapeScore': round(score, 4) if score is not None else None, 'sharedCalls': calls,
                    'sharedNameWords': names, 'existingGroups': common_groups, 'status': '待逐对语义核对'}
            pairs.append(pair)
            for s in (left, right):
                hits[s['id']].append(pair_id)
            channels.update(reasons)
    pairs.sort(key=lambda p: (bool(p['existingGroups']), -len(p['evidence']), -(p['shapeScore'] or 0), p['id']))
    rows = [{key: s[key] for key in ['id', 'name', 'file', 'line', 'endLine', 'kind', 'signature']} |
            {'pairIds': hits.get(s['id'], []), 'responsibilityGroups': group_ids[s['id']],
             'scanStatus': '命中粗筛候选' if hits.get(s['id']) else '本次规则未命中，仍需人工检查',
             'sourceSha256': next(f['sha256'] for f in inventory['files'] if f['file'] == s['file'])} for s in symbols]
    return {'version': 1, 'inputs': {relative: digest(root / relative) for relative in [INVENTORY, SEMANTIC, SCRIPT]},
            'method': {'pairCap': None, 'sameLanguageShapeMinTokens': 20, 'shapeLengthRatio': .55,
                       'supportedShapeThreshold': .66, 'unsupportedShapeThreshold': .90,
                       'nameWordsMinimum': 2, 'nameWordsJaccard': .5, 'sharedCallsMinimum': 3, 'callsJaccard': .5,
                       'limits': '每一定义/匿名块都参与逐对粗筛；零命中不等于无相似；声明与隐式生成函数不比较；跨语言及PowerShell使用名称/调用证据，不对PowerShell套C++形状分词；启发式不证明等价。'},
            'counts': {'definitions': len(symbols), 'comparedPairs': compared, 'candidatePairs': len(pairs),
                       'functionsWithCandidates': len(hits), 'functionsWithoutCandidates': len(symbols)-len(hits),
                       'pairsOutsideExistingGroups': sum(not p['existingGroups'] for p in pairs),
                       'evidenceChannels': dict(channels)}, 'functions': rows, 'pairs': pairs}


def markdown(data):
    c = data['counts']
    esc = lambda s: html.escape(str(s)).replace('|', '&#124;')
    by_id = {s['id']: s for s in data['functions']}
    ref = lambda s: f"[{esc(s['name'])}](../../../{s['file']})：{s['line']}"
    lines = ['# 全量复用粗筛候选', '', '> 文件版号：v1 · 状态：自动粗筛，非语义审核结论 · 来源：当前逐函数索引，由scripts/dev/generate-reuse-candidates.py生成。', '',
             f"当前{c['definitions']}个定义／匿名块全部参加{c['comparedPairs']:,}次两两比较，产生{c['candidatePairs']}对粗筛候选，涉及{c['functionsWithCandidates']}个函数；另外{c['functionsWithoutCandidates']}个规则未命中，仍保留完整名单。没有每函数前三个截断；声明不计入。", '',
             f"候选中{c['pairsOutsideExistingGroups']}对不属于同一个旧职责组。名称、共同调用、完全相同函数体、带佐证结构相似、仅结构高度近似分别记证据；一对可以多次命中，通道计数不可相加。名称相同和分数高都不等于可替换。", '',
             '跨语言及PowerShell使用名称／调用启发式；C++和JS结构比较在同语言内进行（C++头文件与实现同池）。匿名块也比较，微小函数可通过同名／完全相同函数体进入；不声称识别了动态、宏生成或编译器隐式函数。', '',
             '[完整JSON与每函数命中表](../../guide/reuse-candidates.json) · [已有职责对照](CRED-FUNCTION-SIMILARITY.md) · [核对及替换设计](CRED-REUSE-REPLACEMENT-PLAN.md)', '',
             '## 候选对', '', '| 候选ID | 函数A | 函数B | 命中依据 | 旧职责组 |', '|---|---|---|---|---|']
    for p in data['pairs']:
        reasons = ', '.join(p['evidence']) + (f"；shape={p['shapeScore']}" if p['shapeScore'] is not None else '')
        lines.append(f"| {p['id']} | {ref(by_id[p['left']])} | {ref(by_id[p['right']])} | {esc(reasons)} | {', '.join(p['existingGroups']) or '无'} |")
    lines += ['', '## 未命中函数', '', '下列是规则未命中，不是人工确认没有复用机会。完整命中与零命中状态均在JSON逐函数记录。', '', '| 函数 | 类型 |', '|---|---|']
    for s in data['functions']:
        if not s['pairIds']:
            lines.append(f"| {ref(s)} | {s['kind']} |")
    return '\n'.join(lines) + '\n'


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    result = build(ROOT)
    for relative, text in [(OUTPUT, json.dumps(result, ensure_ascii=False, indent=2)+'\n'), (DOCUMENT, markdown(result))]:
        path = ROOT / relative
        if args.check:
            if not path.exists() or path.read_text(encoding='utf-8') != text:
                raise SystemExit('Stale reuse candidates: ' + relative)
        else:
            path.write_text(text, encoding='utf-8', newline='\n')
    print(json.dumps(result['counts'], ensure_ascii=False))


if __name__ == '__main__':
    main()
