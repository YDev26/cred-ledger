#!/usr/bin/env node
// AI 授权计划适配：默认只计算差异，显式 --apply 才调用 cred grant-revoke/issue。
// 事件链有效性和写入由核心 CLI 负责；本工具维护每个设备分区的 tail 作为后续 CAS 基线，不读取凭证秘密。
// Apply an ai-plan draft to a grants event chain with an idempotent diff.
// Dry-run by default; --apply invokes cred grant-issue/grant-revoke.
// No secret is read or printed.

import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import crypto from "node:crypto";
import { spawnSync } from "node:child_process";

const args = process.argv.slice(2);
const apply = args.includes("--apply");
const opt = (name, fallback = "") => {
  const i = args.indexOf(name);
  return i >= 0 ? args[i + 1] : fallback;
};
const folder = opt("--folder");
const planFile = opt("--plan");
const grantsFile = opt("--grants", folder ? path.join(folder, "permissions") : "");
const cred = opt("--cred");
const authorityId = opt("--authority-id");
const authorityEpoch = opt("--authority-epoch", "1");
const revokedBy = opt("--revoked-by-id");
if (!folder || !planFile || !grantsFile || !cred || !authorityId || !revokedBy) {
  console.error("usage: node scripts/setup/apply-ai-plan.mjs --folder DIR --plan FILE --cred EXE --authority-id ID --revoked-by-id ID [--grants DIR_OR_FILE] [--apply]");
  process.exit(2);
}

const readJsonl = (file) => fs.existsSync(file)
  ? fs.readFileSync(file, "utf8").split(/\r?\n/).filter(Boolean).map(JSON.parse)
  : [];
const run = (command, args) => {
  const result = spawnSync(command, args, { encoding: "utf8", windowsHide: true });
  if (result.error || result.status !== 0) {
    // 失败日志不转印事件、备注或子进程原文；仅给出机器错误码。
    try {console.error(JSON.parse(result.stdout).code || "cli_failed");} catch {console.error("cli_failed");}
    throw new Error(`${path.basename(command)} failed with ${result.status}`);
  }
  return result;
};
const plan = readJsonl(planFile);
// 历史解析、分区和事件链验证只由 core 完成；工具只消费已验证快照。
const exists = fs.existsSync(grantsFile);
const directory = exists ? fs.statSync(grantsFile).isDirectory() : path.extname(grantsFile) !== ".jsonl";
const snapshot = exists ? JSON.parse(run(cred,["grant-list","--grants",grantsFile]).stdout)
  : {ok:true,items:[],partitions:[]};
if (snapshot.ok !== true) throw new Error("grant_snapshot_invalid");
const active = new Map(snapshot.items.filter(item => !item.revoke).map(item => [item.issue.id,item.issue]));
const tails = new Map(snapshot.partitions.map(part => [directory ? part.node : "",part.tail_event_id]));
const target = event => directory ? event.execution_node_id : "";
const cas = event => tails.get(target(event)) ? ["--expected-event-id",tails.get(target(event))] : ["--expect-empty"];
const writeGrant = (event,args) => {
  const result = JSON.parse(run(cred,args).stdout);
  if (result.ok !== true) throw new Error("grant_write_failed");
  tails.set(target(event),result.tail_event_id || result.event_id);
};

// 只对授权语义字段求摘要，生成带摘要的新 ID；同一目标内容可复用已存在活动授权，避免无意义重复签发。
const signature = (grant) => {
  const relevant = {
    authority_id: grant.authority_id,
    authority_epoch: grant.authority_epoch,
    subject_type: grant.subject_type,
    subject_id: grant.subject_id,
    run_id: grant.run_id,
    execution_node_id: grant.execution_node_id,
    resource_type: grant.resource_type,
    resource_id: grant.resource_id,
    actions: grant.actions,
    constraints: grant.constraints,
    issued_by: grant.issued_by,
    not_before: grant.not_before,
    expires_at: grant.expires_at,
    state: grant.state,
  };
  return crypto.createHash("sha256")
    .update(JSON.stringify(relevant)).digest("hex");
};
const desired = plan.map((grant) => {
  const hash = signature(grant).slice(0, 10);
  return { grant, base: grant.id, id: `${grant.id}-${hash}`, hash };
});
const desiredIds = new Set(desired.map((item) => item.id));
const desiredBases = new Set(desired.map((item) => item.base));
const toRevoke = [];
const toIssue = [];
for (const [id, event] of active) {
  if (!id.startsWith("grant-ai-")) continue;
  if (desiredIds.has(id)) continue;
  const matchingBase = [...desired].find((item) => id.startsWith(item.base + "-"));
  if (matchingBase) {
    toRevoke.push({ id, event, reason: "changed " + matchingBase.id });
  } else if (!desiredBases.has(id)) {
    toRevoke.push({ id, event, reason: "removed by plan" });
  }
}
for (const item of desired) {
  if (!active.has(item.id)) toIssue.push(item);
}

console.log(`folder: ${folder}`);
console.log(`plan grants: ${plan.length}`);
console.log(`active grants: ${active.size}`);
console.log(`issue: ${toIssue.length}`);
console.log(`revoke: ${toRevoke.length}`);
console.log(`mode: ${apply ? "APPLY" : "DRY-RUN"}`);
if (!apply) {
  for (const item of toIssue) console.log(`  + ${item.id}`);
  for (const item of toRevoke) console.log(`  - ${item.id} (${item.reason})`);
  process.exit(0);
}

if (!exists && directory) fs.mkdirSync(grantsFile,{recursive:true});
// 临时 JSON 包含授权元数据而非凭证秘密；签发完成或失败均删除本次临时文件，CLI 原始错误不会转印到日志。
const writeTemp = (value) => {
  const file = path.join(os.tmpdir(), `cred-grant-${process.pid}-${Date.now()}.json`);
  fs.writeFileSync(file, JSON.stringify(value), "utf8");
  return file;
};
const now = new Date().toISOString().replace(/\.\d{3}Z$/, "Z");

// 先撤销旧计划再逐条签发；多事件/多分区不是原子事务，中途失败会保留已追加事件，须按快照重新计算差异。
for (const [index, item] of toRevoke.entries()) {
  const eventId = `ev-apply-revoke-${Date.now()}-${index}`;
  writeGrant(item.event, ["grant-revoke", "--grants", grantsFile, "--id", item.id,
    "--event-id", eventId, ...cas(item.event),
    "--revoked-by-id", revokedBy, "--reason", "ai-plan apply", "--apply"]);
}
for (const [index, item] of toIssue.entries()) {
  const grant = { ...item.grant,
    event_id: `ev-apply-issue-${Date.now()}-${index}`,
    id: item.id, rev: 1, prev_event_id: null, op: "issue",
    authority_id: authorityId,
    authority_epoch: Number(authorityEpoch),
    issued_at: now, not_before: now, state: "active" };
  const file = writeTemp(grant);
  try {
    const common = ["grant-issue", "--grants", grantsFile, "--json-file", file,
      "--apply",...cas(grant)];
    writeGrant(grant, common);
  } finally {
    fs.rmSync(file, { force: true });
  }
}
console.log("applied");
