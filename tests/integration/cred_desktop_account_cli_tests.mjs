// 以当前构建 cred.exe 验证 desktop-account 的元数据、stdin 秘密写入与显式读取契约。
// 所有记录、审计及辅助脚本在独占临时目录；不创建 Windows 账号、设置 ACL 或调用真实客户端。
// 默认元数据不能返回 password，错误不能回显 argv/stdin 哨兵，成功写入必须追加修订。
// 末组执行真实 PowerShell helper 的 Unicode 往返；该断言独立于前面 CLI 断言，失败不能称全套通过。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

if (!process.argv[2]) throw new Error('Current cred executable is required');
const executable = path.resolve(process.argv[2]);
const root = fs.mkdtempSync(path.join(os.tmpdir(), 'cred desktop account cli '));
const secret = 'SYNTHETIC-desktop-password-1';
let checks = 0;
const check = (value, label) => { checks++; if (!value) throw new Error(label); };
const write = (file, rows) => fs.writeFileSync(path.join(root, file), rows.map(row => JSON.stringify(row)).join('\n') + '\n');
// 每次捕获 stdout/stderr/退出码，显式注入临时 CRED_AUDIT_DIR，不把协议口令直接打印。
const run = (args = [], input) => {
  const result = spawnSync(executable, ['desktop-account', '--folder', root, '--id', 'account-1', '--device', 'Host-1', ...args], {
    encoding: 'utf8', input, windowsHide: true, env: { ...process.env, CRED_AUDIT_DIR: path.join(root, 'audit') },
  });
  check(!result.error, `CLI must launch (${result.error?.code ?? 'ok'})`);
  return { ...result, value: JSON.parse(result.stdout.trim()) };
};
try {
  fs.mkdirSync(path.join(root, 'audit'));
  write('folder-contract.jsonl', [['accounts.jsonl', 'app'], ['devices.jsonl', 'device'], ['assistants.jsonl', 'ai-identity']].map(([file, identity]) => ({
    v: 1, kind: 'folder-contract', file, label: file, identity, key_fields: ['id'], secret_fields: ['secret-*'],
  })));
  write('accounts.jsonl', []);
  write('devices.jsonl', [{ id: 'Host-1', state: 'active' }]);
  write('assistants.jsonl', [{ id: 'AI-1', state: 'active' }]);
// 从缺记录开始验证默认只读，不允许“查不到就偷偷创建”产生写入。
  let result = run();
  check(result.status === 1 && result.value.code === 'account_record_missing', 'Metadata must report missing without a write');
  result = run(['--store-secret', '--file', 'accounts.jsonl', '--account', 'CredLedgerAI', '--ai-id', 'AI-1'], JSON.stringify({ password: secret }));
  check(result.status === 0 && result.value.has_password && result.value.revision === 1 && !result.stdout.includes(secret), 'Stdin store must create exactly one concealed revision');
  result = run();
  check(result.status === 0 && result.value.account === 'CredLedgerAI' && !result.value.password && !result.stdout.includes(secret), 'Default metadata must not reveal a password');
  result = run(['--read-secret']);
  check(result.status === 0 && result.value.password === secret && !result.stderr.includes(secret), 'Explicit read must be captured as JSON without stderr disclosure');
  result = run(['--store-secret'], JSON.stringify({ password: secret + '-updated' }));
  check(result.status === 0 && result.value.revision === 2 && !result.stdout.includes(secret), 'Repeated store must append through the same revision writer');
// 拒绝 argv 秘密和多余/坏 JSON 字段，后续历史行计数证明失败没有追加。
  result = run(['--password', secret]);
  check(result.status === 1 && result.value.code === 'account_request_invalid' && !result.stdout.includes(secret) && !result.stderr.includes(secret), 'Secrets in argv must be rejected without echo');
  result = run(['--store-secret'], JSON.stringify({ password: secret, unrequested: true }));
  check(result.status === 1 && result.value.code === 'account_secret_input_invalid' && !result.stdout.includes(secret), 'Secret stdin must have one password field');
  result = run(['--store-secret'], '{"password":"' + secret);
  check(result.status === 1 && result.value.code === 'account_secret_input_invalid' && !result.stdout.includes(secret), 'Malformed secret JSON must fail with a fixed code');
  result = run(['--read-secret', '--store-secret'], JSON.stringify({ password: secret }));
  check(result.status === 1 && result.value.code === 'account_request_invalid', 'Read and store modes are mutually exclusive');
  const records = fs.readFileSync(path.join(root, 'accounts.jsonl'), 'utf8').trim().split('\n').map(line => JSON.parse(line));
  check(records.length === 2 && records[1].rev === 2 && records[0]['secret-1'] === secret, 'Only successful stores may append and preserve history');
  const audit = fs.readFileSync(path.join(root, 'audit', 'audit.jsonl'), 'utf8');
  check(audit.includes('desktop_account_read') && audit.includes('desktop_account_write') && !audit.includes(secret), 'Audit must retain read/write actions without any password');
// 脚本使用 ASCII 源文与码点构造密码，避免 Windows PowerShell 5.1 对无 BOM 脚本的读取编码干扰协议测试。
// 仅输出固定阶段、异常类型与退出码，不把子进程原始输出或异常消息带入测试日志。
  const adapterTest = path.join(root, 'adapter-check.ps1');
  fs.writeFileSync(adapterTest, String.raw`param([string]$Executable,[string]$Helper,[string]$Folder)
$ErrorActionPreference='Stop'
$stage='load'
try {
. $Helper
$record=@{folder=$Folder;id='account-1';device='Host-1'}
$stage='metadata'
$metadata=Invoke-DesktopAccount $Executable $record
if(-not $metadata.ok -or -not $metadata.has_password -or $metadata.PSObject.Properties['password']){throw 'helper_metadata_failed'}
$stage='read'
$captured=Invoke-DesktopAccount $Executable $record Read
if(-not $captured.ok -or $captured.password -cne 'SYNTHETIC-desktop-password-1-updated'){throw 'helper_read_failed'}
$passwords=@(('SYNTHETIC-p'+[char]0x00E4+'ssword-3'),('SYNTHETIC-'+[char]0x5BC6+[char]0x7801+[char]::ConvertFromUtf32(0x1F512)+'-"\'+[char]13+[char]10+'end'))
for($index=0;$index -lt $passwords.Count;$index++){
$unicode=$passwords[$index]
$stage='store-'+$index
$secure=Convert-DesktopPassword $unicode
try {$stored=Invoke-DesktopAccount $Executable $record Store $secure} finally {$secure.Dispose()}
if(-not $stored.ok -or $stored.revision -ne (3+$index) -or $stored.PSObject.Properties['password']){throw 'helper_store_failed'}
$stage='roundtrip-'+$index
$captured=Invoke-DesktopAccount $Executable $record Read
if(-not $captured.ok -or $captured.password -cne $unicode){throw 'helper_unicode_roundtrip_failed'}
$captured.password=$null
}
Write-Output 'desktop_runtime_helper_passed'
} catch {
[Console]::Error.WriteLine(('desktop_runtime_helper_failed:{0}:{1}' -f $stage,$_.Exception.GetType().Name))
exit 1
}
`);
  const helper = fileURLToPath(new URL('../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1', import.meta.url));
  const adapter = spawnSync('powershell.exe', ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', adapterTest,
    '-Executable', executable, '-Helper', helper, '-Folder', root], {
    encoding: 'utf8', windowsHide: true, env: { ...process.env, CRED_AUDIT_DIR: path.join(root, 'audit') },
  });
  const diagnostic = adapter.stderr?.match(/desktop_runtime_helper_failed:[a-z0-9-]+:[A-Za-z]+/)?.[0] ?? 'no_stage_diagnostic';
  check(adapter.status === 0 && adapter.stdout.includes('desktop_runtime_helper_passed'),
    `PowerShell helper must capture metadata/read and store Unicode through stdin (exit=${adapter.status}, launch=${adapter.error?.code ?? 'ok'}, ${diagnostic})`);
  check(!adapter.stdout.includes('SYNTHETIC-') && !adapter.stderr.includes('SYNTHETIC-'), 'Helper must not print captured password values');
  const helperRecords = fs.readFileSync(path.join(root, 'accounts.jsonl'), 'utf8').trim().split('\n').map(line => JSON.parse(line));
  check(helperRecords.length === 4 && helperRecords[3].rev === 4 && helperRecords[3]['secret-1'] === 'SYNTHETIC-密码🔒-"\\\r\nend',
    'Unicode, supplementary characters and JSON escapes must reach the revision writer unchanged');
  const helperAudit = fs.readFileSync(path.join(root, 'audit', 'audit.jsonl'), 'utf8');
  check(!helperAudit.includes('SYNTHETIC-'), 'Helper read/write audit must not disclose ASCII or Unicode passwords');
  console.log(`${checks} desktop account CLI checks passed`);
// 无论断言成功或抛错都删除本测试拥有的临时目录，不触碰真实客户端 home。
} finally {
  fs.rmSync(root, { recursive: true, force: true });
}
