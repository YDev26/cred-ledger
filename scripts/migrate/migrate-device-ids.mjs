#!/usr/bin/env node
// 历史设备 ID 改名工具，固定 taishi 等映射和旧 placement/AI 字段；默认 dry-run，--apply 追加新键/旧键墓碑与相关引用更新。
// 不等同当前业务 writer：无文件锁、CAS 或跨文件事务，重复/部分执行的恢复需先检查输出与备份。
// Append-only device id migration: taishi -> taishi-01, etc.
// Default dry-run. --apply appends new rows and tombstones old keys.
// Never prints secret values; only ids/counts.

import fs from "node:fs";
import path from "node:path";

const args = process.argv.slice(2);
const folderArg = args.indexOf("--folder");
if (folderArg < 0 || !args[folderArg + 1]) {
  console.error("usage: node scripts/migrate/migrate-device-ids.mjs --folder DIR [--apply]");
  process.exit(2);
}
const folder = args[folderArg + 1];
const apply = args.includes("--apply");
const now = new Date().toISOString().replace(/\.\d{3}Z$/, "Z");

const map = new Map([
  ["taishi", "taishi-01"],
  ["jiguang", "jiguang-01"],
  ["tianxuan", "tianxuan-01"],
  ["aliyun-gz", "aliyun-gz-01"],
]);

function readLines(name) {
  const file = path.join(folder, name);
  if (!fs.existsSync(file)) return [];
  return fs.readFileSync(file, "utf8").split(/\r?\n/).filter(Boolean).map(JSON.parse);
}

// 旧快照以 rev、updated_ts、最后行顺序决胜；用于本次历史映射，不应作为当前核心修订验证的替代。
function currentRows(rows, keyFields) {
  const best = new Map();
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    const key = keyFields.map((field) => String(row[field] ?? "")).join("|");
    const prev = best.get(key);
    if (!prev ||
        (row.rev ?? 0) > (prev.row.rev ?? 0) ||
        ((row.rev ?? 0) === (prev.row.rev ?? 0) &&
         String(row.updated_ts ?? "") > String(prev.row.updated_ts ?? "")) ||
        ((row.rev ?? 0) === (prev.row.rev ?? 0) &&
         String(row.updated_ts ?? "") === String(prev.row.updated_ts ?? "") &&
         i > prev.index)) {
      best.set(key, { row, index: i });
    }
  }
  return [...best.values()].map((entry) => entry.row);
}

function append(name, rows) {
  if (!rows.length) return;
  if (!apply) return;
  fs.appendFileSync(path.join(folder, name),
    rows.map((row) => JSON.stringify(row)).join("\n") + "\n");
}

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function mapDevice(value) {
  return map.get(value) ?? value;
}

function mapArray(values) {
  if (!Array.isArray(values)) return values;
  return values.map(mapDevice);
}

function tombstone(row, note) {
  const copy = clone(row);
  copy.rev = (row.rev ?? 1) + 1;
  copy.op = "delete";
  copy.state = "archived";
  copy.updated_ts = now;
  copy.note = row.note ? `${row.note} | ${note}` : note;
  return copy;
}

function newRow(row, origin) {
  const copy = clone(row);
  copy.rev = 1;
  copy.op = "create";
  copy.updated_ts = now;
  copy.origin = origin;
  return copy;
}

// devices
const deviceRows = readLines("devices.jsonl");
const devices = currentRows(deviceRows, ["id"]);
const deviceNew = [];
const deviceOld = [];
for (const row of devices) {
  if (row.op === "delete" || !map.has(row.id)) continue;
  const oldId = row.id;
  const newId = map.get(oldId);
  const aliases = new Set([
    ...(Array.isArray(row.aliases) ? row.aliases : []),
    ...(row.meta && Array.isArray(row.meta.aliases) ? row.meta.aliases : []),
    oldId,
    newId,
  ]);
  const created = newRow(row, "migrated-device-id");
  created.id = newId;
  created.aliases = [...aliases];
  if (created.meta && typeof created.meta === "object") {
    created.meta.aliases = [...aliases];
  }
  deviceNew.push(created);
  deviceOld.push(tombstone(row, `renamed to ${newId}`));
}

// placements
const placementRows = readLines("placements.jsonl");
const placements = currentRows(placementRows, ["id", "device_id"]);
const placementNew = [];
const placementOld = [];
for (const row of placements) {
  if (row.op === "delete" || !map.has(row.device_id)) continue;
  const oldDevice = row.device_id;
  const newDevice = map.get(oldDevice);
  const created = newRow(row, "migrated-device-id");
  created.device_id = newDevice;
  const suffix = `@${oldDevice}`;
  created.id = row.id && row.id.endsWith(suffix)
    ? `${row.id.slice(0, -suffix.length)}@${newDevice}`
    : `${row.id}@${newDevice}`;
  created.usable_on = mapArray(row.usable_on);
  created.backup_only = mapArray(row.backup_only);
  if (created.meta && typeof created.meta === "object") {
    if (created.meta.machine) created.meta.machine = mapDevice(created.meta.machine);
  }
  placementNew.push(created);
  placementOld.push(tombstone(row, `device renamed to ${newDevice}`));
}

// ai-bindings
const bindingRows = readLines("ai-bindings.jsonl");
const bindings = currentRows(bindingRows, ["id"]);
const bindingNew = [];
const bindingOld = [];
for (const row of bindings) {
  if (row.op === "delete" || !map.has(row.device_id)) continue;
  const oldDevice = row.device_id;
  const newDevice = map.get(oldDevice);
  const created = newRow(row, "migrated-device-id");
  created.device_id = newDevice;
  const suffix = `-${oldDevice}`;
  created.id = row.id && row.id.endsWith(suffix)
    ? `${row.id.slice(0, -suffix.length)}-${newDevice}`
    : `${row.id}-${newDevice}`;
  bindingNew.push(created);
  bindingOld.push(tombstone(row, `device renamed to ${newDevice}`));
}

// ai-identities.allowed_devices
const aiRows = readLines("ai-identities.jsonl");
const ais = currentRows(aiRows, ["id"]);
const aiUpdates = [];
for (const row of ais) {
  if (row.op === "delete" || !Array.isArray(row.allowed_devices)) continue;
  const mapped = mapArray(row.allowed_devices);
  if (JSON.stringify(mapped) === JSON.stringify(row.allowed_devices)) continue;
  const updated = clone(row);
  updated.allowed_devices = mapped;
  updated.rev = (row.rev ?? 1) + 1;
  updated.op = "update";
  updated.updated_ts = now;
  aiUpdates.push(updated);
}

const summary = {
  apply,
  folder,
  devices: { new: deviceNew.length, tombstones: deviceOld.length },
  placements: { new: placementNew.length, tombstones: placementOld.length },
  ai_bindings: { new: bindingNew.length, tombstones: bindingOld.length },
  ai_identities: { updates: aiUpdates.length },
  mapping: Object.fromEntries(map),
};

// 顺序追加四个文件，任何后续失败都会保留先前追加；本脚本不自动创建备份或回滚前面的墓碑。
if (apply) {
  append("devices.jsonl", [...deviceNew, ...deviceOld]);
  append("placements.jsonl", [...placementNew, ...placementOld]);
  append("ai-bindings.jsonl", [...bindingNew, ...bindingOld]);
  append("ai-identities.jsonl", aiUpdates);
}

console.log(JSON.stringify(summary, null, 2));
