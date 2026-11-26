// Node 的目录只读快照：依据契约发现集合，按文件事实戳缓存回放结果，按实体/ID 查询。
// 只缓存行而非 allow；多个集合逐个检查，不保证跨文件原子快照，业务阶段仍须重验。
// 普通读取保留兼容的宽松历史规则，strict=true 额外拒绝解析坏行；输出记录可能含秘密。
import fs from "node:fs";
import path from "node:path";

// 启动预读；每次借用前检查文件事实。只缓存行，不缓存授权决定。
// folder 是显式凭证目录；返回 load(identity,id,strict) 闭包，异常/歧义/非 active 统一返回 null。
export function createFolderSnapshot(folder) {
  const snapshots = new Map();
  const snapshotFor = (file) => {
    const target = path.join(folder, file);
    const stat = fs.lstatSync(target, {bigint: true, throwIfNoEntry: false});
    if (stat && (!stat.isFile() || stat.isSymbolicLink() ||
        path.dirname(fs.realpathSync(target)) !== fs.realpathSync(folder))) throw Error('collection_invalid');
// inode/大小/纳秒修改与变更时间变化时重新读取；缓存失效不等于全目录事务隔离。
    const stamp = stat ? `${stat.ino}:${stat.size}:${stat.mtimeNs}:${stat.ctimeNs}` : "missing";
    let snapshot = snapshots.get(file);
    if (!snapshot || snapshot.stamp !== stamp) {
      const rows = new Map(), objects = [];let valid = !!stat;
      if (stat) for (const line of fs.readFileSync(target, "utf8").replace(/^\uFEFF/, '').split(/\r?\n/)) {
        if (!line.trim()) continue;
        try {
          const row = JSON.parse(line);objects.push(row);
          const previous = rows.get(row.id);
          if (!previous || Number(row.rev || 0) >= Number(previous.rev || 0)) rows.set(row.id, row);
        } catch {
          // 保持原规则：损坏历史行交由 folder-check 报告。
          valid = false;
        }
      }
      snapshot = {stamp, rows, objects, valid};
      snapshots.set(file, snapshot);
    }
    return snapshot;
  };
// 契约只允许直接 JSONL 子文件和单个星号模式；同一文件若匹配多条模式就拒绝。
  const collections = () => {
    const contracts = snapshotFor('folder-contract.jsonl');
    if (!contracts.valid || !contracts.objects.length) throw Error('contract_invalid');
    const files = new Map(), patterns = [];
    for (const contract of contracts.objects) {
      const name = contract?.file;
      if (contract?.v !== 1 || contract.kind !== 'folder-contract' || typeof contract.identity !== 'string' || !contract.identity.trim() ||
          typeof name !== 'string' || !/\.jsonl$/i.test(name) || /[\\/:?\x00-\x1f]/.test(name) ||
          name === 'folder-contract.jsonl' || name.indexOf('*') !== name.lastIndexOf('*')) throw Error('contract_invalid');
      if (name.includes('*')) patterns.push(contract);
      else {
        if (files.has(name)) throw Error('contract_invalid');
        files.set(name, contract.identity.trim());
      }
    }
    for (const name of fs.readdirSync(folder)) {
      if (name === 'folder-contract.jsonl' || !/\.jsonl$/i.test(name) || files.has(name)) continue;
      const matches = patterns.filter(({file}) => {
        const [prefix,suffix] = file.split('*');
        return name.length >= prefix.length + suffix.length && name.startsWith(prefix) && name.endsWith(suffix);
      });
      if (matches.length > 1) throw Error('contract_invalid');
      if (matches.length) files.set(name, matches[0].identity.trim());
    }
    return files;
  };
// 跨集合重复 ID 即使其中一个已删除也拒绝，不能因为筛掉坏候选而另选一个 active 行。
  const load = (identity, id, strict = false) => {
    try {
      let found;
      for (const [file, entity] of collections()) {
        if (entity !== identity) continue;
        const snapshot = snapshotFor(file);
        if (strict && !snapshot.valid) return null;
        const row = snapshot.rows.get(id);
        // 即使其中一份已删除或停用，跨集合重复 ID 仍不得选择其中一份。
        if (row) {if (found) return null;found = row;}
      }
      return found?.state === "active" && !found.deleted && found.op !== "delete" ? found : null;
    } catch { return null; }
  };
// 启动预热只读取实际需要的实体；配置/集合无效不使失败记录变成允许访问。
  try {
    for (const [file,identity] of collections())
      if (['credential','service','model-service','ai-identity','ai-binding','device'].includes(identity)) snapshotFor(file);
  } catch { /* 契约无效时查询返回空。 */ }
  return load;
}
