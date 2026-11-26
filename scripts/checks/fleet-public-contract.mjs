// 公开投影的唯一 Node 契约：有界解析／字段白名单／修订投影／秘密扫描／写入／验证。
// “公开”指允许输出的字段集合，不表示互联网发布或来源认证；工件摘要必须从可信外部获得。
// 本工具会读取调用者明确指定的源夹（包括秘密字段用于泄漏比对），禁止打印原行或异常正文。

import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import { fileURLToPath } from 'node:url';
import { isIP } from 'node:net';

export const SCHEMA = 'credledger/fleet-public/v0';
export const MAX_BYTES = 1048576;
// 严格输出字段集，新增源字段不会自动进入公开面；完整字段数与名称都由 validateDocument 核对。
export const FIELDS = Object.freeze({
  devices: ['id', 'name', 'os', 'role', 'tailnet_ip', 'capabilities'],
  ai_identities: ['id', 'models', 'capabilities', 'allowed_devices'],
  services: ['id', 'name', 'kind', 'base_url'],
});
const TOP = ['schema', 'generated_at', 'source', ...Object.keys(FIELDS)];
export class ContractError extends Error {
  constructor(code) { super(code); this.code = code; }
}
const fail = code => { throw new ContractError(code); };
const object = v => v !== null && typeof v === 'object' && !Array.isArray(v);
const has = (v, k) => Object.hasOwn(v, k);
function keys(v, expected, code = 'field_set') {
  if (!object(v)) fail('invalid_type');
  if (Object.keys(v).length !== expected.length || expected.some(k => !has(v, k))) fail(code);
}
function string(v) { if (typeof v !== 'string') fail('invalid_type'); return v; }
function id(v) { string(v); if (!v.trim() || v.trim() !== v) fail('invalid_id'); return v; }
function array(v) {
  if (!Array.isArray(v)) fail('invalid_type');
  for (const item of v) if (typeof item !== 'string' || !item.trim()) fail('invalid_type');
  return v;
}
export function utc(v) {
  string(v);
  if (!/^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z$(?![\s\S])/.test(v)) fail('invalid_timestamp');
  const n = Date.parse(v);
  if (!Number.isFinite(n) || new Date(n).toISOString() !== v.replace('Z', '.000Z')) fail('invalid_timestamp');
  return n;
}
function sourceId(v) {
  string(v);
  if (!/^[A-Za-z0-9][A-Za-z0-9._-]{0,63}$(?![\s\S])/.test(v)) fail('invalid_source');
  return v;
}
export const sha256 = raw => crypto.createHash('sha256').update(raw).digest('hex');

// 扫描仅负责深度和重复键，完整语法仍交由 JSON.parse；诊断不包含输入。
// 先拒绝无效 UTF-8、超限／过深和重复键，再交 JSON.parse 完整语法；重复键不靠最后一个值覆盖。
export function parseJson(raw, limit = MAX_BYTES) {
  if (!Buffer.isBuffer(raw)) fail('invalid_type');
  if (raw.length > limit) fail('document_too_large');
  let text;
  try { text = new TextDecoder('utf-8', { fatal: true, ignoreBOM: true }).decode(raw); }
  catch { fail('invalid_utf8'); }
  let i = 0;
  const white = () => { while (/[\x20\t\r\n]/.test(text[i] ?? '') && i < text.length) i++; };
  const token = () => {
    const start = i++;
    while (i < text.length) {
      const c = text[i++];
      if (c === '\\') { i++; continue; }
      if (c === '"') {
        try { return JSON.parse(text.slice(start, i)); } catch { fail('invalid_json'); }
      }
    }
    fail('invalid_json');
  };
  const value = depth => {
    white();
    const c = text[i];
    if (c === '{' || c === '[') {
      if (depth >= 64) fail('document_too_deep');
      i++; white(); const close = c === '{' ? '}' : ']'; const seen = new Set();
      if (text[i] === close) { i++; return; }
      while (i < text.length) {
        if (c === '{') {
          white(); if (text[i] !== '"') fail('invalid_json');
          const key = token(); if (seen.has(key)) fail('duplicate_key'); seen.add(key);
          white(); if (text[i++] !== ':') fail('invalid_json');
        }
        value(depth + 1); white();
        if (text[i] === close) { i++; return; }
        if (text[i++] !== ',') fail('invalid_json');
      }
      fail('invalid_json');
    } else if (c === '"') token();
    else {
      const start = i;
      while (i < text.length && !/[\x20\t\r\n,\]}]/.test(text[i])) i++;
      if (i === start) fail('invalid_json');
    }
  };
  value(0); white(); if (i !== text.length) fail('invalid_json');
  try { return JSON.parse(text); } catch { fail('invalid_json'); }
}

export function ipv4(v) {
  if (typeof v !== 'string' || !/^(?:0|[1-9]\d{0,2})(?:\.(?:0|[1-9]\d{0,2})){3}$(?![\s\S])/.test(v)) fail('invalid_ip');
  const parts = v.split('.').map(Number);
  if (parts.some(n => n > 255)) fail('invalid_ip');
  return parts.reduce((n, p) => n * 256 + p, 0);
}
const TAIL_MIN = 1681915904;
const TAIL_MAX = 1686110207;
function tailnet(v, network) {
  if (v === '') return;
  const n = ipv4(v);
  if (n < TAIL_MIN || n > TAIL_MAX) fail('non_tailnet_ip');
  if (network && (n < network.start || n > network.end)) fail('non_tailnet_ip');
}

// 先检查原始 authority/path，避免 URL 归一化掩盖反斜杠、空端口、缩写 IP 等。
export function publicUrl(v, schemes = ['http', 'https']) {
  string(v); if (v === '') return;
  if (/[\s\x00-\x20\x7f\\?#]/u.test(v)) fail('invalid_url');
  const match = /^(https?):\/\/([^/]+)(\/.*)?$/.exec(v);
  if (!match || !schemes.includes(match[1])) fail('invalid_url');
  const authority = match[2];
  if (authority.includes('@')) fail('invalid_url');
  let host, port;
  if (authority.startsWith('[')) {
    const m = /^(\[[^\]]+\])(?::([0-9]+))?$/.exec(authority);
    if (!m || isIP(m[1].slice(1, -1)) !== 6) fail('invalid_url');
    [, host, port] = m;
  } else {
    const m = /^([^:]+)(?::([0-9]+))?$/.exec(authority);
    if (!m) fail('invalid_url'); [, host, port] = m;
    if (host.length > 253 || !host.split('.').every(label => /^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$/.test(label))) fail('invalid_url');
    if (/^[0-9.]+$/.test(host)) { try { ipv4(host); } catch { fail('invalid_url'); } }
  }
  if (port !== undefined && (!/^\d{1,5}$/.test(port) || +port < 1 || +port > 65535)) fail('invalid_url');
  try {
    const u = new URL(v);
    if (!u.hostname || u.username || u.password || (isIP(u.hostname) === 4 && u.hostname !== host)) fail('invalid_url');
  }
  catch { fail('invalid_url'); }
}

// 结构校验不做网络请求；URL 是公开元数据，不证明服务可达或授权已允许调用。
export function validateDocument(doc, policy) {
  keys(doc, TOP);
  if (doc.schema !== SCHEMA) fail('unsupported_schema');
  utc(doc.generated_at); sourceId(doc.source);
  for (const [collection, fields] of Object.entries(FIELDS)) {
    if (!Array.isArray(doc[collection])) fail('invalid_type');
    const ids = new Set();
    for (const row of doc[collection]) {
      keys(row, fields);
      for (const field of fields) {
        if (['models', 'capabilities', 'allowed_devices'].includes(field)) array(row[field]);
        else string(row[field]);
      }
      id(row.id); if (ids.has(row.id)) fail('duplicate_id'); ids.add(row.id);
      if (collection === 'devices') tailnet(row.tailnet_ip, policy?.network);
      if (collection === 'services') publicUrl(row.base_url, policy?.service_url_schemes);
    }
  }
  return doc;
}

// 外部工件策略限制网络、URL 协议、大小与新鲜度；这份策略本身也必须有准确字段及数值范围。
export function validatePolicy(p) {
  keys(p, ['tailnet_ipv4_cidr', 'service_url_schemes', 'max_age_seconds', 'max_future_skew_seconds', 'max_document_bytes'], 'invalid_policy');
  const m = typeof p.tailnet_ipv4_cidr === 'string' && /^(.*)\/(\d{1,2})$(?![\s\S])/.exec(p.tailnet_ipv4_cidr);
  if (!m || +m[2] < 10 || +m[2] > 32) fail('invalid_policy');
  let start; try { start = ipv4(m[1]); } catch { fail('invalid_policy'); }
  const span = 2 ** (32 - +m[2]);
  if (start % span || start < TAIL_MIN || start + span - 1 > TAIL_MAX) fail('invalid_policy');
  if (!Array.isArray(p.service_url_schemes) || !p.service_url_schemes.length || p.service_url_schemes.some(s => !['http', 'https'].includes(s))) fail('invalid_policy');
  for (const k of ['max_age_seconds', 'max_future_skew_seconds', 'max_document_bytes']) if (!Number.isSafeInteger(p[k]) || p[k] < 0) fail('invalid_policy');
  if (!p.max_document_bytes) fail('invalid_policy');
  return { ...p, network: { start, end: start + span - 1 } };
}

// 普通模式只验结构；artifact 模式同时要求预期摘要与策略，再检查完整性／时间窗。
// 同一组 raw 字节同时用于摘要和解析，避免先后读取变化；摘要匹配仍不是数字签名。
export function verifyBytes(raw, { artifactCheck = false, expectedSha256, policy, nowUtc } = {}) {
  let checkedPolicy;
  if (artifactCheck) {
    if (!policy || expectedSha256 === undefined) fail('artifact_inputs_required');
    checkedPolicy = validatePolicy(policy);
  } else if (expectedSha256 !== undefined || policy !== undefined || nowUtc !== undefined) fail('artifact_mode_required');
  const limit = Math.min(MAX_BYTES, checkedPolicy?.max_document_bytes ?? MAX_BYTES);
  if (raw.length > limit) fail('document_too_large');
  if (artifactCheck) {
    if (typeof expectedSha256 !== 'string' || !/^[0-9a-fA-F]{64}$(?![\s\S])/.test(expectedSha256)) fail('invalid_digest');
    if (sha256(raw) !== expectedSha256.toLowerCase()) fail('integrity_mismatch');
  }
  const doc = validateDocument(parseJson(raw, limit), checkedPolicy);
  if (artifactCheck) {
    const now = utc(nowUtc ?? new Date().toISOString().replace(/\.\d{3}Z$/, 'Z'));
    const age = (now - utc(doc.generated_at)) / 1000;
    if (age > checkedPolicy.max_age_seconds) fail('stale_projection');
    if (-age > checkedPolicy.max_future_skew_seconds) fail('future_projection');
  }
  return doc;
}

// 显式本地路径；拒绝现存链接及祖先链接，不承诺抵御并发路径替换或断电事务。
export function safePath(file) {
  const absolute = path.resolve(file);
  let current = absolute;
  while (true) {
    try { if (fs.lstatSync(current).isSymbolicLink()) fail('path_rejected'); }
    catch (e) { if (e instanceof ContractError) throw e; if (e.code !== 'ENOENT') fail('file_unavailable'); }
    const parent = path.dirname(current); if (parent === current) break; current = parent;
  }
  return absolute;
}
// 最多读 limit+1 字节，用多出的一个字节辨别超限；finally 关闭句柄，避免全量读入超大文件。
export function readBounded(file, limit = MAX_BYTES) {
  let fd;
  try {
    fd = fs.openSync(safePath(file), 'r');
    if (!fs.fstatSync(fd).isFile()) fail('file_unavailable');
    const buffer = Buffer.alloc(limit + 1); let size = 0;
    while (size < buffer.length) { const n = fs.readSync(fd, buffer, size, buffer.length - size, null); if (!n) break; size += n; }
    if (size > limit) fail('document_too_large');
    return buffer.subarray(0, size);
  } catch (e) { if (e instanceof ContractError) throw e; fail('file_unavailable'); }
  finally { if (fd !== undefined) fs.closeSync(fd); }
}
function lines(file) {
  const raw = readBounded(file); let text;
  try { text = new TextDecoder('utf-8', { fatal: true, ignoreBOM: true }).decode(raw); } catch { fail('invalid_utf8'); }
  return text.split(/\r?\n/).filter(line => line.trim()).map(line => {
    const row = parseJson(Buffer.from(line)); if (!object(row)) fail('invalid_source_row'); return row;
  });
}
const optionalString = (row, key) => has(row, key) ? string(row[key]) : '';
const optionalArray = (row, key) => has(row, key) ? array(row[key]) : [];
const sortedArray = v => [...new Set(v)].sort();
function endpoints(row) {
  if (!has(row, 'network')) return [];
  if (!object(row.network)) fail('invalid_type');
  if (!has(row.network, 'endpoints')) return [];
  if (!Array.isArray(row.network.endpoints)) fail('invalid_type');
  for (const endpoint of row.network.endpoints) {
    if (!object(endpoint)) fail('invalid_type');
    for (const field of ['kind', 'family', 'scope', 'address', 'url']) if (has(endpoint, field)) string(endpoint[field]);
  }
  return row.network.endpoints;
}
// 按三类集合分别白名单投影；services 去掉 query／fragment 后仍重新验证 URL，不能带出认证参数。
function projectRow(row, collection) {
  const identity = id(row.id);
  if (collection === 'devices') {
    let ip = '';
    for (const ep of endpoints(row)) {
      // 只选择地址类 IPv4/未标 family 的地址；其他类型保留源语义，不作 IPv4 校验。
      if (ep.kind && ep.kind !== 'address') continue;
      if (ep.family && ep.family !== 'ipv4') continue;
      const address = ep.address ?? '';
      const second = /^100\.([0-9]+)/.exec(address.trim());
      const candidate = ep.scope === 'tailnet' || (second && +second[1] >= 64 && +second[1] <= 127);
      if (!candidate) continue;
      const numeric = ipv4(address);
      if (numeric < TAIL_MIN || numeric > TAIL_MAX) continue;
      if (!ip) ip = address;
    }
    return { id: identity, name: optionalString(row, 'name'), os: optionalString(row, 'platform'), role: optionalString(row, 'purpose'), tailnet_ip: ip, capabilities: sortedArray(optionalArray(row, 'capabilities')) };
  }
  if (collection === 'ai_identities') {
    const models = []; const model = optionalString(row, 'model'); if (model) models.push(model);
    if (has(row, 'models_by_device')) {
      if (!object(row.models_by_device)) fail('invalid_type');
      for (const value of Object.values(row.models_by_device)) { string(value); if (value) models.push(value); }
    }
    array(models);
    return { id: identity, models: sortedArray(models), capabilities: sortedArray(optionalArray(row, 'capabilities')), allowed_devices: sortedArray(optionalArray(row, 'allowed_devices')) };
  }
  const candidates = [optionalString(row, 'url'), ...endpoints(row).filter(ep => ep.kind === 'url').map(ep => ep.url ?? '')];
  let base = '';
  for (const candidate of candidates) {
    if (!candidate || /[\s\x00-\x20\x7f\\]/u.test(candidate)) continue;
    const stripped = candidate.split(/[?#]/, 1)[0];
    try { publicUrl(stripped); if (!stripped) continue; base = stripped.replace(/\/+$/, ''); break; }
    catch (e) { if (!(e instanceof ContractError)) throw e; }
  }
  return { id: identity, name: optionalString(row, 'name'), kind: optionalString(row, 'kind'), base_url: base };
}
function canonicalValue(value) {
  if (Array.isArray(value)) return value.map(canonicalValue);
  if (object(value)) return Object.fromEntries(Object.keys(value).sort().map(k => [k, canonicalValue(value[k])]));
  return value;
}
// 以 id／rev 选择当前记录；相同修订不同内容拒绝，op=delete 的墓碑及 state=archived 不作为公开当前对象。
// 只用于公开快照，不替代产品加载器或提供跨文件原子快照。
function currentRows(files, collection) {
  const revisions = new Map(), selected = new Map();
  for (const file of files) for (const row of lines(file)) {
    id(row.id); const rev = has(row, 'rev') ? row.rev : 0;
    if (!Number.isSafeInteger(rev) || rev < 0) fail('invalid_revision');
    optionalString(row, 'state'); optionalString(row, 'op');
    const projected = projectRow(row, collection);
    const key = JSON.stringify([row.id, rev]); const content = JSON.stringify(canonicalValue(row));
    if (revisions.has(key) && revisions.get(key) !== content) fail('revision_conflict');
    revisions.set(key, content);
    if (selected.has(row.id) && selected.get(row.id).file !== file) fail('revision_conflict');
    if (!selected.has(row.id) || selected.get(row.id).rev < rev) selected.set(row.id, { rev, row, projected, file });
  }
  return [...selected.values()].filter(({row}) => row.state !== 'archived' && row.op !== 'delete').map(v => v.projected).sort((a, b) => a.id < b.id ? -1 : a.id > b.id ? 1 : 0);
}
// 从目录契约收集参与源文件和标为秘密的值；只作内存泄漏检测，不在错误中携带这些值。
// 当前此投影接受精确 JSONL 文件名，不是产品契约支持的通用 glob 解析器。
function secretInputs(folder) {
  const files = new Set(['folder-contract.jsonl']), secrets = new Set();
  const collections = { devices: [], ai_identities: [], services: [] };
  const identities = { device: 'devices', 'ai-identity': 'ai_identities', service: 'services' };
  for (const contract of lines(path.join(folder, 'folder-contract.jsonl'))) {
    if (typeof contract.file !== 'string' || !/^[A-Za-z0-9][A-Za-z0-9._-]*\.jsonl$(?![\s\S])/.test(contract.file) || files.has(contract.file)) fail('invalid_contract');
    files.add(contract.file);
    const collection = Object.hasOwn(identities, contract.identity) ? identities[contract.identity] : undefined;
    if (collection) collections[collection].push(path.join(folder, contract.file));
    const fields = has(contract, 'secret_fields') ? array(contract.secret_fields) : [];
    if (!fields.length) continue;
    // 重复字段按契约通配符扫描，避免改名后的secret-*落在泄漏检查之外。
    const matches = (field, pattern) => {
      const parts = pattern.split('*');
      if (parts.length > 2) fail('invalid_contract');
      return parts.length === 1 ? field === pattern : field.length >= parts[0].length + parts[1].length && field.startsWith(parts[0]) && field.endsWith(parts[1]);
    };
    for (const row of lines(path.join(folder, contract.file))) for (const field of Object.keys(row)) {
      if (!fields.some(pattern => matches(field, pattern))) continue;
      const value = row[field];
      if (typeof value === 'string') { if (value.length >= 4) secrets.add(value); }
      else if (value !== null) fail('invalid_secret_type');
    }
  }
  if (Object.values(collections).some(files => !files.length)) fail('invalid_contract');
  return { files: [...files].map(f => path.resolve(folder, f)), secrets, collections };
}
// 同时匹配原始／JSON转义形式；小于4字符的值未入集合，不能声称任意秘密都能被检测。
function scanSecrets(raw, secrets) {
  const text = raw.toString('utf8');
  for (const secret of secrets) if (text.includes(secret) || text.includes(JSON.stringify(secret).slice(1, -1))) fail('secret_detected');
}
export const canonicalBytes = doc => Buffer.from(JSON.stringify(doc, null, 2) + '\n', 'utf8');
// 生成只返回字节，不落盘：读取来源 → 当前对象 → 结构复验 → 对同一字节做秘密比对。
export function generate(folder, { source = 'credledger', generatedAtUtc } = {}) {
  safePath(folder); const input = secretInputs(folder);
  const doc = { schema: SCHEMA, generated_at: generatedAtUtc ?? new Date().toISOString().replace(/\.\d{3}Z$/, 'Z'), source: sourceId(source),
    devices: currentRows(input.collections.devices, 'devices'),
    ai_identities: currentRows(input.collections.ai_identities, 'ai_identities'),
    services: currentRows(input.collections.services, 'services') };
  validateDocument(doc); const raw = canonicalBytes(doc);
  verifyBytes(raw); scanSecrets(raw, input.secrets);
  return { raw, sourceFiles: input.files };
}
// 独占同目录临时文件再 rename；拒绝输出覆盖源路径／已知硬链接，路径检查不抵御并发恶意替换。
export function writeGenerated(folder, out, options) {
  const target = safePath(out);
  const { raw, sourceFiles } = generate(folder, options);
  const equal = (a, b) => process.platform === 'win32' ? a.toLowerCase() === b.toLowerCase() : a === b;
  if (sourceFiles.some(f => equal(f, target))) fail('output_is_source');
  // 同一文件的硬链接也不能成为输出；不修改 ACL，不删除既有用户文件。
  if (fs.existsSync(target)) {
    const stat = fs.statSync(target, { bigint: true });
    for (const source of sourceFiles) { const s = fs.statSync(source, { bigint: true }); if (stat.dev === s.dev && stat.ino === s.ino) fail('output_is_source'); }
  }
  fs.mkdirSync(path.dirname(target), { recursive: true }); safePath(target);
  const temporary = target + '.tmp-' + crypto.randomUUID();
  try { fs.writeFileSync(temporary, raw, { flag: 'wx' }); safePath(target); fs.renameSync(temporary, target); }
  finally { if (fs.existsSync(temporary)) fs.unlinkSync(temporary); }
  return raw;
}
// 每份工件只读取一次，后续结构／摘要／新鲜度／秘密检测都使用同一 raw；不修复工件。
export function verifyFile(folder, file, options = {}) {
  // 工件摘要与解析共用同一次有界读取，秘密扫描也检查相同字节。
  const policy = options.policyFile === undefined ? undefined : parseJson(readBounded(options.policyFile));
  const limit = options.artifactCheck && policy ? Math.min(MAX_BYTES, validatePolicy(policy).max_document_bytes) : MAX_BYTES;
  const raw = readBounded(file, limit);
  const doc = verifyBytes(raw, { ...options, policy });
  scanSecrets(raw, secretInputs(folder).secrets); return doc;
}

function cli(argv) {
  const command = argv.shift(); const options = {};
  const allowed = command === 'generate' ? ['folder', 'out', 'source-id', 'generated-at-utc'] : command === 'verify' ? ['folder', 'public-file', 'artifact-check', 'expected-sha256', 'policy-file', 'now-utc'] : [];
  if (!allowed.length) fail('invalid_arguments');
  while (argv.length) {
    const key = argv.shift(); if (!key.startsWith('--') || !allowed.includes(key.slice(2)) || has(options, key.slice(2))) fail('invalid_arguments');
    options[key.slice(2)] = key === '--artifact-check' ? true : argv.shift();
    if (options[key.slice(2)] === undefined) fail('invalid_arguments');
  }
  if (!options.folder || !(command === 'generate' ? options.out : options['public-file'])) fail('invalid_arguments');
  if (command === 'generate') {
    writeGenerated(options.folder, options.out, { source: options['source-id'] ?? 'credledger', generatedAtUtc: options['generated-at-utc'] });
    console.log('PASS mode=generate structure=checked secret_scan=checked authenticity=not_checked');
  } else {
    verifyFile(options.folder, options['public-file'], { artifactCheck: options['artifact-check'] ?? false, expectedSha256: options['expected-sha256'], policyFile: options['policy-file'], nowUtc: options['now-utc'] });
    console.log(options['artifact-check'] ? 'PASS mode=artifact structure=checked secret_scan=checked integrity=checked freshness=checked authenticity=not_checked' : 'PASS mode=structure structure=checked secret_scan=checked integrity=not_checked freshness=not_checked authenticity=not_checked');
  }
}
if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try { cli(process.argv.slice(2)); }
  catch (error) { console.log('FAIL code=' + (error instanceof ContractError ? error.code : 'operation_failed')); process.exitCode = 1; }
}
