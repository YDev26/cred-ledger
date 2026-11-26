#!/usr/bin/env node
// 历史 v2 字段归一化工具，默认旧 D:\Backup 目录和固定日期备份；--folder=/--backup= 可覆盖，--apply 才写。
// 仅处理列出的旧集合，不是当前 v3 兼容层；在内存重建全部记录，秘密可参与迁移但输出只含字段/行数。
// One-shot field unification. Dry-run by default; --apply writes.
// Never prints field values.
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';

const args = process.argv.slice(2);
const folder = args.find((a) => a.startsWith('--folder='))?.slice(9) ||
  'D:\\Backup\\creds';
const apply = args.includes('--apply');
const backupRoot = args.find((a) => a.startsWith('--backup='))?.slice(9) ||
  'D:\\Backup\\creds-snapshots\\2026-11-13-unify';

const CORE = ['v', 'entity', 'id', 'rev', 'op', 'state', 'created',
              'updated_ts', 'origin', 'note'];
const SECRETS = ['secret', 'pin', 'otp_key', 'product_key',
                 'recovery_email', 'recovery_phone'];
const FILES = ['Game.jsonl', 'identities.jsonl', 'devices.jsonl',
               'apps.jsonl', 'accounts.jsonl', 'index.jsonl',
               'presence.jsonl'];

const isObject = (v) => v && typeof v === 'object' && !Array.isArray(v);
const copy = (v) => (v === undefined ? undefined : JSON.parse(JSON.stringify(v)));

function base(row, entity) {
  const out = {};
  for (const key of CORE) {
    if (row[key] !== undefined && row[key] !== null && row[key] !== '') {
      out[key] = copy(row[key]);
    }
  }
  if (!out.v) out.v = 2;
  out.entity = entity;
  if (out.note === undefined) out.note = '';
  return out;
}

function putMeta(meta, row, keys) {
  for (const key of keys) {
    if (row[key] !== undefined && row[key] !== null && row[key] !== '') {
      meta[key] = copy(row[key]);
    }
  }
}

function finish(out, meta) {
  if (Object.keys(meta).length) out.meta = meta;
  return out;
}

// 显式映射常见旧字段，遇非空 pw2/key2 会登记拒绝信息；其余 mapper 的已列/未列字段保留范围应逐项核对。
function mapGame(row, warnings) {
  const meta = {};
  const out = base(row, 'game');
  out.kind = row.kind || 'game-account';
  if (row.name) out.name = copy(row.name);
  if (row.display_name) out.name = copy(row.display_name);
  if (row.game) out.service = copy(row.game);
  else if (row.service) out.service = copy(row.service);
  if (row.login) out.username = copy(row.login);
  else if (row.username) out.username = copy(row.username);
  if (row.pw) out.secret = copy(row.pw);
  else if (row.secret) out.secret = copy(row.secret);
  if (row.platform) out.platform = copy(row.platform);
  if (row.launcher) out.launcher = copy(row.launcher);
  if (row.pin) out.pin = copy(row.pin);
  if (row.otp_key) out.otp_key = copy(row.otp_key);
  if (row.product_key) out.product_key = copy(row.product_key);
  if (row.recovery_email) out.recovery_email = copy(row.recovery_email);
  if (row.recovery_phone) out.recovery_phone = copy(row.recovery_phone);
  if (row.tags) out.tags = copy(row.tags);
  if (row.expires) out.expires = copy(row.expires);
  if (row.last_login) out.last_used_at = copy(row.last_login);
  else if (row.last_used_at) out.last_used_at = copy(row.last_used_at);
  putMeta(meta, row, ['store', 'account_kind', 'owned_games', 'uid', 'region',
    'server', 'account_created', 'linked_accounts', 'login_kind', 'otp_type',
    'otp_issuer', 'otp_account', 'recovery_codes_count',
    'security_questions', 'ownership', 'edition', 'dlc', 'anti_cheat',
    'subscription', 'cross_save', 'risk', 'security_state', 'purpose']);
  for (const key of ['pw2', 'key2']) {
    if (row[key] !== undefined && row[key] !== null && row[key] !== '') {
      warnings.push(`non-empty ${key} would be dropped; aborting`);
    }
  }
  return finish(out, meta);
}

function mapIdentity(row) {
  const meta = {};
  const out = base(row, 'identity');
  out.kind = row.kind || 'identity';
  if (row.name) out.name = copy(row.name);
  else if (row.label) out.name = copy(row.label);
  else if (row.display) out.name = copy(row.display);
  if (row.state) out.state = copy(row.state);
  putMeta(meta, row, ['domain', 'display', 'aliases', 'owner_id',
    'identity']);
  return finish(out, meta);
}

function mapDevice(row) {
  const meta = {};
  const out = base(row, 'device');
  out.kind = row.kind || row.role || 'device';
  if (row.name) out.name = copy(row.name);
  else if (row.label) out.name = copy(row.label);
  if (row.os) out.platform = copy(row.os);
  else if (row.platform) out.platform = copy(row.platform);
  putMeta(meta, row, ['trust_zone', 'owner_id',
    'allowed_identity_ids', 'aliases', 'address', 'value_store', 'policy',
    'hardware']);
  return finish(out, meta);
}

function mapApp(row) {
  const meta = {};
  const out = base(row, 'app');
  out.kind = row.kind || row.category || 'app';
  if (row.name) out.name = copy(row.name);
  else if (row.label) out.name = copy(row.label);
  putMeta(meta, row, ['domains', 'url', 'account_model', 'totp_supported']);
  return finish(out, meta);
}

function mapAccount(row) {
  const meta = {};
  const out = base(row, 'account');
  out.kind = row.kind || 'account';
  if (row.name) out.name = copy(row.name);
  else if (row.display_name) out.name = copy(row.display_name);
  if (row.host) out.host = copy(row.host);
  if (row.username) out.username = copy(row.username);
  putMeta(meta, row, ['identity_id', 'app_id', 'target_device_id', 'purpose',
    'domain', 'display_name']);
  return finish(out, meta);
}

function mapCredential(row) {
  const meta = {};
  const out = base(row, 'credential');
  out.kind = row.kind || 'credential';
  if (row.name) out.name = copy(row.name);
  else if (row.account) out.name = copy(row.account);
  if (row.host) out.host = copy(row.host);
  if (row.username) out.username = copy(row.username);
  if (row.expires) out.expires = copy(row.expires);
  putMeta(meta, row, ['account', 'account_id', 'identity_id', 'app_id',
    'scope', 'perm', 'env', 'revoke', 'value_kind', 'sensitivity',
    'recovery']);
  return finish(out, meta);
}

function mapPresence(row) {
  const meta = {};
  const out = base(row, 'presence');
  out.kind = row.kind || 'presence';
  // device_id 是 presence 的 key 之一，保留为扁平字段。
  if (row.device_id) out.device_id = copy(row.device_id);
  else if (row.machine) out.device_id = copy(row.machine);
  putMeta(meta, row, ['machine', 'store', 'store_kind', 'stores',
    'credential_rev', 'presence_state']);
  return finish(out, meta);
}

const MAPPERS = {
  'Game.jsonl': mapGame,
  'identities.jsonl': mapIdentity,
  'devices.jsonl': mapDevice,
  'apps.jsonl': mapApp,
  'accounts.jsonl': mapAccount,
  'index.jsonl': mapCredential,
  'presence.jsonl': mapPresence,
};

function readRows(file) {
  const text = fs.readFileSync(file, 'utf8');
  const rows = [];
  for (const line of text.split(/\r?\n/)) {
    if (!line.trim()) continue;
    rows.push(JSON.parse(line));
  }
  return rows;
}

function sha256(file) {
  return crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex');
}

let failed = false;
const outputs = [];
const report = [];

for (const name of FILES) {
  const file = path.join(folder, name);
  if (!fs.existsSync(file)) {
    console.log(`${name}: MISSING`);
    continue;
  }
  const rows = readRows(file);
  const warnings = [];
  const mapped = rows.map((row) => MAPPERS[name](row, warnings));
  if (warnings.length) {
    console.log(`${name}: ${warnings.join('; ')}`);
    failed = true;
    continue;
  }
  outputs.push({ name, file, mapped });
  const keys = new Set();
  mapped.forEach((row) => Object.keys(row).forEach((k) => keys.add(k)));
  report.push(`${name}: rows=${rows.length} fields=${keys.size}`);
}

// 先完成全部输入检查，有已知危险字段就整体中止而不写；这不证明任意未知字段都已被保留。
if (failed) {
  console.error('aborted: unsafe field drop detected');
  process.exit(1);
}

console.log(report.join('\n'));
if (!apply) {
  console.log('dry-run only; use --apply to write');
  process.exit(0);
}

// Apply 先逐文件复制备份并计算 SHA256，再经临时文件替换；跨文件失败仍可能部分完成，固定备份目标也可能覆盖旧备份。
fs.mkdirSync(backupRoot, { recursive: true });
const manifest = [];
for (const { name, file, mapped } of outputs) {
  const backup = path.join(backupRoot, name);
  fs.copyFileSync(file, backup);
  manifest.push(`${sha256(backup)}  ${name}`);
  const temp = `${file}.unify-tmp`;
  fs.writeFileSync(temp, mapped.map((row) => JSON.stringify(row)).join('\n') + '\n',
                   'utf8');
  fs.renameSync(temp, file);
}
fs.writeFileSync(path.join(backupRoot, 'SHA256SUMS.txt'),
                 manifest.join('\n') + '\n', 'ascii');
console.log(`applied; backup=${backupRoot}`);
