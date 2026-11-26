# 全部源函数索引

> 本文件由语法树生成，不手工复制维护。文件归属和规范来自功能对照；调用候选、完整元数据和人工审阅边界见下列入口。

[逐函数审阅](docs/design/engineering/CRED-FUNCTION-AUDIT.md) · [功能规范对照](docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md) · [搜索视图](docs/guide/function-index.html) · [完整JSON](docs/guide/function-index.json)

覆盖 240 个产品文件、2203 条定义／声明／匿名回调记录。编译器隐式生成代码与动态生成代码不在枚举范围；已枚举不等于人工审阅通过。

## src/pipeline/L0-Pre/L0-AuthCli.cpp

[源文件](src/pipeline/L0-Pre/L0-AuthCli.cpp) · F02 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::write_error</code> | definition | 22–24 | <code>void write_error(std::ostream&amp; err, const std::string&amp; message)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.cpp:22:definition:845 -->
| <code>cred::&lt;anonymous-namespace&gt;::machine_or_current</code> | definition | 26–28 | <code>std::string machine_or_current(const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.cpp:26:definition:942 -->
| <code>cred::&lt;anonymous-namespace&gt;::load_for_auth</code> | definition | 31–43 | <code>bool load_for_auth(const std::string&amp; folder, FolderLoad&amp; load, std::ostream&amp; err)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.cpp:31:definition:1182 -->
| <code>cred::run_folder_git_credential</code> | definition | 48–97 | <code>int run_folder_git_credential(const std::string&amp; folder, const std::string&amp; file, const std::string&amp; key, const std::string&amp; operation, std::istream&amp; in, std::ostream&amp; out, std::ostream&amp; err, const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.cpp:48:definition:1682 -->
| <code>cred::run_folder_ssh_identity</code> | definition | 100–140 | <code>int run_folder_ssh_identity(const std::string&amp; folder, const std::string&amp; file, const std::string&amp; key, const std::string&amp; print, std::ostream&amp; out, std::ostream&amp; err, const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.cpp:100:definition:3656 -->
| <code>cred::run_folder_ensure_keys</code> | definition | 142–158 | <code>int run_folder_ensure_keys(const std::string&amp; folder, std::ostream&amp; out, std::ostream&amp; err)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.cpp:142:definition:5104 -->

## src/pipeline/L0-Pre/L0-AuthCli.h

[源文件](src/pipeline/L0-Pre/L0-AuthCli.h) · F02 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::run_folder_git_credential</code> | declaration | 19–24 | <code>run_folder_git_credential(const std::string&amp; folder, const std::string&amp; file, const std::string&amp; key, const std::string&amp; operation, std::istream&amp; in, std::ostream&amp; out, std::ostream&amp; err, const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.h:19:declaration:884 -->
| <code>cred::run_folder_ssh_identity</code> | declaration | 29–32 | <code>run_folder_ssh_identity(const std::string&amp; folder, const std::string&amp; file, const std::string&amp; key, const std::string&amp; print, std::ostream&amp; out, std::ostream&amp; err, const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.h:29:declaration:1456 -->
| <code>cred::run_folder_ensure_keys</code> | declaration | 36–37 | <code>run_folder_ensure_keys(const std::string&amp; folder, std::ostream&amp; out, std::ostream&amp; err)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-AuthCli.h:36:declaration:1966 -->

## src/pipeline/L0-Pre/L0-Cli.cpp

[源文件](src/pipeline/L0-Pre/L0-Cli.cpp) · F01 · [USER](docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>&lt;anonymous-namespace&gt;::is_known_flag</code> | definition | 119–129 | <code>bool is_known_flag(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:119:definition:6162 -->
| <code>&lt;anonymous-namespace&gt;::parse_options</code> | definition | 133–179 | <code>Options parse_options(const std::vector&lt;std::string&gt;&amp; args)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:133:definition:6920 -->
| <code>&lt;anonymous-namespace&gt;::matches_filter</code> | definition | 181–185 | <code>bool matches_filter(const std::string&amp; text, const std::string&amp; filter)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:181:definition:8720 -->
| <code>&lt;anonymous-namespace&gt;::command_list_folder</code> | definition | 189–234 | <code>int command_list_folder(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:189:definition:9178 -->
| <code>&lt;anonymous-namespace&gt;::split_csv</code> | definition | 237–257 | <code>std::vector&lt;std::string&gt; split_csv(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:237:definition:11279 -->
| <code>&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 240–245 | <code>[&amp;](std::string item)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:240:lambda:11431 -->
| <code>&lt;anonymous-namespace&gt;::command_grant_list</code> | definition | 261–306 | <code>int command_grant_list(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:261:definition:12156 -->
| <code>&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 272–277 | <code>[&amp;](const cred::GrantStore&amp; failure)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:272:lambda:12846 -->
| <code>&lt;anonymous-namespace&gt;::command_grant_check</code> | definition | 310–364 | <code>int command_grant_check(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:310:definition:15011 -->
| <code>&lt;anonymous-namespace&gt;::print_grant_write_result</code> | definition | 367–380 | <code>void print_grant_write_result(const cred::GrantWriteResult&amp; result)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:367:definition:17449 -->
| <code>&lt;anonymous-namespace&gt;::command_grant_issue</code> | definition | 384–415 | <code>int command_grant_issue(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:384:definition:18211 -->
| <code>&lt;anonymous-namespace&gt;::command_grant_revoke</code> | definition | 418–447 | <code>int command_grant_revoke(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:418:definition:19551 -->
| <code>&lt;anonymous-namespace&gt;::write_folder_audit</code> | definition | 451–462 | <code>void write_folder_audit(const std::string&amp; machine, const std::string&amp; credential_id, const char* action, const char* caller, const char* result)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:451:definition:20988 -->
| <code>&lt;anonymous-namespace&gt;::command_placement_check</code> | definition | 466–497 | <code>int command_placement_check(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:466:definition:21653 -->
| <code>&lt;anonymous-namespace&gt;::CheckAllowedOptions</code> | definition | 501–522 | <code>bool CheckAllowedOptions(const Options&amp; options, const std::set&lt;std::string&gt;&amp; values, const std::set&lt;std::string&gt;&amp; flags, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:501:definition:23010 -->
| <code>&lt;anonymous-namespace&gt;::command_desktop_account</code> | definition | 526–553 | <code>int command_desktop_account(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:526:definition:24003 -->
| <code>&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 528–530 | <code>[](const char* code)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:528:lambda:24102 -->
| <code>&lt;anonymous-namespace&gt;::command_desktop_reference_prepare</code> | definition | 555–565 | <code>int command_desktop_reference_prepare(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:555:definition:25774 -->
| <code>&lt;anonymous-namespace&gt;::read_secret_source</code> | definition | 570–632 | <code>bool read_secret_source(const Options&amp; options, const std::filesystem::path&amp; folder, std::string&amp; secret, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:570:definition:26718 -->
| <code>&lt;anonymous-namespace&gt;::in</code> | declaration | 594–594 | <code>in(std::filesystem::u8path(file), std::ios::binary)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:594:declaration:27888 -->
| <code>&lt;anonymous-namespace&gt;::print_entity_upsert</code> | definition | 636–655 | <code>void print_entity_upsert(const Result&amp; result)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:636:definition:29230 -->
| <code>&lt;anonymous-namespace&gt;::parse_expected_revision</code> | definition | 658–661 | <code>bool parse_expected_revision(const Options&amp; options, int&amp; revision)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:658:definition:30328 -->
| <code>&lt;anonymous-namespace&gt;::command_credential_upsert</code> | definition | 665–719 | <code>int command_credential_upsert(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:665:definition:30826 -->
| <code>&lt;anonymous-namespace&gt;::command_service_upsert</code> | definition | 722–754 | <code>int command_service_upsert(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:722:definition:33434 -->
| <code>&lt;anonymous-namespace&gt;::command_placement_upsert</code> | definition | 758–809 | <code>int command_placement_upsert(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:758:definition:35064 -->
| <code>&lt;anonymous-namespace&gt;::command_ai_plan</code> | definition | 813–859 | <code>int command_ai_plan(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:813:definition:37600 -->
| <code>&lt;anonymous-namespace&gt;::command_folder_check</code> | definition | 862–894 | <code>int command_folder_check(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:862:definition:39327 -->
| <code>&lt;anonymous-namespace&gt;::repository</code> | declaration | 868–868 | <code>repository(std::filesystem::u8path(folder))</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:868:declaration:39561 -->
| <code>&lt;anonymous-namespace&gt;::command_folder_git_credential</code> | definition | 898–917 | <code>int command_folder_git_credential(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:898:definition:40677 -->
| <code>&lt;anonymous-namespace&gt;::command_folder_ssh</code> | definition | 920–936 | <code>int command_folder_ssh(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:920:definition:41724 -->
| <code>&lt;anonymous-namespace&gt;::command_folder_keys</code> | definition | 939–942 | <code>int command_folder_keys(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:939:definition:42570 -->
| <code>&lt;anonymous-namespace&gt;::command_folder_git_config</code> | definition | 946–1019 | <code>int command_folder_git_config(const Options&amp; options)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:946:definition:42959 -->
| <code>main</code> | definition | 1025–1083 | <code>int main(int argc, char** argv)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Cli.cpp:1025:definition:45856 -->

## src/pipeline/L0-Pre/L0-Gui.cpp

[源文件](src/pipeline/L0-Pre/L0-Gui.cpp) · F01 · [USER](docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>&lt;anonymous-namespace&gt;::StartupArgument</code> | definition | 24–38 | <code>std::filesystem::path StartupArgument(const wchar_t* option,bool flag=false)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Gui.cpp:24:definition:1148 -->
| <code>wWinMain</code> | definition | 41–73 | <code>int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR, int show)</code> |<!-- symbol:src/pipeline/L0-Pre/L0-Gui.cpp:41:definition:1640 -->

## src/pipeline/L1-Core/L1-Events.h

[源文件](src/pipeline/L1-Core/L1-Events.h) · F03 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ChangeBus::Subscribe</code> | definition | 24–31 | <code>Subscription Subscribe(std::function&lt;void(ChangeKind)&gt; callback)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:24:definition:880 -->
| <code>cred::ChangeBus::lock</code> | declaration | 28–28 | <code>lock(mutex_)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:28:declaration:1161 -->
| <code>cred::ChangeBus::Publish</code> | definition | 34–34 | <code>void Publish(ChangeKind kind) noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:34:definition:1421 -->
| <code>cred::ChangeBus::Dispatch</code> | definition | 38–55 | <code>void Dispatch()</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:38:definition:1778 -->
| <code>cred::ChangeBus::lock</code> | declaration | 41–41 | <code>lock(mutex_)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:41:declaration:1901 -->
| <code>cred::ChangeBus::&lt;lambda&gt;</code> | lambda | 43–43 | <code>[](const auto&amp; item)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:43:lambda:2013 -->
| <code>cred::Changes</code> | definition | 61–61 | <code>inline ChangeBus&amp; Changes()</code> |<!-- symbol:src/pipeline/L1-Core/L1-Events.h:61:definition:2714 -->

## src/pipeline/L1-Core/L1-GitTypes.h

[源文件](src/pipeline/L1-Core/L1-GitTypes.h) · F04 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L1-Core/L1-GrantEvaluation.cpp

[源文件](src/pipeline/L1-Core/L1-GrantEvaluation.cpp) · F03 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::HasAction</code> | definition | 19–22 | <code>bool HasAction(const GrantEvent&amp; event, const std::string&amp; action)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:19:definition:641 -->
| <code>cred::&lt;anonymous-namespace&gt;::Deny</code> | definition | 33–42 | <code>GrantDecision Deny(const Denial&amp; denial)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:33:definition:986 -->
| <code>cred::&lt;anonymous-namespace&gt;::LoadFailure</code> | definition | 44–52 | <code>GrantDecision LoadFailure(const GrantStore&amp; store)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:44:definition:1306 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidateRequest</code> | definition | 55–116 | <code>bool ValidateRequest(const GrantRequest&amp; request, int64_t&amp; now, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:55:definition:1823 -->
| <code>cred::&lt;anonymous-namespace&gt;::IdentityMatch</code> | definition | 118–129 | <code>bool IdentityMatch(const GrantEvent&amp; event, const GrantRequest&amp; request)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:118:definition:3985 -->
| <code>cred::&lt;anonymous-namespace&gt;::StaticMatch</code> | definition | 130–132 | <code>bool StaticMatch(const GrantEvent&amp; event,const GrantRequest&amp; request)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:130:definition:4516 -->
| <code>cred::&lt;anonymous-namespace&gt;::CheckPolicy</code> | definition | 134–150 | <code>bool CheckPolicy(const GrantEvent&amp; event, const GrantRequest&amp; request, const GrantPolicy&amp; policy, Denial&amp; denial)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:134:definition:4665 -->
| <code>cred::&lt;anonymous-namespace&gt;::CheckConstraints</code> | definition | 152–195 | <code>bool CheckConstraints(const GrantEvent&amp; event, const GrantRequest&amp; request, Denial&amp; denial)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:152:definition:5384 -->
| <code>cred::evaluate_grants</code> | definition | 201–340 | <code>GrantDecision evaluate_grants(const GrantStore&amp; store, const GrantRequest&amp; request, const GrantPolicy&amp; policy)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:201:definition:7546 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 225–232 | <code>[&amp;](const GrantEvent&amp; event, const Denial&amp; denial,bool current=false)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.cpp:225:lambda:8465 -->

## src/pipeline/L1-Core/L1-GrantEvaluation.h

[源文件](src/pipeline/L1-Core/L1-GrantEvaluation.h) · F03 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::evaluate_grants</code> | declaration | 13–15 | <code>evaluate_grants(const GrantStore&amp; store, const GrantRequest&amp; request, const GrantPolicy&amp; policy)</code> |<!-- symbol:src/pipeline/L1-Core/L1-GrantEvaluation.h:13:declaration:704 -->

## src/pipeline/L1-Core/L1-GrantTypes.h

[源文件](src/pipeline/L1-Core/L1-GrantTypes.h) · F03 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L1-Core/L1-GrantVocabulary.h

[源文件](src/pipeline/L1-Core/L1-GrantVocabulary.h) · F03 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L1-Core/L1-HttpTransport.h

[源文件](src/pipeline/L1-Core/L1-HttpTransport.h) · F05 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::HttpTransport::~HttpTransport</code> | definition | 52–52 | <code>virtual ~HttpTransport() = default;</code> |<!-- symbol:src/pipeline/L1-Core/L1-HttpTransport.h:52:definition:2212 -->
| <code>cred::HttpTransport::Send</code> | declaration | 54–57 | <code>Send(const HttpRequestSpec&amp; request, const HttpHeadSink&amp; head_sink, const HttpChunkSink&amp; chunk_sink, HttpResponseHead&amp; head, HttpTransportError&amp; error, bool&amp; truncated)</code> |<!-- symbol:src/pipeline/L1-Core/L1-HttpTransport.h:54:declaration:2394 -->

## src/pipeline/L1-Core/L1-ModelPolicy.h

[源文件](src/pipeline/L1-Core/L1-ModelPolicy.h) · F06 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::valid_model_id</code> | definition | 11–16 | <code>inline bool valid_model_id(const std::string&amp; model)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ModelPolicy.h:11:definition:569 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 13–15 | <code>[](unsigned char ch)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ModelPolicy.h:13:lambda:724 -->

## src/pipeline/L1-Core/L1-ProxyState.cpp

[源文件](src/pipeline/L1-Core/L1-ProxyState.cpp) · F04 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::proxy_command_name</code> | definition | 6–9 | <code>const char* proxy_command_name(ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:6:definition:387 -->
| <code>cred::proxy_command_allowed</code> | definition | 10–15 | <code>bool proxy_command_allowed(const ProxyState&amp; state,bool busy,ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:10:definition:608 -->
| <code>cred::begin_proxy_command</code> | definition | 16–18 | <code>void begin_proxy_command(ProxyState&amp; state,ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:16:definition:910 -->
| <code>cred::merge_proxy_observation</code> | definition | 20–29 | <code>std::string merge_proxy_observation(ProxyState&amp; state,const ProxyObservation&amp; value,uint64_t now)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:20:definition:1197 -->
| <code>cred::reject_proxy_command</code> | definition | 30–34 | <code>std::string reject_proxy_command(ProxyState&amp; state,ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:30:definition:1803 -->
| <code>cred::proxy_command_dispatched</code> | definition | 35–37 | <code>void proxy_command_dispatched(ProxyState&amp; state,ProxyCommand command,bool busy)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:35:definition:2028 -->
| <code>cred::next_proxy_command</code> | definition | 38–43 | <code>ProxyCommand next_proxy_command(const ProxyState&amp; state,bool busy,bool refresh,bool selected)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:38:definition:2252 -->
| <code>cred::request_proxy_stop</code> | definition | 45–48 | <code>ProxyCommand request_proxy_stop(ProxyState&amp; state)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:45:definition:2733 -->
| <code>cred::rollback_proxy_start</code> | definition | 50–53 | <code>ProxyCommand rollback_proxy_start(ProxyState&amp; state,bool busy)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.cpp:50:definition:3027 -->

## src/pipeline/L1-Core/L1-ProxyState.h

[源文件](src/pipeline/L1-Core/L1-ProxyState.h) · F04 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::proxy_command_allowed</code> | declaration | 19–19 | <code>proxy_command_allowed(const ProxyState&amp; state,bool busy,ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:19:declaration:1048 -->
| <code>cred::begin_proxy_command</code> | declaration | 20–20 | <code>begin_proxy_command(ProxyState&amp; state,ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:20:declaration:1132 -->
| <code>cred::merge_proxy_observation</code> | declaration | 21–21 | <code>merge_proxy_observation(ProxyState&amp; state,const ProxyObservation&amp; observation,uint64_t now)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:21:declaration:1205 -->
| <code>cred::reject_proxy_command</code> | declaration | 22–22 | <code>reject_proxy_command(ProxyState&amp; state,ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:22:declaration:1310 -->
| <code>cred::proxy_command_dispatched</code> | declaration | 23–23 | <code>proxy_command_dispatched(ProxyState&amp; state,ProxyCommand command,bool busy)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:23:declaration:1377 -->
| <code>cred::next_proxy_command</code> | declaration | 24–24 | <code>next_proxy_command(const ProxyState&amp; state,bool busy,bool refresh,bool selected)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:24:declaration:1466 -->
| <code>cred::request_proxy_stop</code> | declaration | 25–25 | <code>request_proxy_stop(ProxyState&amp; state)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:25:declaration:1561 -->
| <code>cred::rollback_proxy_start</code> | declaration | 26–26 | <code>rollback_proxy_start(ProxyState&amp; state,bool busy)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:26:declaration:1613 -->
| <code>cred::proxy_command_name</code> | declaration | 27–27 | <code>proxy_command_name(ProxyCommand command)</code> |<!-- symbol:src/pipeline/L1-Core/L1-ProxyState.h:27:declaration:1676 -->

## src/pipeline/L1-Core/L1-Result.h

[源文件](src/pipeline/L1-Core/L1-Result.h) · F06 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::Error::empty</code> | definition | 21–21 | <code>bool empty() const noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:21:definition:807 -->
| <code>cred::Result::Result</code> | definition | 28–28 | <code>Result(T value) : value_(std::move(value))</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:28:definition:1052 -->
| <code>cred::Result::Result</code> | definition | 29–29 | <code>Result(Error error) : error_(std::move(error))</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:29:definition:1102 -->
| <code>cred::Result::ok</code> | definition | 31–31 | <code>bool ok() const noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:31:definition:1157 -->
| <code>cred::Result::operator bool() const noexcept</code> | definition | 32–32 | <code>explicit operator bool() const noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:32:definition:1217 -->
| <code>cred::Result::operator*</code> | definition | 35–38 | <code>T&amp; operator*() &amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:35:definition:1389 -->
| <code>cred::Result::operator*</code> | definition | 39–42 | <code>const T&amp; operator*() const&amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:39:definition:1464 -->
| <code>cred::Result::operator*</code> | definition | 43–46 | <code>T&amp;&amp; operator*() &amp;&amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:43:definition:1550 -->
| <code>cred::Result::operator-&gt;</code> | definition | 48–51 | <code>T* operator-&gt;()</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:48:definition:1639 -->
| <code>cred::Result::operator-&gt;</code> | definition | 52–55 | <code>const T* operator-&gt;() const</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:52:definition:1714 -->
| <code>cred::Result::value</code> | definition | 57–60 | <code>const T&amp; value() const&amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:57:definition:1802 -->
| <code>cred::Result::value</code> | definition | 61–64 | <code>T&amp;&amp; value() &amp;&amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:61:definition:1884 -->
| <code>cred::Result::error</code> | definition | 66–66 | <code>const Error&amp; error() const noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:66:definition:1969 -->
| <code>cred::Result::value_or</code> | definition | 70–72 | <code>T value_or(T fallback) const&amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:70:definition:2177 -->
| <code>cred::Result::value_or</code> | definition | 73–75 | <code>T value_or(T fallback) &amp;&amp;</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:73:definition:2272 -->
| <code>cred::Ok</code> | definition | 83–85 | <code>Result&lt;T&gt; Ok(T value)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:83:definition:2453 -->
| <code>cred::Err</code> | definition | 88–90 | <code>Result&lt;T&gt; Err(std::string code, std::string message)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Result.h:88:definition:2542 -->

## src/pipeline/L1-Core/L1-StreamRedactor.cpp

[源文件](src/pipeline/L1-Core/L1-StreamRedactor.cpp) · F05 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::StreamRedactor::StreamRedactor</code> | definition | 10–21 | <code>StreamRedactor::StreamRedactor(std::vector&lt;std::string&gt; patterns)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:10:definition:404 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 13–13 | <code>[&amp;](const auto&amp; p)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:13:lambda:602 -->
| <code>cred::StreamRedactor::Abort</code> | definition | 22–24 | <code>void StreamRedactor::Abort() noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:22:definition:1004 -->
| <code>cred::StreamRedactor::Emit</code> | definition | 25–29 | <code>bool StreamRedactor::Emit(const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:25:definition:1132 -->
| <code>cred::StreamRedactor::DrainOne</code> | definition | 31–38 | <code>bool StreamRedactor::DrainOne(const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:31:definition:1455 -->
| <code>cred::StreamRedactor::Push</code> | definition | 39–58 | <code>bool StreamRedactor::Push(std::string_view bytes,const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:39:definition:1888 -->
| <code>cred::StreamRedactor::Finish</code> | definition | 60–65 | <code>bool StreamRedactor::Finish(const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.cpp:60:definition:3108 -->

## src/pipeline/L1-Core/L1-StreamRedactor.h

[源文件](src/pipeline/L1-Core/L1-StreamRedactor.h) · F05 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::StreamRedactor::StreamRedactor</code> | declaration | 19–19 | <code>StreamRedactor(std::vector&lt;std::string&gt; patterns)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:19:declaration:779 -->
| <code>cred::StreamRedactor::StreamRedactor</code> | definition | 20–20 | <code>StreamRedactor(const StreamRedactor&amp;) = delete;</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:20:definition:834 -->
| <code>cred::StreamRedactor::operator=</code> | definition | 21–21 | <code>StreamRedactor&amp; operator=(const StreamRedactor&amp;) = delete;</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:21:definition:886 -->
| <code>cred::StreamRedactor::Push</code> | declaration | 23–23 | <code>Push(std::string_view bytes, const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:23:declaration:1048 -->
| <code>cred::StreamRedactor::Finish</code> | declaration | 24–24 | <code>Finish(const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:24:declaration:1105 -->
| <code>cred::StreamRedactor::Abort</code> | declaration | 26–26 | <code>Abort() noexcept</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:26:declaration:1252 -->
| <code>cred::StreamRedactor::Emit</code> | declaration | 29–29 | <code>Emit(const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:29:declaration:1377 -->
| <code>cred::StreamRedactor::DrainOne</code> | declaration | 30–30 | <code>DrainOne(const Sink&amp; sink)</code> |<!-- symbol:src/pipeline/L1-Core/L1-StreamRedactor.h:30:declaration:1410 -->

## src/pipeline/L1-Core/L1-Text.h

[源文件](src/pipeline/L1-Core/L1-Text.h) · F06 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::lower_ascii</code> | definition | 9–13 | <code>inline std::string lower_ascii(std::string text)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Text.h:9:definition:375 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 11–11 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Text.h:11:lambda:493 -->
| <code>cred::has_control_chars</code> | definition | 15–20 | <code>inline bool has_control_chars(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Text.h:15:definition:684 -->
| <code>cred::to_lower_ascii</code> | definition | 21–27 | <code>inline std::string to_lower_ascii(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Text.h:21:definition:850 -->
| <code>cred::trim_text</code> | definition | 30–34 | <code>inline std::string trim_text(const std::string&amp; text, const char* whitespace = &quot; \t\r\n&quot;)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Text.h:30:definition:1278 -->

## src/pipeline/L1-Core/L1-Utc.cpp

[源文件](src/pipeline/L1-Core/L1-Utc.cpp) · F06 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::all_digits</code> | definition | 11–17 | <code>bool all_digits(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Utc.cpp:11:definition:327 -->
| <code>cred::parse_utc_rfc3339</code> | definition | 21–61 | <code>bool parse_utc_rfc3339(const std::string&amp; text, int64_t&amp; epoch)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Utc.cpp:21:definition:528 -->

## src/pipeline/L1-Core/L1-Utc.h

[源文件](src/pipeline/L1-Core/L1-Utc.h) · F06 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::parse_utc_rfc3339</code> | declaration | 11–11 | <code>parse_utc_rfc3339(const std::string&amp; text, int64_t&amp; epoch)</code> |<!-- symbol:src/pipeline/L1-Core/L1-Utc.h:11:declaration:445 -->

## src/pipeline/L2-Common/assets/ai_workspace.jsonl

[源文件](src/pipeline/L2-Common/assets/ai_workspace.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/credential_management.jsonl

[源文件](src/pipeline/L2-Common/assets/credential_management.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/credential_proxy/folder-contract.jsonl

[源文件](src/pipeline/L2-Common/assets/credential_proxy/folder-contract.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/credential_proxy/proxy.jsonl

[源文件](src/pipeline/L2-Common/assets/credential_proxy/proxy.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/credential_proxy.jsonl

[源文件](src/pipeline/L2-Common/assets/credential_proxy.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/CredLedger.ico

[源文件](src/pipeline/L2-Common/assets/CredLedger.ico) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/CredLedger.rc

[源文件](src/pipeline/L2-Common/assets/CredLedger.rc) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/CredLedger.svg

[源文件](src/pipeline/L2-Common/assets/CredLedger.svg) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/CredLedgerProxy.ico

[源文件](src/pipeline/L2-Common/assets/CredLedgerProxy.ico) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/git_assistant/folder-contract.jsonl

[源文件](src/pipeline/L2-Common/assets/git_assistant/folder-contract.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/git_assistant/helpers.jsonl

[源文件](src/pipeline/L2-Common/assets/git_assistant/helpers.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/git_assistant.jsonl

[源文件](src/pipeline/L2-Common/assets/git_assistant.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/git_templates.jsonl

[源文件](src/pipeline/L2-Common/assets/git_templates.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/permissions_management/definition.jsonl

[源文件](src/pipeline/L2-Common/assets/permissions_management/definition.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/permissions_management/folder-contract.jsonl

[源文件](src/pipeline/L2-Common/assets/permissions_management/folder-contract.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/resource.h

[源文件](src/pipeline/L2-Common/assets/resource.h) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/setup-guide.jsonl

[源文件](src/pipeline/L2-Common/assets/setup-guide.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/ui_text.jsonl

[源文件](src/pipeline/L2-Common/assets/ui_text.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/user_config.jsonl

[源文件](src/pipeline/L2-Common/assets/user_config.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/user_settings.jsonl

[源文件](src/pipeline/L2-Common/assets/user_settings.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/assets/workspace.jsonl

[源文件](src/pipeline/L2-Common/assets/workspace.jsonl) · F17 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [DIST](docs/design/engineering/../../manuals/CRED-WINDOWS-DISTRIBUTION.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/L2_1-AuditView.cpp

[源文件](src/pipeline/L2-Common/L2_1-AuditView.cpp) · F10 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Clean</code> | definition | 15–19 | <code>std::string Clean(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:15:definition:615 -->
| <code>cred::&lt;anonymous-namespace&gt;::Text</code> | definition | 20–22 | <code>std::string Text(const nlohmann::json&amp; j,const char* name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:20:definition:822 -->
| <code>cred::&lt;anonymous-namespace&gt;::Number</code> | definition | 23–26 | <code>long long Number(const nlohmann::json&amp; j,const char* name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:23:definition:982 -->
| <code>cred::&lt;anonymous-namespace&gt;::Timestamp</code> | definition | 27–50 | <code>bool Timestamp(const std::string&amp; text,int64_t&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:27:definition:1186 -->
| <code>cred::&lt;anonymous-namespace&gt;::Match</code> | definition | 51–57 | <code>bool Match(const RequestAuditRow&amp; row,const RequestAuditFilter&amp; filter)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:51:definition:2384 -->
| <code>cred::&lt;anonymous-namespace&gt;::Latest::operator()</code> | definition | 59–59 | <code>bool operator()(const Candidate&amp; a,const Candidate&amp; b)const</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:59:definition:3063 -->
| <code>cred::read_request_audits</code> | definition | 63–106 | <code>RequestAuditPage read_request_audits(const std::vector&lt;std::filesystem::path&gt;&amp; paths,const RequestAuditFilter&amp; filter,size_t page,size_t page_size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:63:definition:3394 -->
| <code>cred::read_request_audit</code> | definition | 107–109 | <code>RequestAuditPage read_request_audit(const std::filesystem::path&amp; path,const std::string&amp; filter,const std::string&amp; result,size_t page,size_t page_size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:107:definition:6726 -->
| <code>cred::export_request_audit</code> | definition | 110–119 | <code>std::string export_request_audit(const std::vector&lt;RequestAuditRow&gt;&amp; rows)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:110:definition:7009 -->
| <code>cred::inspect_audit_export_target</code> | definition | 121–129 | <code>AuditExportSnapshot inspect_audit_export_target(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:121:definition:7771 -->
| <code>cred::input</code> | declaration | 127–127 | <code>input(path,std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:127:declaration:8166 -->
| <code>cred::save_request_audit_export</code> | definition | 130–176 | <code>bool save_request_audit_export(const std::filesystem::path&amp; path,const AuditExportSnapshot&amp; original, const std::vector&lt;RequestAuditRow&gt;&amp; rows,const std::vector&lt;std::filesystem::path&gt;&amp; sources, std::filesystem::path&amp; backup,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:130:definition:8319 -->
| <code>cred::SourceHandles::~SourceHandles</code> | definition | 139–139 | <code>~SourceHandles()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:139:definition:8980 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 153–163 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:153:lambda:9808 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 159–162 | <code>[&amp;](const auto&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.cpp:159:lambda:10332 -->

## src/pipeline/L2-Common/L2_1-AuditView.h

[源文件](src/pipeline/L2-Common/L2_1-AuditView.h) · F10 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::read_request_audits</code> | declaration | 26–27 | <code>read_request_audits(const std::vector&lt;std::filesystem::path&gt;&amp; paths, const RequestAuditFilter&amp; filter={},size_t page=0,size_t page_size=50)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.h:26:declaration:1154 -->
| <code>cred::export_request_audit</code> | declaration | 28–28 | <code>export_request_audit(const std::vector&lt;RequestAuditRow&gt;&amp; rows)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.h:28:declaration:1311 -->
| <code>cred::inspect_audit_export_target</code> | declaration | 31–31 | <code>inspect_audit_export_target(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.h:31:declaration:1576 -->
| <code>cred::save_request_audit_export</code> | declaration | 35–37 | <code>save_request_audit_export(const std::filesystem::path&amp; path,const AuditExportSnapshot&amp; original, const std::vector&lt;RequestAuditRow&gt;&amp; rows,const std::vector&lt;std::filesystem::path&gt;&amp; sources, std::filesystem::path&amp; backup,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.h:35:declaration:1920 -->
| <code>cred::read_request_audit</code> | declaration | 40–41 | <code>read_request_audit(const std::filesystem::path&amp; path, const std::string&amp; filter={}, const std::string&amp; result={}, size_t page=0, size_t page_size=50)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-AuditView.h:40:declaration:2337 -->

## src/pipeline/L2-Common/L2_1-EditCommands.cpp

[源文件](src/pipeline/L2-Common/L2_1-EditCommands.cpp) · F09 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Writable</code> | definition | 11–13 | <code>bool Writable(const FileContract&amp; contract)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:11:definition:429 -->
| <code>cred::&lt;anonymous-namespace&gt;::UndoField</code> | definition | 14–19 | <code>bool UndoField(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:14:definition:568 -->
| <code>cred::&lt;anonymous-namespace&gt;::Same</code> | definition | 20–22 | <code>bool Same(const nlohmann::json&amp; a,const nlohmann::json&amp; b,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:20:definition:1031 -->
| <code>cred::EditCommands::Edit</code> | definition | 24–32 | <code>Result&lt;EditApplied&gt; EditCommands::Edit(const std::filesystem::path&amp; folder, const FileContract&amp; contract,const FolderRow&amp; current,const nlohmann::json&amp; updated)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:24:definition:1212 -->
| <code>cred::EditCommands::Remember</code> | definition | 33–46 | <code>void EditCommands::Remember(const std::filesystem::path&amp; folder,const FileContract&amp; contract,const FolderRow&amp; current,const nlohmann::json&amp; updated)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:33:definition:1808 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 39–39 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:39:lambda:2377 -->
| <code>cred::EditCommands::UndoLast</code> | definition | 49–92 | <code>Result&lt;EditApplied&gt; EditCommands::UndoLast()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:49:definition:2883 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 57–57 | <code>[&amp;](const auto&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:57:lambda:3462 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 62–62 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:62:lambda:3966 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 63–63 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:63:lambda:4093 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 65–65 | <code>[&amp;](const auto&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:65:lambda:4355 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 68–68 | <code>[&amp;](const auto&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:68:lambda:4739 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 70–70 | <code>[&amp;](const auto&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.cpp:70:lambda:5011 -->

## src/pipeline/L2-Common/L2_1-EditCommands.h

[源文件](src/pipeline/L2-Common/L2_1-EditCommands.h) · F09 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::EditCommands::Edit</code> | declaration | 23–24 | <code>Edit(const std::filesystem::path&amp; folder, const FileContract&amp; contract,const FolderRow&amp; current,const nlohmann::json&amp; updated)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.h:23:declaration:975 -->
| <code>cred::EditCommands::UndoLast</code> | declaration | 26–26 | <code>UndoLast()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.h:26:declaration:1253 -->
| <code>cred::EditCommands::Remember</code> | declaration | 27–27 | <code>Remember(const std::filesystem::path&amp; folder,const FileContract&amp; contract,const FolderRow&amp; current,const nlohmann::json&amp; updated)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.h:27:declaration:1274 -->
| <code>cred::EditCommands::Last</code> | definition | 28–28 | <code>const EditUndoEntry* Last() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.h:28:definition:1409 -->
| <code>cred::EditCommands::Count</code> | definition | 29–29 | <code>size_t Count() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditCommands.h:29:definition:1499 -->

## src/pipeline/L2-Common/L2_1-EditorDraft.cpp

[源文件](src/pipeline/L2-Common/L2_1-EditorDraft.cpp) · F09 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::convert_editor_value</code> | definition | 7–30 | <code>EditorValueResult convert_editor_value(const nlohmann::json&amp; current,const EditorFieldInput&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditorDraft.cpp:7:definition:305 -->
| <code>cred::convert_editor_fields</code> | definition | 32–42 | <code>EditorDraftResult convert_editor_fields(const nlohmann::json&amp; current,const std::vector&lt;EditorFieldInput&gt;&amp; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditorDraft.cpp:32:definition:1849 -->
| <code>cred::submit_editor_draft</code> | definition | 43–50 | <code>EditorSaveResult submit_editor_draft(const EditorIdentity&amp; object,bool confirmed, const std::function&lt;std::string()&gt;&amp; validate,const std::function&lt;std::string()&gt;&amp; write)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditorDraft.cpp:43:definition:2476 -->

## src/pipeline/L2-Common/L2_1-EditorDraft.h

[源文件](src/pipeline/L2-Common/L2_1-EditorDraft.h) · F09 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::convert_editor_value</code> | declaration | 27–27 | <code>convert_editor_value(const nlohmann::json&amp; current,const EditorFieldInput&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditorDraft.h:27:declaration:1481 -->
| <code>cred::convert_editor_fields</code> | declaration | 29–29 | <code>convert_editor_fields(const nlohmann::json&amp; current,const std::vector&lt;EditorFieldInput&gt;&amp; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditorDraft.h:29:declaration:1676 -->
| <code>cred::submit_editor_draft</code> | declaration | 39–40 | <code>submit_editor_draft(const EditorIdentity&amp; object,bool confirmed, const std::function&lt;std::string()&gt;&amp; validate,const std::function&lt;std::string()&gt;&amp; write)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-EditorDraft.h:39:declaration:2313 -->

## src/pipeline/L2-Common/L2_1-FolderAudit.cpp

[源文件](src/pipeline/L2-Common/L2_1-FolderAudit.cpp) · F10 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::SanitizeNote</code> | definition | 19–25 | <code>std::string SanitizeNote(std::string note)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.cpp:19:definition:639 -->
| <code>cred::folder_audit_path</code> | definition | 29–31 | <code>std::filesystem::path folder_audit_path()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.cpp:29:definition:857 -->
| <code>cred::append_folder_audit</code> | definition | 33–36 | <code>bool append_folder_audit(const std::string&amp; machine, const FolderAuditEvent&amp; event, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.cpp:33:definition:949 -->
| <code>cred::append_folder_audit_to</code> | definition | 37–67 | <code>bool append_folder_audit_to(const std::filesystem::path&amp; path,const std::string&amp; machine, const FolderAuditEvent&amp; event,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.cpp:37:definition:1158 -->

## src/pipeline/L2-Common/L2_1-FolderAudit.h

[源文件](src/pipeline/L2-Common/L2_1-FolderAudit.h) · F10 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::folder_audit_path</code> | declaration | 35–35 | <code>folder_audit_path()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.h:35:declaration:1333 -->
| <code>cred::append_folder_audit</code> | declaration | 37–38 | <code>append_folder_audit(const std::string&amp; machine, const FolderAuditEvent&amp; event, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.h:37:declaration:1360 -->
| <code>cred::append_folder_audit_to</code> | declaration | 41–42 | <code>append_folder_audit_to(const std::filesystem::path&amp; path,const std::string&amp; machine, const FolderAuditEvent&amp; event,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderAudit.h:41:declaration:1707 -->

## src/pipeline/L2-Common/L2_1-FolderModel.cpp

[源文件](src/pipeline/L2-Common/L2_1-FolderModel.cpp) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::seed_config_records</code> | definition | 25–31 | <code>bool seed_config_records(const std::filesystem::path&amp; path,const std::vector&lt;nlohmann::json&gt;&amp; rows,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:25:definition:938 -->
| <code>cred::json_string</code> | definition | 32–36 | <code>std::string json_string(const nlohmann::json&amp; obj, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:32:definition:1427 -->
| <code>cred::json_true</code> | definition | 37–41 | <code>bool json_true(const nlohmann::json&amp; obj, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:37:definition:1678 -->
| <code>cred::&lt;anonymous-namespace&gt;::trim_copy</code> | definition | 44–49 | <code>std::string trim_copy(std::string text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:44:definition:1915 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 45–45 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:45:lambda:1977 -->
| <code>cred::&lt;anonymous-namespace&gt;::ends_with_jsonl</code> | definition | 51–54 | <code>bool ends_with_jsonl(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:51:definition:2197 -->
| <code>cred::&lt;anonymous-namespace&gt;::safe_jsonl_name</code> | definition | 56–65 | <code>bool safe_jsonl_name(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:56:definition:2353 -->
| <code>cred::&lt;anonymous-namespace&gt;::string_array</code> | definition | 67–88 | <code>bool string_array(const nlohmann::json&amp; value, std::vector&lt;std::string&gt;&amp; out, std::string&amp; error, const char* field, bool allow_empty)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:67:definition:2771 -->
| <code>cred::&lt;anonymous-namespace&gt;::optional_string</code> | definition | 90–98 | <code>bool optional_string(const nlohmann::json&amp; j, const char* field, std::string&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:90:definition:3652 -->
| <code>cred::&lt;anonymous-namespace&gt;::parse_contract_line</code> | definition | 100–408 | <code>bool parse_contract_line(const nlohmann::json&amp; j, FileContract&amp; contract, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:100:definition:3980 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 186–186 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:186:lambda:9189 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 302–302 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:302:lambda:17746 -->
| <code>cred::detail::read_folder_contracts</code> | definition | 412–446 | <code>bool read_folder_contracts(std::istream&amp; in, std::vector&lt;FileContract&gt;&amp; contracts, std::string&amp; error, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:412:definition:22966 -->
| <code>cred::detail::reader</code> | declaration | 417–417 | <code>reader(in)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:417:declaration:23206 -->
| <code>cred::&lt;anonymous-namespace&gt;::load_contracts</code> | definition | 449–460 | <code>bool load_contracts(const std::filesystem::path&amp; path, std::vector&lt;FileContract&gt;&amp; contracts, std::string&amp; error, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:449:definition:24275 -->
| <code>cred::&lt;anonymous-namespace&gt;::in</code> | declaration | 453–453 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:453:declaration:24485 -->
| <code>cred::&lt;anonymous-namespace&gt;::file_is_direct_child</code> | definition | 463–475 | <code>bool file_is_direct_child(const std::filesystem::path&amp; folder, const std::filesystem::path&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:463:definition:24868 -->
| <code>cred::&lt;anonymous-namespace&gt;::key_value</code> | definition | 477–492 | <code>bool key_value(const nlohmann::json&amp; obj, const std::string&amp; field, std::string&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:477:definition:25476 -->
| <code>cred::&lt;anonymous-namespace&gt;::row_key</code> | definition | 494–507 | <code>bool row_key(const nlohmann::json&amp; obj, const FileContract&amp; contract, std::string&amp; key, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:494:definition:26036 -->
| <code>cred::&lt;anonymous-namespace&gt;::row_rev</code> | definition | 509–517 | <code>int row_rev(const nlohmann::json&amp; obj, const FileContract&amp; contract)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:509:definition:26520 -->
| <code>cred::&lt;anonymous-namespace&gt;::revision_out_of_range</code> | definition | 519–526 | <code>bool revision_out_of_range(const nlohmann::json&amp; obj, const FileContract&amp; contract)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:519:definition:26859 -->
| <code>cred::&lt;anonymous-namespace&gt;::better_row</code> | definition | 529–535 | <code>bool better_row(const FolderRow&amp; candidate, const FolderRow&amp; best)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:529:definition:27478 -->
| <code>cred::detail::read_folder_rows</code> | definition | 539–658 | <code>bool read_folder_rows(std::istream&amp; in, const FileContract&amp; contract, FolderFile&amp; file, std::string&amp; error, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:539:definition:27804 -->
| <code>cred::detail::reader</code> | declaration | 546–546 | <code>reader(in)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:546:declaration:28120 -->
| <code>cred::&lt;anonymous-namespace&gt;::load_file_rows</code> | definition | 661–677 | <code>bool load_file_rows(const std::filesystem::path&amp; folder, const FileContract&amp; contract, FolderFile&amp; file, std::string&amp; error, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:661:definition:33527 -->
| <code>cred::&lt;anonymous-namespace&gt;::in</code> | declaration | 670–670 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:670:declaration:33983 -->
| <code>cred::&lt;anonymous-namespace&gt;::ensure_trailing_newline</code> | definition | 679–690 | <code>bool ensure_trailing_newline(const std::filesystem::path&amp; path, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:679:definition:34237 -->
| <code>cred::&lt;anonymous-namespace&gt;::append_json</code> | definition | 692–704 | <code>bool append_json(const std::filesystem::path&amp; path, nlohmann::json row, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:692:definition:34656 -->
| <code>cred::&lt;anonymous-namespace&gt;::contract_path</code> | definition | 706–709 | <code>std::filesystem::path contract_path(const std::filesystem::path&amp; folder, const FileContract&amp; contract)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:706:definition:35169 -->
| <code>cred::detail::scan_max_revision</code> | definition | 715–753 | <code>bool scan_max_revision(std::istream&amp; in, const FileContract&amp; contract, const std::string&amp; key, int&amp; max_rev, bool&amp; found, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:715:definition:35544 -->
| <code>cred::detail::reader</code> | declaration | 720–720 | <code>reader(in)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:720:declaration:35792 -->
| <code>cred::&lt;anonymous-namespace&gt;::max_rev_for_key</code> | definition | 756–769 | <code>bool max_rev_for_key(const std::filesystem::path&amp; path, const FileContract&amp; contract, const std::string&amp; key, int&amp; max_rev, bool&amp; found, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:756:definition:36964 -->
| <code>cred::&lt;anonymous-namespace&gt;::in</code> | declaration | 761–761 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:761:declaration:37217 -->
| <code>cred::&lt;anonymous-namespace&gt;::LogFolderFailure</code> | definition | 774–781 | <code>void LogFolderFailure(FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:774:definition:37547 -->
| <code>cred::load_folder_file</code> | definition | 785–788 | <code>FolderFile load_folder_file(const std::filesystem::path&amp; path,const FileContract&amp; contract,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:785:definition:37919 -->
| <code>cred::load_folder</code> | definition | 790–867 | <code>FolderLoad load_folder(const std::filesystem::path&amp; folder)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:790:definition:38221 -->
| <code>cred::it</code> | declaration | 817–817 | <code>it(folder, ec)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:817:declaration:39244 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 849–849 | <code>[](const auto&amp; a,const auto&amp; b)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:849:lambda:41035 -->
| <code>cred::append_create_unlocked</code> | definition | 869–916 | <code>bool append_create_unlocked(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const nlohmann::json&amp; row, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:869:definition:41621 -->
| <code>cred::&lt;anonymous-namespace&gt;::append_revision_unlocked</code> | definition | 923–974 | <code>bool append_revision_unlocked(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, const nlohmann::json&amp; updated, RevisionOperation operation, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:923:definition:43893 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 956–956 | <code>[&amp;](const auto&amp; candidate)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:956:lambda:45605 -->
| <code>cred::FolderWriteSession::~FolderWriteSession</code> | definition | 977–981 | <code>FolderWriteSession::~FolderWriteSession()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:977:definition:46714 -->
| <code>cred::FolderWriteSession::Acquire</code> | definition | 983–1011 | <code>bool FolderWriteSession::Acquire(const std::filesystem::path&amp; target_file, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:983:definition:46848 -->
| <code>cred::append_create</code> | definition | 1013–1019 | <code>bool append_create(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const nlohmann::json&amp; row, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1013:definition:47852 -->
| <code>cred::append_create</code> | definition | 1021–1027 | <code>bool append_create(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const nlohmann::json&amp; row, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1021:definition:48205 -->
| <code>cred::append_update</code> | definition | 1029–1035 | <code>bool append_update(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, const nlohmann::json&amp; updated, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1029:definition:48607 -->
| <code>cred::append_update</code> | definition | 1037–1043 | <code>bool append_update(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, const nlohmann::json&amp; updated, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1037:definition:49032 -->
| <code>cred::save_config_record</code> | definition | 1045–1059 | <code>std::string save_config_record(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow* current, const nlohmann::json&amp; value, const std::string&amp; occupied_create_error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1045:definition:49412 -->
| <code>cred::append_delete</code> | definition | 1061–1067 | <code>bool append_delete(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1061:definition:50287 -->
| <code>cred::append_delete</code> | definition | 1069–1074 | <code>bool append_delete(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1069:definition:50685 -->
| <code>cred::append_restore</code> | definition | 1076–1082 | <code>bool append_restore(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1076:definition:51019 -->
| <code>cred::append_history_restore</code> | definition | 1084–1098 | <code>bool append_history_restore(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; historical, int expected_revision, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1084:definition:51421 -->
| <code>cred::append_restore</code> | definition | 1100–1105 | <code>bool append_restore(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.cpp:1100:definition:52352 -->

## src/pipeline/L2-Common/L2_1-FolderModel.h

[源文件](src/pipeline/L2-Common/L2_1-FolderModel.h) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::folder_field_value</code> | declaration | 73–73 | <code>folder_field_value(const nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:73:declaration:3574 -->
| <code>cred::set_folder_field</code> | declaration | 75–75 | <code>set_folder_field(nlohmann::json&amp; row,const std::string&amp; field,nlohmann::json value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:75:declaration:3769 -->
| <code>cred::erase_folder_field</code> | declaration | 76–76 | <code>erase_folder_field(nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:76:declaration:3859 -->
| <code>cred::folder_record_fields</code> | declaration | 77–77 | <code>folder_record_fields(const FileContract&amp; contract,const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:77:declaration:3950 -->
| <code>cred::folder_field_reference</code> | declaration | 79–79 | <code>folder_field_reference(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:79:declaration:4137 -->
| <code>cred::load_folder</code> | declaration | 128–128 | <code>load_folder(const std::filesystem::path&amp; folder)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:128:declaration:6109 -->
| <code>cred::same_folder_snapshot</code> | declaration | 130–130 | <code>same_folder_snapshot(const FolderLoad&amp; left, const FolderLoad&amp; right)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:130:declaration:6243 -->
| <code>cred::load_folder_file</code> | declaration | 133–133 | <code>load_folder_file(const std::filesystem::path&amp; path, const FileContract&amp; contract, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:133:declaration:6522 -->
| <code>cred::find_folder_file</code> | declaration | 137–137 | <code>find_folder_file(const FolderLoad&amp; load, const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:137:declaration:6863 -->
| <code>cred::find_current_row</code> | declaration | 139–139 | <code>find_current_row(const FolderFile* file, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:139:declaration:7056 -->
| <code>cred::has_folder_entity</code> | declaration | 141–141 | <code>has_folder_entity(const FolderLoad&amp; load, const std::string&amp; identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:141:declaration:7223 -->
| <code>cred::collect_folder_entity</code> | declaration | 143–143 | <code>collect_folder_entity(const FolderLoad&amp; load, const std::string&amp; identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:143:declaration:7423 -->
| <code>cred::find_entity_file</code> | declaration | 146–147 | <code>find_entity_file(const FolderLoad&amp; load, const std::string&amp; identity, const std::string&amp; id = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:146:declaration:7720 -->
| <code>cred::detail::read_folder_contracts</code> | declaration | 151–152 | <code>read_folder_contracts(std::istream&amp; input, std::vector&lt;FileContract&gt;&amp; contracts, std::string&amp; error, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:151:declaration:7985 -->
| <code>cred::detail::scan_max_revision</code> | declaration | 153–154 | <code>scan_max_revision(std::istream&amp; input, const FileContract&amp; contract, const std::string&amp; key, int&amp; max_rev, bool&amp; found, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:153:declaration:8138 -->
| <code>cred::detail::read_folder_rows</code> | declaration | 156–157 | <code>read_folder_rows(std::istream&amp; input, const FileContract&amp; contract, FolderFile&amp; file, std::string&amp; error, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:156:declaration:8392 -->
| <code>cred::is_public_label_field</code> | declaration | 160–160 | <code>is_public_label_field(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:160:declaration:8623 -->
| <code>cred::is_secret_field</code> | declaration | 161–161 | <code>is_secret_field(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:161:declaration:8706 -->
| <code>cred::field_matches</code> | declaration | 163–163 | <code>field_matches(const std::string&amp; pattern, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:163:declaration:8868 -->
| <code>cred::field_or_child_matches</code> | declaration | 165–165 | <code>field_or_child_matches(const std::string&amp; pattern, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:165:declaration:9062 -->
| <code>cred::folder_field_groups</code> | declaration | 166–168 | <code>folder_field_groups(const FileContract&amp; contract, const std::vector&lt;std::string&gt;&amp; fields, const nlohmann::json* current = nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:166:declaration:9168 -->
| <code>cred::is_readonly_field</code> | declaration | 169–169 | <code>is_readonly_field(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:169:declaration:9399 -->
| <code>cred::is_required_field</code> | declaration | 170–170 | <code>is_required_field(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:170:declaration:9479 -->
| <code>cred::validate_required_fields</code> | declaration | 172–173 | <code>validate_required_fields(const FileContract&amp; contract, const nlohmann::json&amp; row, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:172:declaration:9672 -->
| <code>cred::folder_field_removable</code> | declaration | 175–175 | <code>folder_field_removable(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:175:declaration:9923 -->
| <code>cred::folder_custom_field_key_valid</code> | declaration | 177–177 | <code>folder_custom_field_key_valid(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:177:declaration:10105 -->
| <code>cred::field_label</code> | declaration | 178–178 | <code>field_label(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:178:declaration:10204 -->
| <code>cred::derive_table_fields</code> | declaration | 181–181 | <code>derive_table_fields(const FolderFile&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:181:declaration:10465 -->
| <code>cred::derive_detail_fields</code> | declaration | 182–183 | <code>derive_detail_fields(const FolderFile&amp; file, const FolderRow* current = nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:182:declaration:10535 -->
| <code>cred::derive_edit_fields</code> | declaration | 185–186 | <code>derive_edit_fields(const FolderFile&amp; file, const FolderRow* current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:185:declaration:10798 -->
| <code>cred::field_raw</code> | declaration | 188–188 | <code>field_raw(const nlohmann::json&amp; obj, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:188:declaration:11038 -->
| <code>cred::json_string</code> | declaration | 191–191 | <code>json_string(const nlohmann::json&amp; obj, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:191:declaration:11318 -->
| <code>cred::json_true</code> | declaration | 193–193 | <code>json_true(const nlohmann::json&amp; obj, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:193:declaration:11500 -->
| <code>cred::field_strings</code> | declaration | 195–195 | <code>field_strings(const nlohmann::json&amp; obj, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:195:declaration:11690 -->
| <code>cred::parse_edited_value</code> | declaration | 199–201 | <code>parse_edited_value(const nlohmann::json&amp; current, const std::string&amp; field, const std::string&amp; text, nlohmann::json&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:199:declaration:12006 -->
| <code>cred::field_display</code> | declaration | 203–204 | <code>field_display(const FileContract&amp; contract, const nlohmann::json&amp; obj, const std::string&amp; field, bool mask_secret)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:203:declaration:12311 -->
| <code>cred::format_timestamp_local</code> | declaration | 206–206 | <code>format_timestamp_local(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:206:declaration:12539 -->
| <code>cred::format_timestamp_local</code> | declaration | 207–207 | <code>format_timestamp_local(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:207:declaration:12604 -->
| <code>cred::format_timestamp_local</code> | declaration | 208–208 | <code>format_timestamp_local(int64_t epoch)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:208:declaration:12666 -->
| <code>cred::FolderWriteSession::FolderWriteSession</code> | definition | 214–214 | <code>FolderWriteSession() = default;</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:214:definition:12973 -->
| <code>cred::FolderWriteSession::~FolderWriteSession</code> | declaration | 215–215 | <code>~FolderWriteSession()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:215:declaration:13009 -->
| <code>cred::FolderWriteSession::FolderWriteSession</code> | definition | 216–216 | <code>FolderWriteSession(const FolderWriteSession&amp;) = delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:216:definition:13036 -->
| <code>cred::FolderWriteSession::operator=</code> | definition | 217–217 | <code>FolderWriteSession&amp; operator=(const FolderWriteSession&amp;) = delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:217:definition:13096 -->
| <code>cred::FolderWriteSession::Acquire</code> | declaration | 219–220 | <code>Acquire(const std::filesystem::path&amp; target_file, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:219:declaration:13293 -->
| <code>cred::append_create</code> | declaration | 228–230 | <code>append_create(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const nlohmann::json&amp; row, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:228:declaration:13597 -->
| <code>cred::append_create</code> | declaration | 231–233 | <code>append_create(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const nlohmann::json&amp; row, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:231:declaration:13769 -->
| <code>cred::append_update</code> | declaration | 234–236 | <code>append_update(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, const nlohmann::json&amp; updated, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:234:declaration:13970 -->
| <code>cred::append_update</code> | declaration | 237–240 | <code>append_update(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, const nlohmann::json&amp; updated, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:237:declaration:14172 -->
| <code>cred::save_config_record</code> | declaration | 243–245 | <code>save_config_record(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow* current, const nlohmann::json&amp; value, const std::string&amp; occupied_create_error = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:243:declaration:14670 -->
| <code>cred::seed_config_records</code> | declaration | 247–247 | <code>seed_config_records(const std::filesystem::path&amp; path,const std::vector&lt;nlohmann::json&gt;&amp; rows,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:247:declaration:15059 -->
| <code>cred::append_delete</code> | declaration | 248–250 | <code>append_delete(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:248:declaration:15179 -->
| <code>cred::append_delete</code> | declaration | 251–253 | <code>append_delete(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:251:declaration:15350 -->
| <code>cred::append_restore</code> | declaration | 255–257 | <code>append_restore(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:255:declaration:15668 -->
| <code>cred::append_restore</code> | declaration | 258–260 | <code>append_restore(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; current, FolderWriteSession&amp; session, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:258:declaration:15842 -->
| <code>cred::append_history_restore</code> | declaration | 262–264 | <code>append_history_restore(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow&amp; historical, int expected_revision, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderModel.h:262:declaration:16157 -->

## src/pipeline/L2-Common/L2_1-FolderProjection.cpp

[源文件](src/pipeline/L2-Common/L2_1-FolderProjection.cpp) · F08 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::same_folder_snapshot</code> | definition | 20–45 | <code>bool same_folder_snapshot(const FolderLoad&amp; left, const FolderLoad&amp; right)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:20:definition:578 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 21–27 | <code>[](const FileContract&amp; c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:21:lambda:681 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 28–36 | <code>[](const std::vector&lt;FolderRow&gt;&amp; a,const std::vector&lt;FolderRow&gt;&amp; b)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:28:lambda:1184 -->
| <code>cred::field_matches</code> | definition | 47–53 | <code>bool field_matches(const std::string&amp; pattern,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:47:definition:2194 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 52–52 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:52:lambda:2588 -->
| <code>cred::field_or_child_matches</code> | definition | 55–58 | <code>bool field_or_child_matches(const std::string&amp; pattern, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:55:definition:2641 -->
| <code>cred::is_secret_field</code> | definition | 60–63 | <code>bool is_secret_field(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:60:definition:2866 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 62–62 | <code>[&amp;](const auto&amp; pattern)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:62:lambda:3037 -->
| <code>cred::is_public_label_field</code> | definition | 65–68 | <code>bool is_public_label_field(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:65:definition:3114 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 67–67 | <code>[&amp;](const auto&amp; pattern)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:67:lambda:3325 -->
| <code>cred::is_readonly_field</code> | definition | 70–74 | <code>bool is_readonly_field(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:70:definition:3402 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 73–73 | <code>[&amp;](const auto&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:73:lambda:3973 -->
| <code>cred::is_required_field</code> | definition | 76–79 | <code>bool is_required_field(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:76:definition:4042 -->
| <code>cred::validate_required_fields</code> | definition | 81–87 | <code>bool validate_required_fields(const FileContract&amp; contract,const nlohmann::json&amp; row,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:81:definition:4357 -->
| <code>cred::folder_field_value</code> | definition | 89–94 | <code>const nlohmann::json* folder_field_value(const nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:89:definition:4797 -->
| <code>cred::set_folder_field</code> | definition | 95–99 | <code>void set_folder_field(nlohmann::json&amp; row,const std::string&amp; field,nlohmann::json value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:95:definition:5212 -->
| <code>cred::erase_folder_field</code> | definition | 100–105 | <code>void erase_folder_field(nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:100:definition:5504 -->
| <code>cred::folder_field_reference</code> | definition | 106–109 | <code>const nlohmann::json* folder_field_reference(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:106:definition:5843 -->
| <code>cred::folder_record_fields</code> | definition | 110–121 | <code>std::vector&lt;std::string&gt; folder_record_fields(const FileContract&amp; contract,const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:110:definition:6120 -->
| <code>cred::field_label</code> | definition | 123–132 | <code>std::string field_label(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:123:definition:6844 -->
| <code>cred::folder_field_groups</code> | definition | 135–179 | <code>std::vector&lt;FileFieldGroup&gt; folder_field_groups(const FileContract&amp; contract,const std::vector&lt;std::string&gt;&amp; fields,const nlohmann::json* current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:135:definition:7524 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 163–166 | <code>[&amp;](const auto&amp; a,const auto&amp; b)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:163:lambda:9873 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 164–164 | <code>[&amp;](const auto&amp; item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:164:lambda:9941 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 174–174 | <code>[&amp;](const auto&amp; group)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:174:lambda:10684 -->
| <code>cred::&lt;anonymous-namespace&gt;::is_hidden_field</code> | definition | 183–186 | <code>bool is_hidden_field(const FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:183:definition:10973 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 185–185 | <code>[&amp;](const auto&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:185:lambda:11156 -->
| <code>cred::&lt;anonymous-namespace&gt;::system_field</code> | definition | 188–192 | <code>bool system_field(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:188:definition:11225 -->
| <code>cred::&lt;anonymous-namespace&gt;::declared_field</code> | definition | 194–210 | <code>bool declared_field(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:194:definition:11705 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 195–195 | <code>[&amp;](const auto&amp; patterns)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:195:lambda:11804 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 195–195 | <code>[&amp;](const auto&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:195:lambda:11881 -->
| <code>cred::&lt;anonymous-namespace&gt;::omitted_detail_field</code> | definition | 212–214 | <code>bool omitted_detail_field(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:212:definition:14163 -->
| <code>cred::&lt;anonymous-namespace&gt;::any_current_value</code> | definition | 216–221 | <code>bool any_current_value(const FolderFile&amp; file, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:216:definition:14444 -->
| <code>cred::&lt;anonymous-namespace&gt;::any_current_field</code> | definition | 223–225 | <code>bool any_current_field(const FolderFile&amp; file,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:223:definition:14660 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 224–224 | <code>[&amp;](const auto&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:224:lambda:14806 -->
| <code>cred::&lt;anonymous-namespace&gt;::fallback_fields</code> | definition | 227–240 | <code>std::vector&lt;std::string&gt; fallback_fields(const FolderFile&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:227:definition:14889 -->
| <code>cred::&lt;anonymous-namespace&gt;::expanded_fields</code> | definition | 242–253 | <code>std::vector&lt;std::string&gt; expanded_fields(const FolderFile&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:242:definition:15401 -->
| <code>cred::folder_field_removable</code> | definition | 257–260 | <code>bool folder_field_removable(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:257:definition:16585 -->
| <code>cred::folder_custom_field_key_valid</code> | definition | 262–266 | <code>bool folder_custom_field_key_valid(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:262:definition:16903 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 265–265 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:265:lambda:17241 -->
| <code>cred::derive_table_fields</code> | definition | 268–298 | <code>std::vector&lt;std::string&gt; derive_table_fields(const FolderFile&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:268:definition:17327 -->
| <code>cred::derive_detail_fields</code> | definition | 300–321 | <code>std::vector&lt;std::string&gt; derive_detail_fields(const FolderFile&amp; file,const FolderRow* current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:300:definition:19027 -->
| <code>cred::derive_edit_fields</code> | definition | 323–359 | <code>std::vector&lt;std::string&gt; derive_edit_fields(const FolderFile&amp; file, const FolderRow* current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:323:definition:20923 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 326–334 | <code>[&amp;](const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:326:lambda:21127 -->
| <code>cred::field_raw</code> | definition | 361–369 | <code>std::string field_raw(const nlohmann::json&amp; obj, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:361:definition:23347 -->
| <code>cred::parse_edited_value</code> | definition | 372–427 | <code>bool parse_edited_value(const nlohmann::json&amp; current, const std::string&amp; field, const std::string&amp; text, nlohmann::json&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:372:definition:23896 -->
| <code>cred::&lt;anonymous-namespace&gt;::is_date_only</code> | definition | 431–433 | <code>bool is_date_only(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:431:definition:25673 -->
| <code>cred::&lt;anonymous-namespace&gt;::parse_rfc3339_utc</code> | definition | 435–499 | <code>bool parse_rfc3339_utc(const std::string&amp; value, std::time_t&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:435:definition:25791 -->
| <code>cred::&lt;anonymous-namespace&gt;::local_offset_label</code> | definition | 501–521 | <code>std::string local_offset_label(const std::tm&amp; local)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:501:definition:28072 -->
| <code>cred::&lt;anonymous-namespace&gt;::format_local</code> | definition | 523–533 | <code>std::string format_local(std::time_t t)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:523:definition:28846 -->
| <code>cred::format_timestamp_local</code> | definition | 537–550 | <code>std::string format_timestamp_local(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:537:definition:29228 -->
| <code>cred::format_timestamp_local</code> | definition | 552–554 | <code>std::string format_timestamp_local(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:552:definition:29754 -->
| <code>cred::format_timestamp_local</code> | definition | 556–558 | <code>std::string format_timestamp_local(int64_t epoch)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:556:definition:29878 -->
| <code>cred::field_display</code> | definition | 560–578 | <code>std::string field_display(const FileContract&amp; contract, const nlohmann::json&amp; obj, const std::string&amp; field, bool mask_secret)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:560:definition:29991 -->
| <code>cred::field_strings</code> | definition | 580–589 | <code>std::vector&lt;std::string&gt; field_strings(const nlohmann::json&amp; obj, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:580:definition:30968 -->
| <code>cred::find_folder_file</code> | definition | 591–596 | <code>const FolderFile* find_folder_file(const FolderLoad&amp; load, const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:591:definition:31422 -->
| <code>cred::find_current_row</code> | definition | 598–605 | <code>const FolderRow* find_current_row(const FolderFile* file, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:598:definition:31633 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 601–603 | <code>[&amp;](const FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:601:lambda:31902 -->
| <code>cred::has_folder_entity</code> | definition | 607–611 | <code>bool has_folder_entity(const FolderLoad&amp; load, const std::string&amp; identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:607:definition:32043 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 608–610 | <code>[&amp;](const auto&amp; file)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:608:lambda:32182 -->
| <code>cred::collect_folder_entity</code> | definition | 613–627 | <code>FolderFile collect_folder_entity(const FolderLoad&amp; load, const std::string&amp; identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:613:definition:32268 -->
| <code>cred::find_entity_file</code> | definition | 629–640 | <code>const FolderFile* find_entity_file(const FolderLoad&amp; load, const std::string&amp; identity, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:629:definition:33209 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 633–635 | <code>[&amp;](const auto&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderProjection.cpp:633:lambda:33570 -->

## src/pipeline/L2-Common/L2_1-FolderRepository.cpp

[源文件](src/pipeline/L2-Common/L2_1-FolderRepository.cpp) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::CredFolderRepository::CredFolderRepository</code> | definition | 10–11 | <code>CredFolderRepository::CredFolderRepository(std::filesystem::path folder) : folder_(std::move(folder))</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderRepository.cpp:10:definition:335 -->
| <code>cred::CredFolderRepository::Load</code> | definition | 13–26 | <code>Result&lt;FolderLoad&gt; CredFolderRepository::Load() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderRepository.cpp:13:definition:445 -->

## src/pipeline/L2-Common/L2_1-FolderRepository.h

[源文件](src/pipeline/L2-Common/L2_1-FolderRepository.h) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::CredFolderRepository::CredFolderRepository</code> | declaration | 17–17 | <code>CredFolderRepository(std::filesystem::path folder)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderRepository.h:17:declaration:627 -->
| <code>cred::CredFolderRepository::Load</code> | declaration | 20–20 | <code>Load() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderRepository.h:20:declaration:811 -->

## src/pipeline/L2-Common/L2_1-FolderSupport.cpp

[源文件](src/pipeline/L2-Common/L2_1-FolderSupport.cpp) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::detail::read_stream_bytes</code> | definition | 20–34 | <code>ByteReadResult detail::read_stream_bytes(std::istream&amp; input, std::size_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:20:definition:533 -->
| <code>cred::read_file_bytes</code> | definition | 36–50 | <code>ByteReadResult read_file_bytes(const std::filesystem::path&amp; path, std::size_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:36:definition:1392 -->
| <code>cred::input</code> | declaration | 47–47 | <code>input(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:47:declaration:2192 -->
| <code>cred::rotate_file_backup</code> | definition | 52–60 | <code>void rotate_file_backup(const std::filesystem::path&amp; path, std::uintmax_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:52:definition:2361 -->
| <code>cred::seed_filename_id</code> | definition | 62–66 | <code>std::string seed_filename_id(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:62:definition:2778 -->
| <code>cred::seed_text_file</code> | definition | 67–71 | <code>bool seed_text_file(const std::filesystem::path&amp; path,const std::string&amp; bytes,std::string&amp; error,bool require_new)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:67:definition:3123 -->
| <code>cred::append_line</code> | definition | 73–109 | <code>bool append_line(const std::filesystem::path&amp; path, const std::string&amp; line, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:73:definition:3551 -->
| <code>cred::write_text_atomic</code> | definition | 113–157 | <code>bool write_text_atomic(const std::filesystem::path&amp; path, const std::string&amp; content, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:113:definition:5192 -->
| <code>cred::today_iso</code> | definition | 160–171 | <code>std::string today_iso()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:160:definition:7100 -->
| <code>cred::now_iso8601_utc</code> | definition | 173–184 | <code>std::string now_iso8601_utc()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.cpp:173:definition:7411 -->

## src/pipeline/L2-Common/L2_1-FolderSupport.h

[源文件](src/pipeline/L2-Common/L2_1-FolderSupport.h) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::read_file_bytes</code> | declaration | 21–21 | <code>read_file_bytes(const std::filesystem::path&amp; path, std::size_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:21:declaration:938 -->
| <code>cred::detail::read_stream_bytes</code> | declaration | 24–24 | <code>read_stream_bytes(std::istream&amp; input, std::size_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:24:declaration:1156 -->
| <code>cred::rotate_file_backup</code> | declaration | 27–27 | <code>rotate_file_backup(const std::filesystem::path&amp; path, std::uintmax_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:27:declaration:1346 -->
| <code>cred::append_line</code> | declaration | 31–32 | <code>append_line(const std::filesystem::path&amp; path, const std::string&amp; line, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:31:declaration:1635 -->
| <code>cred::write_text_atomic</code> | declaration | 34–35 | <code>write_text_atomic(const std::filesystem::path&amp; path, const std::string&amp; content, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:34:declaration:1869 -->
| <code>cred::seed_text_file</code> | declaration | 37–37 | <code>seed_text_file(const std::filesystem::path&amp; path,const std::string&amp; bytes,std::string&amp; error,bool require_new=false)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:37:declaration:2117 -->
| <code>cred::seed_filename_id</code> | declaration | 39–39 | <code>seed_filename_id(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:39:declaration:2350 -->
| <code>cred::today_iso</code> | declaration | 40–40 | <code>today_iso()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:40:declaration:2403 -->
| <code>cred::now_iso8601_utc</code> | declaration | 41–41 | <code>now_iso8601_utc()</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-FolderSupport.h:41:declaration:2428 -->

## src/pipeline/L2-Common/L2_1-JsonlReader.cpp

[源文件](src/pipeline/L2-Common/L2_1-JsonlReader.cpp) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::pipeline::JsonlReader::Next</code> | definition | 8–25 | <code>bool JsonlReader::Next(JsonlRow&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-JsonlReader.cpp:8:definition:313 -->
| <code>cred::pipeline::&lt;lambda&gt;</code> | lambda | 19–19 | <code>[](unsigned char value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-JsonlReader.cpp:19:lambda:984 -->

## src/pipeline/L2-Common/L2_1-JsonlReader.h

[源文件](src/pipeline/L2-Common/L2_1-JsonlReader.h) · F07 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::pipeline::JsonlReader::JsonlReader</code> | definition | 19–21 | <code>explicit JsonlReader(std::istream&amp; input, JsonlWhitespace whitespace = JsonlWhitespace::CWhitespace) : input_(input), whitespace_(whitespace)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-JsonlReader.h:19:definition:721 -->
| <code>cred::pipeline::JsonlReader::Next</code> | declaration | 24–24 | <code>Next(JsonlRow&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-JsonlReader.h:24:declaration:1103 -->

## src/pipeline/L2-Common/L2_1-NetworkView.cpp

[源文件](src/pipeline/L2-Common/L2_1-NetworkView.cpp) · F10 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::SafeSshHost</code> | definition | 22–44 | <code>bool SafeSshHost(const std::string&amp; host)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:22:definition:575 -->
| <code>cred::&lt;anonymous-namespace&gt;::GetPort</code> | definition | 46–64 | <code>int GetPort(const nlohmann::json&amp; obj)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:46:definition:1733 -->
| <code>cred::&lt;anonymous-namespace&gt;::StartsWithLower</code> | definition | 66–75 | <code>bool StartsWithLower(const std::string&amp; text, const std::string&amp; prefix)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:66:definition:2363 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValueFor</code> | definition | 77–88 | <code>std::string ValueFor(const NetworkEndpointView&amp; endpoint)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:77:definition:2714 -->
| <code>cred::network_visible_record</code> | definition | 92–121 | <code>nlohmann::json network_visible_record(const FileContract&amp; contract, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:92:definition:3202 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 93–97 | <code>[](const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:93:lambda:3323 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 98–119 | <code>[&amp;](const auto&amp; self, const nlohmann::json&amp; value, const std::string&amp; pointer, const std::string&amp; field) -&gt; std::optional&lt;nlohmann::json&gt;</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:98:lambda:3531 -->
| <code>cred::network_overview</code> | definition | 123–141 | <code>NetworkOverview network_overview(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:123:definition:4706 -->
| <code>cred::has_network_info</code> | definition | 143–148 | <code>bool has_network_info(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:143:definition:5676 -->
| <code>cred::resource_links</code> | definition | 151–182 | <code>std::vector&lt;ResourceLink&gt; resource_links(const FileContract&amp; contract, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:151:definition:6086 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 155–158 | <code>[&amp;](const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:155:lambda:6357 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 159–167 | <code>[&amp;](const std::string&amp; label, const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:159:lambda:6596 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 163–165 | <code>[&amp;](const ResourceLink&amp; link)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:163:lambda:6830 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 177–177 | <code>[&amp;](const ResourceLink&amp; item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:177:lambda:7544 -->
| <code>cred::network_endpoints</code> | definition | 184–263 | <code>std::vector&lt;NetworkEndpointView&gt; network_endpoints( const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:184:definition:7795 -->
| <code>cred::network_primary_endpoint</code> | definition | 265–280 | <code>std::string network_primary_endpoint(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:265:definition:11843 -->
| <code>cred::network_endpoint_matches</code> | definition | 282–308 | <code>bool network_endpoint_matches(const NetworkEndpointView&amp; endpoint, const std::string&amp; query, const std::string&amp; field, const std::string&amp; kind)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:282:definition:12549 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 287–291 | <code>[](const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:287:lambda:12870 -->
| <code>cred::network_endpoint_openable</code> | definition | 311–338 | <code>bool network_endpoint_openable(const NetworkEndpointView&amp; endpoint)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:311:definition:14052 -->
| <code>cred::web_url_authority</code> | definition | 340–343 | <code>std::string web_url_authority(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:340:definition:15297 -->
| <code>cred::field_is_web_link</code> | definition | 344–349 | <code>bool field_is_web_link(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:344:definition:15557 -->
| <code>cred::field_web_url</code> | definition | 350–353 | <code>std::string field_web_url(const FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.cpp:350:definition:15971 -->

## src/pipeline/L2-Common/L2_1-NetworkView.h

[源文件](src/pipeline/L2-Common/L2_1-NetworkView.h) · F10 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::network_visible_record</code> | declaration | 14–14 | <code>network_visible_record(const FileContract&amp; contract, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:14:declaration:474 -->
| <code>cred::resource_links</code> | declaration | 22–23 | <code>resource_links(const FileContract&amp; contract, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:22:declaration:853 -->
| <code>cred::network_overview</code> | declaration | 50–50 | <code>network_overview(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:50:declaration:1646 -->
| <code>cred::has_network_info</code> | declaration | 51–51 | <code>has_network_info(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:51:declaration:1696 -->
| <code>cred::network_primary_endpoint</code> | declaration | 53–53 | <code>network_primary_endpoint(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:53:declaration:1833 -->
| <code>cred::network_endpoint_matches</code> | declaration | 55–58 | <code>network_endpoint_matches(const NetworkEndpointView&amp; endpoint, const std::string&amp; query, const std::string&amp; field = {}, const std::string&amp; kind = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:55:declaration:1962 -->
| <code>cred::network_endpoints</code> | declaration | 61–61 | <code>network_endpoints(const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:61:declaration:2298 -->
| <code>cred::network_endpoint_openable</code> | declaration | 66–66 | <code>network_endpoint_openable(const NetworkEndpointView&amp; endpoint)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:66:declaration:2527 -->
| <code>cred::web_url_authority</code> | declaration | 68–68 | <code>web_url_authority(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:68:declaration:2696 -->
| <code>cred::field_is_web_link</code> | declaration | 69–69 | <code>field_is_web_link(const FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:69:declaration:2744 -->
| <code>cred::field_web_url</code> | declaration | 70–70 | <code>field_web_url(const FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-NetworkView.h:70:declaration:2830 -->

## src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp

[源文件](src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp) · F08 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::workspace_seed_rows</code> | definition | 6–11 | <code>std::vector&lt;nlohmann::json&gt; workspace_seed_rows(const FolderLoad&amp; load,const std::string&amp; identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:6:definition:273 -->
| <code>cred::row_state_active</code> | definition | 12–15 | <code>bool row_state_active(const FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:12:definition:661 -->
| <code>cred::find_unique_id</code> | definition | 18–25 | <code>const FolderRow* find_unique_id(const FolderFile* file, const std::string&amp; id, bool&amp; ambiguous)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:18:definition:924 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 21–23 | <code>[&amp;](const FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:21:lambda:1136 -->
| <code>cred::folder_reference_label</code> | definition | 27–32 | <code>std::string folder_reference_label(const FolderLoad&amp; source,const std::string&amp; identity,const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:27:definition:1271 -->
| <code>cred::query_folder_rows</code> | definition | 34–47 | <code>std::vector&lt;int&gt; query_folder_rows(const FolderFile&amp; file, const FolderQuery&amp; query)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:34:definition:1689 -->
| <code>cred::folder_search_text</code> | definition | 50–58 | <code>std::string folder_search_text(const FolderFile&amp; file, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp:50:definition:2427 -->

## src/pipeline/L2-Common/L2_1-SnapshotQuery.h

[源文件](src/pipeline/L2-Common/L2_1-SnapshotQuery.h) · F08 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::row_state_active</code> | declaration | 8–8 | <code>row_state_active(const FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:8:declaration:354 -->
| <code>cred::find_unique_id</code> | declaration | 10–10 | <code>find_unique_id(const FolderFile* file, const std::string&amp; id, bool&amp; ambiguous)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:10:declaration:486 -->
| <code>cred::folder_reference_label</code> | declaration | 11–11 | <code>folder_reference_label(const FolderLoad&amp; source,const std::string&amp; identity,const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:11:declaration:578 -->
| <code>cred::query_folder_rows</code> | declaration | 18–18 | <code>query_folder_rows(const FolderFile&amp; file, const FolderQuery&amp; query = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:18:declaration:869 -->
| <code>cred::folder_search_text</code> | declaration | 19–19 | <code>folder_search_text(const FolderFile&amp; file, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:19:declaration:955 -->
| <code>cred::workspace_seed_rows</code> | declaration | 21–21 | <code>workspace_seed_rows(const FolderLoad&amp; load,const std::string&amp; identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:21:declaration:1170 -->
| <code>cred::find_unique_row</code> | definition | 26–35 | <code>const FolderRow* find_unique_row(const FolderFile* file, bool&amp; ambiguous, Matches matches)</code> |<!-- symbol:src/pipeline/L2-Common/L2_1-SnapshotQuery.h:26:definition:1484 -->

## src/pipeline/L2-Common/L2_2-AppContext.cpp

[源文件](src/pipeline/L2-Common/L2_2-AppContext.cpp) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::AppContext::AppContext</code> | definition | 13–16 | <code>AppContext::AppContext(std::filesystem::path startup_folder, std::filesystem::path proxy_config) : startup_folder(std::move(startup_folder)), proxy_config(std::move(proxy_config))</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.cpp:13:definition:398 -->
| <code>cred::AppContext::audit_dir</code> | definition | 18–20 | <code>std::filesystem::path AppContext::audit_dir() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.cpp:18:definition:615 -->
| <code>cred::AppContext::log_path</code> | definition | 23–25 | <code>std::filesystem::path AppContext::log_path() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.cpp:23:definition:816 -->

## src/pipeline/L2-Common/L2_2-AppContext.h

[源文件](src/pipeline/L2-Common/L2_2-AppContext.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::AppContext::AppContext</code> | definition | 17–17 | <code>AppContext() = default;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.h:17:definition:543 -->
| <code>cred::AppContext::AppContext</code> | declaration | 18–19 | <code>AppContext(std::filesystem::path startup_folder, std::filesystem::path proxy_config = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.h:18:declaration:571 -->
| <code>cred::AppContext::audit_dir</code> | declaration | 22–22 | <code>audit_dir() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.h:22:declaration:815 -->
| <code>cred::AppContext::log_path</code> | declaration | 23–23 | <code>log_path() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-AppContext.h:23:declaration:860 -->

## src/pipeline/L2-Common/L2_2-ChildEnvironment.h

[源文件](src/pipeline/L2-Common/L2_2-ChildEnvironment.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ChildEnvironment::Less::operator()</code> | definition | 11–13 | <code>bool operator()(const std::wstring&amp; a,const std::wstring&amp; b) const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:11:definition:296 -->
| <code>cred::ChildEnvironment::Wipe</code> | definition | 17–17 | <code>static void Wipe(std::wstring&amp; value) noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:17:definition:608 -->
| <code>cred::ChildEnvironment::Rebuild</code> | definition | 18–24 | <code>void Rebuild()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:18:definition:740 -->
| <code>cred::ChildEnvironment::Validate</code> | definition | 25–27 | <code>static void Validate(const std::wstring&amp; name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:25:definition:1183 -->
| <code>cred::ChildEnvironment::ChildEnvironment</code> | definition | 29–36 | <code>ChildEnvironment()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:29:definition:1378 -->
| <code>cred::ChildEnvironment::entry</code> | declaration | 32–32 | <code>entry(p)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:32:declaration:1574 -->
| <code>cred::ChildEnvironment::~ChildEnvironment</code> | definition | 37–37 | <code>~ChildEnvironment() noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:37:definition:1927 -->
| <code>cred::ChildEnvironment::ChildEnvironment</code> | definition | 38–38 | <code>ChildEnvironment(const ChildEnvironment&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:38:definition:2085 -->
| <code>cred::ChildEnvironment::operator=</code> | definition | 39–39 | <code>ChildEnvironment&amp; operator=(const ChildEnvironment&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:39:definition:2139 -->
| <code>cred::ChildEnvironment::ChildEnvironment</code> | definition | 40–40 | <code>ChildEnvironment(ChildEnvironment&amp;&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:40:definition:2204 -->
| <code>cred::ChildEnvironment::operator=</code> | definition | 41–41 | <code>ChildEnvironment&amp; operator=(ChildEnvironment&amp;&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:41:definition:2253 -->
| <code>cred::ChildEnvironment::Set</code> | definition | 42–45 | <code>void Set(const std::wstring&amp; name,const std::wstring&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:42:definition:2313 -->
| <code>cred::ChildEnvironment::Erase</code> | definition | 46–46 | <code>void Erase(const std::wstring&amp; name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:46:definition:2580 -->
| <code>cred::ChildEnvironment::data</code> | definition | 47–47 | <code>const wchar_t* data() const noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-ChildEnvironment.h:47:definition:2752 -->

## src/pipeline/L2-Common/L2_2-CliSupport.cpp

[源文件](src/pipeline/L2-Common/L2_2-CliSupport.cpp) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::parse_integer_option</code> | definition | 12–28 | <code>bool parse_integer_option(const CliOptions&amp; options, const char* name, int&amp; value, int minimum, int maximum, const char* range_error, const char* parse_error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.cpp:12:definition:460 -->
| <code>cred::read_json_object_file</code> | definition | 30–53 | <code>bool read_json_object_file(const std::string&amp; path, nlohmann::json&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.cpp:30:definition:1296 -->
| <code>cred::in</code> | declaration | 32–32 | <code>in(std::filesystem::u8path(path), std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.cpp:32:declaration:1436 -->

## src/pipeline/L2-Common/L2_2-CliSupport.h

[源文件](src/pipeline/L2-Common/L2_2-CliSupport.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::CliOptions::has_flag</code> | definition | 21–23 | <code>bool has_flag(const std::string&amp; name) const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.h:21:definition:844 -->
| <code>cred::CliOptions::value</code> | definition | 24–28 | <code>std::string value(const std::string&amp; name, const std::string&amp; fallback = &quot;&quot;) const</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.h:24:definition:949 -->
| <code>cred::parse_integer_option</code> | declaration | 35–37 | <code>parse_integer_option(const CliOptions&amp; options, const char* name, int&amp; value, int minimum, int maximum, const char* range_error, const char* parse_error = nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.h:35:declaration:1499 -->
| <code>cred::read_json_object_file</code> | declaration | 40–41 | <code>read_json_object_file(const std::string&amp; path, nlohmann::json&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-CliSupport.h:40:declaration:1911 -->

## src/pipeline/L2-Common/L2_2-Log.cpp

[源文件](src/pipeline/L2-Common/L2_2-Log.cpp) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::IsUtf8Continuation</code> | definition | 39–41 | <code>bool IsUtf8Continuation(unsigned char c)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:39:definition:1118 -->
| <code>cred::&lt;anonymous-namespace&gt;::TruncateUtf8</code> | definition | 44–53 | <code>std::string TruncateUtf8(std::string text, std::size_t max_bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:44:definition:1311 -->
| <code>cred::&lt;anonymous-namespace&gt;::SanitizeText</code> | definition | 55–67 | <code>std::string SanitizeText(std::string_view value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:55:definition:1616 -->
| <code>cred::&lt;anonymous-namespace&gt;::SanitizeName</code> | definition | 69–86 | <code>std::string SanitizeName(std::string_view value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:69:definition:2088 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsReservedKey</code> | definition | 88–90 | <code>bool IsReservedKey(const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:88:definition:2732 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsSecretKey</code> | definition | 93–102 | <code>bool IsSecretKey(const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:93:definition:2955 -->
| <code>cred::&lt;anonymous-namespace&gt;::OpenLocked</code> | definition | 104–118 | <code>bool OpenLocked(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:104:definition:3364 -->
| <code>cred::&lt;anonymous-namespace&gt;::MaybeRotateLocked</code> | definition | 120–130 | <code>void MaybeRotateLocked()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:120:definition:3816 -->
| <code>cred::LogLevelName</code> | definition | 134–142 | <code>const char* LogLevelName(LogLevel level) noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:134:definition:4196 -->
| <code>cred::DefaultLogPath</code> | definition | 144–146 | <code>std::filesystem::path DefaultLogPath()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:144:definition:4464 -->
| <code>cred::InitLog</code> | definition | 148–157 | <code>bool InitLog(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:148:definition:4556 -->
| <code>cred::lock</code> | declaration | 149–149 | <code>lock(g_mutex)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:149:declaration:4638 -->
| <code>cred::ShutdownLog</code> | definition | 159–164 | <code>void ShutdownLog()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:159:definition:4831 -->
| <code>cred::lock</code> | declaration | 160–160 | <code>lock(g_mutex)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:160:declaration:4884 -->
| <code>cred::LogEnabled</code> | definition | 166–169 | <code>bool LogEnabled()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:166:definition:4964 -->
| <code>cred::lock</code> | declaration | 167–167 | <code>lock(g_mutex)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:167:declaration:5016 -->
| <code>cred::&lt;anonymous-namespace&gt;::LogWriteVector</code> | definition | 174–216 | <code>void LogWriteVector(LogLevel level, std::string_view event, const std::vector&lt;LogField&gt;&amp; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:174:definition:5305 -->
| <code>cred::&lt;anonymous-namespace&gt;::lock</code> | declaration | 176–176 | <code>lock(g_mutex)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:176:declaration:5456 -->
| <code>cred::LogWrite</code> | definition | 219–226 | <code>void LogWrite(LogLevel level, std::string_view event, std::initializer_list&lt;LogField&gt; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:219:definition:6774 -->
| <code>cred::LogWrite</code> | definition | 228–231 | <code>void LogWrite(LogLevel level, std::string_view event, const std::vector&lt;LogField&gt;&amp; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:228:definition:7043 -->
| <code>cred::ScopedLogTimer::ScopedLogTimer</code> | definition | 233–234 | <code>ScopedLogTimer::ScopedLogTimer(std::string event, LogLevel level) : event_(std::move(event)), level_(level), started_(std::chrono::steady_clock::now())</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:233:definition:7218 -->
| <code>cred::ScopedLogTimer::~ScopedLogTimer</code> | definition | 237–250 | <code>ScopedLogTimer::~ScopedLogTimer() noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:237:definition:7473 -->
| <code>cred::ScopedLogTimer::Field</code> | definition | 252–254 | <code>void ScopedLogTimer::Field(std::string key, std::string value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:252:definition:8128 -->
| <code>cred::ScopedLogTimer::Result</code> | definition | 256–256 | <code>void ScopedLogTimer::Result(std::string value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.cpp:256:definition:8280 -->

## src/pipeline/L2-Common/L2_2-Log.h

[源文件](src/pipeline/L2-Common/L2_2-Log.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::LogLevelName</code> | declaration | 20–20 | <code>LogLevelName(LogLevel level) noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:20:declaration:593 -->
| <code>cred::InitLog</code> | declaration | 30–30 | <code>InitLog(const std::filesystem::path&amp; path = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:30:declaration:1031 -->
| <code>cred::ShutdownLog</code> | declaration | 31–31 | <code>ShutdownLog()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:31:declaration:1085 -->
| <code>cred::LogEnabled</code> | declaration | 32–32 | <code>LogEnabled()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:32:declaration:1105 -->
| <code>cred::DefaultLogPath</code> | declaration | 33–33 | <code>DefaultLogPath()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:33:declaration:1141 -->
| <code>cred::LogWrite</code> | declaration | 37–38 | <code>LogWrite(LogLevel level, std::string_view event, std::initializer_list&lt;LogField&gt; fields = {})</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:37:declaration:1398 -->
| <code>cred::LogWrite</code> | declaration | 39–40 | <code>LogWrite(LogLevel level, std::string_view event, const std::vector&lt;LogField&gt;&amp; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:39:declaration:1512 -->
| <code>cred::ScopedLogTimer::ScopedLogTimer</code> | declaration | 46–46 | <code>ScopedLogTimer(std::string event, LogLevel level = LogLevel::Info)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:46:declaration:1909 -->
| <code>cred::ScopedLogTimer::~ScopedLogTimer</code> | declaration | 47–47 | <code>~ScopedLogTimer() noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:47:declaration:1981 -->
| <code>cred::ScopedLogTimer::ScopedLogTimer</code> | definition | 48–48 | <code>ScopedLogTimer(const ScopedLogTimer&amp;) = delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:48:definition:2013 -->
| <code>cred::ScopedLogTimer::operator=</code> | definition | 49–49 | <code>ScopedLogTimer&amp; operator=(const ScopedLogTimer&amp;) = delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:49:definition:2065 -->
| <code>cred::ScopedLogTimer::Field</code> | declaration | 50–50 | <code>Field(std::string key, std::string value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:50:declaration:2133 -->
| <code>cred::ScopedLogTimer::Result</code> | declaration | 51–51 | <code>Result(std::string value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Log.h:51:declaration:2185 -->

## src/pipeline/L2-Common/L2_2-pch_core.h

[源文件](src/pipeline/L2-Common/L2_2-pch_core.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/L2_2-pch_ui.h

[源文件](src/pipeline/L2-Common/L2_2-pch_ui.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/L2_2-Platform.cpp

[源文件](src/pipeline/L2-Common/L2_2-Platform.cpp) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::path_exists_without_reparse</code> | definition | 26–29 | <code>bool path_exists_without_reparse(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:26:definition:712 -->
| <code>cred::quote_process_argument</code> | definition | 30–41 | <code>std::wstring quote_process_argument(const std::wstring&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:30:definition:944 -->
| <code>cred::&lt;anonymous-namespace&gt;::get_env_utf8</code> | definition | 45–51 | <code>std::string get_env_utf8(const wchar_t* name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:45:definition:1467 -->
| <code>cred::utf8_to_wide</code> | definition | 55–62 | <code>std::wstring utf8_to_wide(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:55:definition:1833 -->
| <code>cred::wide_to_utf8</code> | definition | 64–75 | <code>std::string wide_to_utf8(const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:64:definition:2209 -->
| <code>cred::read_machine_alias</code> | definition | 77–84 | <code>std::string read_machine_alias(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:77:definition:2730 -->
| <code>cred::in</code> | declaration | 78–78 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:78:declaration:2816 -->
| <code>cred::current_machine</code> | definition | 86–96 | <code>std::string current_machine()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:86:definition:3039 -->
| <code>cred::expand_home</code> | definition | 98–105 | <code>std::filesystem::path expand_home(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:98:definition:3497 -->
| <code>cred::config_path</code> | definition | 109–114 | <code>std::filesystem::path config_path(const std::filesystem::path&amp; file,const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:109:definition:4094 -->
| <code>cred::portable_path</code> | definition | 115–119 | <code>std::string portable_path(const std::filesystem::path&amp; directory,const std::filesystem::path&amp; target)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:115:definition:4481 -->
| <code>cred::executable_directory</code> | definition | 120–124 | <code>std::filesystem::path executable_directory()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:120:definition:4842 -->
| <code>cred::runtime_resource</code> | definition | 125–131 | <code>std::filesystem::path runtime_resource(const std::filesystem::path&amp; relative)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:125:definition:5109 -->
| <code>cred::cred_keys_dir</code> | definition | 133–137 | <code>std::filesystem::path cred_keys_dir()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:133:definition:5662 -->
| <code>cred::read_audit_directory</code> | definition | 139–148 | <code>static std::filesystem::path read_audit_directory(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:139:definition:5868 -->
| <code>cred::in</code> | declaration | 140–140 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:140:declaration:5973 -->
| <code>cred::cred_audit_dir</code> | definition | 150–157 | <code>std::filesystem::path cred_audit_dir()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:150:definition:6244 -->
| <code>cred::ScopedSecretWipe::~ScopedSecretWipe</code> | definition | 159–161 | <code>ScopedSecretWipe::~ScopedSecretWipe() noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:159:definition:6609 -->
| <code>cred::&lt;anonymous-namespace&gt;::CaptureLine</code> | definition | 164–192 | <code>CapturedCommand CaptureLine(std::wstring line)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:164:definition:6743 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 168–168 | <code>[&amp;](CaptureStatus status)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:168:lambda:6938 -->
| <code>cred::capture_command</code> | definition | 195–197 | <code>CapturedCommand capture_command(const std::string&amp; command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:195:definition:8539 -->
| <code>cred::capture_process</code> | definition | 199–209 | <code>CapturedCommand capture_process(const std::vector&lt;std::string&gt;&amp; arguments)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:199:definition:8666 -->
| <code>cred::run_command_capture</code> | definition | 211–214 | <code>bool run_command_capture(const std::string&amp; command,std::string&amp; output,int&amp; exit_code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:211:definition:9188 -->
| <code>cred::should_clear_clipboard</code> | definition | 216–218 | <code>bool should_clear_clipboard(unsigned long current, unsigned long expected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:216:definition:9434 -->
| <code>cred::clipboard_write_text</code> | definition | 220–286 | <code>bool clipboard_write_text(const std::string&amp; utf8, unsigned long&amp; sequence, std::string&amp; error, void* owner)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:220:definition:9563 -->
| <code>cred::clipboard_sequence</code> | definition | 288–290 | <code>unsigned long clipboard_sequence()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:288:definition:11895 -->
| <code>cred::clipboard_clear_if_sequence</code> | definition | 292–302 | <code>bool clipboard_clear_if_sequence(unsigned long expected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.cpp:292:definition:11976 -->

## src/pipeline/L2-Common/L2_2-Platform.h

[源文件](src/pipeline/L2-Common/L2_2-Platform.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::utf8_to_wide</code> | declaration | 16–16 | <code>utf8_to_wide(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:16:declaration:637 -->
| <code>cred::wide_to_utf8</code> | declaration | 17–17 | <code>wide_to_utf8(const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:17:declaration:688 -->
| <code>cred::quote_process_argument</code> | declaration | 19–19 | <code>quote_process_argument(const std::wstring&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:19:declaration:857 -->
| <code>cred::path_exists_without_reparse</code> | declaration | 21–21 | <code>path_exists_without_reparse(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:21:declaration:1042 -->
| <code>cred::read_machine_alias</code> | declaration | 25–25 | <code>read_machine_alias(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:25:declaration:1331 -->
| <code>cred::current_machine</code> | declaration | 26–26 | <code>current_machine()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:26:declaration:1398 -->
| <code>cred::expand_home</code> | declaration | 28–28 | <code>expand_home(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:28:declaration:1521 -->
| <code>cred::config_path</code> | declaration | 31–31 | <code>config_path(const std::filesystem::path&amp; file,const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:31:declaration:1776 -->
| <code>cred::portable_path</code> | declaration | 33–33 | <code>portable_path(const std::filesystem::path&amp; directory,const std::filesystem::path&amp; target)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:33:declaration:1975 -->
| <code>cred::executable_directory</code> | declaration | 34–34 | <code>executable_directory()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:34:declaration:2088 -->
| <code>cred::runtime_resource</code> | declaration | 36–36 | <code>runtime_resource(const std::filesystem::path&amp; relative)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:36:declaration:2230 -->
| <code>cred::cred_keys_dir</code> | declaration | 38–38 | <code>cred_keys_dir()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:38:declaration:2374 -->
| <code>cred::cred_audit_dir</code> | declaration | 40–40 | <code>cred_audit_dir()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:40:declaration:2494 -->
| <code>cred::capture_command</code> | declaration | 50–50 | <code>capture_command(const std::string&amp; command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:50:declaration:2926 -->
| <code>cred::capture_process</code> | declaration | 52–52 | <code>capture_process(const std::vector&lt;std::string&gt;&amp; arguments)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:52:declaration:3084 -->
| <code>cred::run_command_capture</code> | declaration | 56–57 | <code>run_command_capture(const std::string&amp; command, std::string&amp; output, int&amp; exit_code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:56:declaration:3470 -->
| <code>cred::clipboard_write_text</code> | declaration | 61–62 | <code>clipboard_write_text(const std::string&amp; utf8, unsigned long&amp; sequence, std::string&amp; error, void* owner = nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:61:declaration:3843 -->
| <code>cred::clipboard_sequence</code> | declaration | 63–63 | <code>clipboard_sequence()</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:63:declaration:3998 -->
| <code>cred::clipboard_clear_if_sequence</code> | declaration | 65–65 | <code>clipboard_clear_if_sequence(unsigned long expected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:65:declaration:4149 -->
| <code>cred::should_clear_clipboard</code> | declaration | 66–66 | <code>should_clear_clipboard(unsigned long current, unsigned long expected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-Platform.h:66:declaration:4207 -->

## src/pipeline/L2-Common/L2_2-SecretWipe.h

[源文件](src/pipeline/L2-Common/L2_2-SecretWipe.h) · F11 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ScopedSecretWipe::ScopedSecretWipe</code> | definition | 9–9 | <code>explicit ScopedSecretWipe(std::string&amp; value) noexcept : value_(value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-SecretWipe.h:9:definition:338 -->
| <code>cred::ScopedSecretWipe::~ScopedSecretWipe</code> | declaration | 10–10 | <code>~ScopedSecretWipe() noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-SecretWipe.h:10:declaration:416 -->
| <code>cred::ScopedSecretWipe::ScopedSecretWipe</code> | definition | 11–11 | <code>ScopedSecretWipe(const ScopedSecretWipe&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-SecretWipe.h:11:definition:450 -->
| <code>cred::ScopedSecretWipe::operator=</code> | definition | 12–12 | <code>ScopedSecretWipe&amp; operator=(const ScopedSecretWipe&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-SecretWipe.h:12:definition:504 -->
| <code>cred::ScopedSecretWipe::ScopedSecretWipe</code> | definition | 13–13 | <code>ScopedSecretWipe(ScopedSecretWipe&amp;&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-SecretWipe.h:13:definition:569 -->
| <code>cred::ScopedSecretWipe::operator=</code> | definition | 14–14 | <code>ScopedSecretWipe&amp; operator=(ScopedSecretWipe&amp;&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_2-SecretWipe.h:14:definition:618 -->

## src/pipeline/L2-Common/L2_3-AppActions.cpp

[源文件](src/pipeline/L2-Common/L2_3-AppActions.cpp) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::AppFeature::Contract</code> | definition | 10–10 | <code>const WorkspaceContract&amp; AppFeature::Contract() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:10:definition:402 -->
| <code>cred::ui::AppFeatures</code> | definition | 12–31 | <code>const std::vector&lt;AppFeature&gt;&amp; AppFeatures()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:12:definition:645 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 13–29 | <code>[]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:13:lambda:723 -->
| <code>cred::ui::FeatureForPage</code> | definition | 32–35 | <code>const AppFeature&amp; FeatureForPage(int page)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:32:definition:1839 -->
| <code>cred::ui::FeatureForCommand</code> | definition | 36–39 | <code>const AppFeature* FeatureForCommand(int command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:36:definition:2022 -->
| <code>cred::ui::CreateAppActions</code> | definition | 40–45 | <code>void CreateAppActions(HWND parent,bool sidebar)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:40:definition:2182 -->
| <code>cred::ui::ForwardAppAction</code> | definition | 47–50 | <code>bool ForwardAppAction(HWND view,WPARAM command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.cpp:47:definition:2606 -->

## src/pipeline/L2-Common/L2_3-AppActions.h

[源文件](src/pipeline/L2-Common/L2_3-AppActions.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::AppFeature::Contract</code> | declaration | 13–13 | <code>Contract() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.h:13:declaration:502 -->
| <code>cred::ui::AppFeatures</code> | declaration | 15–15 | <code>AppFeatures()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.h:15:declaration:554 -->
| <code>cred::ui::FeatureForPage</code> | declaration | 16–16 | <code>FeatureForPage(int page)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.h:16:declaration:587 -->
| <code>cred::ui::FeatureForCommand</code> | declaration | 17–17 | <code>FeatureForCommand(int command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.h:17:declaration:631 -->
| <code>cred::ui::CreateAppActions</code> | declaration | 18–18 | <code>CreateAppActions(HWND parent, bool sidebar = false)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.h:18:declaration:668 -->
| <code>cred::ui::ForwardAppAction</code> | declaration | 19–19 | <code>ForwardAppAction(HWND view, WPARAM command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppActions.h:19:declaration:726 -->

## src/pipeline/L2-Common/L2_3-AppCommands.h

[源文件](src/pipeline/L2-Common/L2_3-AppCommands.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/L2_3-AppIcon.cpp

[源文件](src/pipeline/L2-Common/L2_3-AppIcon.cpp) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::SharedIcon</code> | definition | 10–12 | <code>HICON SharedIcon(int resource,int size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:10:definition:326 -->
| <code>cred::ui::ProxyIcon</code> | definition | 14–14 | <code>HICON ProxyIcon(int size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:14:definition:505 -->
| <code>cred::ui::AppIcon</code> | definition | 15–15 | <code>HICON AppIcon(int size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:15:definition:579 -->
| <code>cred::ui::SetAppIcons</code> | definition | 17–20 | <code>void SetAppIcons(WNDCLASSEXW&amp; wc)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:17:definition:646 -->
| <code>cred::ui::DrawAppIcon</code> | definition | 23–35 | <code>void DrawAppIcon(HDC dc, RECT rect)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:23:definition:919 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 25–25 | <code>[&amp;](int value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:25:lambda:1065 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 26–26 | <code>[&amp;](int value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.cpp:26:lambda:1158 -->

## src/pipeline/L2-Common/L2_3-AppIcon.h

[源文件](src/pipeline/L2-Common/L2_3-AppIcon.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::AppIcon</code> | declaration | 9–9 | <code>AppIcon(int size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.h:9:declaration:339 -->
| <code>cred::ui::ProxyIcon</code> | declaration | 10–10 | <code>ProxyIcon(int size)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.h:10:declaration:364 -->
| <code>cred::ui::SetAppIcons</code> | declaration | 11–11 | <code>SetAppIcons(WNDCLASSEXW&amp; window_class)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.h:11:declaration:390 -->
| <code>cred::ui::DrawAppIcon</code> | declaration | 12–12 | <code>DrawAppIcon(HDC dc, RECT rect)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AppIcon.h:12:declaration:435 -->

## src/pipeline/L2-Common/L2_3-AuditDialog.cpp

[源文件](src/pipeline/L2-Common/L2_3-AuditDialog.cpp) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Refresh</code> | definition | 25–40 | <code>void Refresh(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:25:definition:1184 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 36–36 | <code>[paths,filters,page]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:36:lambda:2159 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Poll</code> | definition | 42–60 | <code>void Poll(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:42:definition:2532 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ExportPage</code> | definition | 62–74 | <code>void ExportPage(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:62:definition:4494 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 75–84 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:75:definition:5897 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 85–135 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:85:definition:6723 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 86–86 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:86:declaration:6817 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 105–107 | <code>[state](cred::ChangeKind kind)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:105:lambda:9273 -->
| <code>cred::ui::ShowRequestAuditDialog</code> | definition | 137–141 | <code>void ShowRequestAuditDialog(HWND owner,const std::filesystem::path&amp; path,const std::string&amp; filter)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.cpp:137:definition:10782 -->

## src/pipeline/L2-Common/L2_3-AuditDialog.h

[源文件](src/pipeline/L2-Common/L2_3-AuditDialog.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowRequestAuditDialog</code> | declaration | 8–8 | <code>ShowRequestAuditDialog(HWND owner,const std::filesystem::path&amp; path={},const std::string&amp; filter={})</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-AuditDialog.h:8:declaration:288 -->

## src/pipeline/L2-Common/L2_3-FieldDialog.cpp

[源文件](src/pipeline/L2-Common/L2_3-FieldDialog.cpp) · F13 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Operation</code> | definition | 61–66 | <code>bool Operation(const FieldDialogState&amp; state,const char* name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:61:definition:2335 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutFieldDialog</code> | declaration | 68–68 | <code>LayoutFieldDialog(HWND hwnd, FieldDialogState* state,bool measure=true)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:68:declaration:2641 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BuildFields</code> | declaration | 69–69 | <code>BuildFields(HWND hwnd,FieldDialogState* state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:69:declaration:2719 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RefreshGroups</code> | definition | 72–88 | <code>void RefreshGroups(HWND hwnd,FieldDialogState* state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:72:definition:2812 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReadDraft</code> | declaration | 97–97 | <code>ReadDraft(HWND hwnd,FieldDialogState* state,nlohmann::json&amp; result,bool feedback=true)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:97:declaration:4075 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::StepContains</code> | definition | 98–101 | <code>bool StepContains(const FieldDialogStep&amp; step,const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:98:definition:4163 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CanRemoveField</code> | definition | 102–115 | <code>bool CanRemoveField(const FieldDialogState&amp; state,const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:102:definition:4432 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 103–108 | <code>[&amp;](const std::string&amp; field_key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:103:lambda:4538 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AddCustomField</code> | definition | 117–139 | <code>bool AddCustomField(HWND owner,FieldDialogState* state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:117:definition:5382 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 125–134 | <code>[&amp;](const auto&amp; candidate)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:125:lambda:6251 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 128–128 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:128:lambda:6525 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutFieldDialog</code> | definition | 143–250 | <code>void LayoutFieldDialog(HWND hwnd, FieldDialogState* state,bool measure)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:143:definition:8022 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 180–180 | <code>[&amp;](const auto&amp; f)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:180:lambda:10319 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::layout</code> | declaration | 196–196 | <code>layout(hwnd)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:196:declaration:11505 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ScrollFieldDialog</code> | definition | 252–263 | <code>void ScrollFieldDialog(HWND hwnd, FieldDialogState* state, int position)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:252:definition:15972 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::FieldTabProc</code> | definition | 265–306 | <code>LRESULT CALLBACK FieldTabProc(HWND control,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:265:definition:16535 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 266–266 | <code>dpi(control,msg)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:266:declaration:16667 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 272–272 | <code>[&amp;](HWND item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:272:lambda:17004 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 277–277 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:277:lambda:17614 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 290–290 | <code>[&amp;](const auto&amp; item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:290:lambda:18673 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReadDraft</code> | definition | 309–332 | <code>bool ReadDraft(HWND hwnd,FieldDialogState* state,nlohmann::json&amp; result,bool feedback)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:309:definition:19688 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::StepError</code> | definition | 334–347 | <code>std::wstring StepError(const FieldDialogState&amp; state,size_t index,const nlohmann::json&amp; draft)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:334:definition:21086 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetStepDescription</code> | definition | 349–352 | <code>void SetStepDescription(FieldDialogState&amp; state,const nlohmann::json&amp; draft)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:349:definition:21766 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowStep</code> | definition | 354–368 | <code>void ShowStep(HWND hwnd,FieldDialogState&amp; state,size_t index)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:354:definition:21992 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ValidGuide</code> | definition | 370–381 | <code>bool ValidGuide(const FieldDialogGuide&amp; guide,const std::vector&lt;ContractField&gt;&amp; fields)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:370:definition:22872 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BuildFields</code> | definition | 384–426 | <code>void BuildFields(HWND hwnd,FieldDialogState* state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:384:definition:23532 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::FieldProc</code> | definition | 428–692 | <code>LRESULT CALLBACK FieldProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:428:definition:29400 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 430–430 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:430:declaration:29538 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 558–558 | <code>[&amp;](const auto&amp; existing)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:558:lambda:38004 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 596–596 | <code>[&amp;](int n)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:596:lambda:41676 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 608–608 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:608:lambda:43214 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 610–610 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:610:lambda:43441 -->
| <code>cred::ui::ShowFieldDialog</code> | definition | 699–726 | <code>bool ShowFieldDialog(HWND owner,const std::wstring&amp; title,std::vector&lt;ContractField&gt; fields, const nlohmann::json* current,nlohmann::json&amp; result,const EditorSave&amp; save,const FieldGenerator&amp; generate,const cred::FileContract* layout,const cred::FolderLoad* source,bool confirm_dirty_close,bool prompt_on_close_even_clean,const FieldDialogGuide* guide)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.cpp:699:definition:47735 -->

## src/pipeline/L2-Common/L2_3-FieldDialog.h

[源文件](src/pipeline/L2-Common/L2_3-FieldDialog.h) · F13 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowFieldDialog</code> | declaration | 26–28 | <code>ShowFieldDialog(HWND owner,const std::wstring&amp; title,std::vector&lt;ContractField&gt; fields, const nlohmann::json* current,nlohmann::json&amp; result,const EditorSave&amp; save,const FieldGenerator&amp; generate={},const cred::FileContract* layout=nullptr,const cred::FolderLoad* source=nullptr, bool confirm_dirty_close=false,bool prompt_on_close_even_clean=false,const FieldDialogGuide* guide=nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FieldDialog.h:26:declaration:1569 -->

## src/pipeline/L2-Common/L2_3-FolderDialogs.h

[源文件](src/pipeline/L2-Common/L2_3-FolderDialogs.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowRecordDialog</code> | declaration | 22–23 | <code>ShowRecordDialog(HWND owner,const cred::FolderFile&amp; file,const cred::FileContract&amp; contract, const nlohmann::json* current,nlohmann::json&amp; result,const EditorSave&amp; save,const std::string&amp; workspace=&quot;credential_management&quot;)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:22:declaration:614 -->
| <code>cred::ui::ShowServiceApiDialog</code> | declaration | 24–24 | <code>ShowServiceApiDialog(HWND owner,const cred::FolderRow&amp; service,nlohmann::json&amp; updated,const EditorSave&amp; save)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:24:declaration:847 -->
| <code>cred::ui::ShowHistory</code> | declaration | 25–26 | <code>ShowHistory(HWND owner, const std::filesystem::path&amp; folder, const cred::FolderFile&amp; file, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:25:declaration:964 -->
| <code>cred::ui::ShowRawText</code> | declaration | 27–28 | <code>ShowRawText(HWND owner, const std::filesystem::path&amp; path, const std::string&amp; file_name)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:27:declaration:1102 -->
| <code>cred::ui::ShowSecretText</code> | declaration | 30–31 | <code>ShowSecretText(HWND owner, const std::wstring&amp; title, const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:30:declaration:1311 -->
| <code>cred::ui::ShowNetworkDialog</code> | declaration | 33–34 | <code>ShowNetworkDialog(HWND owner, const std::string&amp; owner_id, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:33:declaration:1500 -->
| <code>cred::ui::ShowAiHttpAccessDialog</code> | declaration | 40–41 | <code>ShowAiHttpAccessDialog(HWND owner,const cred::FolderLoad&amp; load,const nlohmann::json&amp; binding, std::string&amp; credential_id,const HttpBindingSave&amp; save)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderDialogs.h:40:declaration:1963 -->

## src/pipeline/L2-Common/L2_3-FolderPicker.cpp

[源文件](src/pipeline/L2-Common/L2_3-FolderPicker.cpp) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::PickWithFileDialog</code> | definition | 13–53 | <code>bool PickWithFileDialog(HWND owner, const wchar_t* title, std::filesystem::path&amp; out, bool&amp; cancelled)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderPicker.cpp:13:definition:427 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::PickWithBrowse</code> | definition | 55–68 | <code>bool PickWithBrowse(HWND owner, const wchar_t* title, std::filesystem::path&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderPicker.cpp:55:definition:1771 -->
| <code>cred::ui::PickFolder</code> | definition | 72–80 | <code>bool PickFolder(HWND owner, const wchar_t* title, std::filesystem::path&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderPicker.cpp:72:definition:2345 -->
| <code>cred::ui::PickCredentialFolder</code> | definition | 82–86 | <code>bool PickCredentialFolder(HWND owner, std::filesystem::path&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderPicker.cpp:82:definition:2743 -->

## src/pipeline/L2-Common/L2_3-FolderPicker.h

[源文件](src/pipeline/L2-Common/L2_3-FolderPicker.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PickCredentialFolder</code> | declaration | 12–12 | <code>PickCredentialFolder(HWND owner, std::filesystem::path&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderPicker.h:12:declaration:334 -->
| <code>cred::ui::PickFolder</code> | declaration | 13–14 | <code>PickFolder(HWND owner, const wchar_t* title, std::filesystem::path&amp; out)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-FolderPicker.h:13:declaration:401 -->

## src/pipeline/L2-Common/L2_3-UiControls.cpp

[源文件](src/pipeline/L2-Common/L2_3-UiControls.cpp) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::controls::ChildLayout::Damage</code> | definition | 12–14 | <code>void ChildLayout::Damage(const RECT&amp; area)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:12:definition:434 -->
| <code>cred::ui::controls::ChildLayout::Place</code> | definition | 16–35 | <code>void ChildLayout::Place(HWND child, int x, int y, int width, int height, bool visible)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:16:definition:522 -->
| <code>cred::ui::controls::ChildLayout::Hide</code> | definition | 37–43 | <code>void ChildLayout::Hide(HWND child)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:37:definition:1817 -->
| <code>cred::ui::controls::ChildLayout::Apply</code> | definition | 45–79 | <code>void ChildLayout::Apply()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:45:definition:2196 -->
| <code>cred::ui::controls::&lt;lambda&gt;</code> | lambda | 72–72 | <code>[&amp;](const auto&amp; item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:72:lambda:3913 -->
| <code>cred::ui::controls::LayoutButtons</code> | definition | 81–93 | <code>int LayoutButtons(HWND parent,const std::vector&lt;int&gt;&amp; ids,int x,int y,int width,int maximum_columns)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:81:definition:4320 -->
| <code>cred::ui::controls::Create</code> | definition | 95–104 | <code>HWND Create(HWND parent, const wchar_t* type, const std::wstring&amp; text, int id, DWORD style, DWORD extended_style)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:95:definition:5262 -->
| <code>cred::ui::controls::dpi</code> | declaration | 97–97 | <code>dpi(parent)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:97:declaration:5411 -->
| <code>cred::ui::controls::&lt;anonymous-namespace&gt;::LabelProc</code> | definition | 107–127 | <code>LRESULT CALLBACK LabelProc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:107:definition:5706 -->
| <code>cred::ui::controls::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 108–108 | <code>dpi(hwnd)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:108:declaration:5821 -->
| <code>cred::ui::controls::Label</code> | definition | 129–132 | <code>HWND Label(HWND parent, int id, const std::wstring&amp; text, DWORD style)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:129:definition:7105 -->
| <code>cred::ui::controls::Button</code> | definition | 134–139 | <code>HWND Button(HWND parent, int id, const std::wstring&amp; text, bool primary)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:134:definition:7320 -->
| <code>cred::ui::controls::DangerButton</code> | definition | 140–142 | <code>HWND DangerButton(HWND parent,int id,const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:140:definition:7556 -->
| <code>cred::ui::controls::DrawToggle</code> | definition | 144–175 | <code>bool DrawToggle(const DRAWITEMSTRUCT* item, bool on)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:144:definition:7706 -->
| <code>cred::ui::controls::SetText</code> | definition | 177–179 | <code>void SetText(HWND control, const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:177:definition:9686 -->
| <code>cred::ui::controls::ReadText</code> | definition | 181–188 | <code>std::wstring ReadText(HWND control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:181:definition:9800 -->
| <code>cred::ui::controls::SetChoices</code> | definition | 190–196 | <code>void SetChoices(HWND combo, const std::vector&lt;std::wstring&gt;&amp; labels, int selected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:190:definition:10102 -->
| <code>cred::ui::controls::AddColumn</code> | definition | 198–205 | <code>void AddColumn(HWND list, int index, int width, const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:198:definition:10422 -->
| <code>cred::ui::controls::AddRow</code> | definition | 207–219 | <code>void AddRow(HWND list, int row, const std::vector&lt;std::wstring&gt;&amp; cells)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:207:definition:10776 -->
| <code>cred::ui::controls::ClearList</code> | definition | 221–223 | <code>void ClearList(HWND list)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:221:definition:11335 -->
| <code>cred::ui::controls::RecordList</code> | definition | 225–231 | <code>HWND RecordList(HWND parent, int id, DWORD style, DWORD extended)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:225:definition:11426 -->
| <code>cred::ui::controls::SelectedRecord</code> | definition | 233–239 | <code>int SelectedRecord(HWND list)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:233:definition:11747 -->
| <code>cred::ui::controls::SelectRecord</code> | definition | 241–253 | <code>bool SelectRecord(HWND list, int identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:241:definition:12039 -->
| <code>cred::ui::controls::RenderRecordList</code> | definition | 256–270 | <code>void RenderRecordList(HWND list, const std::vector&lt;RecordListRow&gt;&amp; rows, int preferred)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:256:definition:12682 -->
| <code>cred::ui::controls::PasteSecretFromClipboard</code> | definition | 274–311 | <code>bool PasteSecretFromClipboard(HWND owner, HWND edit)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:274:definition:13549 -->
| <code>cred::ui::controls::PopupMenu</code> | definition | 313–328 | <code>UINT PopupMenu(HWND owner, HWND anchor, const std::vector&lt;MenuItem&gt;&amp; items)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.cpp:313:definition:15193 -->

## src/pipeline/L2-Common/L2_3-UiControls.h

[源文件](src/pipeline/L2-Common/L2_3-UiControls.h) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::controls::ChildLayout::ChildLayout</code> | definition | 13–13 | <code>explicit ChildLayout(HWND parent) : parent_(parent)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:13:definition:489 -->
| <code>cred::ui::controls::ChildLayout::Place</code> | declaration | 14–14 | <code>Place(HWND child, int x, int y, int width, int height, bool visible = true)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:14:declaration:553 -->
| <code>cred::ui::controls::ChildLayout::Hide</code> | declaration | 15–15 | <code>Hide(HWND child)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:15:declaration:639 -->
| <code>cred::ui::controls::ChildLayout::Damage</code> | declaration | 16–16 | <code>Damage(const RECT&amp; area)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:16:declaration:666 -->
| <code>cred::ui::controls::ChildLayout::Apply</code> | declaration | 17–17 | <code>Apply()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:17:declaration:701 -->
| <code>cred::ui::controls::Create</code> | declaration | 29–30 | <code>Create(HWND parent, const wchar_t* type, const std::wstring&amp; text, int id, DWORD style, DWORD extended_style = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:29:declaration:1172 -->
| <code>cred::ui::controls::Label</code> | declaration | 31–32 | <code>Label(HWND parent, int id, const std::wstring&amp; text = L&quot;&quot;, DWORD style = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:31:declaration:1304 -->
| <code>cred::ui::controls::Button</code> | declaration | 33–33 | <code>Button(HWND parent, int id, const std::wstring&amp; text, bool primary = false)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:33:declaration:1397 -->
| <code>cred::ui::controls::DangerButton</code> | declaration | 34–34 | <code>DangerButton(HWND parent, int id, const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:34:declaration:1479 -->
| <code>cred::ui::controls::DrawToggle</code> | declaration | 36–36 | <code>DrawToggle(const DRAWITEMSTRUCT* item, bool on)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:36:declaration:1630 -->
| <code>cred::ui::controls::SetText</code> | declaration | 38–38 | <code>SetText(HWND control, const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:38:declaration:1797 -->
| <code>cred::ui::controls::ReadText</code> | declaration | 40–40 | <code>ReadText(HWND control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:40:declaration:1977 -->
| <code>cred::ui::controls::SetChoices</code> | declaration | 42–42 | <code>SetChoices(HWND combo, const std::vector&lt;std::wstring&gt;&amp; labels, int selected = -1)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:42:declaration:2094 -->
| <code>cred::ui::controls::AddColumn</code> | declaration | 44–44 | <code>AddColumn(HWND list, int index, int width, const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:44:declaration:2299 -->
| <code>cred::ui::controls::AddRow</code> | declaration | 46–46 | <code>AddRow(HWND list, int row, const std::vector&lt;std::wstring&gt;&amp; cells)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:46:declaration:2492 -->
| <code>cred::ui::controls::ClearList</code> | declaration | 47–47 | <code>ClearList(HWND list)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:47:declaration:2565 -->
| <code>cred::ui::controls::RecordList</code> | declaration | 48–48 | <code>RecordList(HWND parent, int id, DWORD style = 0, DWORD extended = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:48:declaration:2592 -->
| <code>cred::ui::controls::RenderRecordList</code> | declaration | 52–52 | <code>RenderRecordList(HWND list, const std::vector&lt;RecordListRow&gt;&amp; rows, int preferred = -1)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:52:declaration:2963 -->
| <code>cred::ui::controls::SelectedRecord</code> | declaration | 54–54 | <code>SelectedRecord(HWND list)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:54:declaration:3167 -->
| <code>cred::ui::controls::SelectRecord</code> | declaration | 56–56 | <code>SelectRecord(HWND list, int identity)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:56:declaration:3298 -->
| <code>cred::ui::controls::LayoutButtons</code> | declaration | 58–58 | <code>LayoutButtons(HWND parent,const std::vector&lt;int&gt;&amp; ids,int x,int y,int width,int maximum_columns)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:58:declaration:3438 -->
| <code>cred::ui::controls::PasteSecretFromClipboard</code> | declaration | 60–60 | <code>PasteSecretFromClipboard(HWND owner, HWND edit)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:60:declaration:3625 -->
| <code>cred::ui::controls::PopupMenu</code> | declaration | 70–70 | <code>PopupMenu(HWND owner, HWND anchor, const std::vector&lt;MenuItem&gt;&amp; items)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiControls.h:70:declaration:3981 -->

## src/pipeline/L2-Common/L2_3-UiDialogSupport.h

[源文件](src/pipeline/L2-Common/L2_3-UiDialogSupport.h) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::dialog::W</code> | definition | 18–18 | <code>inline std::wstring W(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDialogSupport.h:18:definition:739 -->
| <code>cred::ui::dialog::JoinValues</code> | definition | 20–27 | <code>inline std::wstring JoinValues(const std::vector&lt;std::string&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDialogSupport.h:20:definition:947 -->

## src/pipeline/L2-Common/L2_3-UiDpi.cpp

[源文件](src/pipeline/L2-Common/L2_3-UiDpi.cpp) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Metric::Scale</code> | definition | 13–16 | <code>int Scale(int actual,int before,int after)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:13:definition:588 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Cleanup</code> | definition | 19–22 | <code>LRESULT CALLBACK Cleanup(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:19:definition:857 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Stored</code> | definition | 23–27 | <code>Metrics&amp; Stored(HWND window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:23:definition:1139 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshControl</code> | definition | 29–57 | <code>BOOL CALLBACK RefreshControl(HWND hwnd,LPARAM data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:29:definition:1456 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::scope</code> | declaration | 30–30 | <code>scope(hwnd)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:30:declaration:1573 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::NotifyControl</code> | definition | 58–61 | <code>BOOL CALLBACK NotifyControl(HWND hwnd,LPARAM data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:58:definition:3273 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::FinishControl</code> | definition | 62–71 | <code>BOOL CALLBACK FinishControl(HWND hwnd,LPARAM)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:62:definition:3451 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshOwned</code> | definition | 73–82 | <code>BOOL CALLBACK RefreshOwned(HWND hwnd,LPARAM data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:73:definition:4027 -->
| <code>cred::ui::theme::EnablePerMonitorDpi</code> | definition | 84–92 | <code>bool EnablePerMonitorDpi()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:84:definition:4613 -->
| <code>cred::ui::theme::DpiUpdating</code> | definition | 93–95 | <code>bool DpiUpdating(HWND window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:93:definition:5131 -->
| <code>cred::ui::theme::ClientRect</code> | definition | 96–102 | <code>void ClientRect(HWND window,RECT* rect)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:96:definition:5264 -->
| <code>cred::ui::theme::UpdateDpi</code> | definition | 105–129 | <code>void UpdateDpi(HWND window,int dpi,const RECT* suggested)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:105:definition:5906 -->
| <code>cred::ui::theme::scope</code> | declaration | 110–110 | <code>scope(window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiDpi.cpp:110:declaration:6240 -->

## src/pipeline/L2-Common/L2_3-UiFilePicker.cpp

[源文件](src/pipeline/L2-Common/L2_3-UiFilePicker.cpp) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PickDataFile</code> | definition | 9–25 | <code>bool PickDataFile(HWND owner,const wchar_t* title,std::filesystem::path&amp; path,bool save,const wchar_t* extension,const wchar_t* filter_name,const wchar_t* pattern,bool include_all)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiFilePicker.cpp:9:definition:394 -->
| <code>cred::ui::PickDataFiles</code> | definition | 27–48 | <code>bool PickDataFiles(HWND owner,const wchar_t* title,std::vector&lt;std::filesystem::path&gt;&amp; paths)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiFilePicker.cpp:27:definition:1457 -->

## src/pipeline/L2-Common/L2_3-UiFilePicker.h

[源文件](src/pipeline/L2-Common/L2_3-UiFilePicker.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PickDataFile</code> | declaration | 8–8 | <code>PickDataFile(HWND owner,const wchar_t* title,std::filesystem::path&amp; path,bool save=false,const wchar_t* extension=L&quot;json&quot;,const wchar_t* filter_name=L&quot;JSON / JSONL&quot;,const wchar_t* pattern=L&quot;*.json;*.jsonl&quot;,bool include_all=true)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiFilePicker.h:8:declaration:306 -->
| <code>cred::ui::PickDataFiles</code> | declaration | 9–9 | <code>PickDataFiles(HWND owner,const wchar_t* title,std::vector&lt;std::filesystem::path&gt;&amp; paths)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiFilePicker.h:9:declaration:541 -->

## src/pipeline/L2-Common/L2_3-UiLayers.h

[源文件](src/pipeline/L2-Common/L2_3-UiLayers.h) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PageLayer::Window</code> | definition | 14–14 | <code>HWND Window() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:14:definition:636 -->
| <code>cred::ui::PageLayer::Replace</code> | definition | 15–22 | <code>bool Replace(HWND candidate, bool preserve=false, bool show=true)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:15:definition:680 -->
| <code>cred::ui::PageLayer::Layout</code> | definition | 23–26 | <code>void Layout(HWND parent)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:23:definition:1066 -->
| <code>cred::ui::ToolLayer::ToolLayer</code> | definition | 34–37 | <code>explicit ToolLayer(HWND owner,bool embedded=false):owner_(owner),focus_(GetFocus()), enabled_(!embedded&amp;&amp;owner&amp;&amp;IsWindowEnabled(owner))</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:34:definition:1503 -->
| <code>cred::ui::ToolLayer::ToolLayer</code> | definition | 38–38 | <code>ToolLayer(const ToolLayer&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:38:definition:1707 -->
| <code>cred::ui::ToolLayer::~ToolLayer</code> | definition | 39–46 | <code>~ToolLayer()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:39:definition:1747 -->
| <code>cred::ui::ToolLayer::Attach</code> | definition | 47–47 | <code>void Attach(HWND window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:47:definition:2054 -->
| <code>cred::ui::ToolLayer::Close</code> | definition | 48–53 | <code>void Close()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:48:definition:2128 -->
| <code>cred::ui::ToolLayer::Depth</code> | definition | 54–54 | <code>static size_t Depth()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:54:definition:2332 -->
| <code>cred::ui::ToolLayer::Current</code> | definition | 55–55 | <code>static HWND Current()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLayers.h:55:definition:2384 -->

## src/pipeline/L2-Common/L2_3-UiLocale.cpp

[源文件](src/pipeline/L2-Common/L2_3-UiLocale.cpp) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::locale::&lt;anonymous-namespace&gt;::Catalog</code> | definition | 16–34 | <code>const std::map&lt;std::wstring,std::wstring&gt;&amp; Catalog()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:16:definition:545 -->
| <code>cred::ui::locale::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 17–32 | <code>[]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:17:lambda:630 -->
| <code>cred::ui::locale::&lt;anonymous-namespace&gt;::Detect</code> | definition | 35–42 | <code>Language Detect()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:35:definition:1650 -->
| <code>cred::ui::locale::Current</code> | definition | 44–44 | <code>Language Current()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:44:definition:2122 -->
| <code>cred::ui::locale::English</code> | definition | 45–45 | <code>bool English()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:45:definition:2199 -->
| <code>cred::ui::locale::Text</code> | definition | 46–46 | <code>std::wstring Text(const wchar_t* id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:46:definition:2252 -->
| <code>cred::ui::locale::Get</code> | definition | 47–51 | <code>const wchar_t* Get(const wchar_t* id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:47:definition:2306 -->
| <code>cred::ui::locale::CatalogValid</code> | definition | 52–52 | <code>bool CatalogValid()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.cpp:52:definition:2544 -->

## src/pipeline/L2-Common/L2_3-UiLocale.h

[源文件](src/pipeline/L2-Common/L2_3-UiLocale.h) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::locale::Current</code> | declaration | 9–9 | <code>Current()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.h:9:declaration:327 -->
| <code>cred::ui::locale::English</code> | declaration | 10–10 | <code>English()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.h:10:declaration:343 -->
| <code>cred::ui::locale::Text</code> | declaration | 11–11 | <code>Text(const wchar_t* id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.h:11:declaration:367 -->
| <code>cred::ui::locale::Get</code> | declaration | 14–14 | <code>Get(const wchar_t* id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.h:14:declaration:567 -->
| <code>cred::ui::locale::CatalogValid</code> | declaration | 15–15 | <code>CatalogValid()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiLocale.h:15:declaration:596 -->

## src/pipeline/L2-Common/L2_3-UiModal.cpp

[源文件](src/pipeline/L2-Common/L2_3-UiModal.cpp) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::ScrollChildren</code> | definition | 18–27 | <code>void ScrollChildren(HWND hwnd,int delta,int dx=0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:18:definition:899 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::layout</code> | declaration | 20–20 | <code>layout(hwnd)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:20:declaration:1004 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetHorizontal</code> | definition | 28–34 | <code>void SetHorizontal(HWND hwnd,ModalScroll&amp; state,int desired)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:28:definition:1443 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetScroll</code> | definition | 35–42 | <code>void SetScroll(HWND hwnd,ModalScroll&amp; state,int desired)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:35:definition:1930 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ModalStyleProc</code> | definition | 43–131 | <code>LRESULT CALLBACK ModalStyleProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:43:definition:2396 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 45–45 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:45:declaration:2554 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 54–56 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:54:lambda:3263 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 56–56 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:56:lambda:3367 -->
| <code>cred::ui::SetModalContentHeight</code> | definition | 134–134 | <code>void SetModalContentHeight(HWND window,int height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:134:definition:7438 -->
| <code>cred::ui::ConstrainModalGeometry</code> | definition | 136–142 | <code>ModalGeometry ConstrainModalGeometry(ModalGeometry geometry,const RECT&amp; work)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:136:definition:7585 -->
| <code>cred::ui::RunModal</code> | definition | 144–226 | <code>bool RunModal(HWND owner,const wchar_t* class_name,WNDPROC proc, const std::wstring&amp; title,void* parameter,const ModalOptions&amp; options)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:144:definition:8082 -->
| <code>cred::ui::owner_dpi</code> | declaration | 150–150 | <code>owner_dpi(owner)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:150:declaration:8474 -->
| <code>cred::ui::dialog_dpi</code> | declaration | 201–201 | <code>dialog_dpi(dialog)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.cpp:201:declaration:11711 -->

## src/pipeline/L2-Common/L2_3-UiModal.h

[源文件](src/pipeline/L2-Common/L2_3-UiModal.h) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::SetModalContentHeight</code> | declaration | 12–12 | <code>SetModalContentHeight(HWND window,int height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.h:12:declaration:613 -->
| <code>cred::ui::ConstrainModalGeometry</code> | declaration | 24–24 | <code>ConstrainModalGeometry(ModalGeometry geometry,const RECT&amp; work)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.h:24:declaration:1056 -->
| <code>cred::ui::RunModal</code> | declaration | 25–26 | <code>RunModal(HWND owner,const wchar_t* class_name,WNDPROC proc, const std::wstring&amp; title,void* parameter,const ModalOptions&amp; options)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiModal.h:25:declaration:1126 -->

## src/pipeline/L2-Common/L2_3-UiReadTask.h

[源文件](src/pipeline/L2-Common/L2_3-UiReadTask.h) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ReadWorkers::Instance</code> | definition | 20–20 | <code>static ReadWorkers&amp; Instance()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:20:definition:693 -->
| <code>cred::ui::ReadWorkers::Lease::Lease</code> | definition | 24–24 | <code>explicit Lease(ReadWorkers* owner) noexcept : owner_(owner)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:24:definition:858 -->
| <code>cred::ui::ReadWorkers::Lease::Lease</code> | definition | 26–26 | <code>Lease(Lease&amp;&amp; other) noexcept : owner_(std::exchange(other.owner_,nullptr))</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:26:definition:941 -->
| <code>cred::ui::ReadWorkers::Lease::operator=</code> | definition | 27–27 | <code>Lease&amp; operator=(Lease&amp;&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:27:definition:1028 -->
| <code>cred::ui::ReadWorkers::Lease::Lease</code> | definition | 28–28 | <code>Lease(const Lease&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:28:definition:1070 -->
| <code>cred::ui::ReadWorkers::Lease::operator=</code> | definition | 29–29 | <code>Lease&amp; operator=(const Lease&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:29:definition:1106 -->
| <code>cred::ui::ReadWorkers::Lease::~Lease</code> | definition | 30–30 | <code>~Lease() noexcept</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:30:definition:1153 -->
| <code>cred::ui::ReadWorkers::Acquire</code> | definition | 32–36 | <code>std::optional&lt;Lease&gt; Acquire()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:32:definition:1209 -->
| <code>cred::ui::ReadWorkers::lock</code> | declaration | 33–33 | <code>lock(mutex_)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:33:declaration:1278 -->
| <code>cred::ui::ReadWorkers::End</code> | definition | 38–40 | <code>void End()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:38:definition:1380 -->
| <code>cred::ui::ReadWorkers::lock</code> | declaration | 39–39 | <code>lock(mutex_)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:39:declaration:1429 -->
| <code>cred::ui::ReadWorkers::Drain</code> | definition | 43–45 | <code>void Drain()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:43:definition:1620 -->
| <code>cred::ui::ReadWorkers::lock</code> | declaration | 44–44 | <code>lock(mutex_)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:44:declaration:1672 -->
| <code>cred::ui::ReadWorkers::&lt;lambda&gt;</code> | lambda | 44–44 | <code>[this]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:44:lambda:1701 -->
| <code>cred::ui::ReadWorkers::~ReadWorkers</code> | definition | 48–48 | <code>~ReadWorkers()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:48:definition:1876 -->
| <code>cred::ui::ReadTask::ReadTask</code> | definition | 63–63 | <code>ReadTask()=default;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:63:definition:2564 -->
| <code>cred::ui::ReadTask::ReadTask</code> | definition | 64–64 | <code>ReadTask(const ReadTask&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:64:definition:2588 -->
| <code>cred::ui::ReadTask::operator=</code> | definition | 65–65 | <code>ReadTask&amp; operator=(const ReadTask&amp;)=delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:65:definition:2626 -->
| <code>cred::ui::ReadTask::~ReadTask</code> | definition | 66–66 | <code>~ReadTask()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:66:definition:2675 -->
| <code>cred::ui::ReadTask::Busy</code> | definition | 68–68 | <code>bool Busy() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:68:definition:2844 -->
| <code>cred::ui::ReadTask::Start</code> | definition | 70–89 | <code>bool Start(Read read)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:70:definition:3057 -->
| <code>cred::ui::ReadTask::&lt;lambda&gt;</code> | lambda | 76–86 | <code>[mailbox,read=std::move(read),lease=std::move(*lease)]() mutable</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:76:lambda:3289 -->
| <code>cred::ui::ReadTask::&lt;lambda&gt;</code> | lambda | 77–80 | <code>[&amp;]() -&gt; cred::Result&lt;T&gt;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:77:lambda:3384 -->
| <code>cred::ui::ReadTask::Take</code> | definition | 91–97 | <code>std::optional&lt;cred::Result&lt;T&gt;&gt; Take()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:91:definition:4093 -->
| <code>cred::ui::ReadTask::Cancel</code> | definition | 100–105 | <code>void Cancel()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiReadTask.h:100:definition:4580 -->

## src/pipeline/L2-Common/L2_3-UiTheme.cpp

[源文件](src/pipeline/L2-Common/L2_3-UiTheme.cpp) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::Resources</code> | definition | 16–28 | <code>explicit Resources(int value) : dpi(value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:16:definition:570 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::&lt;lambda&gt;</code> | lambda | 17–22 | <code>[this](int height, int weight)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:17:lambda:635 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::~Resources</code> | definition | 29–32 | <code>~Resources()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:29:definition:1289 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::SystemDpi</code> | definition | 34–37 | <code>int SystemDpi()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:34:definition:1485 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 35–36 | <code>[]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:35:lambda:1528 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Cache</code> | definition | 39–41 | <code>std::map&lt;int,std::unique_ptr&lt;Resources&gt;&gt;&amp; Cache()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:39:definition:1717 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::R</code> | definition | 42–44 | <code>Resources&amp; R()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:42:definition:1843 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::RoleFont</code> | definition | 46–49 | <code>HFONT RoleFont(FontRole role)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:46:definition:2052 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Measure</code> | definition | 51–58 | <code>SIZE Measure(HDC dc, const std::wstring&amp; text, HFONT font, int width = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:51:definition:2319 -->
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::ButtonProc</code> | definition | 60–89 | <code>LRESULT CALLBACK ButtonProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:60:definition:2731 -->
| <code>cred::ui::theme::Dpi</code> | definition | 92–92 | <code>int Dpi()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:92:definition:4179 -->
| <code>cred::ui::theme::WindowDpi</code> | definition | 93–99 | <code>int WindowDpi(HWND window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:93:definition:4235 -->
| <code>cred::ui::theme::DpiScope::DpiScope</code> | definition | 101–109 | <code>DpiScope::DpiScope(HWND window,UINT message):previous_(current_dpi),cleanup_(message==WM_NCDESTROY?window:nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:101:definition:4857 -->
| <code>cred::ui::theme::DpiScope::~DpiScope</code> | definition | 110–110 | <code>DpiScope::~DpiScope()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:110:definition:5470 -->
| <code>cred::ui::theme::Px</code> | definition | 111–111 | <code>int Px(int value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:111:definition:5567 -->
| <code>cred::ui::theme::Logical</code> | definition | 112–112 | <code>int Logical(int value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:112:definition:5622 -->
| <code>cred::ui::theme::Body</code> | definition | 113–113 | <code>HFONT Body()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:113:definition:5682 -->
| <code>cred::ui::theme::Small</code> | definition | 114–114 | <code>HFONT Small()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:114:definition:5716 -->
| <code>cred::ui::theme::Heading</code> | definition | 115–115 | <code>HFONT Heading()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:115:definition:5752 -->
| <code>cred::ui::theme::Hero</code> | definition | 116–116 | <code>HFONT Hero()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:116:definition:5792 -->
| <code>cred::ui::theme::Metric</code> | definition | 117–117 | <code>HFONT Metric()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:117:definition:5826 -->
| <code>cred::ui::theme::Strong</code> | definition | 118–118 | <code>HFONT Strong()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:118:definition:5864 -->
| <code>cred::ui::theme::BackgroundBrush</code> | definition | 119–119 | <code>HBRUSH BackgroundBrush()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:119:definition:5902 -->
| <code>cred::ui::theme::SurfaceBrush</code> | definition | 120–120 | <code>HBRUSH SurfaceBrush()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:120:definition:5954 -->
| <code>cred::ui::theme::SidebarBrush</code> | definition | 121–121 | <code>HBRUSH SidebarBrush()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:121:definition:6000 -->
| <code>cred::ui::theme::Font</code> | definition | 123–136 | <code>void Font(HWND control, HFONT font)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:123:definition:6172 -->
| <code>cred::ui::theme::dpi</code> | declaration | 125–125 | <code>dpi(control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:125:declaration:6247 -->
| <code>cred::ui::theme::RefreshFont</code> | definition | 137–141 | <code>void RefreshFont(HWND control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:137:definition:6789 -->
| <code>cred::ui::theme::dpi</code> | declaration | 138–138 | <code>dpi(control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:138:declaration:6835 -->
| <code>cred::ui::theme::Move</code> | definition | 143–155 | <code>void Move(HWND control, int x, int y, int width, int height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:143:definition:7167 -->
| <code>cred::ui::theme::MeasureText</code> | definition | 156–162 | <code>SIZE MeasureText(const std::wstring&amp; text, HFONT font, int width)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:156:definition:7862 -->
| <code>cred::ui::theme::MeasureText</code> | definition | 163–169 | <code>SIZE MeasureText(HWND control, int width)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:163:definition:8195 -->
| <code>cred::ui::theme::dpi</code> | declaration | 165–165 | <code>dpi(control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:165:declaration:8281 -->
| <code>cred::ui::theme::Box</code> | definition | 170–172 | <code>RECT Box(int x, int y, int width, int height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:170:definition:8572 -->
| <code>cred::ui::theme::Fill</code> | definition | 173–175 | <code>void Fill(HDC dc, RECT rect, COLORREF color)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:173:definition:8680 -->
| <code>cred::ui::theme::Card</code> | definition | 176–183 | <code>void Card(HDC dc, RECT rect, COLORREF color, COLORREF border,int radius,int pen_width)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:176:definition:8822 -->
| <code>cred::ui::theme::Text</code> | definition | 184–194 | <code>void Text(HDC dc,const std::wstring&amp; text,RECT rect,HFONT font,COLORREF color,UINT flags)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:184:definition:9293 -->
| <code>cred::ui::theme::Button</code> | definition | 195–209 | <code>void Button(HWND button, bool primary, bool sidebar)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:195:definition:9966 -->
| <code>cred::ui::theme::DangerButton</code> | definition | 210–214 | <code>void DangerButton(HWND button)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:210:definition:10825 -->
| <code>cred::ui::theme::DrawButton</code> | definition | 215–245 | <code>bool DrawButton(const DRAWITEMSTRUCT* item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:215:definition:10988 -->
| <code>cred::ui::theme::ControlColor</code> | definition | 246–250 | <code>LRESULT ControlColor(HDC dc, HWND control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.cpp:246:definition:13012 -->

## src/pipeline/L2-Common/L2_3-UiTheme.h

[源文件](src/pipeline/L2-Common/L2_3-UiTheme.h) · F14 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::theme::Px</code> | declaration | 24–24 | <code>Px(int value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:24:declaration:1119 -->
| <code>cred::ui::theme::Logical</code> | declaration | 26–26 | <code>Logical(int value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:26:declaration:1250 -->
| <code>cred::ui::theme::Dpi</code> | declaration | 28–28 | <code>Dpi()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:28:declaration:1351 -->
| <code>cred::ui::theme::WindowDpi</code> | declaration | 29–29 | <code>WindowDpi(HWND window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:29:declaration:1362 -->
| <code>cred::ui::theme::DpiScope::DpiScope</code> | declaration | 33–33 | <code>DpiScope(HWND window, UINT message = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:33:declaration:1568 -->
| <code>cred::ui::theme::DpiScope::~DpiScope</code> | declaration | 34–34 | <code>~DpiScope()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:34:declaration:1613 -->
| <code>cred::ui::theme::DpiScope::DpiScope</code> | definition | 35–35 | <code>DpiScope(const DpiScope&amp;) = delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:35:definition:1630 -->
| <code>cred::ui::theme::DpiScope::operator=</code> | definition | 36–36 | <code>DpiScope&amp; operator=(const DpiScope&amp;) = delete;</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:36:definition:1670 -->
| <code>cred::ui::theme::EnablePerMonitorDpi</code> | declaration | 43–43 | <code>EnablePerMonitorDpi()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:43:declaration:1949 -->
| <code>cred::ui::theme::UpdateDpi</code> | declaration | 45–45 | <code>UpdateDpi(HWND window, int dpi, const RECT* suggested = nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:45:declaration:2099 -->
| <code>cred::ui::theme::DpiUpdating</code> | declaration | 46–46 | <code>DpiUpdating(HWND window)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:46:declaration:2170 -->
| <code>cred::ui::theme::ClientRect</code> | declaration | 50–50 | <code>ClientRect(HWND window, RECT* rect)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:50:declaration:2489 -->
| <code>cred::ui::theme::RefreshFont</code> | declaration | 52–52 | <code>RefreshFont(HWND control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:52:declaration:2641 -->
| <code>cred::ui::theme::Body</code> | declaration | 54–54 | <code>Body()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:54:declaration:2769 -->
| <code>cred::ui::theme::Small</code> | declaration | 55–55 | <code>Small()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:55:declaration:2783 -->
| <code>cred::ui::theme::Heading</code> | declaration | 56–56 | <code>Heading()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:56:declaration:2798 -->
| <code>cred::ui::theme::Hero</code> | declaration | 57–57 | <code>Hero()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:57:declaration:2815 -->
| <code>cred::ui::theme::Metric</code> | declaration | 58–58 | <code>Metric()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:58:declaration:2829 -->
| <code>cred::ui::theme::Strong</code> | declaration | 59–59 | <code>Strong()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:59:declaration:2845 -->
| <code>cred::ui::theme::BackgroundBrush</code> | declaration | 60–60 | <code>BackgroundBrush()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:60:declaration:2862 -->
| <code>cred::ui::theme::SurfaceBrush</code> | declaration | 61–61 | <code>SurfaceBrush()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:61:declaration:2888 -->
| <code>cred::ui::theme::SidebarBrush</code> | declaration | 62–62 | <code>SidebarBrush()</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:62:declaration:2911 -->
| <code>cred::ui::theme::Font</code> | declaration | 63–63 | <code>Font(HWND control, HFONT font = nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:63:declaration:2932 -->
| <code>cred::ui::theme::Move</code> | declaration | 65–65 | <code>Move(HWND control, int x, int y, int width, int height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:65:declaration:3088 -->
| <code>cred::ui::theme::MeasureText</code> | declaration | 67–67 | <code>MeasureText(const std::wstring&amp; text, HFONT font, int width = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:67:declaration:3252 -->
| <code>cred::ui::theme::MeasureText</code> | declaration | 68–68 | <code>MeasureText(HWND control, int width = 0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:68:declaration:3323 -->
| <code>cred::ui::theme::Box</code> | declaration | 69–69 | <code>Box(int x, int y, int width, int height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:69:declaration:3370 -->
| <code>cred::ui::theme::Fill</code> | declaration | 70–70 | <code>Fill(HDC dc, RECT rect, COLORREF color)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:70:declaration:3417 -->
| <code>cred::ui::theme::Card</code> | declaration | 71–71 | <code>Card(HDC dc, RECT rect, COLORREF color = Surface, COLORREF border = Border,int radius = 6,int pen_width = 1)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:71:declaration:3463 -->
| <code>cred::ui::theme::Text</code> | declaration | 73–74 | <code>Text(HDC dc, const std::wstring&amp; text, RECT rect, HFONT font, COLORREF color = Ink, UINT flags = DT_LEFT &#124; DT_SINGLELINE &#124; DT_VCENTER &#124; DT_END_ELLIPSIS)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:73:declaration:3693 -->
| <code>cred::ui::theme::Button</code> | declaration | 75–75 | <code>Button(HWND button, bool primary = false, bool sidebar = false)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:75:declaration:3862 -->
| <code>cred::ui::theme::DangerButton</code> | declaration | 76–76 | <code>DangerButton(HWND button)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:76:declaration:3932 -->
| <code>cred::ui::theme::DrawButton</code> | declaration | 78–78 | <code>DrawButton(const DRAWITEMSTRUCT* item)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:78:declaration:4094 -->
| <code>cred::ui::theme::ControlColor</code> | declaration | 79–79 | <code>ControlColor(HDC dc, HWND control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-UiTheme.h:79:declaration:4142 -->

## src/pipeline/L2-Common/L2_3-UserPreferences.h

[源文件](src/pipeline/L2-Common/L2_3-UserPreferences.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/L2_3-WorkspaceAdapter.h

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceAdapter.h) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp) · F12 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::MakeEditableField</code> | definition | 13–20 | <code>ContractField MakeEditableField(std::string key, WorkspaceLabel label, std::string type)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:13:definition:575 -->
| <code>cred::ui::WorkspaceLabel::Text</code> | definition | 21–21 | <code>std::wstring WorkspaceLabel::Text() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:21:definition:844 -->
| <code>cred::ui::ParseWorkspaceJson</code> | definition | 23–32 | <code>nlohmann::json ParseWorkspaceJson(const std::string&amp; bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:23:definition:1202 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 25–30 | <code>[&amp;](int,nlohmann::json::parse_event_t event,nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:25:lambda:1327 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Require</code> | definition | 34–34 | <code>void Require(bool ok,const char* code)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:34:definition:1754 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Members</code> | definition | 35–35 | <code>void Members(const nlohmann::json&amp; row,const std::set&lt;std::string&gt;&amp; allowed)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:35:definition:1833 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::String</code> | definition | 36–36 | <code>std::string String(const nlohmann::json&amp; row,const char* key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:36:definition:2051 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Label</code> | definition | 37–37 | <code>WorkspaceLabel Label(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:37:definition:2347 -->
| <code>cred::ui::ParseWorkspaceContract</code> | definition | 47–74 | <code>WorkspaceContractResult ParseWorkspaceContract(const std::string&amp; bytes,const std::string&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:47:definition:3319 -->
| <code>cred::ui::input</code> | declaration | 50–50 | <code>input(bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:50:declaration:3628 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 71–71 | <code>[](const auto&amp; a,const auto&amp; b)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:71:lambda:8055 -->
| <code>cred::ui::WorkspaceTemplateFolder</code> | definition | 75–80 | <code>std::filesystem::path WorkspaceTemplateFolder(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:75:definition:8340 -->
| <code>cred::ui::IsWorkspaceTemplate</code> | definition | 81–85 | <code>bool IsWorkspaceTemplate(const std::filesystem::path&amp; folder)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:81:definition:8694 -->
| <code>cred::ui::WorkspaceResource</code> | definition | 86–97 | <code>std::string WorkspaceResource(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:86:definition:9024 -->
| <code>cred::ui::BuiltinWorkspaceContract</code> | definition | 98–98 | <code>const WorkspaceContract&amp; BuiltinWorkspaceContract(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:98:definition:10546 -->
| <code>cred::ui::WorkspaceFieldFor</code> | definition | 99–99 | <code>const ContractField&amp; WorkspaceFieldFor(const WorkspaceContract&amp; contract,const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:99:definition:10940 -->
| <code>cred::ui::WorkspaceFolderViewContract</code> | definition | 100–119 | <code>cred::FileContract WorkspaceFolderViewContract(const cred::FileContract&amp; source,const std::string&amp; workspace)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:100:definition:11160 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 104–108 | <code>[]</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:104:lambda:11492 -->
| <code>cred::ui::WorkspaceActionFor</code> | definition | 120–120 | <code>const ContractAction&amp; WorkspaceActionFor(const WorkspaceContract&amp; contract,const std::string&amp; command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:120:definition:12893 -->
| <code>cred::ui::MergeWorkspaceField</code> | definition | 122–122 | <code>ContractField MergeWorkspaceField(ContractField field,const cred::FileContract&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:122:definition:13239 -->
| <code>cred::ui::ProjectFileFields</code> | definition | 123–133 | <code>std::vector&lt;ContractField&gt; ProjectFileFields(const WorkspaceContract&amp; contract,const cred::FileContract&amp; source,const std::vector&lt;std::string&gt;&amp; keys)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:123:definition:13683 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 127–127 | <code>[&amp;](const auto&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp:127:lambda:14090 -->

## src/pipeline/L2-Common/L2_3-WorkspaceContract.h

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceContract.h) · F12 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::WorkspaceLabel::Text</code> | declaration | 9–9 | <code>Text() const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:9:declaration:521 -->
| <code>cred::ui::MakeEditableField</code> | declaration | 21–21 | <code>MakeEditableField(std::string key, WorkspaceLabel label, std::string type = &quot;string&quot;)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:21:declaration:1527 -->
| <code>cred::ui::ParseWorkspaceJson</code> | declaration | 31–31 | <code>ParseWorkspaceJson(const std::string&amp; bytes)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:31:declaration:2714 -->
| <code>cred::ui::ParseWorkspaceContract</code> | declaration | 33–33 | <code>ParseWorkspaceContract(const std::string&amp; bytes,const std::string&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:33:declaration:2929 -->
| <code>cred::ui::WorkspaceResource</code> | declaration | 35–35 | <code>WorkspaceResource(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:35:declaration:3156 -->
| <code>cred::ui::WorkspaceTemplateFolder</code> | declaration | 37–37 | <code>WorkspaceTemplateFolder(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:37:declaration:3335 -->
| <code>cred::ui::IsWorkspaceTemplate</code> | declaration | 39–39 | <code>IsWorkspaceTemplate(const std::filesystem::path&amp; folder)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:39:declaration:3517 -->
| <code>cred::ui::BuiltinWorkspaceContract</code> | declaration | 41–41 | <code>BuiltinWorkspaceContract(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:41:declaration:3732 -->
| <code>cred::ui::WorkspaceFieldFor</code> | declaration | 43–43 | <code>WorkspaceFieldFor(const WorkspaceContract&amp; contract,const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:43:declaration:3921 -->
| <code>cred::ui::WorkspaceActionFor</code> | declaration | 45–45 | <code>WorkspaceActionFor(const WorkspaceContract&amp; contract,const std::string&amp; command)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:45:declaration:4123 -->
| <code>cred::ui::ProjectFileFields</code> | declaration | 47–47 | <code>ProjectFileFields(const WorkspaceContract&amp; contract,const cred::FileContract&amp; source,const std::vector&lt;std::string&gt;&amp; keys)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:47:declaration:4378 -->
| <code>cred::ui::MergeWorkspaceField</code> | declaration | 49–49 | <code>MergeWorkspaceField(ContractField field,const cred::FileContract&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:49:declaration:4647 -->
| <code>cred::ui::WorkspaceFolderViewContract</code> | declaration | 51–51 | <code>WorkspaceFolderViewContract(const cred::FileContract&amp; source,const std::string&amp; workspace)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceContract.h:51:declaration:4899 -->

## src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp) · F12 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::same_file_reference</code> | definition | 18–18 | <code>bool same_file_reference(const FileReferenceTarget&amp; left,const FileReferenceTarget&amp; right)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:18:definition:776 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Restricted</code> | definition | 20–20 | <code>bool Restricted(const cred::FileContract&amp; layout,const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:20:definition:929 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 20–20 | <code>[&amp;](const auto&amp; pattern)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:20:lambda:1112 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DisplayValue</code> | definition | 21–25 | <code>std::wstring DisplayValue(const ContractField&amp; field,const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:21:definition:1191 -->
| <code>cred::ui::ContractViewFields</code> | definition | 27–27 | <code>std::vector&lt;ContractField&gt; ContractViewFields(const WorkspaceContract&amp; contract,const std::string&amp; view,const std::string&amp; group)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:27:definition:1504 -->
| <code>cred::ui::ContractViewColumns</code> | definition | 28–28 | <code>void ContractViewColumns(HWND list,const WorkspaceContract&amp; contract,const std::string&amp; group)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:28:definition:1842 -->
| <code>cred::ui::ContractViewCells</code> | definition | 29–29 | <code>std::vector&lt;std::wstring&gt; ContractViewCells(const WorkspaceContract&amp; contract,const nlohmann::json&amp; data,const std::string&amp; group)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:29:definition:2083 -->
| <code>cred::ui::CreateContractActions</code> | definition | 30–33 | <code>void CreateContractActions(HWND parent,const WorkspaceContract&amp; contract,const std::vector&lt;ContractActionBinding&gt;&amp; bindings)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:30:definition:2431 -->
| <code>cred::ui::DispatchContractAction</code> | definition | 34–38 | <code>bool DispatchContractAction(const WorkspaceContract&amp; contract,const std::vector&lt;ContractActionBinding&gt;&amp; bindings,int control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:34:definition:2758 -->
| <code>cred::ui::CreateContractField</code> | definition | 39–55 | <code>void CreateContractField(HWND parent,const ContractField&amp; field,const WorkspaceControlBinding&amp; binding,DWORD edit_style)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:39:definition:3104 -->
| <code>cred::ui::SetContractFieldValue</code> | definition | 56–69 | <code>void SetContractFieldValue(HWND control,const ContractField&amp; field,const nlohmann::json&amp; current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:56:definition:4448 -->
| <code>cred::ui::ReadContractFieldValue</code> | definition | 71–96 | <code>cred::EditorValueResult ReadContractFieldValue(HWND control,const ContractField&amp; field,const nlohmann::json&amp; current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:71:definition:5836 -->
| <code>cred::ui::input</code> | declaration | 88–88 | <code>input(text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:88:declaration:7392 -->
| <code>cred::ui::CreateContractFields</code> | definition | 97–99 | <code>void CreateContractFields(HWND parent,const WorkspaceContract&amp; contract,const std::vector&lt;WorkspaceControlBinding&gt;&amp; bindings)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:97:definition:8039 -->
| <code>cred::ui::LayoutContractFields</code> | definition | 101–117 | <code>int LayoutContractFields(HWND parent,const WorkspaceContract&amp; contract,const std::vector&lt;WorkspaceControlBinding&gt;&amp; bindings,int x,int y,int width,int row_height)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:101:definition:8313 -->
| <code>cred::ui::ContractDetails</code> | definition | 119–119 | <code>std::wstring ContractDetails(const WorkspaceContract&amp; contract,const nlohmann::json&amp; data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:119:definition:9332 -->
| <code>cred::ui::FileFieldLabel</code> | definition | 120–123 | <code>std::wstring FileFieldLabel(const cred::FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:120:definition:9786 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ResolveReferences</code> | definition | 126–202 | <code>std::vector&lt;FileReferenceTarget&gt; ResolveReferences(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad&amp; source,ReferenceVisits&amp; active)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:126:definition:10264 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 150–170 | <code>[&amp;](const cred::FolderFile&amp; file,const cred::FolderRow&amp; target)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:150:lambda:12381 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 157–157 | <code>[&amp;](const auto&amp; existing)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:157:lambda:13094 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 169–169 | <code>[&amp;](const auto&amp; existing)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:169:lambda:14176 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 176–176 | <code>[&amp;](const auto&amp; key)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:176:lambda:14891 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 191–191 | <code>[&amp;](const auto&amp; existing)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:191:lambda:16165 -->
| <code>cred::ui::FileFieldReferences</code> | definition | 204–206 | <code>std::vector&lt;FileReferenceTarget&gt; FileFieldReferences(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:204:definition:16959 -->
| <code>cred::ui::ChooseFileReference</code> | definition | 207–213 | <code>bool ChooseFileReference(HWND owner,HWND anchor,const std::vector&lt;FileReferenceTarget&gt;&amp; targets,FileReferenceTarget&amp; selected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:207:definition:17220 -->
| <code>cred::ui::AuditFileReveal</code> | definition | 215–218 | <code>void AuditFileReveal(const nlohmann::json&amp; row,const char* caller,const char* result)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:215:definition:17937 -->
| <code>cred::ui::CopyFileField</code> | definition | 220–230 | <code>bool CopyFileField(HWND owner,const nlohmann::json&amp; row,const std::wstring&amp; label,std::string value,bool sensitive)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:220:definition:18379 -->
| <code>cred::ui::FileFieldCopyValue</code> | definition | 231–235 | <code>std::string FileFieldCopyValue(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad* source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:231:definition:19415 -->
| <code>cred::ui::FileFieldValue</code> | definition | 236–267 | <code>std::wstring FileFieldValue(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad* source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:236:definition:20004 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 263–263 | <code>[](const auto&amp; value)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:263:lambda:22771 -->
| <code>cred::ui::OpenFileField</code> | definition | 268–271 | <code>bool OpenFileField(HWND owner,const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp:268:definition:23170 -->

## src/pipeline/L2-Common/L2_3-WorkspaceFields.h

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceFields.h) · F12 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ContractViewFields</code> | declaration | 10–10 | <code>ContractViewFields(const WorkspaceContract&amp; contract,const std::string&amp; view,const std::string&amp; group={})</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:10:declaration:563 -->
| <code>cred::ui::ContractViewColumns</code> | declaration | 12–12 | <code>ContractViewColumns(HWND list,const WorkspaceContract&amp; contract,const std::string&amp; group={})</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:12:declaration:774 -->
| <code>cred::ui::ContractViewCells</code> | declaration | 14–14 | <code>ContractViewCells(const WorkspaceContract&amp; contract,const nlohmann::json&amp; data,const std::string&amp; group={})</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:14:declaration:1009 -->
| <code>cred::ui::CreateContractActions</code> | declaration | 23–23 | <code>CreateContractActions(HWND parent,const WorkspaceContract&amp; contract,const std::vector&lt;ContractActionBinding&gt;&amp; bindings)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:23:declaration:1502 -->
| <code>cred::ui::DispatchContractAction</code> | declaration | 25–25 | <code>DispatchContractAction(const WorkspaceContract&amp; contract,const std::vector&lt;ContractActionBinding&gt;&amp; bindings,int control)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:25:declaration:1753 -->
| <code>cred::ui::CreateContractField</code> | declaration | 29–29 | <code>CreateContractField(HWND parent,const ContractField&amp; field,const WorkspaceControlBinding&amp; binding,DWORD edit_style=0)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:29:declaration:2197 -->
| <code>cred::ui::SetContractFieldValue</code> | declaration | 31–31 | <code>SetContractFieldValue(HWND control,const ContractField&amp; field,const nlohmann::json&amp; current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:31:declaration:2442 -->
| <code>cred::ui::ReadContractFieldValue</code> | declaration | 34–34 | <code>ReadContractFieldValue(HWND control,const ContractField&amp; field,const nlohmann::json&amp; current)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:34:declaration:2788 -->
| <code>cred::ui::CreateContractFields</code> | declaration | 36–36 | <code>CreateContractFields(HWND parent,const WorkspaceContract&amp; contract,const std::vector&lt;WorkspaceControlBinding&gt;&amp; bindings)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:36:declaration:2989 -->
| <code>cred::ui::LayoutContractFields</code> | declaration | 38–38 | <code>LayoutContractFields(HWND parent,const WorkspaceContract&amp; contract,const std::vector&lt;WorkspaceControlBinding&gt;&amp; bindings,int x,int y,int width,int row_height=64)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:38:declaration:3227 -->
| <code>cred::ui::ContractDetails</code> | declaration | 40–40 | <code>ContractDetails(const WorkspaceContract&amp; contract,const nlohmann::json&amp; data)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:40:declaration:3531 -->
| <code>cred::ui::FileFieldLabel</code> | declaration | 42–42 | <code>FileFieldLabel(const cred::FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:42:declaration:3746 -->
| <code>cred::ui::same_file_reference</code> | declaration | 46–46 | <code>same_file_reference(const FileReferenceTarget&amp; left,const FileReferenceTarget&amp; right)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:46:declaration:4088 -->
| <code>cred::ui::FileFieldReferences</code> | declaration | 48–48 | <code>FileFieldReferences(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:48:declaration:4341 -->
| <code>cred::ui::ChooseFileReference</code> | declaration | 50–50 | <code>ChooseFileReference(HWND owner,HWND anchor,const std::vector&lt;FileReferenceTarget&gt;&amp; targets,FileReferenceTarget&amp; selected)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:50:declaration:4613 -->
| <code>cred::ui::AuditFileReveal</code> | declaration | 52–52 | <code>AuditFileReveal(const nlohmann::json&amp; row,const char* caller,const char* result)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:52:declaration:4870 -->
| <code>cred::ui::CopyFileField</code> | declaration | 55–55 | <code>CopyFileField(HWND owner,const nlohmann::json&amp; row,const std::wstring&amp; label,std::string value,bool sensitive)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:55:declaration:5205 -->
| <code>cred::ui::OpenFileField</code> | declaration | 57–57 | <code>OpenFileField(HWND owner,const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:57:declaration:5440 -->
| <code>cred::ui::FileFieldCopyValue</code> | declaration | 59–59 | <code>FileFieldCopyValue(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad* source=nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:59:declaration:5690 -->
| <code>cred::ui::FileFieldValue</code> | declaration | 61–61 | <code>FileFieldValue(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad* source=nullptr)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceFields.h:61:declaration:5986 -->

## src/pipeline/L2-Common/L2_3-WorkspaceSession.h

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceSession.h) · F15 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::WorkspaceDraft::Capture</code> | definition | 48–48 | <code>void Capture(const std::map&lt;std::string,std::wstring&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceSession.h:48:definition:2688 -->
| <code>cred::ui::WorkspaceDraft::Saved</code> | definition | 49–49 | <code>const std::wstring&amp; Saved(const std::string&amp; key)const</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceSession.h:49:definition:2771 -->

## src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PrimaryPanel</code> | definition | 12–16 | <code>PrimaryPanelLayout PrimaryPanel(int width,int height,int left,int top,int bottom)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:12:definition:664 -->
| <code>cred::ui::LayoutPrimaryPanel</code> | definition | 17–23 | <code>void LayoutPrimaryPanel(HWND page,HWND list,HWND details,int top,int bottom)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:17:definition:1282 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 19–19 | <code>[](HWND control,RECT area)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:19:lambda:1526 -->
| <code>cred::ui::PaintPrimaryPanel</code> | definition | 24–27 | <code>void PaintPrimaryPanel(HWND page,HDC dc)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:24:definition:2008 -->
| <code>cred::ui::PaintNavigationLabel</code> | definition | 28–49 | <code>void PaintNavigationLabel(HDC dc,const std::wstring&amp; text,RECT area,COLORREF color)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:28:definition:2539 -->
| <code>cred::ui::PaintWorkspaceNavigation</code> | definition | 50–54 | <code>void PaintWorkspaceNavigation(HDC dc,int width,int height,const std::wstring&amp; feature)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:50:definition:4057 -->
| <code>cred::ui::WorkspaceFeedback</code> | definition | 55–55 | <code>void WorkspaceFeedback(HWND parent,int id,const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:55:definition:4463 -->
| <code>cred::ui::ResolveWorkspaceDraft</code> | definition | 57–62 | <code>bool ResolveWorkspaceDraft(HWND owner,bool dirty,const std::function&lt;bool()&gt;&amp; save,const std::function&lt;void()&gt;&amp; discard)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:57:definition:4712 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::PageStyle</code> | definition | 64–74 | <code>LRESULT CALLBACK PageStyle(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:64:definition:5197 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 65–65 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:65:declaration:5307 -->
| <code>cred::ui::CreateWorkspacePage</code> | definition | 77–82 | <code>HWND CreateWorkspacePage(HWND parent,const wchar_t* name,WNDPROC proc,void* state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp:77:definition:6232 -->

## src/pipeline/L2-Common/L2_3-WorkspaceUi.h

[源文件](src/pipeline/L2-Common/L2_3-WorkspaceUi.h) · F16 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::WorkspaceFeedback</code> | declaration | 27–27 | <code>WorkspaceFeedback(HWND parent,int id,const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:27:declaration:1517 -->
| <code>cred::ui::ResolveWorkspaceDraft</code> | declaration | 28–28 | <code>ResolveWorkspaceDraft(HWND owner,bool dirty,const std::function&lt;bool()&gt;&amp; save,const std::function&lt;void()&gt;&amp; discard)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:28:declaration:1586 -->
| <code>cred::ui::CreateWorkspacePage</code> | declaration | 30–30 | <code>CreateWorkspacePage(HWND parent,const wchar_t* name,WNDPROC proc,void* state)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:30:declaration:1816 -->
| <code>cred::ui::PrimaryPanel</code> | declaration | 32–32 | <code>PrimaryPanel(int width,int height,int left,int top,int bottom=24)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:32:declaration:1974 -->
| <code>cred::ui::LayoutPrimaryPanel</code> | declaration | 33–33 | <code>LayoutPrimaryPanel(HWND page,HWND list,HWND details,int top=100,int bottom=80)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:33:declaration:2046 -->
| <code>cred::ui::PaintPrimaryPanel</code> | declaration | 34–34 | <code>PaintPrimaryPanel(HWND page,HDC dc)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:34:declaration:2131 -->
| <code>cred::ui::PaintWorkspaceNavigation</code> | declaration | 35–35 | <code>PaintWorkspaceNavigation(HDC dc,int width,int height,const std::wstring&amp; feature)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:35:declaration:2173 -->
| <code>cred::ui::PaintNavigationLabel</code> | declaration | 36–36 | <code>PaintNavigationLabel(HDC dc,const std::wstring&amp; text,RECT area,COLORREF color)</code> |<!-- symbol:src/pipeline/L2-Common/L2_3-WorkspaceUi.h:36:declaration:2261 -->

## src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp) · F18 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::HasAuthMapping</code> | definition | 11–16 | <code>bool HasAuthMapping(const FileContract&amp; contract)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp:11:definition:373 -->
| <code>cred::find_auth_file</code> | definition | 20–30 | <code>const FolderFile* find_auth_file(const FolderLoad&amp; load, const std::string&amp; requested)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp:20:definition:627 -->
| <code>cred::resolve_auth</code> | definition | 33–95 | <code>AuthResolveResult resolve_auth(const FolderLoad&amp; load, const std::string&amp; file, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp:33:definition:1232 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 51–54 | <code>[&amp;](const FolderRow&amp; current)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp:51:lambda:2256 -->
| <code>cred::resolve_credential_secret</code> | definition | 98–158 | <code>CredentialSecretResult resolve_credential_secret( const FolderLoad&amp; load, const std::string&amp; file, const std::string&amp; key, bool allow_empty_secret)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp:98:definition:4006 -->

## src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h) · F18 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::find_auth_file</code> | declaration | 47–48 | <code>find_auth_file(const FolderLoad&amp; load, const std::string&amp; requested)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h:47:declaration:1598 -->
| <code>cred::resolve_auth</code> | declaration | 51–52 | <code>resolve_auth(const FolderLoad&amp; load, const std::string&amp; file, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h:51:declaration:1816 -->
| <code>cred::resolve_credential_secret</code> | declaration | 55–57 | <code>resolve_credential_secret( const FolderLoad&amp; load, const std::string&amp; file, const std::string&amp; key, bool allow_empty_secret = false)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h:55:declaration:2043 -->

## src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp) · F18 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Add</code> | definition | 16–25 | <code>void Add(FolderCheckResult&amp; result, const std::string&amp; severity, const std::string&amp; file, const std::string&amp; id, const std::string&amp; message)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp:16:definition:508 -->
| <code>cred::&lt;anonymous-namespace&gt;::Ids</code> | definition | 27–36 | <code>std::set&lt;std::string&gt; Ids(const FolderFile* file)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp:27:definition:834 -->
| <code>cred::&lt;anonymous-namespace&gt;::CheckMetaMismatch</code> | definition | 38–51 | <code>void CheckMetaMismatch(FolderCheckResult&amp; result, const FolderRow&amp; row, const char* field)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp:38:definition:1156 -->
| <code>cred::check_folder_references</code> | definition | 56–334 | <code>FolderCheckResult check_folder_references(const FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp:56:definition:1826 -->

## src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h) · F18 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::check_folder_references</code> | declaration | 30–30 | <code>check_folder_references(const FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h:30:declaration:936 -->

## src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp) · F19 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent</code> | definition | 37–42 | <code>const FolderRow* FindUniqueCurrent(const FolderFile* file, const std::string&amp; id, bool&amp; ambiguous)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:37:definition:1155 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 39–41 | <code>[&amp;](const FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:39:lambda:1335 -->
| <code>cred::&lt;anonymous-namespace&gt;::FindEntityCurrent</code> | definition | 44–49 | <code>const FolderRow* FindEntityCurrent(const FolderLoad&amp; load,const std::string&amp; identity, const std::string&amp; id,bool&amp; ambiguous)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:44:definition:1438 -->
| <code>cred::&lt;anonymous-namespace&gt;::SelectWriteFile</code> | definition | 53–68 | <code>const FolderFile* SelectWriteFile(const FolderLoad&amp; load,const std::string&amp; identity, const std::string&amp; id,const std::string&amp; kind,bool&amp; ambiguous)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:53:definition:2017 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 62–62 | <code>[&amp;](const auto&amp; row)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:62:lambda:2699 -->
| <code>cred::&lt;anonymous-namespace&gt;::CheckRevision</code> | definition | 72–82 | <code>bool CheckRevision(const FolderRow* current, int expected, const char* error, Result&amp; result)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:72:definition:2997 -->
| <code>cred::&lt;anonymous-namespace&gt;::PreviewEntityWrite</code> | definition | 85–92 | <code>bool PreviewEntityWrite(const FolderRow* current, bool apply, Result&amp; result)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:85:definition:3465 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidId</code> | definition | 94–102 | <code>bool ValidId(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:94:definition:3745 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidSecret</code> | definition | 104–120 | <code>bool ValidSecret(const std::string&amp; secret, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:104:definition:4036 -->
| <code>cred::&lt;anonymous-namespace&gt;::KnownKind</code> | definition | 122–127 | <code>bool KnownKind(const std::string&amp; kind)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:122:definition:4505 -->
| <code>cred::&lt;anonymous-namespace&gt;::KnownCategory</code> | definition | 129–134 | <code>bool KnownCategory(const std::string&amp; category)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:129:definition:4794 -->
| <code>cred::&lt;anonymous-namespace&gt;::FindService</code> | definition | 136–139 | <code>const FolderRow* FindService(const FolderLoad&amp; load, const std::string&amp; id, bool&amp; ambiguous)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:136:definition:5065 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidPlacementId</code> | definition | 141–150 | <code>bool ValidPlacementId(const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:141:definition:5254 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidPlacementState</code> | definition | 152–154 | <code>bool ValidPlacementState(const std::string&amp; state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:152:definition:5570 -->
| <code>cred::&lt;anonymous-namespace&gt;::ContainsSecretKey</code> | definition | 156–172 | <code>bool ContainsSecretKey(const nlohmann::json&amp; value, const std::string&amp; path)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:156:definition:5679 -->
| <code>cred::&lt;anonymous-namespace&gt;::BackupFile</code> | definition | 174–212 | <code>bool BackupFile(const std::filesystem::path&amp; folder, const std::string&amp; file_name, const std::string&amp; tag, bool enabled, std::string&amp; backup_path, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:174:definition:6400 -->
| <code>cred::&lt;anonymous-namespace&gt;::RestoreBackup</code> | definition | 214–227 | <code>bool RestoreBackup(const std::filesystem::path&amp; folder, const std::string&amp; file_name, const std::string&amp; backup_path, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:214:definition:8027 -->
| <code>cred::&lt;anonymous-namespace&gt;::PrepareEntityWrite</code> | definition | 232–248 | <code>bool PrepareEntityWrite(const Options&amp; options, const FolderFile&amp; file, const std::string&amp; tag, FolderWriteSession&amp; session, FolderLoad&amp; locked, Result&amp; result, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:232:definition:8755 -->
| <code>cred::&lt;anonymous-namespace&gt;::RollbackEntityWrite</code> | definition | 252–260 | <code>void RollbackEntityWrite(const std::filesystem::path&amp; folder, const FolderFile&amp; file, const char* code, const std::string&amp; error, Result&amp; result)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:252:definition:9662 -->
| <code>cred::&lt;anonymous-namespace&gt;::CommitEntityWrite</code> | definition | 265–284 | <code>bool CommitEntityWrite(const std::filesystem::path&amp; folder, const FolderFile&amp; file, const FolderRow* current, const nlohmann::json&amp; row, FolderWriteSession&amp; session, Result&amp; result, Verify verify)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:265:definition:10393 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReloadEntity</code> | definition | 287–308 | <code>const FolderRow* ReloadEntity(const std::filesystem::path&amp; folder, const char* identity, const std::string&amp; id, int expected_rev, const char* label, bool active, FolderLoad&amp; after, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:287:definition:11263 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReloadPlacement</code> | definition | 310–332 | <code>bool ReloadPlacement(const std::filesystem::path&amp; folder, const std::string&amp; id, int expected_rev, const std::string&amp; credential_id, const std::string&amp; device_id, const std::string&amp; state, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:310:definition:12221 -->
| <code>cred::&lt;anonymous-namespace&gt;::FindSemanticPlacement</code> | definition | 334–351 | <code>bool FindSemanticPlacement(const FolderLoad&amp; load, const std::string&amp; credential_id, const std::string&amp; device_id, const FolderRow*&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:334:definition:13151 -->
| <code>cred::&lt;anonymous-namespace&gt;::AuditWrite</code> | definition | 353–365 | <code>void AuditWrite(const std::string&amp; id, const std::string&amp; service_id, const std::string&amp; action, const std::string&amp; result, const std::string&amp; note)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:353:definition:13891 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReloadCredential</code> | definition | 367–380 | <code>bool ReloadCredential(const std::filesystem::path&amp; folder, const std::string&amp; id, int expected_rev, const std::string&amp; secret_field, const std::string&amp; secret, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:367:definition:14346 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReloadService</code> | definition | 382–388 | <code>bool ReloadService(const std::filesystem::path&amp; folder, const std::string&amp; id, int expected_rev, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:382:definition:14949 -->
| <code>cred::UpsertCredential</code> | definition | 393–557 | <code>CredentialUpsertResult UpsertCredential(const CredentialUpsertOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:393:definition:15387 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 550–553 | <code>[&amp;](std::string&amp; verify_error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:550:lambda:22203 -->
| <code>cred::UpsertService</code> | definition | 560–705 | <code>ServiceUpsertResult UpsertService(const ServiceUpsertOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:560:definition:22652 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 700–702 | <code>[&amp;](std::string&amp; verify_error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:700:lambda:28554 -->
| <code>cred::UpsertPlacement</code> | definition | 708–937 | <code>PlacementUpsertResult UpsertPlacement(const PlacementUpsertOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:708:definition:28892 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 927–930 | <code>[&amp;](std::string&amp; verify_error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp:927:lambda:37678 -->

## src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h) · F19 · [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::UpsertCredential</code> | declaration | 55–55 | <code>UpsertCredential(const CredentialUpsertOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h:55:declaration:2264 -->
| <code>cred::UpsertService</code> | declaration | 80–80 | <code>UpsertService(const ServiceUpsertOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h:80:declaration:3052 -->
| <code>cred::UpsertPlacement</code> | declaration | 114–114 | <code>UpsertPlacement(const PlacementUpsertOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h:114:declaration:4261 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::folder::ClipboardClearSeconds</code> | definition | 19–30 | <code>int ClipboardClearSeconds()</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:19:definition:901 -->
| <code>cred::ui::folder::RejectReadOnly</code> | definition | 34–42 | <code>bool RejectReadOnly(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:34:definition:1361 -->
| <code>cred::ui::folder::ResolveCurrentRecord</code> | definition | 45–58 | <code>bool ResolveCurrentRecord(FolderViewState* state,cred::FolderFile&amp; file,cred::FolderRow&amp; row,bool history=false)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:45:definition:1991 -->
| <code>cred::ui::folder::DispatchWorkspaceEdit</code> | definition | 61–72 | <code>bool DispatchWorkspaceEdit(HWND hwnd,FolderViewState* state,bool create)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:61:definition:3091 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 67–67 | <code>[state](auto&amp; source,auto&amp; row)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:67:lambda:3598 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 68–68 | <code>[state](const auto&amp; contract,const auto&amp; before,const auto&amp; after)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:68:lambda:3700 -->
| <code>cred::ui::folder::CommandAdd</code> | definition | 74–87 | <code>void CommandAdd(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:74:definition:3991 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 82–85 | <code>[&amp;](const auto&amp; candidate)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:82:lambda:4406 -->
| <code>cred::ui::folder::CommandEdit</code> | definition | 90–121 | <code>void CommandEdit(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:90:definition:4770 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 112–119 | <code>[&amp;](const auto&amp; candidate)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:112:lambda:5851 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 113–113 | <code>[]</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:113:lambda:5971 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 113–117 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:113:lambda:5997 -->
| <code>cred::ui::folder::CommandUndo</code> | definition | 124–138 | <code>void CommandUndo(HWND hwnd,FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:124:definition:6500 -->
| <code>cred::ui::folder::CommandDelete</code> | definition | 140–168 | <code>void CommandDelete(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:140:definition:7591 -->
| <code>cred::ui::folder::CommandRestore</code> | definition | 170–190 | <code>void CommandRestore(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:170:definition:9145 -->
| <code>cred::ui::folder::CommandRaw</code> | definition | 192–201 | <code>void CommandRaw(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:192:definition:10332 -->
| <code>cred::ui::folder::CommandNetwork</code> | definition | 203–218 | <code>void CommandNetwork(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:203:definition:10859 -->
| <code>cred::ui::folder::CommandResource</code> | definition | 220–248 | <code>void CommandResource(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:220:definition:11637 -->
| <code>cred::ui::folder::CommandAiHttpAccess</code> | definition | 250–262 | <code>void CommandAiHttpAccess(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:250:definition:13267 -->
| <code>cred::ui::folder::CommandServiceApi</code> | definition | 264–289 | <code>void CommandServiceApi(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:264:definition:13932 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 275–285 | <code>[&amp;](const nlohmann::json&amp; candidate)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:275:lambda:14439 -->
| <code>cred::ui::folder::CommandHistory</code> | definition | 291–295 | <code>void CommandHistory(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:291:definition:15015 -->
| <code>cred::ui::folder::CommandToggleDeleted</code> | definition | 297–300 | <code>void CommandToggleDeleted(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:297:definition:15285 -->
| <code>cred::ui::folder::AuditGuiReveal</code> | definition | 302–305 | <code>void AuditGuiReveal(const cred::FolderRow&amp; row, const char* caller, const char* result)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:302:definition:15443 -->
| <code>cred::ui::folder::ToggleShow</code> | definition | 308–351 | <code>void ToggleShow(HWND hwnd, FolderViewState* state, size_t index)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:308:definition:15705 -->
| <code>cred::ui::folder::CopyField</code> | definition | 354–381 | <code>void CopyField(HWND hwnd, FolderViewState* state, size_t index)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp:354:definition:18012 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::Workspace</code> | definition | 15–26 | <code>WorkspaceLayout Workspace(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp:15:definition:528 -->
| <code>cred::ui::PaintWorkspace</code> | definition | 29–55 | <code>void PaintWorkspace(HWND hwnd, const WorkspaceSummary&amp; summary, HDC dc)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp:29:definition:1251 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::Workspace</code> | declaration | 23–23 | <code>Workspace(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h:23:declaration:751 -->
| <code>cred::ui::PaintWorkspace</code> | declaration | 24–24 | <code>PaintWorkspace(HWND hwnd, const WorkspaceSummary&amp; summary, HDC dc)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h:24:declaration:778 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::folder::LowerCopy</code> | definition | 62–67 | <code>std::wstring LowerCopy(std::wstring text)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:62:definition:2096 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 63–65 | <code>[](wchar_t c)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:63:lambda:2199 -->
| <code>cred::ui::folder::ActiveFile</code> | definition | 69–76 | <code>cred::FolderFile* ActiveFile(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:69:definition:2298 -->
| <code>cred::ui::folder::ActiveFile</code> | definition | 78–80 | <code>const cred::FolderFile* ActiveFile(const FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:78:definition:2641 -->
| <code>cred::ui::folder::LiveRowCount</code> | definition | 82–86 | <code>size_t LiveRowCount(const cred::FolderFile&amp; file, bool permissions)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:82:definition:2771 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 85–85 | <code>[permissions](const cred::FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:85:lambda:2955 -->
| <code>cred::ui::folder::IsSecretDetailField</code> | definition | 88–91 | <code>bool IsSecretDetailField(const cred::FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:88:definition:3115 -->
| <code>cred::ui::folder::DetailFieldLabel</code> | definition | 93–97 | <code>std::string DetailFieldLabel(const cred::FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:93:definition:3378 -->
| <code>cred::ui::folder::ManagedKeyAvailable</code> | definition | 99–110 | <code>bool ManagedKeyAvailable(const FolderViewState* state, const cred::FolderRow&amp; row)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:99:definition:3638 -->
| <code>cred::ui::folder::ReadDetailValue</code> | definition | 112–134 | <code>bool ReadDetailValue(const FolderViewState* state, const cred::FolderRow&amp; row, const std::string&amp; field, std::string&amp; value, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:112:definition:4179 -->
| <code>cred::ui::folder::ComputeVisibleDetailFields</code> | definition | 136–142 | <code>std::vector&lt;std::string&gt; ComputeVisibleDetailFields(const cred::FolderFile&amp; file,const cred::FolderRow* current=nullptr)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:136:definition:4979 -->
| <code>cred::ui::folder::SelectedCurrentIndex</code> | definition | 144–146 | <code>int SelectedCurrentIndex(const FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:144:definition:5454 -->
| <code>cred::ui::folder::AutoSizeColumns</code> | definition | 150–194 | <code>void AutoSizeColumns(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:150:definition:5717 -->
| <code>cred::ui::folder::MatchesFilter</code> | definition | 196–202 | <code>bool MatchesFilter(const FolderViewState* state, const cred::FolderFile&amp; file, const nlohmann::json&amp; obj)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:196:definition:8477 -->
| <code>cred::ui::folder::ClearClipboard</code> | definition | 208–225 | <code>int ClearClipboard(HWND hwnd, FolderViewState* state, bool update_status)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:208:definition:9190 -->
| <code>cred::ui::folder::DestroyDetail</code> | definition | 228–242 | <code>void DestroyDetail(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:228:definition:10134 -->
| <code>cred::ui::folder::LayoutDetailChildren</code> | definition | 244–300 | <code>void LayoutDetailChildren(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:244:definition:10673 -->
| <code>cred::ui::folder::ScrollDetail</code> | definition | 302–312 | <code>void ScrollDetail(FolderViewState* state, int position)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:302:definition:13760 -->
| <code>cred::ui::folder::DetailHostProc</code> | definition | 314–387 | <code>LRESULT CALLBACK DetailHostProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:314:definition:14240 -->
| <code>cred::ui::folder::dpi</code> | declaration | 316–316 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:316:declaration:14377 -->
| <code>cred::ui::folder::UpdateActionButtons</code> | definition | 389–438 | <code>void UpdateActionButtons(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:389:definition:17226 -->
| <code>cred::ui::folder::RebuildDetail</code> | declaration | 440–440 | <code>RebuildDetail(FolderViewState* state,const cred::FolderRow* current=nullptr)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:440:declaration:20805 -->
| <code>cred::ui::folder::ShowDetail</code> | definition | 443–514 | <code>void ShowDetail(FolderViewState* state, int current_index)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:443:definition:20969 -->
| <code>cred::ui::folder::PopulateTable</code> | definition | 517–560 | <code>void PopulateTable(FolderViewState* state, int preferred_current = -1)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:517:definition:25278 -->
| <code>cred::ui::folder::RebuildColumns</code> | definition | 562–575 | <code>void RebuildColumns(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:562:definition:27604 -->
| <code>cred::ui::folder::RebuildDetail</code> | definition | 577–644 | <code>void RebuildDetail(FolderViewState* state,const cred::FolderRow* current)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:577:definition:28184 -->
| <code>cred::ui::folder::CollectionIndices</code> | definition | 646–653 | <code>std::vector&lt;int&gt; CollectionIndices(const FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:646:definition:32017 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 651–651 | <code>[&amp;](int a,int b)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:651:lambda:32510 -->
| <code>cred::ui::folder::ShowOverview</code> | definition | 655–669 | <code>void ShowOverview(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:655:definition:32631 -->
| <code>cred::ui::folder::ActivateCollection</code> | definition | 671–711 | <code>void ActivateCollection(HWND hwnd, FolderViewState* state, int tab)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:671:definition:33615 -->
| <code>cred::ui::folder::CollectionListProc</code> | definition | 713–719 | <code>LRESULT CALLBACK CollectionListProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:713:definition:35748 -->
| <code>cred::ui::folder::CreateControls</code> | definition | 721–788 | <code>void CreateControls(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:721:definition:36139 -->
| <code>cred::ui::folder::ReloadFolder</code> | definition | 791–817 | <code>void ReloadFolder(FolderViewState* state, std::string file_name, const std::string&amp; key, bool quiet)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:791:definition:41051 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 796–805 | <code>[path,source,project]() -&gt; cred::Result&lt;FolderReadSnapshot&gt;</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:796:lambda:41393 -->
| <code>cred::ui::folder::PollReload</code> | definition | 820–863 | <code>void PollReload(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:820:definition:42415 -->
| <code>cred::ui::folder::FolderProc</code> | definition | 865–1127 | <code>LRESULT CALLBACK FolderProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:865:definition:44382 -->
| <code>cred::ui::folder::dpi</code> | declaration | 867–867 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:867:declaration:44511 -->
| <code>cred::ui::folder::&lt;lambda&gt;</code> | lambda | 910–912 | <code>[state](cred::ChangeKind kind)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:910:lambda:46735 -->
| <code>cred::ui::CreateFolderView</code> | definition | 1133–1161 | <code>HWND CreateFolderView(HWND parent, const cred::FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1133:definition:58075 -->
| <code>cred::ui::CurrentCredentialFolder</code> | definition | 1163–1172 | <code>std::filesystem::path CurrentCredentialFolder(HWND folder_view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1163:definition:59347 -->
| <code>cred::ui::FolderCollections</code> | definition | 1174–1179 | <code>std::vector&lt;std::string&gt; FolderCollections(HWND view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1174:definition:59859 -->
| <code>cred::ui::FolderCollectionLabel</code> | definition | 1180–1184 | <code>std::wstring FolderCollectionLabel(HWND view,const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1180:definition:60177 -->
| <code>cred::ui::SetFolderWorkspace</code> | definition | 1186–1200 | <code>void SetFolderWorkspace(HWND view,const std::string&amp; feature_id,WorkspaceAdapter adapter)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1186:definition:60522 -->
| <code>cred::ui::SetFolderRecordWriter</code> | definition | 1202–1204 | <code>void SetFolderRecordWriter(HWND view,FolderRecordWriter writer)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1202:definition:61335 -->
| <code>cred::ui::CurrentFolderRow</code> | definition | 1205–1210 | <code>std::optional&lt;cred::FolderRow&gt; CurrentFolderRow(HWND view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1205:definition:61528 -->
| <code>cred::ui::CurrentFolderCollection</code> | definition | 1212–1216 | <code>std::string CurrentFolderCollection(HWND view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1212:definition:61919 -->
| <code>cred::ui::SelectFolderCollection</code> | definition | 1218–1230 | <code>bool SelectFolderCollection(HWND view,const std::string&amp; file)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1218:definition:62153 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 1224–1224 | <code>[&amp;](int i)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1224:lambda:62501 -->
| <code>cred::ui::SelectFolderRecord</code> | definition | 1232–1238 | <code>bool SelectFolderRecord(HWND view,const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1232:definition:62708 -->
| <code>cred::ui::TrackFolderClipboard</code> | definition | 1240–1245 | <code>void TrackFolderClipboard(HWND view,unsigned long sequence,bool sensitive,const std::wstring&amp; label)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1240:definition:63148 -->
| <code>cred::ui::SetFolderCollections</code> | definition | 1247–1253 | <code>void SetFolderCollections(HWND view,const std::vector&lt;std::string&gt;&amp; files)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp:1247:definition:63749 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::CreateFolderView</code> | declaration | 16–16 | <code>CreateFolderView(HWND parent, const cred::FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:16:declaration:407 -->
| <code>cred::ui::FolderCollections</code> | declaration | 18–18 | <code>FolderCollections(HWND view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:18:declaration:599 -->
| <code>cred::ui::FolderCollectionLabel</code> | declaration | 19–19 | <code>FolderCollectionLabel(HWND view, const std::string&amp; file)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:19:declaration:642 -->
| <code>cred::ui::SetFolderCollections</code> | declaration | 20–20 | <code>SetFolderCollections(HWND view, const std::vector&lt;std::string&gt;&amp; files)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:20:declaration:706 -->
| <code>cred::ui::SetFolderWorkspace</code> | declaration | 22–22 | <code>SetFolderWorkspace(HWND view, const std::string&amp; feature_id, WorkspaceAdapter adapter = {})</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:22:declaration:902 -->
| <code>cred::ui::SetFolderRecordWriter</code> | declaration | 25–25 | <code>SetFolderRecordWriter(HWND view, FolderRecordWriter writer)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:25:declaration:1154 -->
| <code>cred::ui::CurrentFolderRow</code> | declaration | 27–27 | <code>CurrentFolderRow(HWND view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:27:declaration:1352 -->
| <code>cred::ui::SelectFolderCollection</code> | declaration | 28–28 | <code>SelectFolderCollection(HWND view, const std::string&amp; file)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:28:declaration:1386 -->
| <code>cred::ui::SelectFolderRecord</code> | declaration | 29–29 | <code>SelectFolderRecord(HWND view, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:29:declaration:1451 -->
| <code>cred::ui::TrackFolderClipboard</code> | declaration | 31–31 | <code>TrackFolderClipboard(HWND view,unsigned long sequence,bool sensitive,const std::wstring&amp; label)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:31:declaration:1619 -->
| <code>cred::ui::CurrentFolderCollection</code> | declaration | 32–32 | <code>CurrentFolderCollection(HWND view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:32:declaration:1728 -->
| <code>cred::ui::CurrentCredentialFolder</code> | declaration | 39–39 | <code>CurrentCredentialFolder(HWND folder_view)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h:39:declaration:2078 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::folder::PaintFolder</code> | definition | 12–24 | <code>void PaintFolder(HWND hwnd, FolderViewState* state, HDC dc)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp:12:definition:610 -->
| <code>cred::ui::folder::LayoutFolder</code> | definition | 27–84 | <code>void LayoutFolder(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp:27:definition:1298 -->
| <code>cred::ui::folder::dpi</code> | declaration | 28–28 | <code>dpi(hwnd)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp:28:declaration:1373 -->

## src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h) · F20 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::folder::ClipboardClearSeconds</code> | declaration | 94–94 | <code>ClipboardClearSeconds()</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:94:declaration:4095 -->
| <code>cred::ui::folder::W</code> | definition | 95–95 | <code>inline std::wstring W(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:95:definition:4120 -->
| <code>cred::ui::folder::ActiveFile</code> | declaration | 97–97 | <code>ActiveFile(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:97:declaration:4330 -->
| <code>cred::ui::folder::ActiveFile</code> | declaration | 98–98 | <code>ActiveFile(const FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:98:declaration:4390 -->
| <code>cred::ui::folder::ReferenceSource</code> | definition | 99–99 | <code>inline const cred::FolderLoad&amp; ReferenceSource(const FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:99:definition:4432 -->
| <code>cred::ui::folder::SelectedCurrentIndex</code> | declaration | 100–100 | <code>SelectedCurrentIndex(const FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:100:declaration:4595 -->
| <code>cred::ui::folder::LiveRowCount</code> | declaration | 101–101 | <code>LiveRowCount(const cred::FolderFile&amp; file, bool permissions=false)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:101:declaration:4654 -->
| <code>cred::ui::folder::IsSecretDetailField</code> | declaration | 102–102 | <code>IsSecretDetailField(const cred::FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:102:declaration:4727 -->
| <code>cred::ui::folder::DetailFieldLabel</code> | declaration | 103–103 | <code>DetailFieldLabel(const cred::FileContract&amp; contract, const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:103:declaration:4822 -->
| <code>cred::ui::folder::ReadDetailValue</code> | declaration | 104–105 | <code>ReadDetailValue(const FolderViewState* state, const cred::FolderRow&amp; row, const std::string&amp; field, std::string&amp; value, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:104:declaration:4907 -->
| <code>cred::ui::folder::PopulateTable</code> | declaration | 106–106 | <code>PopulateTable(FolderViewState* state, int preferred_current)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:106:declaration:5074 -->
| <code>cred::ui::folder::AutoSizeColumns</code> | declaration | 107–107 | <code>AutoSizeColumns(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:107:declaration:5141 -->
| <code>cred::ui::folder::UpdateActionButtons</code> | declaration | 108–108 | <code>UpdateActionButtons(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:108:declaration:5187 -->
| <code>cred::ui::folder::LayoutDetailChildren</code> | declaration | 109–109 | <code>LayoutDetailChildren(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:109:declaration:5237 -->
| <code>cred::ui::folder::PaintFolder</code> | declaration | 110–110 | <code>PaintFolder(HWND hwnd, FolderViewState* state, HDC dc)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:110:declaration:5288 -->
| <code>cred::ui::folder::LayoutFolder</code> | declaration | 111–111 | <code>LayoutFolder(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:111:declaration:5349 -->
| <code>cred::ui::folder::ReloadFolder</code> | declaration | 112–112 | <code>ReloadFolder(FolderViewState* state, std::string file_name, const std::string&amp; key, bool quiet=false)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:112:declaration:5403 -->
| <code>cred::ui::folder::CommandAdd</code> | declaration | 113–113 | <code>CommandAdd(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:113:declaration:5511 -->
| <code>cred::ui::folder::CommandEdit</code> | declaration | 114–114 | <code>CommandEdit(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:114:declaration:5563 -->
| <code>cred::ui::folder::CommandUndo</code> | declaration | 115–115 | <code>CommandUndo(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:115:declaration:5616 -->
| <code>cred::ui::folder::CommandDelete</code> | declaration | 116–116 | <code>CommandDelete(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:116:declaration:5669 -->
| <code>cred::ui::folder::CommandRestore</code> | declaration | 117–117 | <code>CommandRestore(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:117:declaration:5724 -->
| <code>cred::ui::folder::CommandRaw</code> | declaration | 118–118 | <code>CommandRaw(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:118:declaration:5780 -->
| <code>cred::ui::folder::CommandNetwork</code> | declaration | 119–119 | <code>CommandNetwork(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:119:declaration:5832 -->
| <code>cred::ui::folder::CommandResource</code> | declaration | 120–120 | <code>CommandResource(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:120:declaration:5888 -->
| <code>cred::ui::folder::CommandAiHttpAccess</code> | declaration | 121–121 | <code>CommandAiHttpAccess(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:121:declaration:5945 -->
| <code>cred::ui::folder::CommandServiceApi</code> | declaration | 122–122 | <code>CommandServiceApi(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:122:declaration:6006 -->
| <code>cred::ui::folder::CommandHistory</code> | declaration | 123–123 | <code>CommandHistory(HWND hwnd, FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:123:declaration:6065 -->
| <code>cred::ui::folder::CommandToggleDeleted</code> | declaration | 124–124 | <code>CommandToggleDeleted(FolderViewState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:124:declaration:6121 -->
| <code>cred::ui::folder::ToggleShow</code> | declaration | 125–125 | <code>ToggleShow(HWND hwnd, FolderViewState* state, size_t index)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:125:declaration:6172 -->
| <code>cred::ui::folder::CopyField</code> | declaration | 126–126 | <code>CopyField(HWND hwnd, FolderViewState* state, size_t index)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h:126:declaration:6238 -->

## src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp) · F21 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::HistoryProc</code> | definition | 26–121 | <code>LRESULT CALLBACK HistoryProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp:26:definition:808 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 28–28 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp:28:declaration:949 -->
| <code>cred::ui::ShowHistory</code> | definition | 128–138 | <code>void ShowHistory(HWND owner, const std::filesystem::path&amp; folder, const cred::FolderFile&amp; file, const std::string&amp; key)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp:128:definition:5705 -->

## src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp) · F21 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkSetStatus</code> | definition | 53–55 | <code>void NetworkSetStatus(NetworkDialogState* state, const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:53:definition:1758 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkSelectedIndex</code> | definition | 57–59 | <code>int NetworkSelectedIndex(const NetworkDialogState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:57:definition:1883 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkUpdateActions</code> | definition | 61–82 | <code>void NetworkUpdateActions(NetworkDialogState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:61:definition:2009 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkPopulate</code> | definition | 85–114 | <code>void NetworkPopulate(HWND hwnd, NetworkDialogState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:85:definition:2926 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkCopy</code> | definition | 116–144 | <code>void NetworkCopy(NetworkDialogState* state, bool all)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:116:definition:4781 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkOpen</code> | definition | 147–162 | <code>void NetworkOpen(HWND hwnd, NetworkDialogState* state)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:147:definition:6002 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NetworkProc</code> | definition | 164–359 | <code>LRESULT CALLBACK NetworkProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:164:definition:6753 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 166–166 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:166:declaration:6894 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 176–179 | <code>[&amp;](const wchar_t* type, const std::wstring&amp; text, int id, DWORD style)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:176:lambda:7382 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 257–259 | <code>[&amp;](int id, int x, int y, int w, int h)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:257:lambda:12609 -->
| <code>cred::ui::ShowNetworkDialog</code> | definition | 365–378 | <code>void ShowNetworkDialog(HWND owner, const std::string&amp; owner_id, const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp:365:definition:17659 -->

## src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp) · F21 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::RawProc</code> | definition | 24–98 | <code>LRESULT CALLBACK RawProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp:24:definition:680 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 26–26 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp:26:declaration:813 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog</code> | definition | 100–110 | <code>void ShowTextDialog(HWND owner, const std::wstring&amp; title, const std::wstring&amp; warning, const std::string&amp; content, bool sensitive)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp:100:definition:3779 -->
| <code>cred::ui::ShowRawText</code> | definition | 117–135 | <code>void ShowRawText(HWND owner, const std::filesystem::path&amp; path, const std::string&amp; file_name)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp:117:definition:4487 -->
| <code>cred::ui::in</code> | declaration | 119–119 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp:119:declaration:4618 -->
| <code>cred::ui::ShowSecretText</code> | definition | 137–141 | <code>void ShowSecretText(HWND owner, const std::wstring&amp; title, const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp:137:definition:5410 -->

## src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp

[源文件](src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp) · F21 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowRecordDialog</code> | definition | 12–39 | <code>bool ShowRecordDialog(HWND owner,const cred::FolderFile&amp; input,const cred::FileContract&amp; source_contract, const nlohmann::json* current,nlohmann::json&amp; result,const EditorSave&amp; save,const std::string&amp; workspace)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp:12:definition:561 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 35–38 | <code>[](const std::string&amp; generator,std::string&amp; value,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp:35:lambda:3144 -->

## src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::ProfileActions</code> | definition | 21–38 | <code>bool ProfileActions(const std::string&amp; profile, std::vector&lt;std::string&gt;&amp; actions)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:21:definition:725 -->
| <code>cred::&lt;anonymous-namespace&gt;::NeedsOperations</code> | definition | 40–45 | <code>bool NeedsOperations(const std::vector&lt;std::string&gt;&amp; actions)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:40:definition:1391 -->
| <code>cred::&lt;anonymous-namespace&gt;::HasAction</code> | definition | 47–50 | <code>bool HasAction(const std::vector&lt;std::string&gt;&amp; actions, const std::string&amp; action)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:47:definition:1664 -->
| <code>cred::&lt;anonymous-namespace&gt;::DefaultMetadataFields</code> | definition | 52–58 | <code>std::vector&lt;std::string&gt; DefaultMetadataFields()</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:52:definition:1846 -->
| <code>cred::&lt;anonymous-namespace&gt;::AddWarning</code> | definition | 60–63 | <code>void AddWarning(AiPlanResult&amp; result, const std::string&amp; id, const std::string&amp; message)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:60:definition:2239 -->
| <code>cred::&lt;anonymous-namespace&gt;::StringLimits</code> | definition | 66–80 | <code>bool StringLimits(const nlohmann::json&amp; row,const char* key,bool required, std::vector&lt;std::string&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:66:definition:2492 -->
| <code>cred::&lt;anonymous-namespace&gt;::PlacedCredentials</code> | definition | 82–103 | <code>std::set&lt;std::string&gt; PlacedCredentials(const FolderLoad&amp; load, const FolderFile* placements, const std::string&amp; device_id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:82:definition:3111 -->
| <code>cred::AddAiHttpPermission</code> | definition | 108–135 | <code>nlohmann::json AddAiHttpPermission(const nlohmann::json&amp; binding, const std::string&amp; credential_id,std::string* error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:108:definition:4222 -->
| <code>cred::plan_ai_grants</code> | definition | 138–395 | <code>AiPlanResult plan_ai_grants(const AiPlanOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp:138:definition:5520 -->

## src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::plan_ai_grants</code> | declaration | 36–36 | <code>plan_ai_grants(const AiPlanOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h:36:declaration:1366 -->
| <code>cred::AddAiHttpPermission</code> | declaration | 42–43 | <code>AddAiHttpPermission(const nlohmann::json&amp; binding, const std::string&amp; credential_id,std::string* error=nullptr)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h:42:declaration:1821 -->

## src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::LoadGrantStream</code> | declaration | 27–27 | <code>LoadGrantStream(std::istream&amp; input,GrantSourceRows* rows=nullptr)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:27:declaration:1021 -->
| <code>cred::seed_grant_partitions</code> | definition | 29–46 | <code>bool seed_grant_partitions(const FolderLoad&amp; load,const std::filesystem::path&amp; source,const std::filesystem::path&amp; directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:29:definition:1091 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadString</code> | definition | 63–83 | <code>bool ReadString(const Json&amp; j, const std::string&amp; key, bool required, bool allow_empty, std::string&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:63:definition:2958 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadInt</code> | definition | 85–110 | <code>bool ReadInt(const Json&amp; j, const std::string&amp; key, bool required, int&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:85:definition:3562 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadStringArray</code> | definition | 112–144 | <code>bool ReadStringArray(const Json&amp; j, const std::string&amp; key, bool required, std::vector&lt;std::string&gt;&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:112:definition:4293 -->
| <code>cred::&lt;anonymous-namespace&gt;::ParseIssuer</code> | definition | 146–177 | <code>bool ParseIssuer(const Json&amp; j, const std::string&amp; key, bool required, std::string&amp; type, std::string&amp; id, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:146:definition:5357 -->
| <code>cred::&lt;anonymous-namespace&gt;::ParseConstraints</code> | definition | 179–221 | <code>bool ParseConstraints(const Json&amp; j, const std::vector&lt;std::string&gt;&amp; actions, GrantConstraints&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:179:definition:6356 -->
| <code>cred::&lt;anonymous-namespace&gt;::ParseEvent</code> | definition | 223–396 | <code>bool ParseEvent(const Json&amp; j, GrantEvent&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:223:definition:8032 -->
| <code>cred::&lt;anonymous-namespace&gt;::SameImmutable</code> | definition | 398–419 | <code>bool SameImmutable(const GrantEvent&amp; a, const GrantEvent&amp; b)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:398:definition:14360 -->
| <code>cred::&lt;anonymous-namespace&gt;::BuildGrants</code> | definition | 422–486 | <code>bool BuildGrants(std::vector&lt;GrantEvent&gt;&amp; events, std::vector&lt;Grant&gt;&amp; grants, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:422:definition:15484 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 482–484 | <code>[](const Grant&amp; a, const Grant&amp; b)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:482:lambda:17585 -->
| <code>cred::parse_grant_event</code> | definition | 490–494 | <code>bool parse_grant_event(const nlohmann::json&amp; j, GrantEvent&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:490:definition:17727 -->
| <code>cred::grant_event_json</code> | definition | 496–553 | <code>nlohmann::ordered_json grant_event_json(const GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:496:definition:17902 -->
| <code>cred::load_grants</code> | definition | 556–581 | <code>GrantStore load_grants(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:556:definition:20251 -->
| <code>cred::in</code> | declaration | 573–573 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:573:declaration:20881 -->
| <code>cred::&lt;anonymous-namespace&gt;::LoadGrantStream</code> | definition | 584–626 | <code>GrantStore LoadGrantStream(std::istream&amp; in,GrantSourceRows* rows)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:584:definition:21100 -->
| <code>cred::grant_partition</code> | definition | 629–639 | <code>std::filesystem::path grant_partition(const std::filesystem::path&amp; directory, const std::string&amp; node)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:629:definition:22736 -->
| <code>cred::grant_files</code> | definition | 640–676 | <code>std::vector&lt;std::filesystem::path&gt; grant_files(const std::filesystem::path&amp; directory, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:640:definition:23170 -->
| <code>cred::it</code> | declaration | 649–649 | <code>it(directory, ec)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:649:declaration:23604 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 663–665 | <code>[](char c)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:663:lambda:24394 -->
| <code>cred::load_grant_directory</code> | definition | 678–708 | <code>GrantStore load_grant_directory(const std::filesystem::path&amp; directory)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:678:definition:24948 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 702–704 | <code>[](const auto&amp; a, const auto&amp; b)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp:702:lambda:26033 -->

## src/pipeline/L3_2-Permissions/L4_2_1-Grants.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-Grants.h) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::seed_grant_partitions</code> | declaration | 17–17 | <code>seed_grant_partitions(const FolderLoad&amp; load,const std::filesystem::path&amp; source,const std::filesystem::path&amp; directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:17:declaration:776 -->
| <code>cred::load_grants</code> | declaration | 21–21 | <code>load_grants(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:21:declaration:1137 -->
| <code>cred::grant_partition</code> | declaration | 24–24 | <code>grant_partition(const std::filesystem::path&amp; directory, const std::string&amp; node)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:24:declaration:1425 -->
| <code>cred::grant_files</code> | declaration | 25–25 | <code>grant_files(const std::filesystem::path&amp; directory, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:25:declaration:1542 -->
| <code>cred::load_grant_directory</code> | declaration | 26–26 | <code>load_grant_directory(const std::filesystem::path&amp; directory)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:26:declaration:1626 -->
| <code>cred::parse_grant_event</code> | declaration | 30–31 | <code>parse_grant_event(const nlohmann::json&amp; j, GrantEvent&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:30:declaration:1876 -->
| <code>cred::grant_event_json</code> | declaration | 33–33 | <code>grant_event_json(const GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Grants.h:33:declaration:2057 -->

## src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::check_placement</code> | definition | 7–29 | <code>PlacementDecision check_placement(const FolderLoad&amp; load, const std::string&amp; credential_id, const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp:7:definition:322 -->

## src/pipeline/L3_2-Permissions/L4_2_1-Placements.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-Placements.h) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::check_placement</code> | declaration | 22–24 | <code>check_placement(const FolderLoad&amp; load, const std::string&amp; credential_id, const std::string&amp; machine)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-Placements.h:22:declaration:814 -->

## src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Identifier</code> | definition | 8–12 | <code>bool Identifier(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp:8:definition:361 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 9–11 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp:9:lambda:484 -->
| <code>cred::valid_route_requirement</code> | definition | 14–18 | <code>bool valid_route_requirement(const RouteRequirement&amp; r)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp:14:definition:618 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 17–17 | <code>[](const auto&amp; model)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp:17:lambda:933 -->
| <code>cred::check_route_scope</code> | definition | 20–41 | <code>RouteReadiness check_route_scope(const GrantEvent&amp; event,const RouteRequirement&amp; r)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp:20:definition:1100 -->

## src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h) · F22 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::valid_route_requirement</code> | declaration | 20–20 | <code>valid_route_requirement(const RouteRequirement&amp; requirement)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h:20:declaration:1038 -->
| <code>cred::check_route_scope</code> | declaration | 21–21 | <code>check_route_scope(const GrantEvent&amp; event,const RouteRequirement&amp; requirement)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h:21:declaration:1115 -->

## src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp) · F23 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::permission_binding</code> | definition | 10–18 | <code>nlohmann::json permission_binding(const GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:10:definition:610 -->
| <code>cred::same_permission</code> | definition | 21–25 | <code>bool same_permission(const cred::GrantEvent&amp; a, const cred::GrantEvent&amp; b)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:21:definition:1111 -->
| <code>cred::permission_within</code> | definition | 26–36 | <code>bool permission_within(const cred::GrantEvent&amp; event, const cred::GrantEvent&amp; ceiling)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:26:definition:1480 -->
| <code>cred::permission_candidates</code> | definition | 38–47 | <code>std::vector&lt;GrantEvent&gt; permission_candidates(const AiPlanResult&amp; plan)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:38:definition:2005 -->
| <code>cred::revalidate_ai_permission</code> | definition | 49–54 | <code>bool revalidate_ai_permission(const GrantEvent&amp; event,int64_t expiry,const AiPlanResult&amp; fresh)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:49:definition:2700 -->
| <code>cred::permission_already_granted</code> | definition | 55–57 | <code>bool permission_already_granted(const GrantStore&amp; store,const GrantEvent&amp; candidate,int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:55:definition:3006 -->
| <code>cred::find_active_permission</code> | definition | 58–63 | <code>const Grant* find_active_permission(const GrantStore&amp; store,const GrantEvent&amp; candidate,int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:58:definition:3171 -->
| <code>cred::issue_reviewed_permission</code> | definition | 65–71 | <code>GrantWriteResult issue_reviewed_permission(const GrantEvent&amp; event,const GrantWriteOptions&amp; options, bool confirmed,const std::function&lt;bool()&gt;&amp; revalidate)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:65:definition:3615 -->
| <code>cred::issue_human_permission</code> | definition | 73–84 | <code>HumanPermissionResult issue_human_permission(const GrantEvent&amp; event,const GrantWriteOptions&amp; options, bool confirmed,const GrantStore&amp; displayed_store,const HumanPermissionEnvironment&amp; environment)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:73:definition:4133 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 76–82 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:76:lambda:4438 -->
| <code>cred::set_human_permission_scope</code> | definition | 85–93 | <code>void set_human_permission_scope(GrantEvent&amp; event,const std::string&amp; subject,const std::string&amp; node, const std::string&amp; run,const std::string&amp; type,const std::string&amp; resource,int revision,int action, const std::vector&lt;std::string&gt;&amp; models)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp:85:definition:4772 -->

## src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h) · F23 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::same_permission</code> | declaration | 12–12 | <code>same_permission(const GrantEvent&amp; a,const GrantEvent&amp; b)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:12:declaration:686 -->
| <code>cred::permission_within</code> | declaration | 14–14 | <code>permission_within(const GrantEvent&amp; event,const GrantEvent&amp; ceiling)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:14:declaration:837 -->
| <code>cred::permission_candidates</code> | declaration | 16–16 | <code>permission_candidates(const AiPlanResult&amp; plan)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:16:declaration:1040 -->
| <code>cred::revalidate_ai_permission</code> | declaration | 18–18 | <code>revalidate_ai_permission(const GrantEvent&amp; event,int64_t expiry,const AiPlanResult&amp; fresh)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:18:declaration:1222 -->
| <code>cred::permission_already_granted</code> | declaration | 20–20 | <code>permission_already_granted(const GrantStore&amp; store,const GrantEvent&amp; candidate,int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:20:declaration:1421 -->
| <code>cred::find_active_permission</code> | declaration | 23–23 | <code>find_active_permission(const GrantStore&amp; store,const GrantEvent&amp; candidate,int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:23:declaration:1741 -->
| <code>cred::issue_reviewed_permission</code> | declaration | 25–26 | <code>issue_reviewed_permission(const GrantEvent&amp; event,const GrantWriteOptions&amp; options, bool confirmed,const std::function&lt;bool()&gt;&amp; revalidate)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:25:declaration:1935 -->
| <code>cred::issue_human_permission</code> | declaration | 37–38 | <code>issue_human_permission(const GrantEvent&amp; event,const GrantWriteOptions&amp; options, bool confirmed,const GrantStore&amp; displayed_store,const HumanPermissionEnvironment&amp; environment)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:37:declaration:2582 -->
| <code>cred::set_human_permission_scope</code> | declaration | 40–42 | <code>set_human_permission_scope(GrantEvent&amp; event,const std::string&amp; subject,const std::string&amp; node, const std::string&amp; run,const std::string&amp; type,const std::string&amp; resource,int revision,int action, const std::vector&lt;std::string&gt;&amp; models)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h:40:declaration:2882 -->

## src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) · F23 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::GrantFileLock</code> | definition | 35–35 | <code>GrantFileLock() = default;</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:35:definition:1017 -->
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::~GrantFileLock</code> | definition | 36–38 | <code>~GrantFileLock()</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:36:definition:1048 -->
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::GrantFileLock</code> | definition | 39–39 | <code>GrantFileLock(const GrantFileLock&amp;) = delete;</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:39:definition:1144 -->
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=</code> | definition | 40–40 | <code>GrantFileLock&amp; operator=(const GrantFileLock&amp;) = delete;</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:40:definition:1194 -->
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::Acquire</code> | definition | 42–75 | <code>bool Acquire(const std::filesystem::path&amp; grants, std::string&amp; code, int&amp; exit_code, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:42:definition:1256 -->
| <code>cred::&lt;anonymous-namespace&gt;::Failure</code> | definition | 81–90 | <code>GrantWriteResult Failure(const std::string&amp; code, int exit_code, const std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:81:definition:2707 -->
| <code>cred::&lt;anonymous-namespace&gt;::FromStoreError</code> | definition | 92–96 | <code>GrantWriteResult FromStoreError(const GrantStore&amp; store)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:92:definition:3011 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidateOptions</code> | definition | 98–115 | <code>bool ValidateOptions(const GrantWriteOptions&amp; options, GrantWriteResult&amp; result)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:98:definition:3274 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadRaw</code> | definition | 117–145 | <code>bool ReadRaw(const std::filesystem::path&amp; path, bool&amp; exists, std::string&amp; raw, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:117:definition:3946 -->
| <code>cred::&lt;anonymous-namespace&gt;::in</code> | declaration | 133–133 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:133:declaration:4446 -->
| <code>cred::&lt;anonymous-namespace&gt;::CheckCas</code> | definition | 148–162 | <code>bool CheckCas(const GrantWriteOptions&amp; options, const GrantStore&amp; store, GrantWriteResult&amp; result)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:148:definition:4898 -->
| <code>cred::&lt;anonymous-namespace&gt;::BuildCandidate</code> | definition | 164–176 | <code>bool BuildCandidate(const std::string&amp; raw, bool exists, const nlohmann::ordered_json&amp; event, std::string&amp; content, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:164:definition:5419 -->
| <code>cred::&lt;anonymous-namespace&gt;::FindGrant</code> | definition | 178–183 | <code>const Grant* FindGrant(const GrantStore&amp; store, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:178:definition:5908 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidateCandidate</code> | definition | 185–200 | <code>bool ValidateCandidate(const std::string&amp; content, const std::filesystem::path&amp; temp_path, GrantStore&amp; candidate, bool&amp; loaded, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:185:definition:6105 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidateIssueCandidate</code> | definition | 202–212 | <code>bool ValidateIssueCandidate(const GrantStore&amp; candidate, const GrantEvent&amp; event, GrantWriteResult&amp; result)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:202:definition:6646 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidateRevokeCandidate</code> | definition | 214–226 | <code>bool ValidateRevokeCandidate(const GrantStore&amp; candidate, const std::string&amp; id, const std::string&amp; event_id, GrantWriteResult&amp; result)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:214:definition:7087 -->
| <code>cred::&lt;anonymous-namespace&gt;::Finish</code> | definition | 229–249 | <code>GrantWriteResult Finish(const GrantWriteOptions&amp; options, const std::string&amp; id, const std::string&amp; event_id, const std::string&amp; content, const char* success_code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:229:definition:7746 -->
| <code>cred::&lt;anonymous-namespace&gt;::CandidatePath</code> | definition | 251–259 | <code>std::filesystem::path CandidatePath(const std::filesystem::path&amp; grants)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:251:definition:8447 -->
| <code>cred::&lt;anonymous-namespace&gt;::WriteGrantEvent</code> | definition | 262–329 | <code>GrantWriteResult WriteGrantEvent(const GrantWriteOptions&amp; options, GrantEvent event, const GrantRevokeSpec* revoke)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:262:definition:8923 -->
| <code>cred::&lt;anonymous-namespace&gt;::WritePartition</code> | definition | 332–347 | <code>GrantWriteResult WritePartition(const GrantWriteOptions&amp; options,const GrantEvent* issue, const std::string&amp; id,const std::vector&lt;std::string&gt;&amp; new_events, const std::function&lt;GrantWriteResult(const GrantWriteOptions&amp;)&gt;&amp; write)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:332:definition:11658 -->
| <code>cred::issue_grant</code> | definition | 351–368 | <code>GrantWriteResult issue_grant(const GrantWriteOptions&amp; options, const nlohmann::json&amp; issue_json)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:351:definition:12874 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 366–366 | <code>[&amp;](const auto&amp; target)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:366:lambda:13615 -->
| <code>cred::revoke_grant</code> | definition | 370–394 | <code>GrantWriteResult revoke_grant(const GrantWriteOptions&amp; options, const std::string&amp; grant_id, const GrantRevokeSpec&amp; revoke)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:370:definition:13748 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 389–389 | <code>[&amp;](const auto&amp; target)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:389:lambda:14759 -->
| <code>cred::grant_models_subset</code> | definition | 396–403 | <code>bool grant_models_subset(const std::vector&lt;std::string&gt;&amp; proposed, const std::vector&lt;std::string&gt;&amp; limit)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:396:definition:14946 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 400–402 | <code>[&amp;](const auto&amp; model)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:400:lambda:15212 -->
| <code>cred::grant_scope_subset</code> | definition | 405–437 | <code>bool grant_scope_subset(const GrantEvent&amp; proposed, const GrantEvent&amp; ceiling, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:405:definition:15324 -->
| <code>cred::narrow_grant_models</code> | definition | 440–502 | <code>GrantWriteResult narrow_grant_models(const GrantWriteOptions&amp; options, const std::string&amp; grant_id, const std::vector&lt;std::string&gt;&amp; models, const std::string&amp; replacement_id, const std::string&amp; issue_event_id, const GrantRevokeSpec&amp; revoke)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:440:definition:16868 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 452–456 | <code>[&amp;](const auto&amp; target)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp:452:lambda:17720 -->

## src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h) · F23 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::issue_grant</code> | declaration | 52–53 | <code>issue_grant(const GrantWriteOptions&amp; options, const nlohmann::json&amp; issue_json)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h:52:declaration:2246 -->
| <code>cred::revoke_grant</code> | declaration | 56–58 | <code>revoke_grant(const GrantWriteOptions&amp; options, const std::string&amp; grant_id, const GrantRevokeSpec&amp; revoke)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h:56:declaration:2476 -->
| <code>cred::grant_models_subset</code> | declaration | 62–63 | <code>grant_models_subset(const std::vector&lt;std::string&gt;&amp; proposed, const std::vector&lt;std::string&gt;&amp; limit)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h:62:declaration:2812 -->
| <code>cred::grant_scope_subset</code> | declaration | 68–69 | <code>grant_scope_subset(const GrantEvent&amp; proposed, const GrantEvent&amp; ceiling, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h:68:declaration:3226 -->
| <code>cred::narrow_grant_models</code> | declaration | 74–77 | <code>narrow_grant_models(const GrantWriteOptions&amp; options, const std::string&amp; grant_id, const std::vector&lt;std::string&gt;&amp; models, const std::string&amp; replacement_id, const std::string&amp; issue_event_id, const GrantRevokeSpec&amp; revoke)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h:74:declaration:3703 -->

## src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp) · F23 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::ActiveRow</code> | definition | 11–15 | <code>const FolderRow* ActiveRow(const FolderLoad&amp; load, const std::string&amp; identity, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp:11:definition:452 -->
| <code>cred::validate_human_grant</code> | definition | 18–56 | <code>bool validate_human_grant(const FolderLoad&amp; load, const GrantEvent&amp; event, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp:18:definition:872 -->

## src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h) · F23 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::validate_human_grant</code> | declaration | 11–12 | <code>validate_human_grant(const FolderLoad&amp; load, const GrantEvent&amp; event, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h:11:declaration:674 -->

## src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::ListHttpCredentials</code> | definition | 50–78 | <code>std::vector&lt;AiHttpCredential&gt; ListHttpCredentials( const cred::FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp:50:definition:1690 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutAiHttpDialog</code> | definition | 80–99 | <code>void LayoutAiHttpDialog(HWND hwnd, AiHttpDialogState* state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp:80:definition:3224 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AiHttpProc</code> | definition | 101–217 | <code>LRESULT CALLBACK AiHttpProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp:101:definition:4107 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 103–103 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp:103:declaration:4246 -->
| <code>cred::ui::ShowAiHttpAccessDialog</code> | definition | 224–255 | <code>bool ShowAiHttpAccessDialog(HWND owner,const cred::FolderLoad&amp; load,const nlohmann::json&amp; binding, std::string&amp; credential_id,const HttpBindingSave&amp; save)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp:224:definition:10042 -->

## src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Split</code> | definition | 36–51 | <code>std::vector&lt;std::string&gt; Split(const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:36:definition:1484 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Contains</code> | definition | 52–54 | <code>bool Contains(const std::vector&lt;std::string&gt;&amp; values, const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:52:definition:2019 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AddChoices</code> | definition | 55–64 | <code>void AddChoices(HWND list, const std::vector&lt;std::string&gt;&amp; values, const std::vector&lt;std::string&gt;&amp; selected, const wchar_t* label)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:55:definition:2178 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CollectChecked</code> | definition | 65–71 | <code>void CollectChecked(HWND list, const std::vector&lt;std::string&gt;&amp; values, std::vector&lt;std::string&gt;&amp; selected)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:65:definition:2718 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 72–95 | <code>void Layout(HWND hwnd, const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:72:definition:3024 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::EditConstraintRows</code> | definition | 97–125 | <code>void EditConstraintRows(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:97:definition:4155 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 108–108 | <code>[&amp;](const char* prefix,const auto&amp; values)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:108:lambda:5161 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 113–121 | <code>[&amp;](const auto&amp; data)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:113:lambda:5824 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 114–116 | <code>[&amp;](const char* pattern)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:114:lambda:5874 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ApplyScope</code> | definition | 127–156 | <code>void ApplyScope(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:127:definition:7065 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 157–215 | <code>LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:157:definition:8710 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 158–158 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:158:declaration:8807 -->
| <code>cred::ui::EditGrantScope</code> | definition | 219–230 | <code>bool EditGrantScope(HWND owner, const cred::GrantEvent&amp; ceiling, cred::GrantEvent&amp; selected,const cred::RouteRequirement&amp; route)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp:219:definition:12265 -->

## src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::EditGrantScope</code> | declaration | 15–16 | <code>EditGrantScope(HWND owner, const cred::GrantEvent&amp; ceiling, cred::GrantEvent&amp; selected,const cred::RouteRequirement&amp; route = {})</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h:15:declaration:650 -->

## src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 10–17 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp:10:definition:538 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 18–48 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp:18:definition:954 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 19–19 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp:19:declaration:1048 -->
| <code>cred::ui::ChooseIssuanceSubject</code> | definition | 51–55 | <code>IssuanceSubject ChooseIssuanceSubject(HWND owner)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp:51:definition:3037 -->

## src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ChooseIssuanceSubject</code> | declaration | 9–9 | <code>ChooseIssuanceSubject(HWND owner)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h:9:declaration:486 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::IssuanceField</code> | definition | 62–65 | <code>ContractField IssuanceField(int id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:62:definition:2907 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReadEpoch</code> | definition | 66–72 | <code>bool ReadEpoch(HWND hwnd,int&amp; epoch)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:66:definition:3136 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Actions</code> | definition | 74–76 | <code>std::wstring Actions(const std::vector&lt;std::string&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:74:definition:3476 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Operations</code> | definition | 77–82 | <code>std::wstring Operations(const std::vector&lt;std::string&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:77:definition:3583 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BindingId</code> | definition | 83–88 | <code>std::string BindingId(const cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:83:definition:3854 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Scope</code> | definition | 89–95 | <code>std::wstring Scope(const cred::GrantEvent&amp; event,const std::string&amp; binding)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:89:definition:4147 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CandidateLabel</code> | definition | 96–98 | <code>std::wstring CandidateLabel(const cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:96:definition:4809 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetNote</code> | definition | 99–103 | <code>void SetNote(HWND hwnd,const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:99:definition:4982 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::IssuanceSummary</code> | definition | 104–110 | <code>std::wstring IssuanceSummary(const cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:104:definition:5168 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CandidateSummary</code> | definition | 111–120 | <code>void CandidateSummary(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:111:definition:5607 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Status</code> | definition | 121–123 | <code>std::wstring Status(const cred::Grant&amp; grant, int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:121:definition:6483 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Selection</code> | definition | 124–126 | <code>int Selection(HWND hwnd, int id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:124:definition:6586 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Selected</code> | definition | 127–131 | <code>const cred::Grant* Selected(HWND hwnd, const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:127:definition:6703 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SelectedSummary</code> | definition | 132–139 | <code>void SelectedSummary(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:132:definition:6966 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RenewalPlan</code> | definition | 140–146 | <code>const cred::GrantEvent* RenewalPlan(const State&amp; state, const cred::Grant&amp; grant)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:140:definition:7517 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AlreadyGranted</code> | definition | 147–150 | <code>bool AlreadyGranted(const State&amp; state, const cred::GrantEvent&amp; candidate)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:147:definition:7890 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BindingIndexForId</code> | definition | 151–155 | <code>int BindingIndexForId(const State&amp; state, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:151:definition:8107 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CandidateIndexForBinding</code> | definition | 156–160 | <code>int CandidateIndexForBinding(const State&amp; state, const std::string&amp; binding)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:156:definition:8329 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SelectCandidateForBinding</code> | definition | 161–166 | <code>void SelectCandidateForBinding(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:161:definition:8557 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Buttons</code> | definition | 167–182 | <code>void Buttons(HWND hwnd, const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:167:definition:8858 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Replan</code> | definition | 184–222 | <code>void Replan(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:184:definition:10044 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RenderGrants</code> | definition | 223–277 | <code>void RenderGrants(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:223:definition:12318 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Reload</code> | definition | 279–311 | <code>void Reload(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:279:definition:15921 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::WriteOptions</code> | definition | 313–321 | <code>cred::GrantWriteOptions WriteOptions(const State&amp; state,const std::string&amp; node)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:313:definition:18078 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Report</code> | definition | 322–345 | <code>void Report(HWND hwnd, State&amp; state, const cred::GrantWriteResult&amp; result)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:322:definition:18559 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RandomId</code> | definition | 346–349 | <code>bool RandomId(std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:346:definition:20359 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ChooseScope</code> | definition | 350–365 | <code>void ChooseScope(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:350:definition:20468 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::IssueGrant</code> | definition | 367–426 | <code>void IssueGrant(HWND hwnd, State&amp; state, bool renewal)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:367:definition:21398 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 419–421 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:419:lambda:25397 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::HumanGrant</code> | definition | 428–456 | <code>void HumanGrant(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:428:definition:25839 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 434–455 | <code>[&amp;](cred::GrantEvent&amp; event)-&gt;std::string</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:434:lambda:26179 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 443–443 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:443:lambda:27105 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 443–443 | <code>[]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:443:lambda:27150 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NewAuthorization</code> | definition | 457–475 | <code>void NewAuthorization(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:457:definition:28029 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NarrowModels</code> | definition | 477–516 | <code>void NarrowModels(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:477:definition:29147 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 492–494 | <code>[&amp;](const auto&amp; model)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:492:lambda:30114 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RevokeGrant</code> | definition | 518–532 | <code>void RevokeGrant(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:518:definition:32294 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::HttpBinding</code> | definition | 533–551 | <code>void HttpBinding(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:533:definition:33173 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 538–550 | <code>[&amp;](const std::string&amp; selected)-&gt;std::string</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:538:lambda:33509 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 552–569 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:552:definition:34456 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::PermissionActions</code> | definition | 570–593 | <code>std::vector&lt;ContractActionBinding&gt; PermissionActions(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:570:definition:36389 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 572–572 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:572:lambda:36514 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 573–573 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:573:lambda:36595 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 574–574 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:574:lambda:36677 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 575–575 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:575:lambda:36757 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 576–576 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:576:lambda:36829 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 577–577 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:577:lambda:36912 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 578–578 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:578:lambda:36995 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 579–579 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:579:lambda:37071 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 580–580 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:580:lambda:37144 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 581–591 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:581:lambda:37220 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 594–736 | <code>LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:594:definition:38209 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 595–595 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:595:declaration:38306 -->
| <code>cred::ui::PermissionDialogFolder</code> | definition | 738–738 | <code>std::filesystem::path PermissionDialogFolder(HWND dialog)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:738:definition:48376 -->
| <code>cred::ui::ShowPermissionDialog</code> | definition | 740–754 | <code>bool ShowPermissionDialog(HWND owner, const std::filesystem::path&amp; folder, const std::string&amp; binding_id,const std::string&amp; grant_id,const std::string&amp; partition)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp:740:definition:48684 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PermissionDialogFolder</code> | declaration | 11–11 | <code>PermissionDialogFolder(HWND dialog)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h:11:declaration:527 -->
| <code>cred::ui::ShowPermissionDialog</code> | declaration | 13–16 | <code>ShowPermissionDialog(HWND owner, const std::filesystem::path&amp; folder, const std::string&amp; binding_id = {}, const std::string&amp; grant_id = {}, const std::string&amp; partition = {})</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h:13:declaration:700 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::permission_duration::FormatUtc</code> | definition | 10–17 | <code>inline std::string FormatUtc(int64_t epoch)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h:10:definition:504 -->
| <code>cred::ui::permission_duration::Populate</code> | definition | 22–28 | <code>inline void Populate(HWND hwnd,int combo,bool binding_cap=true)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h:22:definition:1468 -->
| <code>cred::ui::permission_duration::Update</code> | definition | 29–32 | <code>inline void Update(HWND hwnd,int combo,int custom)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h:29:definition:1834 -->
| <code>cred::ui::permission_duration::Expiry</code> | definition | 35–49 | <code>inline bool Expiry(HWND hwnd,int combo,int custom,int64_t now,int64_t cap,int64_t&amp; expiry,bool&amp; permanent)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h:35:definition:2247 -->
| <code>cred::ui::permission_duration::ConfirmPermanent</code> | definition | 51–56 | <code>inline bool ConfirmPermanent(HWND hwnd,bool binding_cap=true)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h:51:definition:3243 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::FormField</code> | definition | 20–25 | <code>ContractField FormField(int id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:20:definition:1029 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::UpdatePreview</code> | declaration | 40–40 | <code>UpdatePreview(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:40:declaration:1973 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Tokens</code> | definition | 41–50 | <code>bool Tokens(HWND hwnd,int id,std::vector&lt;std::string&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:41:definition:2018 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ModelStatusText</code> | definition | 51–57 | <code>void ModelStatusText(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:51:definition:2553 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ModelsFromText</code> | definition | 58–69 | <code>void ModelsFromText(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:58:definition:3122 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ModelsFromChecks</code> | definition | 70–75 | <code>void ModelsFromChecks(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:70:definition:4012 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Selected</code> | definition | 76–76 | <code>int Selected(HWND hwnd,int id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:76:definition:4470 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::UpdatePreview</code> | definition | 77–97 | <code>void UpdatePreview(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:77:definition:4575 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Populate</code> | definition | 98–110 | <code>void Populate(HWND hwnd,int control,const cred::FolderLoad&amp; load,const std::string&amp; identity, std::vector&lt;Choice&gt;&amp; choices,bool people=false)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:98:definition:6186 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Resources</code> | definition | 111–113 | <code>void Resources(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:111:definition:7142 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Accept</code> | definition | 115–152 | <code>bool Accept(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:115:definition:7386 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 153–173 | <code>void Layout(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:153:definition:10414 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 174–261 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:174:definition:11841 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 175–175 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:175:declaration:11935 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Show</code> | definition | 262–265 | <code>void Show(HWND owner,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:262:definition:19407 -->
| <code>cred::ui::EditGrantModels</code> | definition | 267–270 | <code>bool EditGrantModels(HWND owner,const std::vector&lt;std::string&gt;&amp; ceiling,std::vector&lt;std::string&gt;&amp; models)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:267:definition:19848 -->
| <code>cred::ui::CreateHumanGrant</code> | definition | 271–274 | <code>bool CreateHumanGrant(HWND owner,const cred::FolderLoad&amp; load,const std::string&amp; authority,int epoch, const std::string&amp; issuer,cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:271:definition:20145 -->
| <code>cred::ui::CreateHumanGrantWithSubmit</code> | definition | 276–281 | <code>bool CreateHumanGrantWithSubmit(HWND owner,const cred::FolderLoad&amp; load,const std::string&amp; authority,int epoch, const std::string&amp; issuer,cred::GrantEvent&amp; event,const HumanGrantSubmit&amp; submit)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp:276:definition:20522 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::EditGrantModels</code> | declaration | 11–12 | <code>EditGrantModels(HWND owner, const std::vector&lt;std::string&gt;&amp; ceiling, std::vector&lt;std::string&gt;&amp; models)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h:11:declaration:659 -->
| <code>cred::ui::CreateHumanGrantWithSubmit</code> | declaration | 16–17 | <code>CreateHumanGrantWithSubmit(HWND owner,const cred::FolderLoad&amp; load,const std::string&amp; authority,int epoch, const std::string&amp; issuer,cred::GrantEvent&amp; event,const HumanGrantSubmit&amp; submit)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h:16:declaration:1075 -->
| <code>cred::ui::CreateHumanGrant</code> | declaration | 18–20 | <code>CreateHumanGrant(HWND owner, const cred::FolderLoad&amp; load, const std::string&amp; authority, int epoch, const std::string&amp; issuer, cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h:18:declaration:1274 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Action</code> | definition | 10–18 | <code>std::wstring Action(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:10:definition:409 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 19–24 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:19:definition:941 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::HelpProc</code> | definition | 25–40 | <code>LRESULT CALLBACK HelpProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:25:definition:1238 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 26–26 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:26:declaration:1336 -->
| <code>cred::ui::PermissionConcepts</code> | definition | 42–44 | <code>const wchar_t* PermissionConcepts()</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:42:definition:1973 -->
| <code>cred::ui::PermissionActionsText</code> | definition | 46–48 | <code>std::wstring PermissionActionsText(const std::vector&lt;std::string&gt;&amp; values)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:46:definition:2242 -->
| <code>cred::ui::DescribePermission</code> | definition | 50–66 | <code>std::wstring DescribePermission(const cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:50:definition:2590 -->
| <code>cred::ui::ShowPermissionConcepts</code> | definition | 67–70 | <code>void ShowPermissionConcepts(HWND owner)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:67:definition:3816 -->
| <code>cred::ui::PermissionTooltips::Add</code> | definition | 72–86 | <code>void PermissionTooltips::Add(HWND owner,HWND control,const wchar_t* text)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:72:definition:4262 -->
| <code>cred::ui::PermissionTooltips::~PermissionTooltips</code> | definition | 87–87 | <code>PermissionTooltips::~PermissionTooltips()</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp:87:definition:5082 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PermissionActionsText</code> | declaration | 10–10 | <code>PermissionActionsText(const std::vector&lt;std::string&gt;&amp; actions)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:10:declaration:314 -->
| <code>cred::ui::PermissionConcepts</code> | declaration | 11–11 | <code>PermissionConcepts()</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:11:declaration:393 -->
| <code>cred::ui::DescribePermission</code> | declaration | 13–13 | <code>DescribePermission(const cred::GrantEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:13:declaration:530 -->
| <code>cred::ui::ShowPermissionConcepts</code> | declaration | 14–14 | <code>ShowPermissionConcepts(HWND owner)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:14:declaration:586 -->
| <code>cred::ui::PermissionTooltips::Add</code> | declaration | 20–20 | <code>Add(HWND owner, HWND control, const wchar_t* text)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:20:declaration:865 -->
| <code>cred::ui::PermissionTooltips::~PermissionTooltips</code> | declaration | 21–21 | <code>~PermissionTooltips()</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:21:declaration:921 -->
| <code>cred::ui::PermissionTooltips::PermissionTooltips</code> | definition | 22–22 | <code>PermissionTooltips() = default;</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:22:definition:948 -->
| <code>cred::ui::PermissionTooltips::PermissionTooltips</code> | definition | 23–23 | <code>PermissionTooltips(const PermissionTooltips&amp;) = delete;</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:23:definition:984 -->
| <code>cred::ui::PermissionTooltips::operator=</code> | definition | 24–24 | <code>PermissionTooltips&amp; operator=(const PermissionTooltips&amp;) = delete;</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h:24:definition:1044 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PermissionWorkspaceAdapter</code> | definition | 18–28 | <code>WorkspaceAdapter PermissionWorkspaceAdapter(const std::filesystem::path&amp; source)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:18:definition:982 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 20–20 | <code>[](const FolderRow&amp; row,const WorkspaceViewFilter&amp; filter)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:20:lambda:1136 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 21–21 | <code>[](auto&amp; load,const auto&amp; catalog)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:21:lambda:1294 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 22–26 | <code>[](HWND owner,bool create,const WorkspaceEditContext&amp; context)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:22:lambda:1459 -->
| <code>cred::ui::PermissionState</code> | definition | 30–35 | <code>std::string PermissionState(const cred::Grant&amp; grant, int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:30:definition:1940 -->
| <code>cred::ui::PermissionStatus</code> | definition | 36–41 | <code>std::wstring PermissionStatus(const cred::Grant&amp; grant, int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:36:definition:2198 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Restricted</code> | definition | 43–45 | <code>bool Restricted(const cred::FileContract&amp; contract,const std::string&amp; field)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:43:definition:2563 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 44–44 | <code>[&amp;](const auto&amp; key)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:44:lambda:2764 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReferenceLabel</code> | definition | 46–50 | <code>std::string ReferenceLabel(const cred::FileContract&amp; contract,const nlohmann::json&amp; row,const std::string&amp; field,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:46:definition:2829 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DeviceLabel</code> | definition | 51–59 | <code>std::string DeviceLabel(const std::filesystem::path&amp; folder,const std::string&amp; file)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:51:definition:3190 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 56–56 | <code>[](char c)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:56:lambda:3560 -->
| <code>cred::ui::ProjectPermissionFolder</code> | definition | 62–138 | <code>void ProjectPermissionFolder(cred::FolderLoad&amp; load,const cred::GrantStore&amp; grants, const cred::FolderLoad&amp; source,int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:62:definition:3988 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 70–70 | <code>[](const auto&amp; file)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:70:lambda:4840 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 89–89 | <code>[&amp;](const auto&amp; grant)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:89:lambda:6739 -->
| <code>cred::ui::EditPermissionPresentation</code> | definition | 140–170 | <code>bool EditPermissionPresentation(HWND owner,const std::filesystem::path&amp; directory,const std::string&amp; grant_id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:140:definition:11771 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 159–169 | <code>[&amp;](const auto&amp; candidate)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:159:lambda:14103 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 161–161 | <code>[&amp;](const auto&amp; grant)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp:161:lambda:14335 -->

## src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::PermissionState</code> | declaration | 12–12 | <code>PermissionState(const cred::Grant&amp; grant, int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h:12:declaration:633 -->
| <code>cred::ui::PermissionStatus</code> | declaration | 13–13 | <code>PermissionStatus(const cred::Grant&amp; grant, int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h:13:declaration:702 -->
| <code>cred::ui::EditPermissionPresentation</code> | declaration | 14–14 | <code>EditPermissionPresentation(HWND owner,const std::filesystem::path&amp; directory,const std::string&amp; grant_id)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h:14:declaration:764 -->
| <code>cred::ui::ProjectPermissionFolder</code> | declaration | 16–17 | <code>ProjectPermissionFolder(cred::FolderLoad&amp; load, const cred::GrantStore&amp; grants, const cred::FolderLoad&amp; source, int64_t now)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h:16:declaration:987 -->
| <code>cred::ui::PermissionWorkspaceAdapter</code> | declaration | 18–18 | <code>PermissionWorkspaceAdapter(const std::filesystem::path&amp; source)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h:18:declaration:1159 -->

## src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::DescribeRoute</code> | definition | 9–19 | <code>std::wstring DescribeRoute(const cred::GrantEvent&amp; event,const cred::RouteRequirement&amp; r)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp:9:definition:560 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 23–29 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp:23:definition:1576 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 30–59 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp:30:definition:2058 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 31–31 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp:31:declaration:2152 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::input</code> | declaration | 50–50 | <code>input(model_text)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp:50:declaration:4157 -->
| <code>cred::ui::EditRouteRequirement</code> | definition | 62–66 | <code>bool EditRouteRequirement(HWND owner,cred::RouteRequirement&amp; requirement)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp:62:definition:4988 -->

## src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h

[源文件](src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h) · F24 · [PERM](docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::DescribeRoute</code> | declaration | 8–8 | <code>DescribeRoute(const cred::GrantEvent&amp; event,const cred::RouteRequirement&amp; requirement)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h:8:declaration:390 -->
| <code>cred::ui::EditRouteRequirement</code> | declaration | 10–10 | <code>EditRouteRequirement(HWND owner,cred::RouteRequirement&amp; requirement)</code> |<!-- symbol:src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h:10:declaration:589 -->

## src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp) · F25 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::seed_gateway_configs</code> | definition | 19–47 | <code>bool seed_gateway_configs(const FolderLoad&amp; load,const std::filesystem::path&amp; source,const std::filesystem::path&amp; directory,const std::filesystem::path&amp; permissions)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:19:definition:812 -->
| <code>cred::&lt;anonymous-namespace&gt;::Plain</code> | definition | 49–51 | <code>bool Plain(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:49:definition:3119 -->
| <code>cred::&lt;anonymous-namespace&gt;::Read</code> | definition | 52–56 | <code>bool Read(const std::filesystem::path&amp; path,std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:52:definition:3279 -->
| <code>cred::gateway_route_choices</code> | definition | 59–109 | <code>std::vector&lt;GatewayRouteChoice&gt; gateway_route_choices(const FolderLoad&amp; source,int64_t now)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:59:definition:3595 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 62–65 | <code>[&amp;](const std::string&amp; entity,const std::string&amp; id)-&gt;const FolderRow*</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:62:lambda:3814 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 66–68 | <code>[](const Json&amp; object,const char* key,const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:66:lambda:4078 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 79–79 | <code>[](const Json&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:79:lambda:5430 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 89–94 | <code>[&amp;](const std::string&amp; model,const std::string&amp; catalog)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:89:lambda:6483 -->
| <code>cred::gateway_lifecycle</code> | definition | 110–114 | <code>bool gateway_lifecycle(const nlohmann::json&amp; value,GatewayLifecycle&amp; policy)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:110:definition:7984 -->
| <code>cred::gateway_config_files</code> | definition | 115–120 | <code>std::vector&lt;std::filesystem::path&gt; gateway_config_files(const FolderLoad&amp; catalog)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:115:definition:8364 -->
| <code>cred::load_gateway_config</code> | definition | 122–132 | <code>GatewayConfig load_gateway_config(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:122:definition:8794 -->
| <code>cred::validate_gateway_config</code> | definition | 135–188 | <code>bool validate_gateway_config(const nlohmann::json&amp; value,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:135:definition:9742 -->
| <code>cred::resolve_gateway_paths</code> | definition | 190–198 | <code>nlohmann::json resolve_gateway_paths(const nlohmann::json&amp; value,const std::filesystem::path&amp; file)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:190:definition:13320 -->
| <code>cred::save_gateway_config</code> | definition | 199–232 | <code>bool save_gateway_config(const std::filesystem::path&amp; path,const GatewayConfig&amp; original, const nlohmann::json&amp; value,std::filesystem::path&amp; backup,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp:199:definition:13769 -->

## src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h) · F25 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::gateway_route_choices</code> | declaration | 19–19 | <code>gateway_route_choices(const FolderLoad&amp; source,int64_t now)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:19:declaration:817 -->
| <code>cred::gateway_config_files</code> | declaration | 21–21 | <code>gateway_config_files(const FolderLoad&amp; catalog)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:21:declaration:1037 -->
| <code>cred::seed_gateway_configs</code> | declaration | 23–23 | <code>seed_gateway_configs(const FolderLoad&amp; load,const std::filesystem::path&amp; source,const std::filesystem::path&amp; directory,const std::filesystem::path&amp; permissions)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:23:declaration:1203 -->
| <code>cred::gateway_lifecycle</code> | declaration | 30–30 | <code>gateway_lifecycle(const nlohmann::json&amp; value,GatewayLifecycle&amp; policy)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:30:declaration:1667 -->
| <code>cred::load_gateway_config</code> | declaration | 40–40 | <code>load_gateway_config(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:40:declaration:2153 -->
| <code>cred::resolve_gateway_paths</code> | declaration | 43–43 | <code>resolve_gateway_paths(const nlohmann::json&amp; value,const std::filesystem::path&amp; file)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:43:declaration:2400 -->
| <code>cred::validate_gateway_config</code> | declaration | 45–45 | <code>validate_gateway_config(const nlohmann::json&amp; value, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:45:declaration:2564 -->
| <code>cred::save_gateway_config</code> | declaration | 48–49 | <code>save_gateway_config(const std::filesystem::path&amp; path, const GatewayConfig&amp; original, const nlohmann::json&amp; value, std::filesystem::path&amp; backup, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h:48:declaration:2865 -->

## src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp) · F26 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::JsonMedia</code> | definition | 16–21 | <code>bool JsonMedia(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:16:definition:625 -->
| <code>cred::&lt;anonymous-namespace&gt;::Invalid</code> | definition | 22–24 | <code>HttpModelEvidence Invalid(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:22:definition:944 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::Scalar</code> | definition | 32–39 | <code>bool Scalar(const std::string* value=nullptr)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:32:definition:1430 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::null</code> | definition | 40–40 | <code>bool null() override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:40:definition:1752 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::boolean</code> | definition | 41–41 | <code>bool boolean(bool) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:41:definition:1796 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::number_integer</code> | definition | 42–42 | <code>bool number_integer(number_integer_t) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:42:definition:1847 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::number_unsigned</code> | definition | 43–43 | <code>bool number_unsigned(number_unsigned_t) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:43:definition:1917 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::number_float</code> | definition | 44–44 | <code>bool number_float(number_float_t,const string_t&amp;) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:44:definition:1989 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::string</code> | definition | 45–45 | <code>bool string(string_t&amp; value) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:45:definition:2071 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::binary</code> | definition | 46–46 | <code>bool binary(binary_t&amp;) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:46:definition:2138 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::Start</code> | definition | 48–53 | <code>bool Start(bool object)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:48:definition:2297 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::start_object</code> | definition | 54–54 | <code>bool start_object(std::size_t) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:54:definition:2527 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::start_array</code> | definition | 55–55 | <code>bool start_array(std::size_t) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:55:definition:2593 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::key</code> | definition | 56–59 | <code>bool key(string_t&amp; value) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:56:definition:2659 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::end_object</code> | definition | 60–60 | <code>bool end_object() override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:60:definition:2805 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::end_array</code> | definition | 61–61 | <code>bool end_array() override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:61:definition:2869 -->
| <code>cred::&lt;anonymous-namespace&gt;::ModelSax::parse_error</code> | definition | 62–62 | <code>bool parse_error(std::size_t,const std::string&amp;,const nlohmann::detail::exception&amp;) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:62:definition:2932 -->
| <code>cred::&lt;anonymous-namespace&gt;::ResourceId</code> | definition | 64–66 | <code>bool ResourceId(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:64:definition:3044 -->
| <code>cred::&lt;anonymous-namespace&gt;::Denied</code> | definition | 67–69 | <code>HttpBindingDecision Denied(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:67:definition:3150 -->
| <code>cred::inspect_http_model</code> | definition | 73–108 | <code>HttpModelEvidence inspect_http_model(const Json&amp; input)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:73:definition:3435 -->
| <code>cred::check_http_binding_limits</code> | definition | 112–146 | <code>HttpBindingDecision check_http_binding_limits(const Json&amp; binding,const FolderLoad&amp; load, const std::string&amp; credential_id,const std::string&amp; canonical_node,const HttpModelEvidence&amp; model)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:112:definition:5545 -->
| <code>cred::check_http_model_wire</code> | definition | 150–163 | <code>bool check_http_model_wire(const ServiceHttpRequest&amp; request,const Json&amp; signed_input)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp:150:definition:7882 -->

## src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h) · F26 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::inspect_http_model</code> | declaration | 24–24 | <code>inspect_http_model(const nlohmann::json&amp; input)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h:24:declaration:1119 -->
| <code>cred::check_http_binding_limits</code> | declaration | 34–37 | <code>check_http_binding_limits( const nlohmann::json&amp; binding, const FolderLoad&amp; load, const std::string&amp; credential_id, const std::string&amp; canonical_node, const HttpModelEvidence&amp; model)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h:34:declaration:1522 -->
| <code>cred::check_http_model_wire</code> | declaration | 40–41 | <code>check_http_model_wire(const ServiceHttpRequest&amp; request, const nlohmann::json&amp; signed_input)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h:40:declaration:1812 -->

## src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h) · F26 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::configure_http_transport</code> | definition | 13–19 | <code>inline void configure_http_transport(HttpRequestSpec&amp; spec,const ServiceApiPolicy&amp; policy, const std::string&amp; proxy,int timeout_cap,int idle_cap,size_t response_cap)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h:13:definition:683 -->

## src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) · F26 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::FindUnique</code> | definition | 22–25 | <code>const FolderRow* FindUnique(const FolderFile* file, const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:22:definition:801 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsToken</code> | definition | 27–33 | <code>bool IsToken(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:27:definition:957 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsQueryKey</code> | definition | 35–43 | <code>bool IsQueryKey(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:35:definition:1152 -->
| <code>cred::&lt;anonymous-namespace&gt;::ParseHttpsUrl</code> | definition | 47–110 | <code>bool ParseHttpsUrl(const std::string&amp; url, std::string&amp; host, int&amp; port, std::string&amp; path, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:47:definition:1598 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsPrivateHost</code> | definition | 113–140 | <code>bool IsPrivateHost(const std::string&amp; host)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:113:definition:3862 -->
| <code>cred::&lt;anonymous-namespace&gt;::NormalizeBasePath</code> | definition | 142–176 | <code>bool NormalizeBasePath(const std::string&amp; input, std::string&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:142:definition:4948 -->
| <code>cred::&lt;anonymous-namespace&gt;::PrefixMatches</code> | definition | 179–185 | <code>bool PrefixMatches(const std::string&amp; path, const std::string&amp; prefix)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:179:definition:6361 -->
| <code>cred::&lt;anonymous-namespace&gt;::PercentEncode</code> | definition | 187–201 | <code>std::string PercentEncode(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:187:definition:6710 -->
| <code>cred::&lt;anonymous-namespace&gt;::ForbiddenHeader</code> | definition | 204–210 | <code>bool ForbiddenHeader(const std::string&amp; lower_name)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:204:definition:7305 -->
| <code>cred::base64_encode</code> | definition | 214–242 | <code>std::string base64_encode(const std::string&amp; bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:214:definition:7681 -->
| <code>cred::base64_decode</code> | definition | 245–276 | <code>bool base64_decode(const std::string&amp; text, std::string&amp; bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:245:definition:8951 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 248–255 | <code>[](char c) -&gt; int</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:248:lambda:9097 -->
| <code>cred::decode_service_http_body</code> | definition | 280–318 | <code>ServiceHttpBodyResult decode_service_http_body(const nlohmann::json&amp; input, size_t max_bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:280:definition:10259 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 283–285 | <code>[&amp;](const char* message)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:283:lambda:10457 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 286–288 | <code>[&amp;]()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:286:lambda:10584 -->
| <code>cred::percent_encode_query</code> | definition | 320–322 | <code>std::string percent_encode_query(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:320:definition:12441 -->
| <code>cred::load_service_api</code> | definition | 325–535 | <code>ServiceApiResult load_service_api(const FolderLoad&amp; load, const std::string&amp; service_id)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:325:definition:12654 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 476–476 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:476:lambda:18820 -->
| <code>cred::parse_service_api</code> | definition | 538–561 | <code>ServiceApiResult parse_service_api(const nlohmann::json&amp; service, const FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:538:definition:21746 -->
| <code>cred::OpenAiCompatibleApi</code> | definition | 564–584 | <code>nlohmann::json OpenAiCompatibleApi(const std::string&amp; endpoint_id, const std::string&amp; base_path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:564:definition:22670 -->
| <code>cred::build_service_http_request</code> | definition | 587–836 | <code>ServiceHttpBuildResult build_service_http_request( const ServiceApiPolicy&amp; policy, const nlohmann::json&amp; input, const std::string&amp; secret, const std::string&amp; username)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:587:definition:23630 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 615–615 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:615:lambda:24859 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 692–694 | <code>[&amp;](const std::string&amp; allowed)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp:692:lambda:28368 -->

## src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h) · F26 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::load_service_api</code> | declaration | 52–53 | <code>load_service_api(const FolderLoad&amp; load, const std::string&amp; service_id)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:52:declaration:1837 -->
| <code>cred::parse_service_api</code> | declaration | 56–57 | <code>parse_service_api(const nlohmann::json&amp; service, const FolderLoad&amp; load)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:56:declaration:2045 -->
| <code>cred::OpenAiCompatibleApi</code> | declaration | 61–62 | <code>OpenAiCompatibleApi(const std::string&amp; endpoint_id, const std::string&amp; base_path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:61:declaration:2352 -->
| <code>cred::decode_service_http_body</code> | declaration | 82–83 | <code>decode_service_http_body( const nlohmann::json&amp; input, size_t max_bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:82:declaration:3083 -->
| <code>cred::build_service_http_request</code> | declaration | 94–96 | <code>build_service_http_request( const ServiceApiPolicy&amp; policy, const nlohmann::json&amp; input, const std::string&amp; secret, const std::string&amp; username)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:94:declaration:3510 -->
| <code>cred::base64_encode</code> | declaration | 99–99 | <code>base64_encode(const std::string&amp; bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:99:declaration:3767 -->
| <code>cred::base64_decode</code> | declaration | 101–101 | <code>base64_decode(const std::string&amp; text, std::string&amp; bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:101:declaration:3916 -->
| <code>cred::percent_encode_query</code> | declaration | 103–103 | <code>percent_encode_query(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h:103:declaration:4072 -->

## src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::OperationRequiresAuth</code> | definition | 51–53 | <code>bool OperationRequiresAuth(const std::string&amp; operation_id)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:51:definition:1888 -->
| <code>cred::&lt;anonymous-namespace&gt;::Audit</code> | definition | 58–68 | <code>void Audit(const std::string&amp; resource_id, const std::string&amp; result, const std::string&amp; note, const std::string&amp; request_id = {}, const std::string&amp; run_id = {}, const std::string&amp; grant_id = {}, const std::string&amp; event_id = {}, const std::string&amp; service_id = {}, const std::string&amp; http_method = {}, const std::string&amp; http_path = {}, int http_status = 0, size_t bytes = 0, long long duration_ms = 0)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:58:definition:2169 -->
| <code>cred::&lt;anonymous-namespace&gt;::ParseHttpsRemote</code> | definition | 71–106 | <code>bool ParseHttpsRemote(const std::string&amp; remote, std::string&amp; host, std::string&amp; path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:71:definition:2877 -->
| <code>cred::&lt;anonymous-namespace&gt;::HostAllowed</code> | definition | 108–139 | <code>bool HostAllowed(const FolderLoad&amp; load, const AuthBinding&amp; binding, const std::string&amp; host)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:108:definition:4291 -->
| <code>cred::&lt;anonymous-namespace&gt;::ServiceIsCodeHost</code> | definition | 141–148 | <code>bool ServiceIsCodeHost(const FolderLoad&amp; load, const std::string&amp; service_id)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:141:definition:5764 -->
| <code>cred::&lt;anonymous-namespace&gt;::MakeTempFile</code> | definition | 160–166 | <code>std::wstring MakeTempFile()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:160:definition:6441 -->
| <code>cred::&lt;anonymous-namespace&gt;::WriteTextFileW</code> | definition | 168–178 | <code>bool WriteTextFileW(const std::wstring&amp; path, const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:168:definition:6676 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadTextFileW</code> | definition | 180–201 | <code>std::string ReadTextFileW(const std::wstring&amp; path, size_t cap, bool&amp; truncated)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:180:definition:7210 -->
| <code>cred::&lt;anonymous-namespace&gt;::Redact</code> | definition | 203–210 | <code>void Redact(std::string&amp; text, const std::string&amp; secret)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:203:definition:8086 -->
| <code>cred::&lt;anonymous-namespace&gt;::RunGitLsRemote</code> | definition | 214–313 | <code>GitRunResult RunGitLsRemote(const std::string&amp; remote, const std::string&amp; username, const std::string&amp; secret)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:214:definition:8517 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 221–224 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:221:lambda:8899 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 254–254 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:254:lambda:10298 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadString</code> | definition | 316–335 | <code>bool ReadString(const Json&amp; request, const char* field, bool required, std::string&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:316:definition:12855 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadRunId</code> | definition | 337–348 | <code>bool ReadRunId(const Json&amp; request, std::string&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:337:definition:13494 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadStringArray</code> | definition | 350–366 | <code>bool ReadStringArray(const Json&amp; request, const char* field, std::vector&lt;std::string&gt;&amp; out, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:350:definition:13879 -->
| <code>cred::&lt;anonymous-namespace&gt;::HandleGitLsRemote</code> | definition | 370–518 | <code>OrderedJson HandleGitLsRemote(const BrokerConfig&amp; config, const std::string&amp; request_id, const GrantRequest&amp; grant_request, const Json&amp; input, const GrantDecision&amp; decision, const FolderLoad* preloaded)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:370:definition:14715 -->
| <code>cred::&lt;anonymous-namespace&gt;::inspect_authenticated_http</code> | definition | 522–550 | <code>OrderedJson inspect_authenticated_http(const FolderLoad&amp; auth_load,const BrokerAuthResult&amp; auth_result, const Json&amp; input,GrantRequest&amp; grant_request,BrokerHttpEvidence&amp; evidence, const std::function&lt;OrderedJson(const std::string&amp;,const std::string&amp;)&gt;&amp; denied)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:522:definition:22318 -->
| <code>cred::HandleBrokerRequestInternal</code> | definition | 555–742 | <code>OrderedJson HandleBrokerRequestInternal( const BrokerConfig&amp; config, const nlohmann::json&amp; request, const std::string&amp; now, BrokerAuthState&amp; auth_state, BrokerStreamSink* stream_sink)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:555:definition:24497 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 657–660 | <code>[&amp;](const std::string&amp; code, const std::string&amp; message)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:657:lambda:29105 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 706–706 | <code>[]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:706:lambda:31934 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 706–706 | <code>[](const FolderAuditEvent&amp; event)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:706:lambda:31963 -->
| <code>cred::handle_broker_request</code> | definition | 744–749 | <code>nlohmann::ordered_json handle_broker_request( const BrokerConfig&amp; config, const nlohmann::json&amp; request, const std::string&amp; now, BrokerAuthState&amp; auth_state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:744:definition:33649 -->
| <code>cred::handle_broker_request_stream</code> | definition | 751–756 | <code>nlohmann::ordered_json handle_broker_request_stream( const BrokerConfig&amp; config, const nlohmann::json&amp; request, const std::string&amp; now, BrokerAuthState&amp; auth_state, BrokerStreamSink&amp; sink)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp:751:definition:33942 -->

## src/pipeline/L3_3-Proxy/L4_3_2-Broker.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-Broker.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::handle_broker_request</code> | declaration | 41–43 | <code>handle_broker_request( const BrokerConfig&amp; config, const nlohmann::json&amp; request, const std::string&amp; now, BrokerAuthState&amp; auth_state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.h:41:declaration:1807 -->
| <code>cred::handle_broker_request_stream</code> | declaration | 48–51 | <code>handle_broker_request_stream( const BrokerConfig&amp; config, const nlohmann::json&amp; request, const std::string&amp; now, BrokerAuthState&amp; auth_state, BrokerStreamSink&amp; sink)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Broker.h:48:declaration:2247 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Contains</code> | definition | 44–47 | <code>bool Contains(const std::vector&lt;std::string&gt;&amp; values, const std::string&amp; wanted)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:44:definition:1264 -->
| <code>cred::&lt;anonymous-namespace&gt;::HasProxyExecCapability</code> | definition | 49–53 | <code>bool HasProxyExecCapability(const nlohmann::json&amp; identity)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:49:definition:1440 -->
| <code>cred::&lt;anonymous-namespace&gt;::ProfileAllowsProxyExec</code> | definition | 55–57 | <code>bool ProfileAllowsProxyExec(const std::string&amp; profile)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:55:definition:1653 -->
| <code>cred::&lt;anonymous-namespace&gt;::Failure</code> | definition | 59–64 | <code>BrokerAuthResult Failure(const std::string&amp; code, const std::string&amp; message)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:59:definition:1792 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsHex</code> | definition | 66–68 | <code>bool IsHex(char c)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:66:definition:1977 -->
| <code>cred::&lt;anonymous-namespace&gt;::DecodeHex32</code> | definition | 70–85 | <code>bool DecodeHex32(const std::string&amp; text, std::array&lt;unsigned char, 32&gt;&amp; out)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:70:definition:2063 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 72–77 | <code>[](char c) -&gt; int</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:72:lambda:2202 -->
| <code>cred::&lt;anonymous-namespace&gt;::ConstantTimeEqual</code> | definition | 88–93 | <code>bool ConstantTimeEqual(const std::array&lt;unsigned char, 32&gt;&amp; a, const std::array&lt;unsigned char, 32&gt;&amp; b)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:88:definition:2779 -->
| <code>cred::&lt;anonymous-namespace&gt;::IsValidNonce</code> | definition | 95–101 | <code>bool IsValidNonce(const std::string&amp; nonce)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:95:definition:3023 -->
| <code>cred::&lt;anonymous-namespace&gt;::ParseAuthClaims</code> | definition | 111–194 | <code>bool ParseAuthClaims(const nlohmann::json&amp; request, AuthClaims&amp; claims, BrokerAuthResult&amp; failure)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:111:definition:3407 -->
| <code>cred::&lt;anonymous-namespace&gt;::FindBinding</code> | definition | 197–276 | <code>bool FindBinding(const FolderLoad&amp; load, const FolderFile&amp; bindings, const std::string&amp; subject_id, const std::string&amp; run_id, const std::string&amp; node, const std::string&amp; operation_id, const std::string&amp; resource_id, int64_t now_epoch, const FolderRow*&amp; out, BrokerAuthResult&amp; failure)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:197:definition:6636 -->
| <code>cred::&lt;anonymous-namespace&gt;::SafeAdd</code> | definition | 279–283 | <code>int64_t SafeAdd(int64_t a, int64_t b)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:279:definition:9973 -->
| <code>cred::broker_auth_message</code> | definition | 288–294 | <code>std::string broker_auth_message(const nlohmann::json&amp; request)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:288:definition:10275 -->
| <code>cred::hmac_sha256_hex</code> | definition | 297–368 | <code>bool hmac_sha256_hex(const std::string&amp; key, const std::string&amp; message, std::string&amp; out_hex, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:297:definition:10654 -->
| <code>cred::object</code> | declaration | 333–333 | <code>object(object_len)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:333:declaration:11912 -->
| <code>cred::broker_random_hex</code> | definition | 371–399 | <code>bool broker_random_hex(size_t bytes, std::string&amp; out_hex, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:371:definition:13204 -->
| <code>cred::random_bytes</code> | declaration | 380–380 | <code>random_bytes(bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:380:declaration:13518 -->
| <code>cred::broker_random_nonce</code> | definition | 401–403 | <code>bool broker_random_nonce(std::string&amp; out_hex, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:401:definition:14119 -->
| <code>cred::find_ai_auth_key</code> | definition | 406–444 | <code>bool find_ai_auth_key(const FolderLoad&amp; load, const std::string&amp; subject_id, std::string&amp; key, std::string&amp; code, std::string&amp; message)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:406:definition:14368 -->
| <code>cred::verify_broker_auth</code> | definition | 447–628 | <code>BrokerAuthResult verify_broker_auth(const FolderLoad&amp; load, const nlohmann::json&amp; request, int64_t now_epoch, const std::string&amp; broker_id, int skew_seconds, int run_ttl_seconds, BrokerAuthState&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp:447:definition:15774 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::broker_auth_message</code> | declaration | 48–48 | <code>broker_auth_message(const nlohmann::json&amp; request)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h:48:declaration:1748 -->
| <code>cred::hmac_sha256_hex</code> | declaration | 51–52 | <code>hmac_sha256_hex(const std::string&amp; key, const std::string&amp; message, std::string&amp; out_hex, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h:51:declaration:1886 -->
| <code>cred::broker_random_hex</code> | declaration | 55–55 | <code>broker_random_hex(size_t bytes, std::string&amp; out_hex, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h:55:declaration:2098 -->
| <code>cred::broker_random_nonce</code> | declaration | 58–58 | <code>broker_random_nonce(std::string&amp; out_hex, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h:58:declaration:2232 -->
| <code>cred::find_ai_auth_key</code> | declaration | 61–63 | <code>find_ai_auth_key(const FolderLoad&amp; load, const std::string&amp; subject_id, std::string&amp; key, std::string&amp; code, std::string&amp; message)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h:61:declaration:2367 -->
| <code>cred::verify_broker_auth</code> | declaration | 67–72 | <code>verify_broker_auth(const FolderLoad&amp; load, const nlohmann::json&amp; request, int64_t now_epoch, const std::string&amp; broker_id, int skew_seconds, int run_ttl_seconds, BrokerAuthState&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h:67:declaration:2774 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::broker_pipe_path</code> | definition | 19–24 | <code>static std::wstring broker_pipe_path(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:19:definition:771 -->
| <code>cred::PipeStreamSink::PipeStreamSink</code> | definition | 29–29 | <code>explicit PipeStreamSink(HANDLE pipe) : pipe_(pipe)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:29:definition:1184 -->
| <code>cred::PipeStreamSink::Write</code> | definition | 30–39 | <code>bool Write(const nlohmann::ordered_json&amp; message) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:30:definition:1242 -->
| <code>cred::broker_cli_serve</code> | definition | 46–195 | <code>int broker_cli_serve(const CliOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:46:definition:1855 -->
| <code>cred::sink</code> | declaration | 166–166 | <code>sink(pipe)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:166:declaration:6845 -->
| <code>cred::broker_call_stream</code> | definition | 199–314 | <code>static int broker_call_stream(const std::wstring&amp; pipe_path, const std::string&amp; request_text, int timeout_ms, bool frames)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:199:definition:8171 -->
| <code>cred::broker_cli_call</code> | definition | 317–373 | <code>int broker_cli_call(const CliOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:317:definition:13053 -->
| <code>cred::broker_cli_sign</code> | definition | 376–483 | <code>int broker_cli_sign(const CliOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp:376:definition:15442 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::broker_cli_serve</code> | declaration | 10–10 | <code>broker_cli_serve(const CliOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h:10:declaration:607 -->
| <code>cred::broker_cli_call</code> | declaration | 12–12 | <code>broker_cli_call(const CliOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h:12:declaration:772 -->
| <code>cred::broker_cli_sign</code> | declaration | 14–14 | <code>broker_cli_sign(const CliOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h:14:declaration:938 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::audit_http</code> | definition | 26–31 | <code>void audit_http(const BrokerHttpEnvironment&amp; environment,const std::string&amp; resource_id,const std::string&amp; result, const std::string&amp; note,const std::string&amp; request_id={},const std::string&amp; run_id={},const std::string&amp; grant_id={}, const std::string&amp; event_id={},const std::string&amp; service_id={},const std::string&amp; http_method={}, const std::string&amp; http_path={},int http_status=0,size_t bytes=0,long long duration_ms=0)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:26:definition:1394 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReplaceAll</code> | definition | 32–40 | <code>void ReplaceAll(std::string&amp; text, const std::string&amp; from, const std::string&amp; to)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:32:definition:2005 -->
| <code>cred::&lt;anonymous-namespace&gt;::HttpSecretPatterns</code> | definition | 44–75 | <code>std::vector&lt;std::string&gt; HttpSecretPatterns(const CredentialSecretResult&amp; credential, const ServiceApiPolicy&amp; policy,bool limited=false)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:44:definition:2495 -->
| <code>cred::&lt;anonymous-namespace&gt;::RedactHttpSecret</code> | definition | 76–79 | <code>void RedactHttpSecret(std::string&amp; text,const CredentialSecretResult&amp; credential, const ServiceApiPolicy&amp; policy)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:76:definition:4206 -->
| <code>cred::&lt;anonymous-namespace&gt;::ResponseHeaderAllowed</code> | definition | 81–86 | <code>bool ResponseHeaderAllowed(const std::string&amp; lower_name)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:81:definition:4444 -->
| <code>cred::&lt;anonymous-namespace&gt;::UrlPathForAudit</code> | definition | 89–97 | <code>std::string UrlPathForAudit(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:89:definition:4830 -->
| <code>cred::&lt;anonymous-namespace&gt;::FilterResponseHeaders</code> | definition | 99–111 | <code>nlohmann::ordered_json FilterResponseHeaders( const std::vector&lt;std::pair&lt;std::string, std::string&gt;&gt;&amp; headers, const CredentialSecretResult&amp; credential, const ServiceApiPolicy&amp; policy)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:99:definition:5285 -->
| <code>cred::&lt;anonymous-namespace&gt;::StreamFailureCode</code> | definition | 114–118 | <code>std::string StreamFailureCode(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:114:definition:5957 -->
| <code>cred::&lt;anonymous-namespace&gt;::StreamFailureMessage</code> | definition | 119–127 | <code>const char* StreamFailureMessage(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:119:definition:6201 -->
| <code>cred::&lt;anonymous-namespace&gt;::HandleHttpStream</code> | definition | 129–211 | <code>OrderedJson HandleHttpStream(const BrokerHttpEnvironment&amp; environment,const std::string&amp; request_id, const GrantRequest&amp; request,const GrantDecision&amp; decision,const CredentialSecretResult&amp; credential, const ServiceApiPolicy&amp; policy,const HttpRequestSpec&amp; spec,BrokerStreamSink&amp; sink, const std::string&amp; service_id,uint64_t started)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:129:definition:6779 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 141–145 | <code>[&amp;](const OrderedJson&amp; frame)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:141:lambda:7853 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 146–146 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:146:lambda:8067 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 147–152 | <code>[&amp;](std::string_view bytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:147:lambda:8168 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 153–163 | <code>[&amp;](const HttpResponseHead&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:153:lambda:8514 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 165–174 | <code>[&amp;](const char* data,size_t size)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:165:lambda:9213 -->
| <code>cred::&lt;anonymous-namespace&gt;::execute_buffered_http</code> | definition | 214–279 | <code>OrderedJson execute_buffered_http(const BrokerHttpEnvironment&amp; environment,const std::string&amp; request_id, const GrantRequest&amp; grant_request,const GrantDecision&amp; decision,const CredentialSecretResult&amp; credential, const ServiceApiPolicy&amp; policy,const ServiceHttpBuildResult&amp; built,const HttpRequestSpec&amp; spec, const std::string&amp; service_id,uint64_t started)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:214:definition:11792 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 225–227 | <code>[&amp;](const char* data,size_t size)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:225:lambda:12417 -->
| <code>cred::&lt;anonymous-namespace&gt;::validate_http_resource</code> | definition | 282–341 | <code>OrderedJson validate_http_resource(const BrokerHttpEnvironment&amp; environment,const std::string&amp; request_id,const GrantRequest&amp; grant_request, const GrantDecision&amp; decision,const FolderLoad&amp; load,const CredentialSecretResult&amp; credential,ServiceApiResult&amp; service)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:282:definition:15219 -->
| <code>cred::&lt;anonymous-namespace&gt;::validate_http_send</code> | definition | 344–369 | <code>OrderedJson validate_http_send(const BrokerHttpEnvironment&amp; environment,const std::string&amp; request_id,const GrantRequest&amp; grant_request, const GrantDecision&amp; decision,const Json&amp; input,const ServiceHttpBuildResult&amp; built, bool require_model_wire_check,BrokerStreamSink* stream_sink)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:344:definition:18539 -->
| <code>cred::BrokerHttpUseCase::Execute</code> | definition | 374–430 | <code>OrderedJson BrokerHttpUseCase::Execute(const Environment&amp; dependencies, const std::string&amp; request_id, const GrantRequest&amp; grant_request, const Json&amp; input, const GrantDecision&amp; decision, const FolderLoad&amp; load, BrokerStreamSink* stream_sink, bool require_model_wire_check)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp:374:definition:20008 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::BrokerHttpUseCase::Execute</code> | declaration | 27–29 | <code>Execute(const Environment&amp; environment,const std::string&amp; request_id, const GrantRequest&amp; request,const nlohmann::json&amp; input,const GrantDecision&amp; decision, const FolderLoad&amp; load,BrokerStreamSink* stream_sink,bool require_model_wire_check)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h:27:declaration:1419 -->
| <code>cred::BrokerHttpUseCase::HandleBrokerRequestInternal</code> | declaration | 30–31 | <code>HandleBrokerRequestInternal(const BrokerConfig&amp;,const nlohmann::json&amp;, const std::string&amp;,BrokerAuthState&amp;,BrokerStreamSink*)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h:30:declaration:1711 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::broker_denial</code> | definition | 9–22 | <code>inline nlohmann::ordered_json broker_denial(const std::string&amp; request_id, const std::string&amp; code, int exit_code, const std::string&amp; message, const std::string&amp; grant_id = {}, const std::string&amp; event_id = {})</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h:9:definition:546 -->
| <code>cred::broker_success</code> | definition | 25–38 | <code>inline nlohmann::ordered_json broker_success(const std::string&amp; request_id, const std::string&amp; grant_id, const std::string&amp; event_id, const std::string&amp; message, nlohmann::ordered_json output)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h:25:definition:1279 -->
| <code>cred::broker_audit_event</code> | definition | 41–62 | <code>inline FolderAuditEvent broker_audit_event(const std::string&amp; resource_id,const std::string&amp; result, const std::string&amp; note,const std::string&amp; request_id={},const std::string&amp; run_id={}, const std::string&amp; grant_id={},const std::string&amp; event_id={},const std::string&amp; service_id={}, const std::string&amp; http_method={},const std::string&amp; http_path={},int http_status=0,size_t bytes=0,long long duration_ms=0)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h:41:definition:1932 -->

## src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::BrokerStreamSink::~BrokerStreamSink</code> | definition | 10–10 | <code>virtual ~BrokerStreamSink() = default;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h:10:definition:520 -->
| <code>cred::BrokerStreamSink::Write</code> | declaration | 12–12 | <code>Write(const nlohmann::ordered_json&amp; message)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h:12:declaration:653 -->

## src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) · F28 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>opt</code> | lambda | 21–25 | <code>(name, fallback = &quot;&quot;) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:21:lambda:1320 -->
| <code>&lt;anonymous&gt;</code> | lambda | 70–70 | <code>(a, b) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:70:lambda:3172 -->
| <code>loadCredential</code> | lambda | 75–75 | <code>(id) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:75:lambda:3407 -->
| <code>loadService</code> | lambda | 76–76 | <code>(id) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:76:lambda:3462 -->
| <code>loadIdentity</code> | lambda | 77–77 | <code>(id) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:77:lambda:3515 -->
| <code>loadBinding</code> | lambda | 78–78 | <code>(id) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:78:lambda:3571 -->
| <code>loadDevice</code> | lambda | 79–79 | <code>(id) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:79:lambda:3625 -->
| <code>appendAudit</code> | lambda | 82–90 | <code>(event) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:82:lambda:3767 -->
| <code>sendJson</code> | lambda | 92–99 | <code>(res, status, value) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:92:lambda:4076 -->
| <code>&lt;anonymous&gt;</code> | lambda | 104–234 | <code>async (req, res) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:104:lambda:4587 -->
| <code>&lt;anonymous&gt;</code> | lambda | 152–152 | <code>(m) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:152:lambda:6552 -->
| <code>&lt;anonymous&gt;</code> | lambda | 217–217 | <code>() =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:217:lambda:9605 -->
| <code>&lt;anonymous&gt;</code> | lambda | 219–231 | <code>(error) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:219:lambda:9796 -->
| <code>&lt;anonymous&gt;</code> | lambda | 236–239 | <code>(error) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:236:lambda:10503 -->
| <code>&lt;anonymous&gt;</code> | lambda | 245–247 | <code>() =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs:245:lambda:10888 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>decodeGrantProcessResult</code> | definition | 9–22 | <code>function decodeGrantProcessResult(result)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:9:definition:671 -->
| <code>&lt;anonymous&gt;</code> | lambda | 20–20 | <code>field=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:20:lambda:1592 -->
| <code>createAuthorizationStages</code> | definition | 25–165 | <code>function createAuthorizationStages(folder, credExe, grants, authorityId, authorityEpoch, loadBinding, loadDevice, loadIdentity, appendAudit, sendJson, runProcess = spawnSync)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:25:definition:1878 -->
| <code>placementAllows</code> | lambda | 27–37 | <code>(route, scope) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:27:lambda:2197 -->
| <code>bindingAllows</code> | lambda | 39–80 | <code>(route, credentialId, model, now) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:39:lambda:2888 -->
| <code>&lt;anonymous&gt;</code> | lambda | 59–59 | <code>value=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:59:lambda:3885 -->
| <code>&lt;anonymous&gt;</code> | lambda | 69–69 | <code>id =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:69:lambda:4404 -->
| <code>identityAllows</code> | lambda | 83–98 | <code>(route) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:83:lambda:5180 -->
| <code>grantCheck</code> | lambda | 102–119 | <code>(route, credential, model) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:102:lambda:6035 -->
| <code>authorizeRoute</code> | definition | 123–164 | <code>function authorizeRoute(res, route, credential, model, method, requestUrl, started)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs:123:definition:7042 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs) · F28 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>resolveGatewayPaths</code> | definition | 11–24 | <code>function resolveGatewayPaths(config,file,credExecutable=&#x27;&#x27;)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs:11:definition:726 -->
| <code>loadGatewayConfig</code> | definition | 28–48 | <code>function loadGatewayConfig(file)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs:28:definition:1746 -->
| <code>&lt;anonymous&gt;</code> | lambda | 60–60 | <code>route =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs:60:lambda:3949 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>validModelId</code> | lambda | 4–5 | <code>model =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs:4:lambda:376 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>prepareUpstream</code> | definition | 6–68 | <code>function prepareUpstream(req, res, route, suffix, requestUrl, service, credential, api, body, sendJson, catalogEndpoint)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs:6:definition:561 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs) · F28 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>referenceRouteValid</code> | lambda | 7–10 | <code>route =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs:7:lambda:545 -->
| <code>resolveReferenceRoute</code> | definition | 14–38 | <code>function resolveReferenceRoute(route, load)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs:14:definition:1038 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>safeRequestTarget</code> | lambda | 6–11 | <code>(target) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:6:lambda:535 -->
| <code>&lt;anonymous&gt;</code> | lambda | 10–10 | <code>part =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:10:lambda:870 -->
| <code>bindingExpiry</code> | lambda | 14–18 | <code>(value) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:14:lambda:1045 -->
| <code>endpointFor</code> | lambda | 21–28 | <code>(service, api) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:21:lambda:1432 -->
| <code>&lt;anonymous&gt;</code> | lambda | 24–27 | <code>(item) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:24:lambda:1571 -->
| <code>pathAllowed</code> | lambda | 31–37 | <code>(finalPath, prefixes) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:31:lambda:1917 -->
| <code>&lt;anonymous&gt;</code> | lambda | 33–36 | <code>(prefix) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:33:lambda:2013 -->
| <code>matchRoute</code> | lambda | 40–48 | <code>(routes, pathname) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:40:lambda:2310 -->
| <code>authOk</code> | lambda | 51–56 | <code>(req, route) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:51:lambda:2700 -->
| <code>readBody</code> | lambda | 59–73 | <code>(req, maxBytes) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:59:lambda:3055 -->
| <code>&lt;anonymous&gt;</code> | lambda | 59–73 | <code>(resolve, reject) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:59:lambda:3086 -->
| <code>&lt;anonymous&gt;</code> | lambda | 62–70 | <code>(chunk) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:62:lambda:3163 -->
| <code>&lt;anonymous&gt;</code> | lambda | 71–71 | <code>() =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:71:lambda:3394 -->
| <code>parseModel</code> | lambda | 76–85 | <code>(body) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs:76:lambda:3610 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>createResponseHandler</code> | definition | 6–56 | <code>function createResponseHandler(res, route, credential, model, method, started, upstreamUrl, directSecret, auth, appendAudit, maxResponseBytes)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:6:definition:541 -->
| <code>onUpstreamResponse</code> | lambda | 9–53 | <code>async (upstreamRes) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:9:lambda:967 -->
| <code>write</code> | lambda | 20–26 | <code>chunk=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:20:lambda:1802 -->
| <code>&lt;anonymous&gt;</code> | lambda | 20–26 | <code>(resolve,reject)=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:20:lambda:1821 -->
| <code>cleanup</code> | lambda | 23–23 | <code>()=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:23:lambda:1990 -->
| <code>drain</code> | lambda | 24–24 | <code>()=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:24:lambda:2087 -->
| <code>closed</code> | lambda | 24–24 | <code>()=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs:24:lambda:2121 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>responseRedactor</code> | definition | 6–22 | <code>function responseRedactor(values)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs:6:definition:571 -->
| <code>&lt;anonymous&gt;</code> | lambda | 7–7 | <code>value=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs:7:lambda:665 -->
| <code>&lt;anonymous&gt;</code> | lambda | 7–7 | <code>(a,b)=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs:7:lambda:697 -->
| <code>&lt;anonymous&gt;</code> | lambda | 11–21 | <code>(chunk=Buffer.alloc(0),final=false)=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs:11:lambda:923 -->
| <code>&lt;anonymous&gt;</code> | lambda | 15–15 | <code>pattern=&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs:15:lambda:1239 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs) · F28 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>createFolderSnapshot</code> | definition | 9–85 | <code>function createFolderSnapshot(folder)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs:9:definition:639 -->
| <code>snapshotFor</code> | lambda | 11–36 | <code>(file) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs:11:lambda:732 -->
| <code>collections</code> | lambda | 38–63 | <code>() =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs:38:lambda:2147 -->
| <code>&lt;anonymous&gt;</code> | lambda | 55–58 | <code>({file}) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs:55:lambda:3174 -->
| <code>load</code> | lambda | 65–78 | <code>(identity, id, strict = false) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs:65:lambda:3656 -->

## src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs) · F29 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>openUpstream</code> | definition | 9–42 | <code>async function openUpstream(route, upstreamUrl, method, headers, timeoutMs, onUpstreamResponse)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs:9:definition:622 -->
| <code>&lt;anonymous&gt;</code> | lambda | 31–39 | <code>(resolve, reject) =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs:31:lambda:2025 -->
| <code>failed</code> | lambda | 32–32 | <code>error =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs:32:lambda:2069 -->
| <code>&lt;anonymous&gt;</code> | lambda | 34–38 | <code>socket =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs:34:lambda:2159 -->
| <code>ready</code> | lambda | 35–35 | <code>() =&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs:35:lambda:2193 -->

## src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::ParseResponseHeaders</code> | definition | 30–63 | <code>bool ParseResponseHeaders(const std::string&amp; raw, std::vector&lt;std::pair&lt;std::string, std::string&gt;&gt;&amp; out)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp:30:definition:822 -->
| <code>cred::&lt;anonymous-namespace&gt;::QueryRawHeaders</code> | definition | 66–83 | <code>bool QueryRawHeaders(HINTERNET request, std::string&amp; raw)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp:66:definition:2357 -->
| <code>cred::WinHttpTransport::Send</code> | definition | 88–274 | <code>bool WinHttpTransport::Send(const HttpRequestSpec&amp; spec, const HttpHeadSink&amp; head_sink, const HttpChunkSink&amp; chunk_sink, HttpResponseHead&amp; head, HttpTransportError&amp; error, bool&amp; truncated)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp:88:definition:3246 -->

## src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) · F27 · [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::WinHttpTransport::Send</code> | declaration | 14–16 | <code>Send(const HttpRequestSpec&amp; request, const HttpHeadSink&amp; head_sink, const HttpChunkSink&amp; chunk_sink, HttpResponseHead&amp; head, HttpTransportError&amp; error, bool&amp; truncated) override</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h:14:declaration:683 -->

## src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp) · F30 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Adapter</code> | definition | 12–14 | <code>std::filesystem::path Adapter()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:12:definition:656 -->
| <code>cred::ui::ParseGatewaySnapshot</code> | definition | 17–27 | <code>GatewaySnapshot ParseGatewaySnapshot(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:17:definition:865 -->
| <code>cred::ui::ExplainGateway</code> | definition | 28–43 | <code>std::wstring ExplainGateway(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:28:definition:1602 -->
| <code>cred::ui::GatewayController::~GatewayController</code> | definition | 45–48 | <code>GatewayController::~GatewayController()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:45:definition:3184 -->
| <code>cred::ui::GatewayController::Begin</code> | definition | 50–73 | <code>bool GatewayController::Begin(const std::filesystem::path&amp; config,const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:50:definition:3434 -->
| <code>cred::ui::GatewayController::Poll</code> | definition | 75–83 | <code>bool GatewayController::Poll()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:75:definition:5651 -->
| <code>cred::ui::in</code> | declaration | 81–81 | <code>in(result_)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp:81:declaration:6004 -->

## src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h) · F30 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::GatewaySnapshot::CanStart</code> | definition | 16–16 | <code>bool CanStart() const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:16:definition:733 -->
| <code>cred::ui::GatewaySnapshot::CanStop</code> | definition | 17–17 | <code>bool CanStop() const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:17:definition:804 -->
| <code>cred::ui::ParseGatewaySnapshot</code> | declaration | 20–20 | <code>ParseGatewaySnapshot(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:20:declaration:993 -->
| <code>cred::ui::ExplainGateway</code> | declaration | 22–22 | <code>ExplainGateway(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:22:declaration:1160 -->
| <code>cred::ui::GatewayController::GatewayController</code> | definition | 26–26 | <code>GatewayController()=default;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:26:definition:1344 -->
| <code>cred::ui::GatewayController::GatewayController</code> | definition | 27–27 | <code>GatewayController(const GatewayController&amp;)=delete;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:27:definition:1377 -->
| <code>cred::ui::GatewayController::operator=</code> | definition | 28–28 | <code>GatewayController&amp; operator=(const GatewayController&amp;)=delete;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:28:definition:1433 -->
| <code>cred::ui::GatewayController::~GatewayController</code> | declaration | 29–29 | <code>~GatewayController()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:29:declaration:1500 -->
| <code>cred::ui::GatewayController::Begin</code> | declaration | 31–31 | <code>Begin(const std::filesystem::path&amp; config,const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:31:declaration:1639 -->
| <code>cred::ui::GatewayController::Poll</code> | declaration | 33–33 | <code>Poll()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:33:declaration:1831 -->
| <code>cred::ui::GatewayController::Busy</code> | definition | 34–34 | <code>bool Busy()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h:34:definition:1843 -->

## src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1

[源文件](src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1) · F30 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>&lt;scriptblock&gt;</code> | scriptblock | 27–27 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1:27:scriptblock:1628 -->
| <code>Find-OwnedProcess</code> | definition | 34–46 | <code>function Find-OwnedProcess</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1:34:definition:2212 -->
| <code>Listening</code> | definition | 47–49 | <code>function Listening</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1:47:definition:3228 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 131–131 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1:131:scriptblock:8956 -->

## src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp) · F30 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Key</code> | definition | 12–17 | <code>std::wstring Key(const std::filesystem::path&amp; config)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:12:definition:682 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NodeState</code> | definition | 18–21 | <code>ProxyObservation NodeState(const GatewaySnapshot&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:18:definition:974 -->
| <code>cred::ui::ProxyRuntime::Select</code> | definition | 23–33 | <code>ProxyInstance* ProxyRuntime::Select(const std::filesystem::path&amp; config)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:23:definition:1162 -->
| <code>cred::ui::ProxyRuntime::Selected</code> | definition | 34–34 | <code>ProxyInstance* ProxyRuntime::Selected()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:34:definition:1862 -->
| <code>cred::ui::ProxyRuntime::Find</code> | definition | 35–37 | <code>const ProxyInstance* ProxyRuntime::Find(const std::filesystem::path&amp; config)const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:35:definition:2007 -->
| <code>cred::ui::ProxyRuntime::Observe</code> | definition | 38–41 | <code>void ProxyRuntime::Observe(ProxyInstance&amp; item,const ProxyObservation&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:38:definition:2202 -->
| <code>cred::ui::ProxyRuntime::Begin</code> | definition | 43–57 | <code>bool ProxyRuntime::Begin(ProxyInstance&amp; item,const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:43:definition:2550 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 47–48 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:47:lambda:2910 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 50–50 | <code>[adapter,path,operation]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:50:lambda:3164 -->
| <code>cred::ui::ProxyRuntime::StartSelected</code> | definition | 58–66 | <code>bool ProxyRuntime::StartSelected()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:58:definition:3547 -->
| <code>cred::ui::ProxyRuntime::StopSelected</code> | definition | 67–69 | <code>bool ProxyRuntime::StopSelected()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:67:definition:4120 -->
| <code>cred::ui::ProxyRuntime::StopAll</code> | definition | 70–70 | <code>void ProxyRuntime::StopAll()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:70:definition:4378 -->
| <code>cred::ui::ProxyRuntime::CloseManagement</code> | definition | 72–76 | <code>void ProxyRuntime::CloseManagement()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:72:definition:4755 -->
| <code>cred::ui::ProxyRuntime::ConfigureStartup</code> | definition | 77–79 | <code>void ProxyRuntime::ConfigureStartup(const std::filesystem::path&amp; config)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:77:definition:5101 -->
| <code>cred::ui::ProxyRuntime::RollbackNewStarts</code> | definition | 80–81 | <code>void ProxyRuntime::RollbackNewStarts()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:80:definition:5245 -->
| <code>cred::ui::ProxyRuntime::Tick</code> | definition | 83–105 | <code>bool ProxyRuntime::Tick()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:83:definition:5608 -->
| <code>cred::ui::ProxyRuntime::RunningCount</code> | definition | 107–107 | <code>size_t ProxyRuntime::RunningCount()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:107:definition:7548 -->
| <code>cred::ui::ProxyRuntime::Running</code> | definition | 108–108 | <code>bool ProxyRuntime::Running()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:108:definition:7682 -->
| <code>cred::ui::ProxyRuntime::Unknown</code> | definition | 109–109 | <code>bool ProxyRuntime::Unknown()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:109:definition:7743 -->
| <code>cred::ui::ProxyRuntime::Busy</code> | definition | 110–110 | <code>bool ProxyRuntime::Busy()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:110:definition:7870 -->
| <code>cred::ui::ProxyRuntime::Summary</code> | definition | 111–115 | <code>std::wstring ProxyRuntime::Summary()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:111:definition:7977 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 112–112 | <code>[](const auto&amp; p)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp:112:lambda:8086 -->

## src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h) · F30 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ProxyInstance::Busy</code> | definition | 21–21 | <code>bool Busy()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:21:definition:1005 -->
| <code>cred::ui::ProxyRuntime::Select</code> | declaration | 29–29 | <code>Select(const std::filesystem::path&amp; config)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:29:declaration:1480 -->
| <code>cred::ui::ProxyRuntime::Selected</code> | declaration | 31–31 | <code>Selected()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:31:declaration:1633 -->
| <code>cred::ui::ProxyRuntime::Find</code> | declaration | 32–32 | <code>Find(const std::filesystem::path&amp; config) const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:32:declaration:1670 -->
| <code>cred::ui::ProxyRuntime::Instances</code> | definition | 33–33 | <code>const std::map&lt;std::wstring,std::unique_ptr&lt;ProxyInstance&gt;&gt;&amp; Instances()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:33:definition:1723 -->
| <code>cred::ui::ProxyRuntime::StartSelected</code> | declaration | 35–35 | <code>StartSelected()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:35:declaration:1916 -->
| <code>cred::ui::ProxyRuntime::StopSelected</code> | declaration | 36–36 | <code>StopSelected()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:36:declaration:1942 -->
| <code>cred::ui::ProxyRuntime::StopAll</code> | declaration | 38–38 | <code>StopAll()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:38:declaration:2059 -->
| <code>cred::ui::ProxyRuntime::CloseManagement</code> | declaration | 40–40 | <code>CloseManagement()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:40:declaration:2173 -->
| <code>cred::ui::ProxyRuntime::ConfigureStartup</code> | declaration | 42–42 | <code>ConfigureStartup(const std::filesystem::path&amp; config)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:42:declaration:2287 -->
| <code>cred::ui::ProxyRuntime::RollbackNewStarts</code> | declaration | 44–44 | <code>RollbackNewStarts()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:44:declaration:2451 -->
| <code>cred::ui::ProxyRuntime::Tick</code> | declaration | 46–46 | <code>Tick()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:46:declaration:2592 -->
| <code>cred::ui::ProxyRuntime::Running</code> | declaration | 48–48 | <code>Running()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:48:declaration:2734 -->
| <code>cred::ui::ProxyRuntime::Unknown</code> | declaration | 49–49 | <code>Unknown()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:49:declaration:2759 -->
| <code>cred::ui::ProxyRuntime::Busy</code> | declaration | 50–50 | <code>Busy()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:50:declaration:2784 -->
| <code>cred::ui::ProxyRuntime::RetainHost</code> | definition | 51–51 | <code>bool RetainHost()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:51:definition:2801 -->
| <code>cred::ui::ProxyRuntime::RunningCount</code> | declaration | 52–52 | <code>RunningCount()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:52:declaration:2873 -->
| <code>cred::ui::ProxyRuntime::Summary</code> | declaration | 53–53 | <code>Summary()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:53:declaration:2911 -->
| <code>cred::ui::ProxyRuntime::Begin</code> | declaration | 59–59 | <code>Begin(ProxyInstance&amp; item,const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:59:declaration:3115 -->
| <code>cred::ui::ProxyRuntime::Observe</code> | declaration | 60–60 | <code>Observe(ProxyInstance&amp; item,const ProxyObservation&amp; observation)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h:60:declaration:3181 -->

## src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ManagementMenu</code> | definition | 8–10 | <code>std::vector&lt;controls::MenuItem&gt; ManagementMenu()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:8:definition:499 -->
| <code>cred::ui::ProxyMenu</code> | definition | 11–14 | <code>std::vector&lt;controls::MenuItem&gt; ProxyMenu(const std::wstring&amp; summary,bool busy,bool retained)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:11:definition:691 -->
| <code>cred::ui::AiAccessMenu</code> | definition | 15–15 | <code>std::vector&lt;controls::MenuItem&gt; AiAccessMenu(const GatewaySnapshot&amp; state,bool busy,bool configured)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:15:definition:1020 -->
| <code>cred::ui::AiAccessTray::~AiAccessTray</code> | definition | 16–16 | <code>AiAccessTray::~AiAccessTray()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:16:definition:1199 -->
| <code>cred::ui::AiAccessTray::Notify</code> | definition | 18–24 | <code>bool AiAccessTray::Notify(DWORD operation,HWND owner)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:18:definition:1359 -->
| <code>cred::ui::AiAccessTray::SetEnabled</code> | definition | 26–30 | <code>bool AiAccessTray::SetEnabled(HWND owner,bool enabled)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:26:definition:2010 -->
| <code>cred::ui::AiAccessTray::RestoreIcon</code> | definition | 31–31 | <code>bool AiAccessTray::RestoreIcon(HWND owner)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp:31:definition:2225 -->

## src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::AiAccessMenu</code> | declaration | 13–13 | <code>AiAccessMenu(const GatewaySnapshot&amp; state,bool busy,bool configured)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:13:declaration:872 -->
| <code>cred::ui::ProxyMenu</code> | declaration | 15–15 | <code>ProxyMenu(const std::wstring&amp; summary,bool busy,bool retained)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:15:declaration:1071 -->
| <code>cred::ui::ManagementMenu</code> | declaration | 17–17 | <code>ManagementMenu()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:17:declaration:1259 -->
| <code>cred::ui::AiAccessTray::AiAccessTray</code> | definition | 21–21 | <code>explicit AiAccessTray(bool management=false):management_(management)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:21:definition:1386 -->
| <code>cred::ui::AiAccessTray::~AiAccessTray</code> | declaration | 22–22 | <code>~AiAccessTray()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:22:declaration:1461 -->
| <code>cred::ui::AiAccessTray::SetEnabled</code> | declaration | 26–26 | <code>SetEnabled(HWND owner,bool enabled)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:26:declaration:1684 -->
| <code>cred::ui::AiAccessTray::Enabled</code> | definition | 27–27 | <code>bool Enabled()const</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:27:definition:1725 -->
| <code>cred::ui::AiAccessTray::RestoreIcon</code> | declaration | 29–29 | <code>RestoreIcon(HWND owner)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:29:declaration:1857 -->
| <code>cred::ui::AiAccessTray::Notify</code> | declaration | 32–32 | <code>Notify(DWORD operation,HWND owner)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h:32:declaration:1963 -->

## src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::ProxyRow</code> | definition | 41–41 | <code>void ProxyRow(HWND,State&amp; state,const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:41:definition:2017 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ConfigRow</code> | definition | 42–44 | <code>void ConfigRow(HWND hwnd,State&amp; state,const std::string&amp; listen)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:42:definition:2104 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::ProjectionSelection</code> | definition | 48–50 | <code>ProjectionSelection(HWND hwnd,State&amp; value):list(GetDlgItem(hwnd,Routes)),state(value),top(ListView_GetTopIndex(list))</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:48:definition:2566 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::~ProjectionSelection</code> | definition | 51–57 | <code>~ProjectionSelection()</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:51:definition:2879 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Load</code> | definition | 60–121 | <code>void Load(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:60:definition:3653 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::selection</code> | declaration | 61–61 | <code>selection(hwnd,state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:61:declaration:3714 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RenderStatus</code> | definition | 123–153 | <code>void RenderStatus(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:123:definition:8903 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Control</code> | definition | 155–168 | <code>void Control(HWND hwnd, State&amp; state, const wchar_t* operation)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:155:definition:12178 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Poll</code> | definition | 169–174 | <code>void Poll(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:169:definition:13040 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ChooseConfig</code> | definition | 175–181 | <code>void ChooseConfig(HWND hwnd, State&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:175:definition:13288 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 182–193 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:182:definition:13654 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ProxyActions</code> | definition | 194–228 | <code>std::vector&lt;ContractActionBinding&gt; ProxyActions(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:194:definition:14569 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 196–196 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:196:lambda:14684 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 197–199 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:197:lambda:14758 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 200–200 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:200:lambda:15071 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 201–201 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:201:lambda:15241 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 202–207 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:202:lambda:15340 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 208–213 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:208:lambda:15648 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 214–214 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:214:lambda:15936 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 215–222 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:215:lambda:16055 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 223–226 | <code>[hwnd]</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:223:lambda:16827 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 230–269 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:230:definition:17194 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 231–231 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:231:declaration:17288 -->
| <code>cred::ui::ShowCredentialProxyDialog</code> | definition | 272–277 | <code>void ShowCredentialProxyDialog(HWND owner,ProxyRuntime&amp; runtime,const std::filesystem::path&amp; credential_source)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:272:definition:20183 -->
| <code>cred::ui::ShowGatewayDialog</code> | definition | 278–282 | <code>void ShowGatewayDialog(HWND owner,const std::filesystem::path&amp; config)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:278:definition:20739 -->
| <code>cred::ui::ShowAiAccessDialog</code> | definition | 283–287 | <code>void ShowAiAccessDialog(HWND owner,std::filesystem::path&amp; config,GatewayController&amp; controller,bool&amp; tray_enabled)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp:283:definition:21134 -->

## src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowGatewayDialog</code> | declaration | 10–10 | <code>ShowGatewayDialog(HWND owner, const std::filesystem::path&amp; config = {})</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h:10:declaration:517 -->
| <code>cred::ui::ShowCredentialProxyDialog</code> | declaration | 13–13 | <code>ShowCredentialProxyDialog(HWND owner,ProxyRuntime&amp; runtime,const std::filesystem::path&amp; credential_source)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h:13:declaration:731 -->
| <code>cred::ui::ShowAiAccessDialog</code> | declaration | 16–17 | <code>ShowAiAccessDialog(HWND owner, std::filesystem::path&amp; config, GatewayController&amp; controller, bool&amp; tray_enabled)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h:16:declaration:973 -->

## src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Nick</code> | definition | 28–31 | <code>std::wstring Nick(const FolderFile* file,const Json&amp; row)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:28:definition:1128 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BuildChoices</code> | definition | 33–52 | <code>Choices BuildChoices(const FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:33:definition:1483 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 36–39 | <code>[&amp;](const char* entity,const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:36:lambda:1676 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Simple</code> | definition | 54–64 | <code>bool Simple(const Json&amp; value)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:54:definition:3199 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::MatchRoute</code> | definition | 65–73 | <code>std::string MatchRoute(const Choices&amp; choices,const Json&amp; route)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:65:definition:4380 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Guided</code> | definition | 74–121 | <code>bool Guided(HWND owner,const Json&amp; base,const Choices&amp; choices,const std::string&amp; chosen, const std::filesystem::path&amp; source,bool editing,const EditorSave&amp; save)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:74:definition:4860 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 83–85 | <code>[&amp;](const char* key,const char* zh,const char* en,const char* type=&quot;string&quot;)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:83:lambda:5781 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 96–98 | <code>[&amp;](const Json&amp;)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:96:lambda:7151 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 98–98 | <code>[](const Json&amp; d)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:98:lambda:7252 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 99–102 | <code>[&amp;](const Json&amp; d)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:99:lambda:7476 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 102–102 | <code>[&amp;](const Json&amp; d)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:102:lambda:7765 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 103–107 | <code>[&amp;](const Json&amp; d)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:103:lambda:8092 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 110–120 | <code>[&amp;](const Json&amp; d)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:110:lambda:8727 -->
| <code>cred::ui::SaveGatewayWorkspaceRecord</code> | definition | 123–138 | <code>std::string SaveGatewayWorkspaceRecord(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow* current, const nlohmann::json&amp; value, ProxyRuntime&amp; runtime)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:123:definition:9495 -->
| <code>cred::ui::ShowGatewayEditor</code> | definition | 140–205 | <code>bool ShowGatewayEditor(HWND owner,std::filesystem::path&amp; path,GatewayEditorContext&amp; context)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:140:definition:10461 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 174–178 | <code>[&amp;](const Json&amp; candidate)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:174:lambda:13535 -->
| <code>cred::ui::ShowGatewayEditor</code> | definition | 206–208 | <code>bool ShowGatewayEditor(HWND owner,std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp:206:definition:15746 -->

## src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::SaveGatewayWorkspaceRecord</code> | declaration | 11–13 | <code>SaveGatewayWorkspaceRecord(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow* current, const nlohmann::json&amp; value, ProxyRuntime&amp; runtime)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h:11:declaration:600 -->
| <code>cred::ui::ShowGatewayEditor</code> | declaration | 15–15 | <code>ShowGatewayEditor(HWND owner,std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h:15:declaration:954 -->
| <code>cred::ui::ShowGatewayEditor</code> | declaration | 20–20 | <code>ShowGatewayEditor(HWND owner,std::filesystem::path&amp; path,GatewayEditorContext&amp; context)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h:20:declaration:1147 -->

## src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ProxyWorkspaceAdapter</code> | definition | 16–31 | <code>WorkspaceAdapter ProxyWorkspaceAdapter(const std::filesystem::path&amp; source,const std::filesystem::path&amp; grants,ProxyRuntime&amp; runtime)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:16:definition:772 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 18–18 | <code>[&amp;runtime](auto&amp; load)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:18:lambda:1014 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 19–22 | <code>[&amp;runtime](const auto&amp; path)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:19:lambda:1093 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 23–29 | <code>[grants](HWND owner,bool create,const WorkspaceEditContext&amp; context)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:23:lambda:1314 -->
| <code>cred::ui::ProjectProxyFolder</code> | definition | 36–87 | <code>void ProjectProxyFolder(cred::FolderLoad&amp; load,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:36:definition:2175 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 38–50 | <code>[&amp;](const std::string&amp; node,const cred::FileContract&amp; contract)-&gt;cred::FolderFile&amp;</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:38:lambda:2329 -->
| <code>cred::ui::ProjectProxyStatus</code> | definition | 89–98 | <code>void ProjectProxyStatus(cred::FolderLoad&amp; load,const ProxyRuntime&amp; runtime)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp:89:definition:6185 -->

## src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ProjectProxyFolder</code> | declaration | 12–12 | <code>ProjectProxyFolder(cred::FolderLoad&amp; load,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h:12:declaration:706 -->
| <code>cred::ui::ProjectProxyStatus</code> | declaration | 14–14 | <code>ProjectProxyStatus(cred::FolderLoad&amp; load,const ProxyRuntime&amp; runtime)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h:14:declaration:901 -->
| <code>cred::ui::ProxyWorkspaceAdapter</code> | declaration | 15–15 | <code>ProxyWorkspaceAdapter(const std::filesystem::path&amp; source,const std::filesystem::path&amp; grants,ProxyRuntime&amp; runtime)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h:15:declaration:990 -->

## src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp

[源文件](src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp) · F31 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::EndpointBasePath</code> | definition | 82–90 | <code>std::string EndpointBasePath(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:82:definition:2858 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SelectedEndpoint</code> | definition | 92–99 | <code>int SelectedEndpoint(const ServiceApiDialogState* state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:92:definition:3230 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetApiControls</code> | definition | 101–130 | <code>void SetApiControls(ServiceApiDialogState* state, const nlohmann::json&amp; api)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:101:definition:3541 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi</code> | definition | 133–169 | <code>bool BuildServiceApi(ServiceApiDialogState* state, nlohmann::json&amp; api, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:133:definition:4980 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutServiceApiDialog</code> | definition | 172–214 | <code>void LayoutServiceApiDialog(HWND hwnd, ServiceApiDialogState* state)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:172:definition:6636 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc</code> | definition | 217–382 | <code>LRESULT CALLBACK ServiceApiProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:217:definition:9166 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 219–219 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:219:declaration:9313 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 228–247 | <code>[&amp;](int id, const char* key, const char* type, const nlohmann::json&amp; initial, bool auth = false, DWORD style = 0)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:228:lambda:9761 -->
| <code>cred::ui::ShowServiceApiDialog</code> | definition | 389–416 | <code>bool ShowServiceApiDialog(HWND owner,const cred::FolderRow&amp; service,nlohmann::json&amp; updated,const EditorSave&amp; save)</code> |<!-- symbol:src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp:389:definition:18242 -->

## src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp) · F32 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::install_git_helper</code> | definition | 6–20 | <code>GitCommandResult install_git_helper(const GitHelperOptions&amp; options,const std::function&lt;bool()&gt;&amp; confirm, const std::function&lt;bool()&gt;&amp; confirm_conflict,const GitCommandDependencies&amp; dependencies)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp:6:definition:376 -->
| <code>cred::remove_git_helper</code> | definition | 22–29 | <code>GitCommandResult remove_git_helper(const GitHelperOptions&amp; options,const std::function&lt;bool()&gt;&amp; confirm, const GitCommandDependencies&amp; dependencies)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp:22:definition:1468 -->

## src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h

[源文件](src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h) · F32 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::install_git_helper</code> | declaration | 20–21 | <code>install_git_helper(const GitHelperOptions&amp; options,const std::function&lt;bool()&gt;&amp; confirm, const std::function&lt;bool()&gt;&amp; confirm_conflict,const GitCommandDependencies&amp; dependencies)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h:20:declaration:1468 -->
| <code>cred::remove_git_helper</code> | declaration | 23–24 | <code>remove_git_helper(const GitHelperOptions&amp; options,const std::function&lt;bool()&gt;&amp; confirm, const GitCommandDependencies&amp; dependencies)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h:23:declaration:1761 -->

## src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp) · F32 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::ends_with</code> | definition | 12–15 | <code>bool ends_with(const std::string&amp; text, const std::string&amp; suffix)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp:12:definition:501 -->
| <code>cred::normalize_auth_host</code> | definition | 20–28 | <code>std::string normalize_auth_host(const std::string&amp; host)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp:20:definition:823 -->
| <code>cred::auth_hosts_match</code> | definition | 30–33 | <code>bool auth_hosts_match(const std::string&amp; expected, const std::string&amp; requested)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp:30:definition:1335 -->
| <code>cred::auth_url_origin</code> | definition | 36–46 | <code>std::string auth_url_origin(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp:36:definition:1652 -->
| <code>cred::credential_auth_url</code> | definition | 49–78 | <code>std::string credential_auth_url(const FolderLoad&amp; load, const FolderFile&amp; file, const FolderRow&amp; credential)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp:49:definition:2289 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 54–64 | <code>[&amp;](const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp:54:lambda:2686 -->

## src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h

[源文件](src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h) · F32 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::normalize_auth_host</code> | declaration | 12–12 | <code>normalize_auth_host(const std::string&amp; host)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h:12:declaration:543 -->
| <code>cred::auth_hosts_match</code> | declaration | 14–14 | <code>auth_hosts_match(const std::string&amp; expected, const std::string&amp; requested)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h:14:declaration:708 -->
| <code>cred::auth_url_origin</code> | declaration | 16–16 | <code>auth_url_origin(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h:16:declaration:893 -->
| <code>cred::credential_auth_url</code> | declaration | 18–19 | <code>credential_auth_url(const FolderLoad&amp; load, const FolderFile&amp; file, const FolderRow&amp; credential)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h:18:declaration:1069 -->

## src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp) · F33 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::seed_git_configs</code> | definition | 28–50 | <code>bool seed_git_configs(const FolderLoad&amp; load,const std::filesystem::path&amp; source,const std::filesystem::path&amp; directory,const std::vector&lt;nlohmann::json&gt;&amp; templates)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:28:definition:1017 -->
| <code>cred::validate_git_helper_draft</code> | definition | 52–60 | <code>bool validate_git_helper_draft(const nlohmann::json&amp; value,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:52:definition:2650 -->
| <code>cred::save_git_helper_draft</code> | definition | 61–66 | <code>std::string save_git_helper_draft(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow* current, const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:61:definition:3153 -->
| <code>cred::validate_git_helper_config</code> | definition | 67–74 | <code>bool validate_git_helper_config(const nlohmann::json&amp; value,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:67:definition:3499 -->
| <code>cred::load_git_helper_config</code> | definition | 76–91 | <code>bool load_git_helper_config(const std::filesystem::path&amp; path,const std::string&amp; id, GitHelperOptions&amp; options,nlohmann::json&amp; row,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:76:definition:4001 -->
| <code>cred::&lt;anonymous-namespace&gt;::SlashPath</code> | definition | 94–98 | <code>std::string SlashPath(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:94:definition:5143 -->
| <code>cred::&lt;anonymous-namespace&gt;::Quote</code> | definition | 101–103 | <code>std::string Quote(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:101:definition:5416 -->
| <code>cred::&lt;anonymous-namespace&gt;::HelperQuote</code> | definition | 105–110 | <code>std::string HelperQuote(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:105:definition:5632 -->
| <code>cred::&lt;anonymous-namespace&gt;::RunGit</code> | definition | 112–116 | <code>bool RunGit(std::vector&lt;std::string&gt; arguments,std::string&amp; output,int&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:112:definition:5804 -->
| <code>cred::&lt;anonymous-namespace&gt;::RunConfig</code> | definition | 117–123 | <code>bool RunConfig(const GitHelperOptions&amp; options,std::initializer_list&lt;std::string&gt; tail, std::string&amp; output,int&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:117:definition:6083 -->
| <code>cred::&lt;anonymous-namespace&gt;::ConfigPrefix</code> | definition | 126–134 | <code>std::string ConfigPrefix(const GitHelperOptions&amp; options)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:126:definition:6592 -->
| <code>cred::&lt;anonymous-namespace&gt;::FindCredExe</code> | definition | 136–152 | <code>bool FindCredExe(std::filesystem::path&amp; exe, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:136:definition:6886 -->
| <code>cred::&lt;anonymous-namespace&gt;::ValidateRepo</code> | definition | 154–172 | <code>bool ValidateRepo(const GitHelperOptions&amp; options, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:154:definition:7526 -->
| <code>cred::&lt;anonymous-namespace&gt;::ReadExistingValues</code> | definition | 175–194 | <code>bool ReadExistingValues(const GitHelperOptions&amp; options, const std::string&amp; config_key, std::vector&lt;std::string&gt;&amp; values, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:175:definition:8252 -->
| <code>cred::&lt;anonymous-namespace&gt;::stream</code> | declaration | 187–187 | <code>stream(output)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:187:declaration:8774 -->
| <code>cred::&lt;anonymous-namespace&gt;::ClearSecret</code> | definition | 196–203 | <code>bool ClearSecret(AuthResolveResult&amp; resolved)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:196:definition:8978 -->
| <code>cred::GitHelperConfigKey</code> | definition | 207–210 | <code>std::string GitHelperConfigKey(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:207:definition:9269 -->
| <code>cred::BuildGitHelperPlan</code> | definition | 213–297 | <code>bool BuildGitHelperPlan(const GitHelperOptions&amp; options, GitHelperPlan&amp; plan, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:213:definition:9575 -->
| <code>cred::ApplyGitHelper</code> | definition | 300–341 | <code>bool ApplyGitHelper(const GitHelperOptions&amp; options, bool force, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:300:definition:13037 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 316–328 | <code>[&amp;](const std::string&amp; value) -&gt; bool</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:316:lambda:13624 -->
| <code>cred::RemoveGitHelper</code> | definition | 344–368 | <code>bool RemoveGitHelper(const GitHelperOptions&amp; options, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp:344:definition:14626 -->

## src/pipeline/L3_4-Git/L4_4_2-GitConfig.h

[源文件](src/pipeline/L3_4-Git/L4_4_2-GitConfig.h) · F33 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::seed_git_configs</code> | declaration | 17–17 | <code>seed_git_configs(const FolderLoad&amp; load,const std::filesystem::path&amp; source,const std::filesystem::path&amp; directory,const std::vector&lt;nlohmann::json&gt;&amp; templates)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:17:declaration:711 -->
| <code>cred::validate_git_helper_config</code> | declaration | 20–20 | <code>validate_git_helper_config(const nlohmann::json&amp; value, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:20:declaration:1004 -->
| <code>cred::validate_git_helper_draft</code> | declaration | 22–22 | <code>validate_git_helper_draft(const nlohmann::json&amp; value, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:22:declaration:1189 -->
| <code>cred::save_git_helper_draft</code> | declaration | 24–25 | <code>save_git_helper_draft(const std::filesystem::path&amp; folder, const FileContract&amp; contract, const FolderRow* current, const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:24:declaration:1376 -->
| <code>cred::load_git_helper_config</code> | declaration | 28–29 | <code>load_git_helper_config(const std::filesystem::path&amp; path, const std::string&amp; id, GitHelperOptions&amp; options, nlohmann::json&amp; row, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:28:declaration:1764 -->
| <code>cred::BuildGitHelperPlan</code> | declaration | 33–34 | <code>BuildGitHelperPlan(const GitHelperOptions&amp; options, GitHelperPlan&amp; plan, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:33:declaration:2091 -->
| <code>cred::ApplyGitHelper</code> | declaration | 37–38 | <code>ApplyGitHelper(const GitHelperOptions&amp; options, bool force, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:37:declaration:2298 -->
| <code>cred::RemoveGitHelper</code> | declaration | 41–41 | <code>RemoveGitHelper(const GitHelperOptions&amp; options, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:41:declaration:2471 -->
| <code>cred::GitHelperConfigKey</code> | declaration | 44–44 | <code>GitHelperConfigKey(const std::string&amp; url)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitConfig.h:44:declaration:2663 -->

## src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp) · F33 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::is_known_operation</code> | definition | 14–16 | <code>bool is_known_operation(const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:14:definition:513 -->
| <code>cred::&lt;anonymous-namespace&gt;::strip_carriage_return</code> | definition | 18–20 | <code>void strip_carriage_return(std::string&amp; line)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:18:definition:651 -->
| <code>cred::&lt;anonymous-namespace&gt;::consume_line</code> | definition | 25–52 | <code>bool consume_line(const std::string&amp; line, GitCredentialRequest&amp; request, std::string&amp; error, std::size_t line_number)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:25:definition:1036 -->
| <code>cred::&lt;anonymous-namespace&gt;::parse_lines</code> | definition | 54–66 | <code>bool parse_lines(const std::vector&lt;std::string&gt;&amp; lines, GitCredentialRequest&amp; request, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:54:definition:1984 -->
| <code>cred::parse_git_credential_request</code> | definition | 70–74 | <code>bool parse_git_credential_request(const std::vector&lt;std::string&gt;&amp; lines, GitCredentialRequest&amp; request, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:70:definition:2472 -->
| <code>cred::parse_git_credential_request</code> | definition | 77–90 | <code>bool parse_git_credential_request(std::istream&amp; in, GitCredentialRequest&amp; request, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:77:definition:2829 -->
| <code>cred::handle_git_credential</code> | definition | 93–135 | <code>GitCredentialResult handle_git_credential(const AuthBinding&amp; binding, const std::string&amp; machine, const GitCredentialRequest&amp; request)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp:93:definition:3463 -->

## src/pipeline/L3_4-Git/L4_4_2-GitCredential.h

[源文件](src/pipeline/L3_4-Git/L4_4_2-GitCredential.h) · F33 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::parse_git_credential_request</code> | declaration | 33–35 | <code>parse_git_credential_request(std::istream&amp; in, GitCredentialRequest&amp; request, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.h:33:declaration:1262 -->
| <code>cred::parse_git_credential_request</code> | declaration | 38–40 | <code>parse_git_credential_request(const std::vector&lt;std::string&gt;&amp; lines, GitCredentialRequest&amp; request, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.h:38:declaration:1515 -->
| <code>cred::handle_git_credential</code> | declaration | 47–49 | <code>handle_git_credential(const AuthBinding&amp; binding, const std::string&amp; machine, const GitCredentialRequest&amp; request)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-GitCredential.h:47:declaration:2116 -->

## src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp) · F33 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::equals_ignore_case</code> | definition | 27–35 | <code>bool equals_ignore_case(const std::string&amp; a, const std::string&amp; b)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:27:definition:707 -->
| <code>cred::&lt;anonymous-namespace&gt;::has_bad_filename_char</code> | definition | 37–57 | <code>bool has_bad_filename_char(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:37:definition:1076 -->
| <code>cred::&lt;anonymous-namespace&gt;::is_reserved_dos_name</code> | definition | 60–81 | <code>bool is_reserved_dos_name(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:60:definition:1720 -->
| <code>cred::&lt;anonymous-namespace&gt;::is_simple_key_filename</code> | definition | 83–90 | <code>bool is_simple_key_filename(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:83:definition:2427 -->
| <code>cred::&lt;anonymous-namespace&gt;::key_basename</code> | definition | 92–96 | <code>std::string key_basename(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:92:definition:2810 -->
| <code>cred::&lt;anonymous-namespace&gt;::is_reparse_point</code> | definition | 99–108 | <code>bool is_reparse_point(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:99:definition:3122 -->
| <code>cred::&lt;anonymous-namespace&gt;::validate_existing_keys_dir</code> | definition | 110–136 | <code>bool validate_existing_keys_dir(const std::filesystem::path&amp; keys_dir, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:110:definition:3471 -->
| <code>cred::is_safe_key_name</code> | definition | 141–150 | <code>bool is_safe_key_name(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:141:definition:4383 -->
| <code>cred::resolve_managed_key_path</code> | definition | 153–226 | <code>bool resolve_managed_key_path(const std::filesystem::path&amp; folder, const std::string&amp; ssh_key, std::filesystem::path&amp; key_path, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:153:definition:5036 -->
| <code>cred::read_managed_key_text</code> | definition | 229–261 | <code>bool read_managed_key_text(const std::filesystem::path&amp; folder, const std::string&amp; ssh_key, std::string&amp; text, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:229:definition:7321 -->
| <code>cred::in</code> | declaration | 248–248 | <code>in(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:248:declaration:7995 -->
| <code>cred::resolve_ssh_identity</code> | definition | 264–297 | <code>bool resolve_ssh_identity(const AuthBinding&amp; binding, const std::filesystem::path&amp; folder, const std::string&amp; machine, SshIdentity&amp; identity, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:264:definition:8448 -->
| <code>cred::ensure_managed_keys_dir</code> | definition | 300–337 | <code>bool ensure_managed_keys_dir(const std::filesystem::path&amp; folder, std::filesystem::path&amp; keys_dir, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp:300:definition:9629 -->

## src/pipeline/L3_4-Git/L4_4_2-SshKey.h

[源文件](src/pipeline/L3_4-Git/L4_4_2-SshKey.h) · F33 · [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::is_safe_key_name</code> | declaration | 29–29 | <code>is_safe_key_name(const std::string&amp; name)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.h:29:declaration:1343 -->
| <code>cred::resolve_managed_key_path</code> | declaration | 34–37 | <code>resolve_managed_key_path(const std::filesystem::path&amp; folder, const std::string&amp; ssh_key, std::filesystem::path&amp; key_path, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.h:34:declaration:1641 -->
| <code>cred::read_managed_key_text</code> | declaration | 42–44 | <code>read_managed_key_text(const std::filesystem::path&amp; folder, const std::string&amp; ssh_key, std::string&amp; text, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.h:42:declaration:2166 -->
| <code>cred::resolve_ssh_identity</code> | declaration | 53–56 | <code>resolve_ssh_identity(const AuthBinding&amp; binding, const std::filesystem::path&amp; folder, const std::string&amp; machine, SshIdentity&amp; identity, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.h:53:declaration:2861 -->
| <code>cred::ensure_managed_keys_dir</code> | declaration | 61–63 | <code>ensure_managed_keys_dir(const std::filesystem::path&amp; folder, std::filesystem::path&amp; keys_dir, std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_2-SshKey.h:61:declaration:3397 -->

## src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp) · F34 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::LoadOptions</code> | definition | 20–22 | <code>bool LoadOptions(const State&amp; state,cred::GitHelperOptions&amp; options,nlohmann::json&amp; row,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:20:definition:1010 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SameConfig</code> | definition | 24–28 | <code>bool SameConfig(const State&amp; state,const nlohmann::json&amp; reviewed,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:24:definition:1310 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LocalDevice</code> | definition | 30–34 | <code>bool LocalDevice(HWND hwnd,const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:30:definition:1718 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Read</code> | definition | 35–39 | <code>bool Read(HWND hwnd,const State&amp; state,cred::GitHelperOptions&amp; options,nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:35:definition:2013 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowPlan</code> | definition | 41–50 | <code>void ShowPlan(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:41:definition:2673 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Dependencies</code> | definition | 52–68 | <code>cred::GitCommandDependencies Dependencies(const State&amp; state,const nlohmann::json&amp; row)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:52:definition:3483 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 55–58 | <code>[&amp;state,&amp;row](const auto&amp; options,auto&amp; plan,auto&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:55:lambda:3706 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 59–62 | <code>[&amp;state,&amp;row](const auto&amp; options,bool force,auto&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:59:lambda:3955 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 63–66 | <code>[&amp;state,&amp;row](const auto&amp; options,auto&amp; error)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:63:lambda:4199 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Install</code> | definition | 69–77 | <code>void Install(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:69:definition:4428 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 72–72 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:72:lambda:4660 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 73–73 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:73:lambda:4877 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Uninstall</code> | definition | 79–91 | <code>void Uninstall(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:79:definition:5438 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 89–89 | <code>[&amp;]</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:89:lambda:6066 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 92–96 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:92:definition:6429 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Actions</code> | definition | 97–101 | <code>std::vector&lt;ContractActionBinding&gt; Actions(HWND hwnd,const State&amp; state)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:97:definition:6850 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 98–98 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:98:lambda:6965 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 99–99 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:99:lambda:7027 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 100–100 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:100:lambda:7090 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 103–124 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:103:definition:7251 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 104–104 | <code>dpi(hwnd,message)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:104:declaration:7338 -->
| <code>cred::ui::ShowGitHelperDialog</code> | definition | 126–129 | <code>void ShowGitHelperDialog(HWND owner,const std::filesystem::path&amp; config_file,const std::string&amp; record_id,int action)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp:126:definition:8961 -->

## src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.h

[源文件](src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.h) · F34 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowGitHelperDialog</code> | declaration | 12–12 | <code>ShowGitHelperDialog(HWND owner, const std::filesystem::path&amp; config_file, const std::string&amp; record_id,int action=0)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.h:12:declaration:561 -->

## src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp

[源文件](src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp) · F34 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::GitWorkspaceAdapter</code> | definition | 16–41 | <code>WorkspaceAdapter GitWorkspaceAdapter(const std::filesystem::path&amp; source)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp:16:definition:840 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 18–21 | <code>[](const FolderRow&amp; row,const WorkspaceViewFilter&amp; filter)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp:18:lambda:1020 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 22–39 | <code>[](HWND owner,bool create,const WorkspaceEditContext&amp; context)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp:22:lambda:1298 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 33–37 | <code>[&amp;](const auto&amp; value)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp:33:lambda:2341 -->
| <code>cred::ui::ProjectGitFolder</code> | definition | 43–81 | <code>void ProjectGitFolder(cred::FolderLoad&amp; load,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp:43:definition:2987 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 45–56 | <code>[&amp;](const std::string&amp; device,const cred::FileContract&amp; declaration)-&gt;cred::FolderFile&amp;</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp:45:lambda:3138 -->

## src/pipeline/L3_4-Git/L4_4_3-GitProjection.h

[源文件](src/pipeline/L3_4-Git/L4_4_3-GitProjection.h) · F34 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ProjectGitFolder</code> | declaration | 9–9 | <code>ProjectGitFolder(cred::FolderLoad&amp; load,const cred::FolderLoad&amp; source)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.h:9:declaration:587 -->
| <code>cred::ui::GitWorkspaceAdapter</code> | declaration | 10–10 | <code>GitWorkspaceAdapter(const std::filesystem::path&amp; source)</code> |<!-- symbol:src/pipeline/L3_4-Git/L4_4_3-GitProjection.h:10:declaration:677 -->

## src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp

[源文件](src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp) · F35 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Read</code> | definition | 11–19 | <code>bool Read(const std::filesystem::path&amp; path,std::string&amp; bytes,bool&amp; exists,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp:11:definition:488 -->
| <code>cred::ui::ParseUserPreferences</code> | definition | 21–32 | <code>UserConfigSnapshot ParseUserPreferences(const std::string&amp; bytes,const std::string&amp; source)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp:21:definition:1127 -->
| <code>cred::ui::input</code> | declaration | 23–23 | <code>input(bytes)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp:23:declaration:1443 -->
| <code>cred::ui::LoadUserConfig</code> | definition | 34–38 | <code>UserConfigSnapshot LoadUserConfig(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp:34:definition:3118 -->
| <code>cred::ui::SaveUserConfig</code> | definition | 40–56 | <code>bool SaveUserConfig(const std::filesystem::path&amp; path,UserConfigSnapshot&amp; expected,const UserPreferences&amp; value,std::string&amp; error,bool repair)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp:40:definition:3776 -->
| <code>cred::ui::DefaultUserConfigPath</code> | definition | 57–57 | <code>std::filesystem::path DefaultUserConfigPath()</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp:57:definition:5804 -->

## src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h

[源文件](src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h) · F35 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ParseUserPreferences</code> | declaration | 7–7 | <code>ParseUserPreferences(const std::string&amp; bytes,const std::string&amp; source)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h:7:declaration:400 -->
| <code>cred::ui::LoadUserConfig</code> | declaration | 8–8 | <code>LoadUserConfig(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h:8:declaration:493 -->
| <code>cred::ui::SaveUserConfig</code> | declaration | 9–9 | <code>SaveUserConfig(const std::filesystem::path&amp; path,UserConfigSnapshot&amp; expected,const UserPreferences&amp; value,std::string&amp; error,bool repair=false)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h:9:declaration:549 -->
| <code>cred::ui::DefaultUserConfigPath</code> | declaration | 10–10 | <code>DefaultUserConfigPath()</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h:10:declaration:717 -->

## src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp

[源文件](src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp) · F35 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::PreferenceKind</code> | definition | 19–19 | <code>int PreferenceKind(int selected)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:19:definition:985 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Value</code> | definition | 20–20 | <code>std::wstring Value(const UserPreferences&amp; value,int index)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:20:definition:1127 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DetailsText</code> | definition | 21–31 | <code>void DetailsText(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:21:definition:1339 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Refresh</code> | definition | 32–37 | <code>void Refresh(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:32:definition:2426 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::EditPreference</code> | definition | 39–52 | <code>void EditPreference(HWND hwnd,State&amp; state,bool repair)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:39:definition:3269 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 44–50 | <code>[&amp;](const nlohmann::json&amp; draft)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:44:lambda:3769 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 53–58 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:53:definition:4398 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SettingsActions</code> | definition | 60–71 | <code>std::vector&lt;ContractActionBinding&gt; SettingsActions(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:60:definition:4969 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 62–62 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:62:lambda:5088 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 63–66 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:63:lambda:5182 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 67–69 | <code>[&amp;state,hwnd]</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:67:lambda:5612 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 72–88 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:72:definition:5853 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 73–73 | <code>dpi(hwnd,message)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:73:declaration:5940 -->
| <code>cred::ui::CreateUserSettingsPage</code> | definition | 90–90 | <code>HWND CreateUserSettingsPage(HWND parent,WorkspaceSession&amp; session)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp:90:definition:7703 -->

## src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h

[源文件](src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h) · F35 · [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::CreateUserSettingsPage</code> | declaration | 6–6 | <code>CreateUserSettingsPage(HWND parent,WorkspaceSession&amp; session)</code> |<!-- symbol:src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h:6:declaration:315 -->

## src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp) · F36 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::failure</code> | definition | 15–15 | <code>json failure(const char* code)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:15:definition:607 -->
| <code>cred::&lt;anonymous-namespace&gt;::mappings</code> | definition | 18–40 | <code>bool mappings(const FileContract&amp; contract, Fields&amp; fields)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:18:definition:944 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 32–32 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:32:lambda:1891 -->
| <code>cred::&lt;anonymous-namespace&gt;::active_reference</code> | definition | 41–44 | <code>bool active_reference(const FolderLoad&amp; load,const std::string&amp; entity,const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:41:definition:2479 -->
| <code>cred::&lt;anonymous-namespace&gt;::valid_account</code> | definition | 45–50 | <code>bool valid_account(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:45:definition:2694 -->
| <code>cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 46–46 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:46:lambda:2763 -->
| <code>cred::&lt;anonymous-namespace&gt;::resolve</code> | definition | 51–89 | <code>json resolve(const DesktopAccountRequest&amp; request,const FolderLoad&amp; load, const FolderFile*&amp; file,const FolderRow*&amp; row,Fields&amp; fields)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:51:definition:3068 -->
| <code>cred::&lt;anonymous-namespace&gt;::execute</code> | definition | 91–123 | <code>json execute(const DesktopAccountRequest&amp; request)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:91:definition:5984 -->
| <code>cred::desktop_account</code> | definition | 126–137 | <code>json desktop_account(const DesktopAccountRequest&amp; request)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:126:definition:8570 -->
| <code>cred::prepare_desktop_references</code> | definition | 141–204 | <code>json prepare_desktop_references(const std::filesystem::path&amp; folder,const std::string&amp; device,const std::string&amp; ai,bool apply)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:141:definition:9462 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 142–143 | <code>[](const std::string&amp; id)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:142:lambda:9613 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 143–143 | <code>[](unsigned char c)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:143:lambda:9717 -->
| <code>cred::&lt;lambda&gt;</code> | lambda | 150–182 | <code>[&amp;]()-&gt;const char*</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp:150:lambda:10202 -->

## src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h) · F36 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::desktop_account</code> | declaration | 16–16 | <code>desktop_account(const DesktopAccountRequest&amp; request)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h:16:declaration:654 -->
| <code>cred::prepare_desktop_references</code> | declaration | 18–19 | <code>prepare_desktop_references(const std::filesystem::path&amp; folder, const std::string&amp; device,const std::string&amp; ai,bool apply)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h:18:declaration:849 -->

## src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp) · F37 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview</code> | declaration | 22–22 | <code>ShowSetupReview(HWND owner,const std::filesystem::path&amp; plan)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:22:declaration:954 -->
| <code>cred::ui::ShowIsolationSetup</code> | definition | 24–57 | <code>bool ShowIsolationSetup(HWND owner,const std::filesystem::path&amp; folder)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:24:definition:1146 -->
| <code>cred::ui::info</code> | declaration | 29–29 | <code>info(bytes)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:29:declaration:1622 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 47–55 | <code>[&amp;](const auto&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:47:lambda:3274 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Selected</code> | definition | 70–74 | <code>std::filesystem::path Selected(HWND hwnd,const DevelopmentState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:70:definition:4680 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::StateLabel</code> | definition | 75–79 | <code>std::wstring StateLabel(const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:75:definition:5000 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RefreshDevelopment</code> | definition | 80–105 | <code>void RefreshDevelopment(HWND hwnd,DevelopmentState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:80:definition:5383 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BeginDevelopment</code> | definition | 106–114 | <code>void BeginDevelopment(HWND hwnd,DevelopmentState&amp; state,const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:106:definition:7167 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment</code> | definition | 115–120 | <code>void LayoutDevelopment(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:115:definition:7680 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DevelopmentProc</code> | definition | 121–167 | <code>LRESULT CALLBACK DevelopmentProc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:121:definition:8191 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 122–122 | <code>dpi(hwnd,message)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:122:declaration:8289 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview</code> | definition | 168–173 | <code>bool ShowSetupReview(HWND owner,const std::filesystem::path&amp; plan)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:168:definition:11998 -->
| <code>cred::ui::ShowDevelopmentWorkspace</code> | definition | 176–191 | <code>void ShowDevelopmentWorkspace(HWND owner,const std::filesystem::path&amp; folder,const std::filesystem::path&amp; launcher_root,WorkspaceController::Adapter adapter)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:176:definition:12619 -->
| <code>cred::ui::input</code> | declaration | 182–182 | <code>input(manifest)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp:182:declaration:13389 -->

## src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h) · F37 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowIsolationSetup</code> | declaration | 8–8 | <code>ShowIsolationSetup(HWND owner,const std::filesystem::path&amp; folder)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h:8:declaration:406 -->
| <code>cred::ui::CreateDevelopmentView</code> | declaration | 11–13 | <code>CreateDevelopmentView(HWND parent,const std::filesystem::path&amp; folder, const std::filesystem::path&amp; config_root,const std::filesystem::path&amp; launcher_root, WorkspaceController::Adapter adapter = {})</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h:11:declaration:719 -->
| <code>cred::ui::RefreshDevelopmentView</code> | declaration | 14–14 | <code>RefreshDevelopmentView(HWND view)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h:14:declaration:978 -->
| <code>cred::ui::ShowDevelopmentWorkspace</code> | declaration | 15–16 | <code>ShowDevelopmentWorkspace(HWND owner,const std::filesystem::path&amp; folder,const std::filesystem::path&amp; launcher_root, WorkspaceController::Adapter adapter = {})</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h:15:declaration:1018 -->

## src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) · F37 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Failure</code> | definition | 11–14 | <code>nlohmann::json Failure(const char* code)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:11:definition:359 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DisableUnverified</code> | definition | 15–19 | <code>void DisableUnverified(nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:15:definition:624 -->
| <code>cred::ui::WorkspaceCanStart</code> | definition | 21–24 | <code>bool WorkspaceCanStart(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:21:definition:1026 -->
| <code>cred::ui::WorkspaceCanClose</code> | definition | 25–29 | <code>bool WorkspaceCanClose(const nlohmann::json&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:25:definition:1273 -->
| <code>cred::ui::WorkspaceController::~WorkspaceController</code> | definition | 30–34 | <code>WorkspaceController::~WorkspaceController()</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:30:definition:1558 -->
| <code>cred::ui::WorkspaceController::Begin</code> | definition | 35–89 | <code>bool WorkspaceController::Begin(const std::filesystem::path&amp; file, const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:35:definition:1822 -->
| <code>cred::ui::WorkspaceController::Poll</code> | definition | 90–131 | <code>bool WorkspaceController::Poll()</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:90:definition:5139 -->
| <code>cred::ui::input</code> | declaration | 103–103 | <code>input(output_,std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp:103:declaration:5905 -->

## src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h) · F37 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::WorkspaceController::WorkspaceController</code> | definition | 16–16 | <code>WorkspaceController() = default;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:16:definition:548 -->
| <code>cred::ui::WorkspaceController::WorkspaceController</code> | definition | 17–17 | <code>WorkspaceController(const WorkspaceController&amp;) = delete;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:17:definition:585 -->
| <code>cred::ui::WorkspaceController::operator=</code> | definition | 18–18 | <code>WorkspaceController&amp; operator=(const WorkspaceController&amp;) = delete;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:18:definition:647 -->
| <code>cred::ui::WorkspaceController::~WorkspaceController</code> | declaration | 19–19 | <code>~WorkspaceController()</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:19:declaration:720 -->
| <code>cred::ui::WorkspaceController::Begin</code> | declaration | 21–21 | <code>Begin(const std::filesystem::path&amp; file, const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:21:declaration:895 -->
| <code>cred::ui::WorkspaceController::Poll</code> | declaration | 22–22 | <code>Poll()</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:22:declaration:976 -->
| <code>cred::ui::WorkspaceController::Busy</code> | definition | 23–23 | <code>bool Busy() const</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:23:definition:988 -->
| <code>cred::ui::WorkspaceController::Operation</code> | definition | 24–24 | <code>const std::string&amp; Operation() const</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:24:definition:1037 -->
| <code>cred::ui::WorkspaceCanStart</code> | declaration | 32–32 | <code>WorkspaceCanStart(const nlohmann::json&amp; result)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:32:declaration:1323 -->
| <code>cred::ui::WorkspaceCanClose</code> | declaration | 33–33 | <code>WorkspaceCanClose(const nlohmann::json&amp; result)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h:33:declaration:1377 -->

## src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp

[源文件](src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp) · F37 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::T</code> | definition | 41–41 | <code>std::wstring T(const wchar_t* key)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:41:definition:1647 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::W</code> | definition | 42–42 | <code>std::wstring W(const std::string&amp; s)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:42:definition:1709 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SuccessfulScript</code> | definition | 43–46 | <code>bool SuccessfulScript(const json&amp; j,const char* code)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:43:definition:1777 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NewId</code> | definition | 47–49 | <code>std::string NewId(const char* prefix)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:47:definition:2017 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NewAccountName</code> | definition | 50–53 | <code>std::string NewAccountName()</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:50:definition:2189 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RouteSubject</code> | definition | 54–62 | <code>std::string RouteSubject(const std::filesystem::path&amp; config,const std::string&amp; prefix)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:54:definition:2384 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::EnsureStore</code> | definition | 64–86 | <code>bool EnsureStore(const std::filesystem::path&amp; root,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:64:definition:3124 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::File</code> | definition | 87–87 | <code>const cred::FolderFile* File(const ModuleState&amp; s)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:87:definition:4770 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Row</code> | definition | 88–88 | <code>const cred::FolderRow* Row(const ModuleState&amp; s)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:88:definition:4891 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Applied</code> | definition | 89–89 | <code>bool Applied(const cred::FolderRow* row)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:89:definition:4992 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Manifest</code> | definition | 90–90 | <code>std::filesystem::path Manifest(const cred::FolderRow* row)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:90:definition:5100 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ManifestValid</code> | definition | 91–99 | <code>bool ManifestValid(const ModuleState&amp; state,const cred::FolderRow* row)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:91:definition:5260 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::input</code> | declaration | 95–95 | <code>input(path)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:95:declaration:5645 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::StatusText</code> | definition | 100–108 | <code>std::wstring StatusText(const json&amp; status,const char* key,const wchar_t* title)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:100:definition:6057 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::PaintModule</code> | definition | 110–154 | <code>void PaintModule(HWND hwnd,ModuleState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:110:definition:6838 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LoadModule</code> | definition | 155–162 | <code>void LoadModule(HWND hwnd,ModuleState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:155:definition:11164 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::FormFields</code> | definition | 163–205 | <code>std::vector&lt;ContractField&gt; FormFields(const json&amp; draft,bool applied,const cred::FolderLoad&amp; references)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:163:definition:11785 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 165–166 | <code>[&amp;](const char* key,const wchar_t* zh,const char* en,const char* type=&quot;string&quot;,bool required=false,bool readonly=false)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:165:lambda:11943 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 192–192 | <code>[](const auto&amp; pattern)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:192:lambda:14664 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Defaults</code> | definition | 207–242 | <code>void Defaults(ModuleState&amp; state,json&amp; draft)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:207:definition:15592 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 218–218 | <code>[](const auto&amp; pattern)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:218:lambda:16518 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SaveRow</code> | definition | 243–254 | <code>bool SaveRow(ModuleState&amp; state,const cred::FolderRow* current,const json&amp; proposed,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:243:definition:18454 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Edit</code> | definition | 255–291 | <code>void Edit(HWND hwnd,ModuleState&amp; state,bool create)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:255:definition:19249 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 261–288 | <code>[&amp;](const json&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:261:lambda:19766 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 280–280 | <code>[&amp;](const char* name,const char* fallback)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:280:lambda:21372 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OwnerFields</code> | definition | 292–305 | <code>bool OwnerFields(json&amp; plan)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:292:definition:22330 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::data</code> | declaration | 295–295 | <code>data(bytes)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:295:declaration:22571 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::BuildPlan</code> | definition | 306–316 | <code>bool BuildPlan(ModuleState&amp; state,const cred::FolderRow&amp; row,std::string&amp; error)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:306:definition:23298 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OperationDone</code> | declaration | 317–317 | <code>OperationDone(HWND hwnd,ModuleState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:317:declaration:24284 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Begin</code> | definition | 318–327 | <code>void Begin(HWND hwnd,ModuleState&amp; state,const std::filesystem::path&amp; file,const std::string&amp; operation)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:318:definition:24329 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RuntimeStatus</code> | definition | 328–333 | <code>void RuntimeStatus(HWND hwnd,ModuleState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:328:definition:24886 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OperationDone</code> | definition | 334–380 | <code>void OperationDone(HWND hwnd,ModuleState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:334:definition:25206 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Delete</code> | definition | 381–391 | <code>void Delete(HWND hwnd,ModuleState&amp; state)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:381:definition:28513 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 392–420 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:392:definition:29389 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 421–505 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:421:definition:31653 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 422–422 | <code>dpi(hwnd,message)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:422:declaration:31740 -->
| <code>cred::ui::CreateDevelopmentView</code> | definition | 507–516 | <code>HWND CreateDevelopmentView(HWND parent,const std::filesystem::path&amp; folder,const std::filesystem::path&amp; config_root, const std::filesystem::path&amp; launcher_root,WorkspaceController::Adapter adapter)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:507:definition:39170 -->
| <code>cred::ui::RefreshDevelopmentView</code> | definition | 517–520 | <code>void RefreshDevelopmentView(HWND view)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp:517:definition:40168 -->

## src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1

[源文件](src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1) · F38 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>Invoke-DesktopJsonProcess</code> | definition | 2–18 | <code>function Invoke-DesktopJsonProcess</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:2:definition:112 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 7–7 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:7:scriptblock:837 -->
| <code>Invoke-DesktopAccount</code> | definition | 19–31 | <code>function Invoke-DesktopAccount</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:19:definition:1621 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 25–29 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:25:scriptblock:2220 -->
| <code>Invoke-DesktopReferencePrepare</code> | definition | 32–36 | <code>function Invoke-DesktopReferencePrepare</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:32:definition:2864 -->
| <code>Convert-DesktopPassword</code> | definition | 38–41 | <code>function Convert-DesktopPassword</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:38:definition:3196 -->
| <code>New-DesktopPassword</code> | definition | 45–62 | <code>function New-DesktopPassword</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:45:definition:3610 -->
| <code>Test-DesktopChild</code> | definition | 65–67 | <code>function Test-DesktopChild</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1:65:definition:4647 -->

## src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1

[源文件](src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1) · F38 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>Write-IsolationResult</code> | definition | 10–16 | <code>function Write-IsolationResult</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:10:definition:904 -->
| <code>Fail</code> | definition | 17–17 | <code>function Fail</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:17:definition:1321 -->
| <code>Confirm-GuiApply</code> | definition | 20–33 | <code>function Confirm-GuiApply</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:20:definition:1631 -->
| <code>CredLedgerIsolationConfirmation::MessageBox</code> | embedded-declaration | 26–27 | <code>[DllImport(&quot;user32.dll&quot;, CharSet=CharSet.Unicode, SetLastError=true)] public static extern int MessageBox(IntPtr hwnd, string text, string caption, uint type);</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:26:embedded-declaration:1930 -->
| <code>Check-Path</code> | definition | 34–41 | <code>function Check-Path</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:34:definition:2612 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 99–99 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:99:scriptblock:8228 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 100–100 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:100:scriptblock:8295 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 130–130 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:130:scriptblock:11185 -->
| <code>Save-Receipt</code> | definition | 170–170 | <code>function Save-Receipt</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:170:definition:15509 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 216–216 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:216:scriptblock:19748 -->
| <code>Expand-Value</code> | definition | 229–234 | <code>function Expand-Value</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:229:definition:20999 -->
| <code>&lt;scriptblock&gt;</code> | scriptblock | 231–231 | <code>&lt;scriptblock&gt;</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1:231:scriptblock:21223 -->

## src/pipeline/L3_6-Isolation/L4_6_3-IsolatedClient.ps1

[源文件](src/pipeline/L3_6-Isolation/L4_6_3-IsolatedClient.ps1) · F39 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

本文件没有可枚举函数（资源、声明容器或脚本顶层）。

## src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1

[源文件](src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1) · F39 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>Get-ManagedWorkspaceBinary</code> | definition | 3–9 | <code>function Get-ManagedWorkspaceBinary</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1:3:definition:223 -->
| <code>New-ManagedWorkspaceFailure</code> | definition | 10–12 | <code>function New-ManagedWorkspaceFailure</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1:10:definition:690 -->
| <code>Invoke-ManagedWorkspaceNative</code> | definition | 13–29 | <code>function Invoke-ManagedWorkspaceNative</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1:13:definition:1040 -->
| <code>Start-ManagedWorkspaceAccount</code> | definition | 30–49 | <code>function Start-ManagedWorkspaceAccount</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1:30:definition:2292 -->
| <code>New-ManagedWorkspaceShortcut</code> | definition | 50–63 | <code>function New-ManagedWorkspaceShortcut</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1:50:definition:3727 -->
| <code>Invoke-ManagedWorkspaceOperation</code> | definition | 64–93 | <code>function Invoke-ManagedWorkspaceOperation</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1:64:definition:4668 -->

## src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp

[源文件](src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp) · F39 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>&lt;anonymous-namespace&gt;::Require</code> | definition | 30–30 | <code>void Require(bool ok, const char* code)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:30:definition:970 -->
| <code>&lt;anonymous-namespace&gt;::ErrorCode</code> | definition | 31–35 | <code>const char* ErrorCode(const std::exception&amp; error)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:31:definition:1055 -->
| <code>&lt;anonymous-namespace&gt;::Wide</code> | definition | 36–42 | <code>std::wstring Wide(const std::string&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:36:definition:1273 -->
| <code>&lt;anonymous-namespace&gt;::Utf8</code> | definition | 43–48 | <code>std::string Utf8(const std::wstring&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:43:definition:1633 -->
| <code>&lt;anonymous-namespace&gt;::Sid</code> | definition | 49–53 | <code>std::string Sid(PSID sid)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:49:definition:1956 -->
| <code>&lt;anonymous-namespace&gt;::TokenInfo</code> | definition | 54–59 | <code>std::vector&lt;BYTE&gt; TokenInfo(HANDLE token, TOKEN_INFORMATION_CLASS type)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:54:definition:2163 -->
| <code>&lt;anonymous-namespace&gt;::bytes</code> | declaration | 56–56 | <code>bytes(length)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:56:declaration:2336 -->
| <code>&lt;anonymous-namespace&gt;::TokenIdentity</code> | definition | 61–69 | <code>Identity TokenIdentity(HANDLE token)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:61:definition:2539 -->
| <code>&lt;anonymous-namespace&gt;::ProcessIdentity</code> | definition | 70–72 | <code>Identity ProcessIdentity(HANDLE process)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:70:definition:3217 -->
| <code>&lt;anonymous-namespace&gt;::SameLogon</code> | definition | 73–75 | <code>bool SameLogon(const Identity&amp; a, const Identity&amp; b)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:73:definition:3410 -->
| <code>&lt;anonymous-namespace&gt;::Path</code> | definition | 76–85 | <code>fs::path Path(const std::string&amp; text)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:76:definition:3592 -->
| <code>&lt;anonymous-namespace&gt;::path</code> | declaration | 77–77 | <code>path(Wide(text))</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:77:declaration:3646 -->
| <code>&lt;anonymous-namespace&gt;::ReadJson</code> | definition | 86–89 | <code>Json ReadJson(const fs::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:86:definition:4081 -->
| <code>&lt;anonymous-namespace&gt;::input</code> | declaration | 87–87 | <code>input(path, std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:87:declaration:4137 -->
| <code>&lt;anonymous-namespace&gt;::Image</code> | definition | 90–93 | <code>std::wstring Image(HANDLE process)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:90:definition:4246 -->
| <code>&lt;anonymous-namespace&gt;::SameBinary</code> | definition | 94–99 | <code>bool SameBinary(const std::wstring&amp; first, const std::wstring&amp; second)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:94:definition:4483 -->
| <code>&lt;anonymous-namespace&gt;::a</code> | declaration | 96–96 | <code>a(fs::path(first), std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:96:declaration:4641 -->
| <code>&lt;anonymous-namespace&gt;::b</code> | declaration | 96–96 | <code>b(fs::path(second), std::ios::binary)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:96:declaration:4679 -->
| <code>&lt;anonymous-namespace&gt;::Manager</code> | definition | 100–110 | <code>Json Manager(const fs::path&amp; path)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:100:definition:4913 -->
| <code>&lt;anonymous-namespace&gt;::PipeName</code> | definition | 111–114 | <code>std::wstring PipeName(const Json&amp; manager)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:111:definition:5662 -->
| <code>&lt;anonymous-namespace&gt;::Result</code> | definition | 115–120 | <code>Json Result(const fs::path&amp; manifest, const char* account, const char* window, const char* code, bool ok = true)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:115:definition:5978 -->
| <code>&lt;anonymous-namespace&gt;::OtherLogonProcesses</code> | definition | 121–134 | <code>bool OtherLogonProcesses(const std::string&amp; user, const Identity* managed)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:121:definition:6551 -->
| <code>&lt;anonymous-namespace&gt;::Created</code> | definition | 136–140 | <code>ULONGLONG Created(HANDLE process)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:136:definition:7367 -->
| <code>&lt;anonymous-namespace&gt;::Owned</code> | definition | 141–146 | <code>bool Owned(DWORD pid, const Identity&amp; owner, ULONGLONG created = 0)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:141:definition:7686 -->
| <code>&lt;anonymous-namespace&gt;::Processes</code> | definition | 147–160 | <code>std::vector&lt;Process&gt; Processes(const Identity&amp; owner)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:147:definition:8114 -->
| <code>&lt;anonymous-namespace&gt;::CollectWindow</code> | definition | 162–166 | <code>BOOL CALLBACK CollectWindow(HWND window, LPARAM parameter)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:162:definition:9169 -->
| <code>&lt;anonymous-namespace&gt;::WindowList</code> | definition | 167–169 | <code>std::vector&lt;HWND&gt; WindowList(const Identity&amp; owner, const std::set&lt;DWORD&gt;* pids = nullptr)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:167:definition:9493 -->
| <code>&lt;anonymous-namespace&gt;::CloseWindows</code> | definition | 170–180 | <code>void CloseWindows(const Identity&amp; owner, const std::vector&lt;HWND&gt;&amp; windows,const std::map&lt;DWORD,ULONGLONG&gt;* expected=nullptr)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:170:definition:9703 -->
| <code>&lt;anonymous-namespace&gt;::Refresh</code> | definition | 182–199 | <code>void Refresh(Workspace&amp; workspace, const Identity&amp; owner)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:182:definition:10703 -->
| <code>&lt;anonymous-namespace&gt;::Quote</code> | definition | 200–205 | <code>std::wstring Quote(const std::wstring&amp; value)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:200:definition:12059 -->
| <code>&lt;anonymous-namespace&gt;::StartWindow</code> | definition | 206–226 | <code>Workspace StartWindow(const fs::path&amp; manifest, const Json&amp; manager, const Identity&amp; owner)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:206:definition:12340 -->
| <code>&lt;anonymous-namespace&gt;::Send</code> | definition | 227–230 | <code>void Send(HANDLE pipe, const Json&amp; result)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:227:definition:14302 -->
| <code>&lt;anonymous-namespace&gt;::Receive</code> | definition | 231–235 | <code>Json Receive(HANDLE pipe)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:231:definition:14539 -->
| <code>&lt;anonymous-namespace&gt;::AuthenticatedRequest</code> | definition | 236–245 | <code>Json AuthenticatedRequest(HANDLE pipe,const std::string&amp; manager)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:236:definition:14789 -->
| <code>&lt;anonymous-namespace&gt;::GrantQuery</code> | definition | 246–259 | <code>void GrantQuery(HANDLE object, const std::string&amp; manager, DWORD rights)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:246:definition:15432 -->
| <code>&lt;anonymous-namespace&gt;::Host</code> | definition | 260–330 | <code>void Host(const fs::path&amp; initial)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:260:definition:16533 -->
| <code>&lt;anonymous-namespace&gt;::LogonRecord</code> | definition | 331–334 | <code>fs::path LogonRecord(const fs::path&amp; manifest,const Json&amp; manager)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:331:definition:23228 -->
| <code>&lt;anonymous-namespace&gt;::LogonGone</code> | definition | 335–339 | <code>bool LogonGone(LUID luid)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:335:definition:23543 -->
| <code>&lt;anonymous-namespace&gt;::RememberLogon</code> | definition | 340–347 | <code>void RememberLogon(const fs::path&amp; manifest,const Json&amp; manager,const Identity&amp; identity)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:340:definition:23765 -->
| <code>&lt;anonymous-namespace&gt;::Client</code> | definition | 348–381 | <code>Json Client(const fs::path&amp; manifest,const std::string&amp; action)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:348:definition:24516 -->
| <code>wmain</code> | definition | 383–394 | <code>int wmain(int argc,wchar_t** argv)</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp:383:definition:27391 -->

## src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1

[源文件](src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1) · F39 · [DESK](docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>Assert-WorkspacePath</code> | definition | 7–14 | <code>function Assert-WorkspacePath</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:7:definition:518 -->
| <code>Get-WorkspaceCurrentSid</code> | definition | 15–15 | <code>function Get-WorkspaceCurrentSid</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:15:definition:980 -->
| <code>Get-WorkspaceAccountSid</code> | definition | 16–18 | <code>function Get-WorkspaceAccountSid</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:16:definition:1086 -->
| <code>Get-WorkspaceRuntimeFiles</code> | definition | 19–32 | <code>function Get-WorkspaceRuntimeFiles</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:19:definition:1275 -->
| <code>Install-WorkspaceRuntime</code> | definition | 33–51 | <code>function Install-WorkspaceRuntime</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:33:definition:2281 -->
| <code>Read-WorkspaceContext</code> | definition | 52–74 | <code>function Read-WorkspaceContext</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:52:definition:3632 -->
| <code>Write-WorkspaceJson</code> | definition | 75–82 | <code>function Write-WorkspaceJson</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:75:definition:5623 -->
| <code>New-WorkspaceResult</code> | definition | 83–85 | <code>function New-WorkspaceResult</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:83:definition:6077 -->
| <code>Get-WorkspaceProcesses</code> | definition | 86–105 | <code>function Get-WorkspaceProcesses</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:86:definition:6436 -->
| <code>Test-WorkspaceIdentity</code> | definition | 106–108 | <code>function Test-WorkspaceIdentity</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:106:definition:8259 -->
| <code>Get-WorkspaceStatus</code> | definition | 109–131 | <code>function Get-WorkspaceStatus</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:109:definition:8657 -->
| <code>Invoke-WorkspaceLauncher</code> | definition | 132–134 | <code>function Invoke-WorkspaceLauncher</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:132:definition:11042 -->
| <code>Get-WorkspaceAccountResult</code> | definition | 135–158 | <code>function Get-WorkspaceAccountResult</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:135:definition:11340 -->
| <code>Request-WorkspaceClose</code> | definition | 159–170 | <code>function Request-WorkspaceClose</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:159:definition:12942 -->
| <code>Invoke-WorkspaceOperation</code> | definition | 171–203 | <code>function Invoke-WorkspaceOperation</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:171:definition:13807 -->
| <code>Start-WorkspaceEditor</code> | definition | 204–232 | <code>function Start-WorkspaceEditor</code> |<!-- symbol:src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1:204:definition:16318 -->

## src/pipeline/L5-Workspace/L5-AppWindow.cpp

[源文件](src/pipeline/L5-Workspace/L5-AppWindow.cpp) · F40 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::ContentTop</code> | definition | 70–70 | <code>int ContentTop(const AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:70:definition:3262 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Navigate</code> | declaration | 71–71 | <code>Navigate(HWND hwnd,AppState&amp; state,int index,bool back=false,bool approved=false,int feature=0,bool collections=false)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:71:declaration:3408 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CurrentEntry</code> | definition | 72–74 | <code>NavigationEntry CurrentEntry(const AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:72:definition:3528 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AdapterFor</code> | definition | 75–80 | <code>WorkspaceAdapter AdapterFor(AppState&amp; state,int feature,const std::filesystem::path&amp; source,const std::filesystem::path&amp; permissions)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:75:definition:3743 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AdapterFor</code> | definition | 81–81 | <code>WorkspaceAdapter AdapterFor(AppState&amp; state,int feature)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:81:definition:4092 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder</code> | declaration | 82–82 | <code>SetWorkspaceFolder(HWND hwnd,AppState&amp; state,const cred::FolderLoad&amp; folder,int feature=0)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:82:declaration:4242 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RefreshNavigation</code> | declaration | 83–83 | <code>RefreshNavigation(AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:83:declaration:4339 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutApp</code> | declaration | 84–84 | <code>LayoutApp(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:84:declaration:4380 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool</code> | declaration | 85–85 | <code>OpenFeatureTool(HWND hwnd,AppState&amp; state,int action=0)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:85:declaration:4423 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ApplyGuide</code> | declaration | 86–86 | <code>ApplyGuide(HWND hwnd,AppState&amp; state,const GuideResult&amp; result)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:86:declaration:4485 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::EnsureCoreWorkspace</code> | declaration | 87–87 | <code>EnsureCoreWorkspace(HWND hwnd,AppState&amp; state,int feature)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:87:declaration:4555 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RunGuide</code> | declaration | 88–88 | <code>RunGuide(HWND hwnd,AppState&amp; state,int requested)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:88:declaration:4620 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RecordGuide</code> | declaration | 89–89 | <code>RecordGuide(HWND hwnd,AppState&amp; state,const std::string&amp; status,const std::string&amp; note=&quot;&quot;)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:89:declaration:4676 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenAiAccess</code> | definition | 90–90 | <code>void OpenAiAccess(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:90:definition:4769 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowTrayMenu</code> | definition | 91–99 | <code>void ShowTrayMenu(HWND hwnd,AppState&amp; state,bool management=false)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:91:definition:4870 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SyncRuntime</code> | definition | 100–127 | <code>void SyncRuntime(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:100:definition:5522 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::NavigationWidth</code> | definition | 129–129 | <code>int NavigationWidth(const AppState&amp; state,const RECT&amp; client)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:129:definition:7868 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RevealManagementWindow</code> | definition | 131–134 | <code>void RevealManagementWindow(HWND hwnd)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:131:definition:8141 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutApp</code> | definition | 136–198 | <code>void LayoutApp(HWND hwnd, AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:136:definition:8328 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ScrollApp</code> | definition | 200–209 | <code>void ScrollApp(HWND hwnd,AppState&amp; state,int bar,WPARAM request)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:200:definition:13574 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RevealFocus</code> | definition | 210–220 | <code>void RevealFocus(HWND hwnd,HWND focus)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:210:definition:14174 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 213–213 | <code>dpi(hwnd)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:213:declaration:14379 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ConfirmClipboardClear</code> | definition | 224–234 | <code>bool ConfirmClipboardClear(HWND hwnd, AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:224:definition:15165 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowFolderFailure</code> | definition | 236–249 | <code>void ShowFolderFailure(HWND hwnd,const AppState&amp; state,const std::filesystem::path&amp; path,const std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:236:definition:15662 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Navigate</code> | definition | 250–320 | <code>bool Navigate(HWND hwnd,AppState&amp; state,int index,bool back,bool approved,int feature,bool collections)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:250:definition:16839 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CanLeave</code> | definition | 321–323 | <code>bool CanLeave(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:321:definition:22019 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenCollection</code> | definition | 324–335 | <code>bool OpenCollection(HWND hwnd,AppState&amp; state,std::string file)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:324:definition:22235 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Back</code> | definition | 336–346 | <code>void Back(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:336:definition:22987 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenPermissions</code> | definition | 347–350 | <code>bool OpenPermissions(HWND hwnd,AppState&amp; state,const std::filesystem::path&amp; folder,const std::string&amp; binding={})</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:347:definition:23774 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool</code> | definition | 351–369 | <code>bool OpenFeatureTool(HWND hwnd,AppState&amp; state,int action)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:351:definition:23993 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RefreshNavigation</code> | definition | 370–420 | <code>void RefreshNavigation(AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:370:definition:25043 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder</code> | definition | 422–435 | <code>HWND CreateWorkspaceFolder(HWND hwnd,AppState&amp; state,const cred::FolderLoad&amp; folder,int feature,const std::filesystem::path&amp; source,const std::filesystem::path&amp; permissions)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:422:definition:28334 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 426–428 | <code>[source = folder.folder](const auto&amp; contract, const auto* current, const auto&amp; value)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:426:lambda:28760 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 430–432 | <code>[source = folder.folder, &amp;runtime = state.runtime](const auto&amp; contract, const auto* current, const auto&amp; value)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:430:lambda:29015 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder</code> | definition | 437–446 | <code>bool SetWorkspaceFolder(HWND hwnd,AppState&amp; state,const cred::FolderLoad&amp; folder,int feature)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:437:definition:29421 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReplaceView</code> | definition | 447–450 | <code>bool ReplaceView(HWND hwnd,AppState&amp; state,const cred::FolderLoad* folder=nullptr)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:447:definition:30371 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CloseManagement</code> | definition | 452–459 | <code>void CloseManagement(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:452:definition:30765 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenFolder</code> | definition | 462–471 | <code>void OpenFolder(HWND hwnd, AppState&amp; state, const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:462:definition:31299 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 467–467 | <code>[credentials]</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:467:lambda:31595 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::PollFolder</code> | definition | 474–487 | <code>void PollFolder(HWND hwnd,AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:474:definition:32017 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::WorkArea</code> | definition | 489–493 | <code>RECT WorkArea(HWND hwnd = nullptr)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:489:definition:32694 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::OnboardingPath</code> | definition | 495–495 | <code>std::filesystem::path OnboardingPath(const AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:495:definition:32885 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RecordGuide</code> | definition | 496–499 | <code>void RecordGuide(HWND hwnd,AppState&amp; state,const std::string&amp; status,const std::string&amp; note)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:496:definition:33018 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ApplyGuide</code> | definition | 500–530 | <code>bool ApplyGuide(HWND hwnd,AppState&amp; state,const GuideResult&amp; result)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:500:definition:33336 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::WorkspaceReady</code> | definition | 531–531 | <code>bool WorkspaceReady(const AppState&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:531:definition:36444 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::RunGuide</code> | definition | 532–553 | <code>bool RunGuide(HWND hwnd,AppState&amp; state,int requested=1)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:532:definition:36579 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::EnsureCoreWorkspace</code> | definition | 554–567 | <code>bool EnsureCoreWorkspace(HWND hwnd,AppState&amp; state,int feature)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:554:definition:38124 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AppProc</code> | definition | 569–810 | <code>LRESULT CALLBACK AppProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:569:definition:39275 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 570–570 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:570:declaration:39365 -->
| <code>cred::ui::CreateAppWindow</code> | definition | 813–836 | <code>HWND CreateAppWindow(HINSTANCE instance, const cred::AppContext&amp; context,const WorkspaceOptions&amp; options)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:813:definition:57285 -->
| <code>cred::ui::&lt;lambda&gt;</code> | lambda | 817–827 | <code>[instance]</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:817:lambda:57645 -->
| <code>cred::ui::CreateAppWindow</code> | definition | 838–838 | <code>HWND CreateAppWindow(HINSTANCE instance, const cred::AppContext&amp; context)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:838:definition:58508 -->
| <code>cred::ui::CreateAppWindow</code> | definition | 840–842 | <code>HWND CreateAppWindow(HINSTANCE instance, const std::filesystem::path&amp; startup_folder)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:840:definition:58708 -->
| <code>cred::ui::RunApplication</code> | definition | 844–886 | <code>int RunApplication(HINSTANCE instance, int show, const cred::AppContext&amp; context, const WorkspaceOptions&amp; supplied)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:844:definition:58871 -->
| <code>cred::ui::RunApplication</code> | definition | 888–893 | <code>int RunApplication(HINSTANCE instance, int show, const std::filesystem::path&amp; startup_folder, const std::filesystem::path&amp; proxy_config)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.cpp:888:definition:62182 -->

## src/pipeline/L5-Workspace/L5-AppWindow.h

[源文件](src/pipeline/L5-Workspace/L5-AppWindow.h) · F40 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::CreateAppWindow</code> | declaration | 12–12 | <code>CreateAppWindow(HINSTANCE instance, const cred::AppContext&amp; context)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.h:12:declaration:444 -->
| <code>cred::ui::CreateAppWindow</code> | declaration | 13–14 | <code>CreateAppWindow(HINSTANCE instance, const cred::AppContext&amp; context, const WorkspaceOptions&amp; options)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.h:13:declaration:519 -->
| <code>cred::ui::CreateAppWindow</code> | declaration | 16–17 | <code>CreateAppWindow(HINSTANCE instance, const std::filesystem::path&amp; startup_folder = {})</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.h:16:declaration:729 -->
| <code>cred::ui::RunApplication</code> | declaration | 18–19 | <code>RunApplication(HINSTANCE instance, int show, const cred::AppContext&amp; context, const WorkspaceOptions&amp; options = {})</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.h:18:declaration:841 -->
| <code>cred::ui::RunApplication</code> | declaration | 20–22 | <code>RunApplication(HINSTANCE instance, int show, const std::filesystem::path&amp; startup_folder, const std::filesystem::path&amp; proxy_config = {})</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-AppWindow.h:20:declaration:981 -->

## src/pipeline/L5-Workspace/L5-InitializationGuide.cpp

[源文件](src/pipeline/L5-Workspace/L5-InitializationGuide.cpp) · F41 · [USER](docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Terminal</code> | definition | 21–21 | <code>bool Terminal(const std::string&amp; status)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:21:definition:1006 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DefaultNote</code> | definition | 22–28 | <code>std::string DefaultNote(const std::string&amp; status)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:22:definition:1124 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Layout</code> | definition | 36–41 | <code>void Layout(HWND hwnd)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:36:definition:1944 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Select</code> | definition | 42–53 | <code>void Select(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:42:definition:2502 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Choices</code> | definition | 54–63 | <code>void Choices(HWND hwnd,State&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:54:definition:3720 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 56–56 | <code>[&amp;](const wchar_t* key)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:56:lambda:3860 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Pick</code> | definition | 65–73 | <code>bool Pick(HWND hwnd,State&amp; state,bool existing)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:65:definition:4580 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::ExistingResult</code> | definition | 74–74 | <code>void ExistingResult(State&amp; state)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:74:definition:5576 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code> | definition | 75–117 | <code>LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:75:definition:5685 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 76–76 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:76:declaration:5768 -->
| <code>cred::ui::OnboardingNeedsGuide</code> | definition | 120–131 | <code>bool OnboardingNeedsGuide(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:120:definition:9421 -->
| <code>cred::ui::input</code> | declaration | 123–123 | <code>input(path,std::ios::binary)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:123:declaration:9602 -->
| <code>cred::ui::SaveOnboardingState</code> | definition | 133–138 | <code>bool SaveOnboardingState(const std::filesystem::path&amp; path,const std::string&amp; status,const std::string&amp; note)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:133:definition:10547 -->
| <code>cred::ui::ShowInitializationGuide</code> | definition | 139–148 | <code>GuideResult ShowInitializationGuide(HWND owner,const std::filesystem::path&amp; folder,bool,const std::function&lt;bool(HWND,std::filesystem::path&amp;)&gt;&amp; choose)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.cpp:139:definition:11193 -->

## src/pipeline/L5-Workspace/L5-InitializationGuide.h

[源文件](src/pipeline/L5-Workspace/L5-InitializationGuide.h) · F41 · [USER](docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::ShowInitializationGuide</code> | declaration | 18–19 | <code>ShowInitializationGuide(HWND owner,const std::filesystem::path&amp; folder,bool quick=false, const std::function&lt;bool(HWND,std::filesystem::path&amp;)&gt;&amp; choose={})</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.h:18:declaration:728 -->
| <code>cred::ui::OnboardingNeedsGuide</code> | declaration | 20–20 | <code>OnboardingNeedsGuide(const std::filesystem::path&amp; path)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.h:20:declaration:894 -->
| <code>cred::ui::SaveOnboardingState</code> | declaration | 21–21 | <code>SaveOnboardingState(const std::filesystem::path&amp; path,const std::string&amp; status,const std::string&amp; note=&quot;&quot;)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-InitializationGuide.h:21:declaration:956 -->

## src/pipeline/L5-Workspace/L5-WelcomeUi.cpp

[源文件](src/pipeline/L5-Workspace/L5-WelcomeUi.cpp) · F40 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Font</code> | definition | 28–38 | <code>HFONT Font(int size,int weight=FW_NORMAL,bool chinese=false)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:28:definition:1268 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Fonts::~Fonts</code> | definition | 31–31 | <code>~Fonts()</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:31:definition:1417 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::TextFont</code> | definition | 40–42 | <code>HFONT TextFont(const std::wstring&amp; text,int size,int weight=FW_NORMAL)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:40:definition:1909 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 41–41 | <code>[](wchar_t c)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:41:lambda:2045 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Split</code> | definition | 44–49 | <code>Copy Split(const std::wstring&amp; text)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:44:definition:2132 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Text</code> | definition | 50–50 | <code>Copy Text(const wchar_t* id)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:50:definition:2373 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Height</code> | definition | 51–53 | <code>int Height(const std::wstring&amp; text,int width,int size,int weight=FW_NORMAL)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:51:definition:2435 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::CopyHeight</code> | definition | 54–56 | <code>int CopyHeight(const Copy&amp; text,int width,int primary,int translation,int gap=4,int weight=FW_NORMAL)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:54:definition:2633 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DrawText</code> | definition | 57–59 | <code>void DrawText(HDC dc,const std::wstring&amp; text,int x,int y,int width,int size,COLORREF color,int weight=FW_NORMAL)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:57:definition:2868 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DrawCopy</code> | definition | 60–64 | <code>void DrawCopy(HDC dc,const Copy&amp; text,int x,int y,int width,int primary,int translation, COLORREF color=Ink,COLORREF secondary=Muted,int gap=4,int weight=FW_NORMAL)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:60:definition:3115 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Rounded</code> | definition | 65–67 | <code>void Rounded(HDC dc,RECT rect,COLORREF fill,COLORREF border,int radius)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:65:definition:3472 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Measure</code> | definition | 86–125 | <code>Layout Measure(int width,int available_height=0)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:86:definition:4923 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Measure</code> | definition | 126–126 | <code>Layout Measure(HWND hwnd)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:126:definition:7627 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutWelcome</code> | definition | 127–145 | <code>void LayoutWelcome(HWND hwnd)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:127:definition:7752 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::AccessibleStatus</code> | definition | 146–155 | <code>void AccessibleStatus(HWND button,bool on,bool pending)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:146:definition:9217 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::Arrow</code> | definition | 156–161 | <code>void Arrow(HDC dc,int x,int y,bool down=false,COLORREF color=Muted)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:156:definition:10447 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 158–158 | <code>[&amp;](int a,int b)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:158:lambda:10638 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::FeatureIcon</code> | definition | 162–183 | <code>void FeatureIcon(HDC dc,int x,int y,int kind)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:162:definition:10879 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 166–166 | <code>[&amp;](int a,int b,int c,int d)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:166:lambda:11149 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 167–167 | <code>[&amp;](int a,int b,int radius)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:167:lambda:11295 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::PaintWelcome</code> | definition | 184–215 | <code>void PaintWelcome(HWND hwnd,HDC dc)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:184:definition:12580 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::DrawWelcomeItem</code> | definition | 216–275 | <code>bool DrawWelcomeItem(const DRAWITEMSTRUCT* item)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:216:definition:15182 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;</code> | lambda | 237–237 | <code>[&amp;](const auto&amp; value)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:237:lambda:16533 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::WelcomeButtonProc</code> | definition | 276–289 | <code>LRESULT CALLBACK WelcomeButtonProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:276:definition:19679 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::WelcomeProc</code> | definition | 290–330 | <code>LRESULT CALLBACK WelcomeProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:290:definition:20801 -->
| <code>cred::ui::&lt;anonymous-namespace&gt;::dpi</code> | declaration | 291–291 | <code>dpi(hwnd,msg)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:291:declaration:20891 -->
| <code>cred::ui::WelcomeContentHeight</code> | definition | 332–332 | <code>int WelcomeContentHeight(int width)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:332:definition:25039 -->
| <code>cred::ui::CreateWelcomeView</code> | definition | 333–336 | <code>HWND CreateWelcomeView(HWND parent)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.cpp:333:definition:25106 -->

## src/pipeline/L5-Workspace/L5-WelcomeUi.h

[源文件](src/pipeline/L5-Workspace/L5-WelcomeUi.h) · F40 · [UI](docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::CreateWelcomeView</code> | declaration | 10–10 | <code>CreateWelcomeView(HWND parent)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.h:10:declaration:282 -->
| <code>cred::ui::WelcomeContentHeight</code> | declaration | 11–11 | <code>WelcomeContentHeight(int width)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WelcomeUi.h:11:declaration:318 -->

## src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp

[源文件](src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp) · F41 · [USER](docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::CreateFile</code> | definition | 20–23 | <code>void CreateFile(const std::filesystem::path&amp; path,const std::string&amp; bytes,bool require_new=false)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:20:definition:922 -->
| <code>cred::ui::CanCreateCredentialFolder</code> | definition | 26–38 | <code>bool CanCreateCredentialFolder(const std::filesystem::path&amp; destination)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:26:definition:1142 -->
| <code>cred::ui::WorkspaceCredentials</code> | definition | 39–43 | <code>std::filesystem::path WorkspaceCredentials(const std::filesystem::path&amp; workspace)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:39:definition:1917 -->
| <code>cred::ui::CanCreateWorkspace</code> | definition | 44–56 | <code>bool CanCreateWorkspace(const std::filesystem::path&amp; workspace)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:44:definition:2161 -->
| <code>cred::ui::CreateCredentialFolder</code> | definition | 58–81 | <code>bool CreateCredentialFolder(const std::filesystem::path&amp; destination,const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:58:definition:3008 -->
| <code>cred::ui::input</code> | declaration | 64–64 | <code>input(template_file,std::ios::binary)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:64:declaration:3516 -->
| <code>cred::ui::source</code> | declaration | 65–65 | <code>source(bytes)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:65:declaration:3706 -->
| <code>cred::ui::CreateDemoFolder</code> | definition | 82–111 | <code>bool CreateDemoFolder(const std::filesystem::path&amp; destination,const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:82:definition:4754 -->
| <code>cred::ui::InitializeWorkspaceFiles</code> | definition | 112–133 | <code>bool InitializeWorkspaceFiles(const std::filesystem::path&amp; destination,const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:112:definition:6817 -->
| <code>cred::ui::PrepareWorkspaceFiles</code> | definition | 135–148 | <code>bool PrepareWorkspaceFiles(const std::filesystem::path&amp; source,const std::filesystem::path&amp; destination, const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp:135:definition:8499 -->

## src/pipeline/L5-Workspace/L5-WorkspaceSeed.h

[源文件](src/pipeline/L5-Workspace/L5-WorkspaceSeed.h) · F41 · [USER](docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)

| 函数／回调 | 类型 | 起止行 | 签名 |
|---|---|---|---|
| <code>cred::ui::CanCreateCredentialFolder</code> | declaration | 8–8 | <code>CanCreateCredentialFolder(const std::filesystem::path&amp; destination)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:8:declaration:314 -->
| <code>cred::ui::CanCreateWorkspace</code> | declaration | 9–9 | <code>CanCreateWorkspace(const std::filesystem::path&amp; workspace)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:9:declaration:388 -->
| <code>cred::ui::WorkspaceCredentials</code> | declaration | 10–10 | <code>WorkspaceCredentials(const std::filesystem::path&amp; workspace)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:10:declaration:470 -->
| <code>cred::ui::InitializeWorkspaceFiles</code> | declaration | 11–12 | <code>InitializeWorkspaceFiles(const std::filesystem::path&amp; destination, const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:11:declaration:537 -->
| <code>cred::ui::CreateCredentialFolder</code> | declaration | 13–14 | <code>CreateCredentialFolder(const std::filesystem::path&amp; destination, const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:13:declaration:709 -->
| <code>cred::ui::CreateDemoFolder</code> | declaration | 16–17 | <code>CreateDemoFolder(const std::filesystem::path&amp; destination, const std::filesystem::path&amp; executable_directory,std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:16:declaration:965 -->
| <code>cred::ui::PrepareWorkspaceFiles</code> | declaration | 19–22 | <code>PrepareWorkspaceFiles(const std::filesystem::path&amp; source, const std::filesystem::path&amp; destination, const std::filesystem::path&amp; executable_directory, std::string&amp; code)</code> |<!-- symbol:src/pipeline/L5-Workspace/L5-WorkspaceSeed.h:19:declaration:1227 -->

