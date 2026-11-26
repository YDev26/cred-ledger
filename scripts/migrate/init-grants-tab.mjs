#!/usr/bin/env node
// 历史 grants 单文件展示注册器：默认 dry-run，--apply 追加只读集合契约并在缺失时创建空 grants.jsonl。
// 不签发授权；固定 2026-11-14 快照目录和旧文件名只解释当时迁移，当前按设备目录契约另行维护。
// Register the grants event chain as a read-only collection in the live folder.
// Dry-run by default; --apply writes folder-contract.jsonl and an empty grants.jsonl.
// It never creates grants and never prints secrets.

import fs from "node:fs";
import path from "node:path";

const args = process.argv.slice(2);
const apply = args.includes("--apply");
const folderIndex = args.indexOf("--folder");
const folder = folderIndex >= 0 ? args[folderIndex + 1] : "";
if (!folder) {
  console.error("usage: node scripts/migrate/init-grants-tab.mjs --folder <dir> [--apply]");
  process.exit(2);
}
const dir = path.resolve(folder);
const contractFile = path.join(dir, "folder-contract.jsonl");
const grantsFile = path.join(dir, "grants.jsonl");
const backupDir = path.join(dir, "..", "creds-snapshots", "2026-11-14-grants-tab");

const contract = {
  v: 1,
  kind: "folder-contract",
  file: "grants.jsonl",
  label: "授权事件(Grants)",
  identity: "grant",
  key_fields: ["event_id"],
  secret_fields: [],
  read_only_collection: true,
  hidden_fields: ["schema_version"],
  readonly_fields: [
    "event_id", "id", "rev", "prev_event_id", "op", "authority_id",
    "authority_epoch", "subject_type", "subject_id", "run_id",
    "execution_node_id", "resource_type", "resource_id", "actions",
    "constraints", "issued_by", "issued_at", "not_before", "expires_at",
    "state", "reason", "note", "revoked_at", "revoked_by", "revoke_reason",
  ],
  display_fields: [
    "event_id", "id", "rev", "op", "subject_id", "run_id",
    "execution_node_id", "resource_type", "resource_id", "actions",
    "expires_at", "state", "issued_at",
  ],
  field_labels: {
    event_id: "事件ID", id: "授权ID", rev: "修订",
    prev_event_id: "前一事件", op: "操作",
    authority_id: "授权方", authority_epoch: "授权纪元",
    subject_type: "主体类型", subject_id: "主体", run_id: "Run",
    execution_node_id: "节点", resource_type: "资源类型",
    resource_id: "资源", actions: "动作", constraints: "约束",
    issued_by: "签发者", issued_at: "签发时间", not_before: "生效时间",
    expires_at: "到期", state: "状态", reason: "原因", note: "备注",
    revoked_at: "撤销时间", revoked_by: "撤销者",
    revoke_reason: "撤销原因",
  },
};

const lines = fs.readFileSync(contractFile, "utf8").split(/\r?\n/).filter(Boolean);
const contracts = lines.map(JSON.parse);
const exists = contracts.some((item) => item.file === "grants.jsonl");
console.log(`folder: ${dir}`);
console.log(`mode: ${apply ? "APPLY" : "DRY-RUN"}`);
console.log(`grants contract exists: ${exists ? "yes" : "no"}`);
console.log(`grants file exists: ${fs.existsSync(grantsFile) ? "yes" : "no"}`);

if (!apply) {
  console.log("no files written");
  process.exit(0);
}
// 契约已存在便提前退出，不补建缺失 grants 文件；这是当前脚本实际幂等边界，不保证修复所有不一致状态。
if (exists) {
  console.log("grants contract already present");
  process.exit(0);
}
// 先复制原契约到固定备份目录，再改契约/建空文件；同名备份可能被后续运行覆盖，步骤间没有事务回滚。
fs.mkdirSync(backupDir, { recursive: true });
fs.copyFileSync(contractFile, path.join(backupDir, "folder-contract.jsonl"));
const updated = [...contracts, contract];
fs.writeFileSync(contractFile,
  updated.map((item) => JSON.stringify(item)).join("\n") + "\n", "utf8");
if (!fs.existsSync(grantsFile)) {
  fs.writeFileSync(grantsFile, "", "utf8");
}
console.log("written: folder-contract.jsonl, grants.jsonl");
console.log(`backup: ${path.join(backupDir, "folder-contract.jsonl")}`);
