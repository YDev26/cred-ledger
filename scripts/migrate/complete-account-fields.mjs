#!/usr/bin/env node
// 历史资料整理工具，针对旧 apps/Game/services 等固定文件名和个人 ID/日期补字段、标签与服务关联。
// 默认只计算并汇报数量，--apply 直接顺序重写三个 JSONL；不是当前契约的通用迁移器，无自动备份/锁/跨文件回滚。
// Complete account/contact fields and link Game accounts to services.
// Dry-run by default; --apply writes folder-contract.jsonl, services.jsonl and Game.jsonl.
// No secret values are printed or invented.

import fs from "node:fs";
import path from "node:path";

const SECRET_FIELD = "secret";
const args = process.argv.slice(2);
const apply = args.includes("--apply");
const folderIndex = args.indexOf("--folder");
const folder = folderIndex >= 0 ? args[folderIndex + 1] : "";
if (!folder) {
  console.error("usage: node scripts/migrate/complete-account-fields.mjs --folder <dir> [--apply]");
  process.exit(2);
}
const dir = path.resolve(folder);
const contractFile = path.join(dir, "folder-contract.jsonl");
const servicesFile = path.join(dir, "services.jsonl");
const gameFile = path.join(dir, "Game.jsonl");

const readJsonl = (file) => fs.readFileSync(file, "utf8")
  .split(/\r?\n/).filter((line) => line.trim()).map(JSON.parse);
const writeJsonl = (file, rows) => fs.writeFileSync(
  file, rows.map((row) => JSON.stringify(row)).join("\n") + "\n", "utf8");
const appendUnique = (list, values) => {
  for (const value of values) if (!list.includes(value)) list.push(value);
};
const now = new Date().toISOString().replace(/\.\d{3}Z$/, "Z");

const contacts = {
  email: "邮箱(Email)",
  phone: "手机号(Phone)",
  recovery_email: "恢复邮箱(Recovery email)",
  recovery_phone: "恢复手机(Recovery phone)",
  recovery_codes: "恢复码(Recovery codes)",
  pin: "PIN",
  otp_key: "OTP Key",
};

const contracts = readJsonl(contractFile);
for (const c of contracts) {
  c.field_labels = c.field_labels || {};
  const labels = (fields) => Object.assign(c.field_labels, fields);
  const secrets = (fields) => {
    c.secret_fields = Array.isArray(c.secret_fields) ? c.secret_fields : [];
    appendUnique(c.secret_fields, fields);
  };
  const display = (fields) => { c.display_fields = fields; };

  if (c.file === "apps.jsonl") {
    labels({
      account_id: "账号ID/UID", [SECRET_FIELD]: "密码/令牌",
      auth_key: "认证 Key", username: "登录账号",
      ...contacts,
      registered_at: "注册时间", last_used_at: "最近使用",
      expires: "到期", tags: "标签",
    });
    secrets(["auth_key", "email", "phone", "recovery_email",
      "recovery_phone", "recovery_codes", "pin", "otp_key"]);
    display([
      "id", "service_id", "owner_identity_id", "kind", "category", "name",
      "username", "account_id", "email", "phone", "secret", "auth_key",
      "pin", "otp_key", "recovery_email", "recovery_phone", "recovery_codes",
      "registered_at", "last_used_at", "expires", "tags", "network",
      "state", "note", "rev", "op", "created", "updated_ts", "origin",
    ]);
  } else if (c.file === "Game.jsonl") {
    labels({
      owner_identity_id: "所属身份", service_id: "服务",
      account_id: "账号ID/UID", [SECRET_FIELD]: "密码/令牌",
      auth_key: "认证 Key", name: "名称", username: "登录账号",
      ...contacts,
      registered_at: "注册时间", region: "区域",
      last_used_at: "最近使用", expires: "到期", tags: "标签",
    });
    secrets(["auth_key", "email", "phone", "recovery_email",
      "recovery_phone", "recovery_codes", "pin", "otp_key", "product_key"]);
    display([
      "id", "service_id", "service", "platform", "launcher", "region",
      "owner_identity_id", "category", "name", "username", "account_id",
      "email", "phone", "secret", "auth_key", "pin", "otp_key",
      "product_key", "recovery_email", "recovery_phone", "recovery_codes",
      "registered_at", "last_used_at", "expires", "tags", "network", "host",
      "state", "note", "rev", "op", "created", "updated_ts", "origin",
    ]);
  } else if (c.file === "identities.jsonl") {
    labels({
      handle: "Handle", url: "URL", email: "邮箱(Email)", phone: "手机号(Phone)",
      [SECRET_FIELD]: "密码/令牌", auth_key: "认证 Key",
    });
    secrets(["email", "phone"]);
    display([
      "id", "kind", "name", "owner_id", "aliases", "handle", "url",
      "email", "phone", "secret", "auth_key", "state", "note",
      "rev", "op", "created", "updated_ts", "origin",
    ]);
  } else if (c.file === "services.jsonl") {
    labels({
      url: "URL", auth_model: "认证模型", totp_supported: "支持 TOTP",
    });
    display([
      "id", "name", "kind", "category", "domains", "url", "auth_model",
      "totp_supported", "network", "owner_identity_id", "aliases", "state",
      "note", "rev", "op", "created", "updated_ts", "origin",
    ]);
  } else if (c.file === "devices.jsonl") {
    labels({
      login_user: "登录用户", hostname: "主机名",
    });
    display([
      "id", "name", "kind", "platform", "provider", "region", "instance_id",
      "login_user", "hostname", "aliases", "purpose", "exposure",
      "public_services", "policy", "network", "owner_identity_id",
      "secret", "fingerprint", "state", "note", "rev", "op", "created",
      "updated_ts", "origin",
    ]);
  } else if (c.file === "ai-identities.jsonl") {
    labels({
      account_id: "账号ID/UID", email: "邮箱(Email)", api_base_url: "API Base URL",
    });
    secrets(["email"]);
    display([
      "id", "kind", "name", "provider", "model", "account_id", "email",
      "api_base_url", "models_by_device", "owner_identity_id", "capabilities",
      "scopes", "allowed_devices", "allowed_apps", "secret", "auth_key",
      "state", "note", "rev", "op", "created", "updated_ts", "origin",
    ]);
  } else if (c.file === "credentials.jsonl") {
    labels({
      name: "名称", service_id: "服务", app_id: "应用账号",
    });
  } else if (c.file === "placements.jsonl") {
    labels({
      kind: "类型", stores: "存储列表", credential_rev: "凭证明细版本",
    });
  }
}

for (const c of contracts) {
  c.field_labels.created_ts = "创建时间(UTC)";
  c.readonly_fields = Array.isArray(c.readonly_fields) ? c.readonly_fields : [];
  if (!c.readonly_fields.includes("created_ts")) {
    c.readonly_fields.push("created_ts");
  }
  if (Array.isArray(c.display_fields) &&
      !c.display_fields.includes("created_ts")) {
    c.display_fields.push("created_ts");
  }
}

const serviceRows = fs.existsSync(servicesFile) ? readJsonl(servicesFile) : [];
const serviceById = new Map(serviceRows.map((row) => [row.id, row]));
const gameServices = [
  ["svc-steam", "Steam", "Game Science / Steam"],
  ["svc-hoyoverse", "HoYoverse", "原神"],
  ["svc-bilibili", "Bilibili", "碧蓝航线"],
  ["svc-taomee", "Taomee", "赛尔号"],
];
for (const [id, name, alias] of gameServices) {
  if (serviceById.has(id)) continue;
  const row = {
    v: 3, rev: 1, op: "create", created: "2026-11-14", updated_ts: now,
    origin: "manual", state: "active", entity: "service", id, name,
    kind: "game-platform", category: "game", aliases: [alias],
  };
  serviceRows.push(row);
  serviceById.set(id, row);
}

const gameRows = fs.existsSync(gameFile) ? readJsonl(gameFile) : [];
// 先取 Game 各 ID 的最高 rev 当前记录，对缺关联者追加 update；历史行保留，但整个文件仍会重新序列化。
const current = new Map();
for (const row of gameRows) {
  const prev = current.get(row.id);
  if (!prev || (row.rev || 0) >= (prev.rev || 0)) current.set(row.id, row);
}
const gameServiceMap = new Map(gameServices.map(([id, , alias]) => [alias, id]));
const updates = [];
for (const [id, row] of current) {
  if (row.op === "delete" || row.state === "deleted") continue;
  if (row.owner_identity_id && row.service_id) continue;
  const serviceId = gameServiceMap.get(row.service) || "";
  const updated = {
    ...row,
    rev: (row.rev || 0) + 1,
    op: "update",
    updated_ts: now,
    owner_identity_id: row.owner_identity_id || "idn-player",
  };
  if (serviceId && !updated.service_id) updated.service_id = serviceId;
  updates.push(updated);
}
gameRows.push(...updates);

console.log(`folder: ${dir}`);
console.log(`mode: ${apply ? "APPLY" : "DRY-RUN"}`);
console.log(`contracts: ${contracts.length}`);
console.log(`new services: ${serviceRows.length - (fs.existsSync(servicesFile) ? readJsonl(servicesFile).length : 0)}`);
console.log(`game updates: ${updates.length}`);
if (!apply) {
  console.log("no files written");
  process.exit(0);
}
// 进入此处已是显式 apply；任一后续写失败都会留下此前已改文件，运行前应先备份并在独立副本验证。
writeJsonl(contractFile, contracts);
writeJsonl(servicesFile, serviceRows);
writeJsonl(gameFile, gameRows);
console.log("written: folder-contract.jsonl, services.jsonl, Game.jsonl");
