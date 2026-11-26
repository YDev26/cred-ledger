#!/usr/bin/env node
// 历史混合 app 资料拆分器，固定 app→service 映射；默认预览，--apply 顺序替换服务/账号/凭证/契约文件。
// 这里确实映射并重新序列化全部旧行，不是现行 append-only writer；需事先备份，不能套用“历史行从不改写”的旧注释。
// Split the old mixed apps.jsonl into services.jsonl (catalog) and
// apps.jsonl (application accounts), then migrate credentials.app_id to
// service_id. Dry-run by default; use --apply to write.
//
// 本工具不主动打印秘密值；但会重写迁移后的全量历史行，不能替代当前核心的追加修订接口。
// It expects a backup of the credential folder to exist before --apply.

import fs from "node:fs";
import path from "node:path";

const SECRET_FIELD = "secret";
const args = process.argv.slice(2);
const apply = args.includes("--apply");
const folderIndex = args.indexOf("--folder");
const folder = folderIndex >= 0 ? args[folderIndex + 1] : "";
if (!folder) {
  console.error("usage: node scripts/migrate/migrate-services-apps.mjs --folder <dir> [--apply]");
  process.exit(2);
}
const dir = path.resolve(folder);
const files = {
  apps: path.join(dir, "apps.jsonl"),
  services: path.join(dir, "services.jsonl"),
  credentials: path.join(dir, "credentials.jsonl"),
  contract: path.join(dir, "folder-contract.jsonl"),
};

const serviceIds = {
  "app-github": "svc-github",
  "app-gitea": "svc-gitea",
  "app-ssh": "svc-ssh",
};

function readLines(file) {
  if (!fs.existsSync(file)) return [];
  return fs.readFileSync(file, "utf8").split(/\r?\n/).filter((line) => line.trim());
}
function readJsonl(file) {
  return readLines(file).map((line) => JSON.parse(line));
}
function writeJsonl(file, rows) {
  fs.writeFileSync(file, rows.map((row) => JSON.stringify(row)).join("\n") + "\n", "utf8");
}
// 同目录 .tmp + rename 只覆盖单文件替换；固定临时名、无锁/摘要检查，四文件整体不具备原子事务。
function atomicWrite(file, text) {
  const tmp = file + ".tmp";
  fs.writeFileSync(tmp, text, "utf8");
  fs.renameSync(tmp, file);
}
function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

const appRows = readJsonl(files.apps);
const credentialRows = readJsonl(files.credentials);
const contractLines = readLines(files.contract);

const serviceRows = [];
const accountRows = [];
for (const row of appRows) {
  const id = String(row.id || "");
  if (Object.prototype.hasOwnProperty.call(serviceIds, id)) {
    const moved = clone(row);
    moved.id = serviceIds[id];
    moved.entity = "service";
    delete moved.secret;
    delete moved.auth_key;
    const aliases = new Set(Array.isArray(moved.aliases) ? moved.aliases : []);
    aliases.add(id);
    moved.aliases = [...aliases];
    serviceRows.push(moved);
    continue;
  }
  accountRows.push(row);
}

const migratedAccounts = accountRows.map((row) => {
  const account = clone(row);
  if (account.id === "app-github-01") {
    account.entity = "app";
    account.service_id = "svc-github";
    account.owner_identity_id = account.owner_identity_id || "idn-player";
    account.kind = "account";
    account.category = account.category || "work";
  }
  return account;
});

// 明确映射 app_id 及 meta.app_id；遇未知值抛错而不猜测服务。映射覆盖历史行，保留 rev 并不等于保持原字节。
const migratedCredentials = credentialRows.map((row) => {
  const out = clone(row);
  const oldAppId = typeof out.app_id === "string" ? out.app_id : "";
  if (oldAppId) {
    if (!serviceIds[oldAppId]) {
      throw new Error(`unknown credential app_id: ${oldAppId}`);
    }
    out.service_id = serviceIds[oldAppId];
    delete out.app_id;
  }
  if (out.meta && typeof out.meta === "object" && !Array.isArray(out.meta)) {
    const metaAppId = typeof out.meta.app_id === "string" ? out.meta.app_id : "";
    if (metaAppId) {
      if (!serviceIds[metaAppId]) {
        throw new Error(`unknown credential meta.app_id: ${metaAppId}`);
      }
      out.meta.service_id = serviceIds[metaAppId];
      delete out.meta.app_id;
    }
  }
  return out;
});

const servicesContract = {
  v: 1,
  kind: "folder-contract",
  file: "services.jsonl",
  label: "服务",
  identity: "service",
  key_fields: ["id"],
  secret_fields: [],
  hidden_fields: ["v", "entity", "op", "origin"],
  readonly_fields: ["created", "updated_ts", "rev"],
  display_fields: ["id", "name", "kind", "category", "domains", "network",
    "owner_identity_id", "aliases", "state", "note", "rev", "op", "created",
    "updated_ts", "origin"],
  field_labels: {
    id: "ID", name: "名称", kind: "类型", category: "分类",
    domains: "域名", network: "网络", owner_identity_id: "所属身份",
    aliases: "别名", state: "状态", note: "备注", rev: "修订", op: "操作",
    created: "创建日期", updated_ts: "最后修改", origin: "来源",
  },
};
const appsContract = {
  v: 1,
  kind: "folder-contract",
  file: "apps.jsonl",
  label: "应用账号",
  identity: "app",
  key_fields: ["id"],
  secret_fields: ["secret", "auth_key"],
  hidden_fields: ["v", "entity", "op", "origin"],
  readonly_fields: ["created", "updated_ts", "rev"],
  display_fields: ["id", "service_id", "owner_identity_id", "kind", "category",
    "name", "username", "secret", "auth_key", "network", "state", "note",
    "rev", "op", "created", "updated_ts", "origin"],
  field_labels: {
    id: "ID", service_id: "服务", owner_identity_id: "所属身份",
    kind: "类型", category: "分类", name: "名称", username: "登录账号",
    [SECRET_FIELD]: "密码/令牌", auth_key: "认证 Key", network: "网络",
    state: "状态", note: "备注", rev: "修订", op: "操作",
    created: "创建日期", updated_ts: "最后修改", origin: "来源",
  },
};

const updatedContracts = [];
for (const line of contractLines) {
  const contract = JSON.parse(line);
  if (contract.file === "apps.jsonl") {
    updatedContracts.push(servicesContract, appsContract);
  } else {
    if (contract.file === "credentials.jsonl") {
      contract.field_labels = contract.field_labels || {};
      contract.field_labels.service_id = "服务";
      contract.field_labels.app_id = "应用账号";
    }
    updatedContracts.push(contract);
  }
}

console.log(`folder: ${dir}`);
console.log(`mode: ${apply ? "APPLY" : "DRY-RUN"}`);
console.log(`app rows: ${appRows.length}`);
console.log(`service rows: ${serviceRows.length}`);
console.log(`account rows: ${migratedAccounts.length}`);
console.log(`credential rows: ${migratedCredentials.length}`);
console.log(`contracts: ${updatedContracts.length}`);

if (!apply) {
  console.log("no files written");
  process.exit(0);
}
if (!fs.existsSync(files.apps)) {
  console.error("apps.jsonl missing");
  process.exit(1);
}
atomicWrite(files.services, serviceRows.map((row) => JSON.stringify(row)).join("\n") + "\n");
atomicWrite(files.apps, migratedAccounts.map((row) => JSON.stringify(row)).join("\n") + "\n");
atomicWrite(files.credentials, migratedCredentials.map((row) => JSON.stringify(row)).join("\n") + "\n");
atomicWrite(files.contract, updatedContracts.map((row) => JSON.stringify(row)).join("\n") + "\n");
console.log("written: services.jsonl, apps.jsonl, credentials.jsonl, folder-contract.jsonl");
