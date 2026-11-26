"""读取已审阅基线；当前代码变化只能通过已验证实施回执逐文件解释。"""
import hashlib
import json
from pathlib import Path
from functools import lru_cache

BASELINE = 'docs/guide/reuse-analysis-baseline.json'
LEDGER = 'docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json'


def inputs(root):
    """派生报告也记录基线、实施回执与校验器版本，防止静默沿用旧检查。"""
    return [p for p in [BASELINE, LEDGER, 'scripts/dev/reuse_snapshot.py',
                       'scripts/dev/reuse-snapshot.mjs'] if (root/p).is_file()]


@lru_cache(maxsize=4)
def load_baseline(root):
    path = root / BASELINE
    if not path.exists():
        return None
    data = path.read_bytes().replace(b'\r\n', b'\n')
    ledger = json.loads((root / LEDGER).read_text(encoding='utf-8'))
    if hashlib.sha256(data).hexdigest() != ledger['analysisBaselineSha256']:
        raise ValueError('审阅基线摘要不匹配')
    return json.loads(data)


def text(root, path):
    baseline = load_baseline(root)
    if baseline and path in baseline['artifacts']:
        return baseline['artifacts'][path]
    return (root/path).read_text(encoding='utf-8').replace('\r\n', '\n')


def read(root, path):
    return json.loads(text(root,path))


def sha(root, path):
    baseline = load_baseline(root)
    if baseline and path in baseline['sourceHashes']:
        return baseline['sourceHashes'][path]
    return hashlib.sha256(text(root,path).encode('utf-8')).hexdigest()


def verify_source(root, path, expected):
    actual = hashlib.sha256((root/path).read_bytes().replace(b'\r\n',b'\n')).hexdigest()
    if actual == expected:
        return
    if not (root/LEDGER).exists():
        raise ValueError('源码指纹已变化: '+path)
    ledger = json.loads((root/LEDGER).read_text(encoding='utf-8'))
    current = expected
    for change in ledger.get('sourceTransitions', []):
        if change['file']==path and change['before']==current:
            entry = next((e for e in ledger['entries'] if e['id']==change['stage'] and e['status']=='verified'), None)
            if entry is None and (path == 'CMakeLists.txt' or path.startswith('tests/')):
                entry = next((e for e in ledger.get('maintenance', []) if e['id']==change['stage'] and e['status']=='verified' and e.get('kind')=='test-harness'), None)
            if entry is None:
                entry = next((e for e in ledger.get('corrections', []) if e['id']==change['stage'] and e['status']=='verified' and e.get('kind')=='bug-fix' and e.get('reason') and e.get('verification')), None)
            if entry is None:
                raise ValueError('源码变化未验证: '+path)
            if entry.get('sources', {}).get(path) != change['after']:
                raise ValueError('源码变化与实施证据不匹配: '+path)
            current = change['after']
    if current != actual:
        raise ValueError('源码变化未被实施回执解释: '+path)


def source_lines(root, path):
    baseline = load_baseline(root)
    if baseline and path in baseline['sourceLineCounts']:
        return baseline['sourceLineCounts'][path]
    return len((root/path).read_text(encoding='utf-8').splitlines())
