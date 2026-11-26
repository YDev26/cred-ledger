# 函数职责相似性与复用清单

> 文件版号：v1 · 状态：职责对照与检索候选分开登记 · 来源：人工职责规则、当前源码语法索引及调用位置；由scripts/dev/generate-function-similarity.py生成，修改规则文件后重新生成。

## 1. 当前覆盖与判据

这份清单比较职责、输入、输出和副作用，不把函数体相同当作唯一依据。每组是职责相关集合，**不代表组内所有函数两两重复**；上下游步骤、调用者与共享实现也可能在一组中。决策只适用于表内描述的公共部分，不是自动批准合并。

当前有 **50组**，覆盖 **431个不同函数/匿名块**，共450个组内条目；同一函数可参与多个职责组。全部源级函数定义共1587个。另有1156个未进入人工职责组，列于机器清单，不将其视为没有相似实现。声明不计入本次函数数。

结构检索额外留下32对待审候选（阈值筛出32对，每函数选前三个后取并集去重；被另一函数选中可使一函数最终出现超过三次）。采用同语言标识符重命名后的token序列、名称词和调用交集，C++头文件与实现一起比较，阈值0.78、长度比至少0.72、至少24个函数体token。**分数不是语义概率，候选数不是重复函数总数。** 正则token化仅用于检索，不是语法解析器；跨语言职责由人工组对照，检索不覆盖所有近似实现。

[全部函数](../../../Index_1-All.md) · [交互对照](../../guide/function-similarity.html) · [完整JSON及未分组函数](../../guide/function-similarity.json) · [复用原则](CRED-FUNCTION-AUDIT.md) · [当前验证](../../log/STATUS.md)

### 分层覆盖

先看公共基础，再向领域和装配层核对。分组数量只表示进入职责对照，不能作为函数已经逐行审阅的比例；匿名回调也单独计数。

| 层／领域 | 全部定义及匿名块 | 已进入职责组 | 未进入职责组 |
|---|---:|---:|---:|
| L0-Pre | 39 | 7 | 32 |
| L1-Core | 60 | 20 | 40 |
| L2-Common | 509 | 152 | 357 |
| L3_1-Credentials | 139 | 23 | 116 |
| L3_2-Permissions | 202 | 51 | 151 |
| L3_3-Proxy | 309 | 74 | 235 |
| L3_4-Git | 74 | 28 | 46 |
| L3_5-Preferences | 18 | 6 | 12 |
| L3_6-Isolation | 146 | 50 | 96 |
| L5-Workspace | 91 | 20 | 71 |

## 2. 按职责的具体对照

### S01 从JSON取得字符串

**决策：保留差异／部分可复用**。共同职责：读取字段并处理缺失和类型。

差异与禁止误合并：json_string只读顶层；field_raw支持Pointer和类型展示；ReadString通常将错误返回调用方；审计Text还调用Clean脱敏，不能替换成原值读取。

复用位置／下一步：L2 json_string已供state读取复用；严格解析保留领域诊断。 验收关注：缺失、null、数字、对象、Pointer、秘密哨兵。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Text</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：20 | 脱敏输出；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::json_string</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：32 | 共享原值读取；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::field_raw</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：361 | 展示类型转换；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::String</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：36 | 非空及NUL拒绝；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadString</code><br>[L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | 事件schema解析；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadString</code><br>[L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | 签名请求解析；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadRunId</code><br>[L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | 签名请求解析；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S02 布尔值和能力状态读取

**决策：严格读取已共享／领域判据保留**。共同职责：必须是JSON布尔true才允许下一动作。

差异与禁止误合并：Flag和B已合并为json_true；SuccessfulScript仍核对code/exit_code，WorkspaceCanStart/Close保留合法状态。

复用位置／下一步：共用L2 json_true；不把异常类型处理不同的obj.value布尔读取一起替换。 验收关注：字符串true、数字1、缺字段、失败exit_code和未知状态。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::json_true</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：37 | 共享严格布尔读取；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::GatewaySnapshot::CanStart</code><br>[L4_3_3-GatewayController.h](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：16 | 代理状态边界；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::GatewaySnapshot::CanStop</code><br>[L4_3_3-GatewayController.h](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：17 | 代理状态边界；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::WorkspaceCanStart</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：21 | 运行能力边界；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::WorkspaceCanClose</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：25 | 运行能力边界；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::SuccessfulScript</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：43 | 界面读取；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S03 数字／时间输入转换

**决策：保留领域范围**。共同职责：从JSON或文字读取整数，拒绝异常或溢出。

差异与禁止误合并：端口1..65535、UTC秒、CLI选项和显示默认值的允许范围不同；错误码与是否允许缺失也不同。

复用位置／下一步：低层类型转换可复用，范围和默认保留。 验收关注：负数、边界、溢出、浮点、带尾字符。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>&lt;anonymous-namespace&gt;::parse_expected_revision</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：658 | 修订；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Number</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：23 | 审计数字；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::GetPort</code><br>[L2_1-NetworkView.cpp](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：46 | 端口；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::parse_integer_option</code><br>[L2_2-CliSupport.cpp](../../../src/pipeline/L2-Common/L2_2-CliSupport.cpp)：12 | CLI整数；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadInt</code><br>[L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：85 | 授权数值；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReadEpoch</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：66 | 授权时间显示；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S04 字符串集合读取

**决策：保留差异／可共享类型核验**。共同职责：得到字符串数组并处理非法项。

差异与禁止误合并：field_strings跳过非字符串；grant和broker拒绝非法数组；权限表单额外拒绝重复与通配符。宽松投影不能代替严格输入。

复用位置／下一步：保留宽松/严格两个明确接口，不用单个容错函数覆盖。 验收关注：混合数组、重复、空值、通配符。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::field_strings</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：580 | 宽松展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadStringArray</code><br>[L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | 严格事件；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Tokens</code><br>[L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：41 | 编辑输入；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ModelsFromText</code><br>[L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：58 | 编辑输入；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadStringArray</code><br>[L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | 严格请求；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S05 大小写归一与比较

**决策：待核对后复用**。共同职责：不区分大小写的匹配与归一。

差异与禁止误合并：ASCII协议规则、C locale字节转换和Windows宽字符路径大小写不同；IP/DNS校验也不能简单转小写。

复用位置／下一步：ASCII用途复用L1；Windows路径留平台层。 验收关注：非ASCII、空字节、大小写、路径分隔符。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::lower_ascii</code><br>[L1-Text.h](../../../src/pipeline/L1-Core/L1-Text.h)：9 | 通用ASCII/locale接口；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::to_lower_ascii</code><br>[L1-Text.h](../../../src/pipeline/L1-Core/L1-Text.h)：21 | 通用ASCII/locale接口；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::StartsWithLower</code><br>[L2_1-NetworkView.cpp](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：66 | 网络过滤；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::folder::LowerCopy</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：62 | GUI搜索；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Key</code><br>[L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：12 | 配置路径去重；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::normalize_auth_host</code><br>[L4_4_1-HostPolicy.cpp](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：20 | 授权host；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::auth_hosts_match</code><br>[L4_4_1-HostPolicy.cpp](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：30 | 授权host；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::equals_ignore_case</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：27 | Windows文件；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |

### S06 分隔文字与裁边

**决策：保留协议差异**。共同职责：裁边、按分隔符拆项。

差异与禁止误合并：CLI CSV、权限输入空项/重复策略、双语分行和HTTP协议裁边不同；不能统一成默认丢空项。

复用位置／下一步：trim_text已有共享；分隔器需显式策略后才提取。 验收关注：空项、尾分隔、CRLF、制表符、重复。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>&lt;anonymous-namespace&gt;::split_csv</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：237 | 命令数组；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::trim_text</code><br>[L1-Text.h](../../../src/pipeline/L1-Core/L1-Text.h)：30 | 四字符裁边；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::trim_copy</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：44 | C空白；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Split</code><br>[L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：36 | 约束输入；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Split</code><br>[L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：44 | 双语文案；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S07 稳定ID与文件名校验

**决策：保留领域差异**。共同职责：排除非法字符、越界和不安全文件名。

差异与禁止误合并：实体ID、placement键、Windows设备名、模型ID及文件名编码约束不同；合法ID并不自动合法路径。

复用位置／下一步：仅相同字符原语复用。 验收关注：DOS保留名、Unicode、斜杠、空值、长度。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::valid_model_id</code><br>[L1-ModelPolicy.h](../../../src/pipeline/L1-Core/L1-ModelPolicy.h)：11 | 模型协议；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::safe_jsonl_name</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：56 | 集合文件；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::seed_filename_id</code><br>[L2_1-FolderSupport.cpp](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：62 | 编码非拒绝；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ValidId</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | 实体；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ValidPlacementId</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | 实体；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Identifier</code><br>[L4_2_1-RouteReadiness.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：8 | 路由需求；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::has_bad_filename_char</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：37 | 密钥文件；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::is_reserved_dos_name</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：60 | 密钥文件；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::is_simple_key_filename</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：83 | 密钥文件；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::is_safe_key_name</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：141 | 密钥文件；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |

### S08 UTF8与宽字符转换

**决策：共享已有能力／宿主边界保留**。共同职责：Win32文本编码转换。

差异与禁止误合并：L2函数和UI W包装已有共用；独立WorkspaceHost不链接完整core，Wide的失败异常属于其协议。

复用位置／下一步：产品GUI复用Platform，独立宿主保留窄实现或以后独立库。 验收关注：非法UTF8、空文字、代理对。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::utf8_to_wide</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：55 | 共享实现；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::wide_to_utf8</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：64 | 共享实现；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::dialog::W</code><br>[L2_3-UiDialogSupport.h](../../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h)：18 | 便捷包装；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::W</code><br>[L4_1_3-FolderViewState.h](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h)：95 | 私有视图包装；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::W</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：42 | 局部包装；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>&lt;anonymous-namespace&gt;::Wide</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：36 | 独立宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::Utf8</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：43 | 独立宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S09 子进程参数引用

**决策：已合并两处／其余保留边界**。共同职责：Windows argv引用双引号和尾部反斜杠。

差异与禁止误合并：GatewayController与WorkspaceController原实现同义，已共用quote_process_argument；Git的窄字符cmd命令与独立宿主不直接替换。

复用位置／下一步：L2 quote_process_argument，独立宿主后续可抽轻量平台库。 验收关注：CommandLineToArgvW往返，空串、空格、反斜杠、内嵌引号、Unicode。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::quote_process_argument</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：30 | 共享实现；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::GatewayController::Begin</code><br>[L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：50 | 已复用调用者；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Quote</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：101 | cmd命令；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ConfigPrefix</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：126 | cmd命令；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::WorkspaceController::Begin</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：35 | 已复用调用者；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>&lt;anonymous-namespace&gt;::Quote</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：200 | 独立宿主argv；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S10 时间解析和格式

**决策：保留输入契约**。共同职责：解析、比较或显示时间。

差异与禁止误合并：严格UTC-Z、审计带偏移、日期显示和本地时间语义不同；Node毫秒与C++秒不可直接混用。

复用位置／下一步：严格解析复用L1；权限两窗FormatUtc已共享；本地时间显示保留独立语义。 验收关注：闰年、非法日、偏移、秒/毫秒、过期边界。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::parse_utc_rfc3339</code><br>[L1-Utc.cpp](../../../src/pipeline/L1-Core/L1-Utc.cpp)：21 | 严格UTC秒；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Timestamp</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：27 | 审计偏移；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::is_date_only</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：431 | 本地展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::parse_rfc3339_utc</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：435 | 本地展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::format_local</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：523 | 本地展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::format_timestamp_local</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：537 | 本地展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::format_timestamp_local</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：552 | 本地展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::format_timestamp_local</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：556 | 本地展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::today_iso</code><br>[L2_1-FolderSupport.cpp](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：160 | 当前时间；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::now_iso8601_utc</code><br>[L2_1-FolderSupport.cpp](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：173 | 当前时间；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::permission_duration::FormatUtc</code><br>[L4_2_3-PermissionDuration.h](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：10 | 两权限窗口共享UTC格式；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>bindingExpiry</code><br>[L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：14 | Node严格UTC毫秒；lambda | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S11 读取JSON或文件快照

**决策：待提取有限读取原语**。共同职责：打开文件、限制大小、保留错误或原始字节。

差异与禁止误合并：配置快照CAS、偏好缺失默认、审计尾读取、账号manifest和原始文本显示有不同限制。原始字节不能经JSON重序列化。

复用位置／下一步：可共享bounded read；不存在/空/损坏策略由调用者保留。 验收关注：过大、空文件、读取失败、BOM、替换竞态。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::read_json_object_file</code><br>[L2_2-CliSupport.cpp](../../../src/pipeline/L2-Common/L2_2-CliSupport.cpp)：30 | CLI对象；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::ShowRawText</code><br>[L4_1_3-RawDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：117 | 只读原文；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReadRaw</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：117 | 事件CAS；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Read</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：52 | 原字节快照；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::load_gateway_config</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：122 | 原字节快照；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Read</code><br>[L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：11 | 偏好缺失默认；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::LoadUserConfig</code><br>[L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：34 | 偏好缺失默认；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>&lt;anonymous-namespace&gt;::ReadJson</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：86 | 宿主manifest；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S12 JSONL解析与schema

**决策：保留领域验证／复用词法**。共同职责：逐行JSON解析、版本和成员校验。

差异与禁止误合并：JsonlReader允许调用者处理坏行；ParseWorkspaceJson拒重复成员；grant事件链、普通修订和偏好schema不同。

复用位置／下一步：已有JsonlReader与严格JSON解析器；不可用宽松载入代替授权验证。 验收关注：重复键、坏行、BOM、空行、未知成员、链断裂。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::parse_contract_line</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：100 | 目录；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::load_file_rows</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：661 | 目录；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::pipeline::JsonlReader::Next</code><br>[L2_1-JsonlReader.cpp](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：8 | 流词法；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::ParseWorkspaceJson</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：23 | UI声明；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Require</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：34 | UI声明；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Members</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：35 | UI声明；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ParseWorkspaceContract</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：47 | UI声明；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ParseEvent</code><br>[L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：223 | 授权schema/链；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::BuildGrants</code><br>[L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：422 | 授权schema/链；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::ParseUserPreferences</code><br>[L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：21 | 偏好schema；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S13 按实体或ID定位唯一当前记录

**决策：已有共享／部分可收敛**。共同职责：在快照中找对象并拒歧义。

差异与禁止误合并：是否包含墓碑判歧义、是否要求active、返回物理文件还是聚合副本不同。多个本地Find包装应优先委托已有定位。

复用位置／下一步：L2 find_unique_row/find_current_row/find_entity_file。 验收关注：重复ID、墓碑、跨文件、空ID、非active。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::find_folder_file</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：591 | 共享定位；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::find_current_row</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：598 | 共享定位；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::find_entity_file</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：629 | 共享定位；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::find_unique_id</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：18 | 唯一当前；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::find_unique_row</code><br>[L2_1-SnapshotQuery.h](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h)：26 | 通用匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：37 | 写前定位；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::FindEntityCurrent</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：44 | 写前定位；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::FindService</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：136 | 写前定位；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ActiveRow</code><br>[L4_2_2-HumanGrant.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp)：11 | 授权主体；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::FindUnique</code><br>[L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：22 | 服务；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::active_reference</code><br>[L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：41 | 受管账号；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |

### S14 状态筛选与资源候选

**决策：保留策略／待共享遍历**。共同职责：收集当前有效行或关联资源。

差异与禁止误合并：初始化接受空/active/present；运行要求明确active；placement的present是位置事实不是主体激活。

复用位置／下一步：遍历和唯一定位复用，状态策略具名保留。 验收关注：draft、空状态、删除、过期、错误来源。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::workspace_seed_rows</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：6 | 通用筛选；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::row_state_active</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：12 | 通用筛选；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::query_folder_rows</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：34 | 通用筛选；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::PlacedCredentials</code><br>[L4_2_1-AiBindings.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：82 | 计划资源；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ListHttpCredentials</code><br>[L4_2_3-AiHttpDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：50 | HTTP候选；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::gateway_route_choices</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：59 | 中转候选；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::gateway_config_files</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：115 | 中转候选；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |

### S15 路径解析／归一与资源查找

**决策：共享已有接口**。共同职责：区分相对路径、程序目录、配置目录和用户目录。

差异与禁止误合并：config_path按配置父目录、portable_path只序列化、runtime_resource按分发目录；真实路径身份另行验证。

复用位置／下一步：Platform已有实现，避免各GUI重造查找。 验收关注：跨盘、相对路径、Unicode、工作目录变化。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::expand_home</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：98 | 共享路径；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::config_path</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：109 | 共享路径；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::portable_path</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：115 | 共享路径；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::executable_directory</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：120 | 共享路径；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::runtime_resource</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：125 | 共享路径；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>resolveGatewayPaths</code><br>[L4_3_2-GatewayConfig.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：11 | Node同类契约；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Key</code><br>[L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：12 | runtime去重；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::WorkspaceCredentials</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：39 | 外层容器识别；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S16 路径安全与reparse边界

**决策：部分可复用／不可削弱**。共同职责：拒绝越界或reparse路径，检查真实目标。

差异与禁止误合并：path_exists_without_reparse只查当前路径属性；SshKey检查受管目录；PowerShell检查祖先与ACL，强弱检查不能互换。

复用位置／下一步：Plain/PlainPath已合并L2属性查询；完整安全策略留领域。 验收关注：不存在、联接、符号链接、根目录、父路径逃逸。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::file_is_direct_child</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：463 | 集合子文件；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::path_exists_without_reparse</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：26 | 存在且非重解析点属性查询；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::is_reparse_point</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：99 | 密钥边界；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::validate_existing_keys_dir</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：110 | 密钥边界；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::resolve_managed_key_path</code><br>[L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：153 | 密钥边界；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ManifestValid</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：91 | manifest；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>Test-DesktopChild</code><br>[L4_6_2-DesktopRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：65 | 目录包含；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Assert-WorkspacePath</code><br>[L4_6_3-WorkspaceRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：7 | 启动链；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S17 文件锁与资源释放

**决策：保留领域锁／共享底层**。共同职责：取得独占所有权并RAII释放。

差异与禁止误合并：普通文件锁和grant目标分区锁错误码、路径校验及写入步骤不同；不能因此共享授权事务。

复用位置／下一步：底层句柄所有权可以独立抽取，锁协议不改。 验收关注：并发、超时/忙、异常退出、目标变化。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::SourceHandles::~SourceHandles</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：139 | 审计来源固定；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::FolderWriteSession::~FolderWriteSession</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：977 | 普通记录锁；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::FolderWriteSession::Acquire</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：983 | 普通记录锁；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::~GrantFileLock</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：36 | grant锁；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::GrantFileLock::Acquire</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：42 | grant锁；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>&lt;anonymous-namespace&gt;::ProcessIdentity</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：70 | WIL句柄调用方，身份校验保留；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::Owned</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：141 | WIL句柄调用方，身份校验保留；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S18 快照相等与乐观并发

**决策：保留比较范围**。共同职责：确认编辑以来对象没有变化。

差异与禁止误合并：普通rev、授权尾事件、完整字节、GUI呈现快照是不同相等关系；same_permission还是方向性子集，不能当等价。

复用位置／下一步：不要统一成一个万能Equal/CAS。 验收关注：同rev异字节、不同链尾、字段政策变化、墓碑。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Same</code><br>[L2_1-EditCommands.cpp](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：20 | 撤销字段；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::same_folder_snapshot</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：20 | 显示快照；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::CheckRevision</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：72 | 实体rev；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::same_permission</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：21 | 方向性范围；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::permission_within</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：26 | 方向性范围；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::CheckCas</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：148 | 尾事件；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::SameConfig</code><br>[L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：24 | 执行前配置；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |

### S19 配置和实体持久化

**决策：已有共享／保留写入语义**。共同职责：校验、加锁、重读、写入、回传错误。

差异与禁止误合并：普通append、snapshot备份、授权事件写入、偏好替换和AI已应用只读不同。保存不自动执行外部动作。

复用位置／下一步：L2 writer复用；领域校验与副作用留L3。 验收关注：取消、冲突、备份失败、部分写入、权限拒绝。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::append_create</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_create</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_update</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_update</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::save_config_record</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1045 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_delete</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_delete</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_restore</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::append_restore</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | 公共修订；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::CommitEntityWrite</code><br>[L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：265 | 实体提交；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::save_gateway_config</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | 字节CAS/备份；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::save_git_helper_draft</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：61 | Git草稿；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::SaveUserConfig</code><br>[L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：40 | 偏好替换；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::SaveRow</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：243 | 开发空间；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S20 初始化已有资料和缺失文件

**决策：已共用写入／领域派生保留**。共同职责：只建立缺失目标、保留已有数据。

差异与禁止误合并：分区已有事件、Git多ID、代理多路由、空白目录模板均不同；初始化不是运行授权。

复用位置／下一步：seed_text_file/seed_config_records共用，三领域派生L3，L5编排。 验收关注：重复初始化字节不变、锁冲突、空模板、多个ID。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::seed_config_records</code><br>[L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：25 | 缺失配置；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::seed_text_file</code><br>[L2_1-FolderSupport.cpp](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：67 | 缺失文本；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::seed_grant_partitions</code><br>[L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：29 | 已有事件分区；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::seed_gateway_configs</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：19 | 代理资料；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::seed_git_configs</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：28 | Git资料；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::CreateCredentialFolder</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | 编排；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::CreateDemoFolder</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：82 | 编排；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::InitializeWorkspaceFiles</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：112 | 编排；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::PrepareWorkspaceFiles</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：135 | 编排；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S21 ID、随机数与令牌生成

**决策：安全用途需区分**。共同职责：生成不冲突标识。

差异与禁止误合并：broker_random_hex用于认证占位；NewId/NewAccountName用于标识，不一定满足秘密熵；文件名时间戳不应当令牌。

复用位置／下一步：可以统一非秘密ID来源；不得降级认证随机数。 验收关注：失败传播、碰撞、长度、秘密不写日志。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::RandomId</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：346 | 授权ID；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::broker_random_hex</code><br>[L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：371 | 认证随机数；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::broker_random_nonce</code><br>[L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：401 | 认证随机数；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::NewId</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：47 | 本地标识；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::NewAccountName</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：50 | 本地标识；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>New-DesktopPassword</code><br>[L4_6_2-DesktopRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：45 | 密码生成；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S22 秘密清零及异常寿命

**决策：字符串清零已共享／其他副本保留领域清理**。共同职责：使用后擦除拥有的秘密缓冲区。

差异与禁止误合并：CLI局部字符串、Broker认证材料、HTTP缓冲和PowerShell SecureString不同；只擦一个副本不等于其他副本清除。

复用位置／下一步：ScopedSecretWipe借用当前字符串，upsert副本和PowerShell秘密仍单独清理。 验收关注：成功、提前返回、抛异常、移动复制、平台实现。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>&lt;anonymous-namespace&gt;::command_credential_upsert</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：665 | CLI秘密；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ScopedSecretWipe::~ScopedSecretWipe</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：159 | 唯一借用字符串清零实现；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::verify_broker_auth</code><br>[L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：447 | 认证密钥；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::broker_cli_sign</code><br>[L4_3_2-BrokerCli.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：376 | 签名密钥；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::BrokerHttpUseCase::Execute</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：374 | HTTP秘密；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ClearSecret</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：196 | Git校验后；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |

### S23 秘密展示、复制与清理

**决策：已有共享／待减少界面包装**。共同职责：按契约决定掩码、显式展示、复制与倒计时。

差异与禁止误合并：ssh文件需真实读取、普通secret来自JSON；审计记录和Clipboard序列号保护不能省略。

复用位置／下一步：CopyFileField/FileFieldCopyValue和Platform剪贴板共用；R02以field_or_child_matches统一六处字面子路径匹配，保留PermissionProjection的hidden精确匹配。 验收关注：隐藏字段、掩码不回写、用户后续剪贴板不误清。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::field_matches</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：47 | 掩码与各字段限制集合的公共匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::field_or_child_matches</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：55 | 掩码与各字段限制集合的公共匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::is_secret_field</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | 掩码与各字段限制集合的公共匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::is_readonly_field</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：70 | 掩码与各字段限制集合的公共匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::is_hidden_field</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | 掩码与各字段限制集合的公共匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::field_display</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：560 | 掩码与各字段限制集合的公共匹配；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::field_is_web_link</code><br>[L2_1-NetworkView.cpp](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：344 | 链接动作保留秘密与隐藏拒绝；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::should_clear_clipboard</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：216 | 系统剪贴板；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::clipboard_write_text</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：220 | 系统剪贴板；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::clipboard_clear_if_sequence</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：292 | 系统剪贴板；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::CanRemoveField</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：102 | 删除保护仍先检查必填与只读；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Restricted</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | 引用路径的秘密与隐藏限制；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::AuditFileReveal</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：215 | 字段操作；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::CopyFileField</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | 字段操作；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::FileFieldCopyValue</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：231 | 字段操作；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::folder::AuditGuiReveal</code><br>[L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：302 | 详情操作；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::ToggleShow</code><br>[L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：308 | 详情操作；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::CopyField</code><br>[L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：354 | 详情操作；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::ReadDetailValue</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：112 | 视图读取；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::ClearClipboard</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：208 | 视图读取；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Restricted</code><br>[L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：43 | 权限展示hidden只作字段匹配，不增加子路径规则；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S24 日志清洗、轮转与审计事件

**决策：保留审计语义／可共用低层**。共同职责：限制输出长度、敏感字段、控制字符并写日志。

差异与禁止误合并：调试日志、凭证操作审计、HTTP请求审计格式及失败处理不同。不能删审计或把错误原文直接回显。

复用位置／下一步：清洗原语可复用，schema与必需事件保留。 验收关注：秘密哨兵、UTF8截断、换行、并发轮转。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::Clean</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：15 | 审计展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::export_request_audit</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：110 | 审计展示；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::SanitizeNote</code><br>[L2_1-FolderAudit.cpp](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：19 | 资料审计；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::append_folder_audit</code><br>[L2_1-FolderAudit.cpp](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：33 | 资料审计；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::append_folder_audit_to</code><br>[L2_1-FolderAudit.cpp](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：37 | 资料审计；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::rotate_file_backup</code><br>[L2_1-FolderSupport.cpp](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：52 | 日志与审计共用单备份轮转；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::SanitizeText</code><br>[L2_2-Log.cpp](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：55 | 运行日志；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::SanitizeName</code><br>[L2_2-Log.cpp](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：69 | 运行日志；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::IsSecretKey</code><br>[L2_2-Log.cpp](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：93 | 运行日志；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::MaybeRotateLocked</code><br>[L2_2-Log.cpp](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：120 | 运行日志；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::LogWriteVector</code><br>[L2_2-Log.cpp](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：174 | 运行日志；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Audit</code><br>[L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：58 | Broker审计；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::audit_http</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：26 | HTTP审计；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S25 流式和整段脱敏

**决策：跨语言保留／共用测试向量**。共同职责：过滤秘密及编码变体，处理跨块。

差异与禁止误合并：StreamRedactor和Node responseRedactor跨块缓存；RedactHttpSecret等缓冲模式可整段替换；失败终态不能省略。

复用位置／下一步：不为共享每个字节引入跨进程RPC，统一反例。 验收关注：块边界、重叠命中、编码变体、sink拒绝、Abort。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::StreamRedactor::Abort</code><br>[L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：22 | C++流；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::StreamRedactor::Emit</code><br>[L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：25 | C++流；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::StreamRedactor::DrainOne</code><br>[L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：31 | C++流；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::StreamRedactor::Push</code><br>[L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：39 | C++流；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::StreamRedactor::Finish</code><br>[L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：60 | C++流；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Redact</code><br>[L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：203 | 非流响应；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ReplaceAll</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：32 | 缓冲脱敏；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::HttpSecretPatterns</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：44 | 缓冲脱敏；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::RedactHttpSecret</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：76 | 缓冲脱敏；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>responseRedactor</code><br>[L4_3_2-GatewayResponseRedactor.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：6 | Node流；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S26 授权范围包含与实际判定

**决策：保留职责**。共同职责：主体、资源、动作和模型范围对照。

差异与禁止误合并：permission_within/route readiness用于预览；evaluate_grants含时效、修订和身份；提示就绪不代表allow。

复用位置／下一步：基础集合子集可共用，最终判定不能由UI替代。 验收关注：方向性子集、过期、修订、scope、未知模型。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::IdentityMatch</code><br>[L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：118 | 最终授权；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::StaticMatch</code><br>[L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：130 | 最终授权；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::CheckPolicy</code><br>[L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：134 | 最终授权；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::CheckConstraints</code><br>[L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：152 | 最终授权；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::evaluate_grants</code><br>[L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：201 | 最终授权；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::check_route_scope</code><br>[L4_2_1-RouteReadiness.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：20 | 静态范围；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::same_permission</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：21 | 候选/提示；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::permission_within</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：26 | 候选/提示；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::permission_already_granted</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：55 | 候选/提示；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::grant_models_subset</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：396 | 收窄；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::grant_scope_subset</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：405 | 收窄；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S27 绑定、设备和placement前置条件

**决策：保留信任边界／统一用例**。共同职责：匹配身份、设备、资源、操作和期限。

差异与禁止误合并：GUI候选、签发规划、Broker认证和Node每请求校验的输入可信来源不同；空设备与明确设备不同。

复用位置／下一步：共享快照查询，规则对等用共同反例验证。 验收关注：失配run/设备、draft、缺placement、过期、坏来源。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::ProfileActions</code><br>[L4_2_1-AiBindings.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：21 | 签发规划；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::PlacedCredentials</code><br>[L4_2_1-AiBindings.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：82 | 签发规划；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::plan_ai_grants</code><br>[L4_2_1-AiBindings.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：138 | 签发规划；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::check_placement</code><br>[L4_2_1-Placements.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)：7 | 位置；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::gateway_route_choices</code><br>[L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：59 | 只读候选；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::check_http_binding_limits</code><br>[L4_3_1-HttpAccessPolicy.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：112 | 请求范围；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::FindBinding</code><br>[L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：197 | 认证；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::verify_broker_auth</code><br>[L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：447 | 认证；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>createAuthorizationStages</code><br>[L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：25 | Node逐请求；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>authorizeRoute</code><br>[L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：123 | Node逐请求；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S28 模型ID、模型证据与catalog解析

**决策：协议差异待统一**。共同职责：确定实际请求模型及允许范围。

差异与禁止误合并：model-service ID与真实model不同；C++普通路由与Node引用路由不对等；Opaque不能当无限制。

复用位置／下一步：保持模型格式规则，先契约对等再共用引用流程。 验收关注：catalog草稿、非法模型、未知payload、body模型失配。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::valid_model_id</code><br>[L1-ModelPolicy.h](../../../src/pipeline/L1-Core/L1-ModelPolicy.h)：11 | C++格式；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::inspect_http_model</code><br>[L4_3_1-HttpAccessPolicy.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：73 | C++证据；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::check_http_model_wire</code><br>[L4_3_1-HttpAccessPolicy.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：150 | C++证据；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>validModelId</code><br>[L4_3_2-GatewayModelPolicy.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs)：4 | Node格式；lambda | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>resolveReferenceRoute</code><br>[L4_3_2-GatewayReferences.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)：14 | catalog路由；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>parseModel</code><br>[L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：76 | Node证据；lambda | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S29 构造上游请求与注入认证

**决策：分层类似／平台不同**。共同职责：白名单路径、headers、body和认证注入。

差异与禁止误合并：C++ServiceApi和Node prepareUpstream接受结构不同；broker签名输入和NodeURL输入不同；不得扩宽允许路径。

复用位置／下一步：契约测试对齐，避免复制GUI拼请求。 验收关注：SSRF、编码路径、非法header、认证覆盖、模型wire。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::configure_http_transport</code><br>[L4_3_1-HttpTransportPolicy.h](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h)：13 | 传输选项；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::load_service_api</code><br>[L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325 | 服务策略；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::parse_service_api</code><br>[L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538 | 服务策略；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::build_service_http_request</code><br>[L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：587 | 服务策略；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>prepareUpstream</code><br>[L4_3_2-GatewayPreparation.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs)：6 | Node请求；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>safeRequestTarget</code><br>[L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：6 | Node输入；lambda | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>endpointFor</code><br>[L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：21 | Node输入；lambda | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>readBody</code><br>[L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：59 | Node输入；lambda | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S30 HTTP传输与响应终态

**决策：保留平台适配**。共同职责：超时、响应headers、流输出和失败。

差异与禁止误合并：WinHTTP与Node transport平台不同；缓冲成功与已发header后的流错误协议不同。

复用位置／下一步：共同接口/测试，不合并平台实现。 验收关注：超时、重定向、截断、错误后禁止成功终态。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::&lt;anonymous-namespace&gt;::FilterResponseHeaders</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：99 | Broker响应；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::StreamFailureCode</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：114 | Broker响应；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::HandleHttpStream</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：129 | Broker响应；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::execute_buffered_http</code><br>[L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：214 | Broker响应；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>createResponseHandler</code><br>[L4_3_2-GatewayResponse.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：6 | Node响应；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>openUpstream</code><br>[L4_3_2-GatewayTransport.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：9 | Node传输；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::ParseResponseHeaders</code><br>[L4_3_2-WinHttpTransport.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：30 | WinHTTP；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::QueryRawHeaders</code><br>[L4_3_2-WinHttpTransport.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：66 | WinHTTP；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::WinHttpTransport::Send</code><br>[L4_3_2-WinHttpTransport.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：88 | WinHTTP；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |

### S31 异步脚本任务Begin/Poll

**决策：可共享进程原语／生命周期保留**。共同职责：启动隐藏进程，定时收集状态和结果。

差异与禁止误合并：GatewayController超时/析构终止控制脚本；WorkspaceController仅释放观察、不能终止应用中的外部工作。不能合并析构策略。

复用位置／下一步：argv已共用；可再提取显式策略的句柄和结果文件原语。 验收关注：超时、销毁、失败结果、残留文件、不误杀外部工作。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::ReadTask::Start</code><br>[L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：70 | 内存邮箱；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::ReadTask::Take</code><br>[L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：91 | 内存邮箱；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::ReadTask::Cancel</code><br>[L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：100 | 内存邮箱；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::GatewayController::~GatewayController</code><br>[L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：45 | 代理控制脚本；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::GatewayController::Begin</code><br>[L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：50 | 代理控制脚本；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::GatewayController::Poll</code><br>[L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：75 | 代理控制脚本；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::WorkspaceController::~WorkspaceController</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：30 | 隔离工作；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::WorkspaceController::Begin</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：35 | 隔离工作；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::WorkspaceController::Poll</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：90 | 隔离工作；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S32 运行状态、意图和能力派生

**决策：保留领域状态机**。共同职责：unknown/busy/start/stop与按钮可用性。

差异与禁止误合并：ProxyState区分owned/newly_started；开发空间账号和窗口双状态；不能把unknown当stopped或把窗口关闭当注销。

复用位置／下一步：共同状态显示原语可提取，状态转换各自保留。 验收关注：失败、未知、重复点击、账号ON窗口OFF。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::begin_proxy_command</code><br>[L1-ProxyState.cpp](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：16 | 代理纯状态；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::merge_proxy_observation</code><br>[L1-ProxyState.cpp](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：20 | 代理纯状态；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::reject_proxy_command</code><br>[L1-ProxyState.cpp](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：30 | 代理纯状态；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::next_proxy_command</code><br>[L1-ProxyState.cpp](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：38 | 代理纯状态；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::request_proxy_stop</code><br>[L1-ProxyState.cpp](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：45 | 代理纯状态；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::ParseGatewaySnapshot</code><br>[L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：17 | 代理观察解析；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::DisableUnverified</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：15 | 能力；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::WorkspaceCanStart</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：21 | 能力；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::WorkspaceCanClose</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：25 | 能力；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::StatusText</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：100 | 双状态显示；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::RuntimeStatus</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：328 | 双状态显示；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::OperationDone</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：334 | 双状态显示；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S33 进程身份与归属核验

**决策：必须保留强边界**。共同职责：确认进程属于选定配置/受管账号。

差异与禁止误合并：代理监听端口/创建时间与用户登录SID/token不同；单看PID不能证明归属。

复用位置／下一步：事实查询可共享，ownership判据领域自有。 验收关注：PID复用、异账号、外部端口占用、进程重启。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>Find-OwnedProcess</code><br>[L4_3_3-GatewayProcess.ps1](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)：34 | 代理实例；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>Listening</code><br>[L4_3_3-GatewayProcess.ps1](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)：47 | 代理实例；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>&lt;anonymous-namespace&gt;::ProcessIdentity</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：70 | 登录宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::SameLogon</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：73 | 登录宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::SameBinary</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：94 | 登录宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::Created</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：136 | 登录宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::Owned</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：141 | 登录宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Get-WorkspaceProcesses</code><br>[L4_6_3-WorkspaceRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：86 | 脚本身份；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Test-WorkspaceIdentity</code><br>[L4_6_3-WorkspaceRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：106 | 脚本身份；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Get-WorkspaceStatus</code><br>[L4_6_3-WorkspaceRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：109 | 脚本身份；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S34 列表搜索和筛选

**决策：部分可共享查询**。共同职责：按字段/类型/搜索词保留行。

差异与禁止误合并：secret不能进搜索；权限有效过滤、Git全局/仓库、网络字段和审计分页有不同谓词。

复用位置／下一步：query_folder_rows和安全搜索串已有共享；专用谓词保留。 验收关注：秘密哨兵、大小写、删除/历史、scope、空查询。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>&lt;anonymous-namespace&gt;::matches_filter</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：181 | CLI列表；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Match</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：51 | 审计；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::read_request_audits</code><br>[L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：63 | 审计；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::network_endpoint_matches</code><br>[L2_1-NetworkView.cpp](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：282 | 网络；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::query_folder_rows</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：34 | 共享查询；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::folder_search_text</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：50 | 共享查询；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::folder::MatchesFilter</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：196 | 主表；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::PopulateTable</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：517 | 主表；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S35 按设备和关系投影主表

**决策：已有统一宿主／保留投影**。共同职责：将领域对象转可读列，保留物理来源。

差异与禁止误合并：权限按事件有效期，Git保留全历史，代理多路由可跨设备；不能同一套current规则。

复用位置／下一步：WorkspaceAdapter已有共用管道，各领域保持投影函数。 验收关注：相同来源多投影、历史、设备空组、删除还原。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::controls::RenderRecordList</code><br>[L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：256 | 公共渲染；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ProjectPermissionFolder</code><br>[L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：62 | 授权视图；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ProjectProxyFolder</code><br>[L4_3_4-ProxyProjection.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：36 | 代理视图；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::ProjectProxyStatus</code><br>[L4_3_4-ProxyProjection.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：89 | 代理视图；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::ProjectGitFolder</code><br>[L4_4_3-GitProjection.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：43 | Git视图；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::PaintModule</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：110 | 独立开发空间列表；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S36 字段定义、派生与合并

**决策：可继续收敛手写字段**。共同职责：按schema/记录确定字段类型、顺序和可编辑性。

差异与禁止误合并：WorkspaceModule/FormField局部手写，通用ProjectFileFields来源契约；强制只读和应用后限制不可被默认值覆盖。

复用位置／下一步：MakeEditableField已供代理与开发空间共享；必填、已应用只读、枚举选项仍由领域设置。 验收关注：必填、隐藏、只读、未知字段、应用后编辑。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::derive_table_fields</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：268 | 记录派生；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::derive_detail_fields</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：300 | 记录派生；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::derive_edit_fields</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：323 | 记录派生；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::MakeEditableField</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：13 | 共享定义；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::WorkspaceFolderViewContract</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：100 | 共享定义；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::MergeWorkspaceField</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：122 | 共享定义；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ProjectFileFields</code><br>[L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：123 | 共享定义；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::IssuanceField</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：62 | 签发表单；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::FormField</code><br>[L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：20 | 授权手写；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::FormFields</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：163 | 开发空间手写；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S37 字段值到控件及控件到JSON

**决策：已有共享／减少重复读取**。共同职责：双向转换并保留JSON类型。

差异与禁止误合并：只读跳过、secret未变保留、无选择与默认第一项必须区分。不要让每个表单独立parse。

复用位置／下一步：ReadContractFieldValue/SetContractFieldValue和EditorDraft为统一转换入口。 验收关注：boolean/number/array、invalid输入、未选项、masked秘密。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::convert_editor_value</code><br>[L2_1-EditorDraft.cpp](../../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp)：7 | 共享转换；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::convert_editor_fields</code><br>[L2_1-EditorDraft.cpp](../../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp)：32 | 共享转换；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::parse_edited_value</code><br>[L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：372 | 原类型解析；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReadDraft</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：309 | 完整草稿；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::CreateContractField</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：39 | 共享控件；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::SetContractFieldValue</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：56 | 共享控件；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ReadContractFieldValue</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：71 | 共享控件；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S38 二级编辑器与分步表单

**决策：已共享／领域回调保留**。共同职责：表单、返回、保存、取消、错误留草稿。

差异与禁止误合并：记录编辑、代理三步和系统配置只是输入规则不同；真实保存和应用不能混成通用Save。

复用位置／下一步：统一ShowFieldDialog；继续删除重复壳代码。 验收关注：取消无写入、返回保留、错误后窗口不关、最终确认。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::StepError</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：334 | 共用表单；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowStep</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：354 | 共用表单；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::ShowFieldDialog</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | 共用表单；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::ShowRecordDialog</code><br>[L4_1_3-RecordDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | 普通记录适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Guided</code><br>[L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：74 | 代理适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::ShowGatewayEditor</code><br>[L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：140 | 代理适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::ShowGatewayEditor</code><br>[L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：206 | 代理适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::EditPreference</code><br>[L4_5_2-UserSettingsPage.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：39 | 偏好；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ShowIsolationSetup</code><br>[L4_6_1-IsolationSetup.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：24 | 隔离计划；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Edit</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：255 | 开发空间；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S39 窗口消息、布局与销毁

**决策：只能提取共通壳**。共同职责：窗口创建、尺寸、颜色、按钮、销毁。

差异与禁止误合并：不同页面内容/生命周期不同；大量Proc相似骨架不代表整个流程可合并。

复用位置／下一步：已共用RunModal/CreateWorkspacePage/theme；重复消息片段按需要抽取。 验收关注：重复打开/关闭、焦点、主题、句柄释放。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code><br>[L2_3-AuditDialog.cpp](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | 审计窗；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code><br>[L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | 授权窗；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code><br>[L4_2_3-RouteRequirementDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | 需求窗；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code><br>[L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | 运行工具；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code><br>[L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | Git工具；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Proc</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 开发空间页；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S40 滚动和子控件布局

**决策：已有底层复用／布局策略保留**。共同职责：计算范围、移动控件、失效重绘。

差异与禁止误合并：FieldDialog固定底栏、UiModal整页滚动、Folder详情子宿主、主窗横纵滚动拥有者不同。不能套同一偏移。

复用位置／下一步：ChildLayout和DPI/测量共用，滚动范围归宿主。 验收关注：反向滚动、旧像素、剪裁、DPI、固定底栏。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutFieldDialog</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：143 | 固定底栏；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ScrollFieldDialog</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：252 | 固定底栏；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::controls::ChildLayout::Place</code><br>[L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：16 | 批量控件；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::controls::ChildLayout::Hide</code><br>[L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：37 | 批量控件；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::controls::ChildLayout::Apply</code><br>[L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：45 | 批量控件；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::controls::LayoutButtons</code><br>[L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：81 | 批量控件；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ScrollChildren</code><br>[L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：18 | 整页；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetHorizontal</code><br>[L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：28 | 整页；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::SetScroll</code><br>[L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：35 | 整页；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::PrimaryPanel</code><br>[L2_3-WorkspaceUi.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：12 | 列表详情布局；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::LayoutPrimaryPanel</code><br>[L2_3-WorkspaceUi.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：17 | 列表详情布局；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::folder::LayoutDetailChildren</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：244 | 详情；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::ScrollDetail</code><br>[L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：302 | 详情；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::LayoutApp</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：136 | 主窗；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ScrollApp</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：200 | 主窗；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::RevealFocus</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：210 | 主窗；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S41 草稿关闭确认与取消

**决策：单一所有者已实现／继续核对调用**。共同职责：未保存更改的保存、放弃、继续编辑。

差异与禁止误合并：模态壳和编辑器不能同时弹确认；只读页没有草稿；外部运行关闭不等于取消保存。

复用位置／下一步：ModalDraftOwner与ResolveWorkspaceDraft；状态由草稿拥有者判断。 验收关注：一次确认、取消不退出、保存失败留窗。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::&lt;anonymous-namespace&gt;::FieldProc</code><br>[L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：428 | 草稿所有者；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ModalStyleProc</code><br>[L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：43 | 壳；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::RunModal</code><br>[L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：144 | 壳；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::ResolveWorkspaceDraft</code><br>[L2_3-WorkspaceUi.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：57 | 共用确认；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::CanLeave</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：321 | 主窗离开；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::CloseManagement</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：452 | 主窗离开；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S42 可读引用选择与稳定身份

**决策：待进一步共享选择器**。共同职责：显示昵称/关系，保存稳定ID。

差异与禁止误合并：依赖来源、歧义、秘密标签、不同业务过滤条件不同；默认第一个不等于用户选择。

复用位置／下一步：FileFieldReferences/ChooseFileReference与option_labels共用。 验收关注：重名昵称、跨文件歧义、删除、不泄漏秘密。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::folder_reference_label</code><br>[L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：27 | 标签；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ResolveReferences</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：126 | 通用关系；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::FileFieldReferences</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：204 | 通用关系；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ChooseFileReference</code><br>[L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：207 | 通用关系；definition | [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ReferenceLabel</code><br>[L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：46 | 权限标签；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::DeviceLabel</code><br>[L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：51 | 权限标签；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Nick</code><br>[L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：28 | 代理可读选择；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::BuildChoices</code><br>[L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：33 | 代理可读选择；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::MatchRoute</code><br>[L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：65 | 代理可读选择；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::FormFields</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：163 | 开发空间选择；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Defaults</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：207 | 开发空间选择；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S43 功能动作路由与适配

**决策：已解耦／待收敛展示分支**。共同职责：从用户命令路由至领域动作。

差异与禁止误合并：菜单ID、领域命令和后台投影不同；适配器不能偷偷带上另一个领域权限。

复用位置／下一步：AppActions和WorkspaceAdapter，L5装配。 验收关注：当前页面上下文、取消、重复设置、错误返回。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::FeatureForCommand</code><br>[L2_3-AppActions.cpp](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：36 | 动作定义；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::CreateAppActions</code><br>[L2_3-AppActions.cpp](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：40 | 动作定义；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::ForwardAppAction</code><br>[L2_3-AppActions.cpp](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：47 | 动作定义；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::ui::folder::DispatchWorkspaceEdit</code><br>[L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：61 | 共享控制器；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::CommandAdd</code><br>[L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：74 | 共享控制器；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::folder::CommandEdit</code><br>[L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：90 | 共享控制器；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::PermissionWorkspaceAdapter</code><br>[L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：18 | 权限；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::ProxyWorkspaceAdapter</code><br>[L4_3_4-ProxyProjection.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：16 | 代理；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::GitWorkspaceAdapter</code><br>[L4_4_3-GitProjection.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：16 | Git；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::AdapterFor</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：75 | 装配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::AdapterFor</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：81 | 装配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool</code><br>[L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：351 | 装配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S44 默认值和工作区首次创建

**决策：部分可复用／保留来源优先级**。共同职责：生成合理草稿并保护已存在配置。

差异与禁止误合并：个人偏好默认、首次向导完成状态、开发空间引用和代理默认不是同一schema；不能用默认覆盖旧值。

复用位置／下一步：契约默认与现有生成入口，进一步减少手写默认字段。 验收关注：缺失、旧值、损坏、跳过/未完成、多个候选。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::LoadUserConfig</code><br>[L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：34 | 偏好来源；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::DefaultUserConfigPath</code><br>[L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：57 | 偏好来源；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Defaults</code><br>[L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：207 | 开发空间草稿；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ExistingResult</code><br>[L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：74 | 首次状态；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::OnboardingNeedsGuide</code><br>[L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：120 | 首次状态；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::SaveOnboardingState</code><br>[L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：133 | 首次状态；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::CanCreateCredentialFolder</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：26 | 预检；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::CanCreateWorkspace</code><br>[L5-WorkspaceSeed.cpp](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：44 | 预检；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

### S45 错误对象、固定代码与用户反馈

**决策：保留协议对象／可共用格式化**。共同职责：失败变成固定code或用户消息。

差异与禁止误合并：Broker wire错误、grant写入错误、运行unknown与GUI文案不同；不把内部异常/secret回传。

复用位置／下一步：共用Result原则，协议各自编码。 验收关注：异常类型、未知code、输入秘密不回显。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::WorkspaceFeedback</code><br>[L2_3-WorkspaceUi.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：55 | UI反馈；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Failure</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：81 | 写事件；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::FromStoreError</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：92 | 写事件；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::Failure</code><br>[L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：59 | 认证错误；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::broker_denial</code><br>[L4_3_2-BrokerProtocol.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h)：9 | Broker协议；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::broker_success</code><br>[L4_3_2-BrokerProtocol.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h)：25 | Broker协议；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::failure</code><br>[L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：15 | 账号错误；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Failure</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：11 | 运行错误；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>&lt;anonymous-namespace&gt;::ErrorCode</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：31 | 宿主协议；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>&lt;anonymous-namespace&gt;::Result</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：115 | 宿主协议；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S46 签发／续期／撤销的确认后重验

**决策：已有用例共享／页面仅适配**。共同职责：预览候选、确认、重读、再校验、最终写入。

差异与禁止误合并：AI范围、人工身份和续期撤销不同；执行不应复用展示时缓存allow。

复用位置／下一步：issue_reviewed_permission/issue_human_permission；GUI不直接再造写入链。 验收关注：确认期间修订变化、取消、尾事件冲突。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::revalidate_ai_permission</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：49 | 共享用例；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::issue_reviewed_permission</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：65 | 共享用例；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::issue_human_permission</code><br>[L4_2_2-GrantUseCase.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：73 | 共享用例；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::WriteGrantEvent</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262 | 最终写入；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::issue_grant</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：351 | 最终写入；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::revoke_grant</code><br>[L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：370 | 最终写入；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::RenewalPlan</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：140 | 界面适配；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::IssueGrant</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：367 | 界面适配；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::HumanGrant</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：428 | 界面适配；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::RevokeGrant</code><br>[L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：518 | 界面适配；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |

### S47 Git预览／应用／移除

**决策：已有共享／保留显式外部动作**。共同职责：计划、用户确认、冲突检查、执行及反馈。

差异与禁止误合并：保存配置不写Git；移除不能强制依赖已删除的秘密；权限与代理没有同一副作用。

复用位置／下一步：GitUseCase作为UI/CLI共同入口。 验收关注：取消、已有不同helper、全局/仓库、移除无秘密。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>&lt;anonymous-namespace&gt;::command_folder_git_config</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：946 | CLI适配；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::install_git_helper</code><br>[L4_4_1-GitUseCase.cpp](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：6 | 共享用例；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::remove_git_helper</code><br>[L4_4_1-GitUseCase.cpp](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：22 | 共享用例；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::BuildGitHelperPlan</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：213 | 平台执行；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ApplyGitHelper</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：300 | 平台执行；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::RemoveGitHelper</code><br>[L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：344 | 平台执行；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::ShowPlan</code><br>[L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：41 | UI适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Dependencies</code><br>[L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：52 | UI适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Install</code><br>[L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：69 | UI适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Uninstall</code><br>[L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：79 | UI适配；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) |

### S48 受管账号资料与原生访问

**决策：共享账号源／平台边界保留**。共同职责：从同一资料找到设备、AI、账号，读取或保存所需凭据。

差异与禁止误合并：元数据定位、明文读取、系统登录是不同授权动作；不得因资料存在自动创建/登录。

复用位置／下一步：DesktopAccount是统一资料入口，脚本和宿主调用固定CLI。 验收关注：关系冲突、只读元数据、秘密stdin、缺记录。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>&lt;anonymous-namespace&gt;::command_desktop_account</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：526 | CLI路由；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>&lt;anonymous-namespace&gt;::command_desktop_reference_prepare</code><br>[L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：555 | CLI路由；definition | [USER](../../../docs/design/engineering/../../manuals/CRED-USER-MANUAL.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::mappings</code><br>[L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：18 | 资料源；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::&lt;anonymous-namespace&gt;::resolve</code><br>[L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：51 | 资料源；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::desktop_account</code><br>[L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：126 | 资料源；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>cred::prepare_desktop_references</code><br>[L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：141 | 资料源；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [DATA](../../../docs/design/engineering/../data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| <code>Invoke-DesktopAccount</code><br>[L4_6_2-DesktopRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：19 | CLI适配；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Invoke-DesktopReferencePrepare</code><br>[L4_6_2-DesktopRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：32 | CLI适配；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Invoke-ManagedWorkspaceNative</code><br>[L4_6_3-ManagedWorkspace.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：13 | 宿主适配；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |
| <code>Start-ManagedWorkspaceAccount</code><br>[L4_6_3-ManagedWorkspace.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：30 | 宿主适配；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S49 环境变量暂存、子进程和恢复

**决策：子进程环境已共享／启动身份保留**。共同职责：继承并覆盖私有Unicode环境块，保留父环境。

差异与禁止误合并：Broker Git临时环境与独立账号宿主的编辑器环境不能共用身份；环境恢复必须异常安全。

复用位置／下一步：ChildEnvironment供Broker和独立宿主使用；不合并身份、权限或进程终止策略。 验收关注：创建失败、抛异常、原变量不存在、Unicode。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ChildEnvironment::ChildEnvironment</code><br>[L2_2-ChildEnvironment.h](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：29 | 私有子进程环境，不修改父环境；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ChildEnvironment::~ChildEnvironment</code><br>[L2_2-ChildEnvironment.h](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：37 | 私有子进程环境，不修改父环境；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ChildEnvironment::ChildEnvironment</code><br>[L2_2-ChildEnvironment.h](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：38 | 私有子进程环境，不修改父环境；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ChildEnvironment::ChildEnvironment</code><br>[L2_2-ChildEnvironment.h](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：40 | 私有子进程环境，不修改父环境；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ChildEnvironment::Set</code><br>[L2_2-ChildEnvironment.h](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：42 | 私有子进程环境，不修改父环境；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::ChildEnvironment::Erase</code><br>[L2_2-ChildEnvironment.h](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：46 | 私有子进程环境，不修改父环境；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::get_env_utf8</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：45 | 平台适配；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::run_command_capture</code><br>[L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：211 | 平台适配；definition | [OWN](../../../docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) / [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>cred::&lt;anonymous-namespace&gt;::RunGitLsRemote</code><br>[L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：214 | Broker Git；definition | [API](../../../docs/design/engineering/../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) |
| <code>&lt;anonymous-namespace&gt;::StartWindow</code><br>[L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：206 | 账号宿主；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) |

### S50 生命周期资源清理

**决策：保留所有权／待轻量RAII**。共同职责：退出/失败释放句柄、字体、托盘、提示对象。

差异与禁止误合并：有的释放观察，有的必须终止自己启动的控制脚本；不可通过统一析构误杀运行应用。

复用位置／下一步：只提取无业务副作用的资源owner，生命周期决策留领域。 验收关注：重复关闭、部分初始化、异步未完成、借用资源。

| 具体函数／位置 | 本组角色 | 契约／规范 |
|---|---|---|
| <code>cred::ui::ReadWorkers::~ReadWorkers</code><br>[L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：48 | 邮箱worker；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::ReadTask::~ReadTask</code><br>[L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：66 | 邮箱worker；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::~Resources</code><br>[L2_3-UiTheme.cpp](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：29 | GDI；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::PermissionTooltips::~PermissionTooltips</code><br>[L4_2_3-PermissionHelp.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：87 | 提示；definition | [PERM](../../../docs/design/engineering/../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::GatewayController::~GatewayController</code><br>[L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：45 | 控制脚本；definition | [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |
| <code>cred::ui::AiAccessTray::~AiAccessTray</code><br>[L4_3_4-AiAccessTray.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：16 | 托盘；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [PXY](../../../docs/design/engineering/../../manuals/CRED-JSONL-PROXY-GIT.md) / [NEW](../../../docs/design/engineering/../ui/CRED-BEGINNER-CREATION-PREVIEW.md) |
| <code>cred::ui::WorkspaceController::~WorkspaceController</code><br>[L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：30 | 观察句柄；definition | [DESK](../../../docs/design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) / [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) |
| <code>cred::ui::&lt;anonymous-namespace&gt;::Fonts::~Fonts</code><br>[L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：31 | 首页字体；definition | [UI](../../../docs/design/engineering/../ui/CRED-JSONL-WORKSPACE-DESIGN.md) / [OPT](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) |

## 3. 结构检索候选（尚未逐对语义审阅）

以下列表用于补漏，不计入上述职责组的人工判断。匿名块与外层函数可能结构相近但副作用不同，不能按分数自动合并。

| 函数A | 函数B | 结构分数 | 共同调用／名称词 |
|---|---|---:|---|
| [cred::ui::&lt;anonymous-namespace&gt;::Contains](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：52 | [cred::&lt;anonymous-namespace&gt;::Contains](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：44 | 1.0000 | contains |
| [cred::ui::WorkspaceActionFor](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：120 | [cred::ui::WorkspaceFieldFor](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：99 | 0.9808 | runtime_error, for, workspace |
| [cred::find_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：591 | [cred::&lt;anonymous-namespace&gt;::FindGrant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：178 | 0.9608 | find |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：55 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：59 | 0.9593 | SameConfig, &lt;lambda&gt; |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：89 | 0.9545 | MessageBoxW, Text, c_str, &lt;lambda&gt; |
| [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | 0.9385 | any_of, field |
| [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | 0.9385 | any_of, field |
| [cred::ui::&lt;anonymous-namespace&gt;::BindingIndexForId](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：151 | [cred::ui::&lt;anonymous-namespace&gt;::CandidateIndexForBinding](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：156 | 0.9362 | static_cast&lt;int&gt;, binding, for, index |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：25 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：26 | 0.9355 | MulDiv, &lt;lambda&gt; |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：73 | 0.9213 | MessageBoxW, Text, c_str, &lt;lambda&gt; |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：73 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：89 | 0.9213 | MessageBoxW, Text, c_str, &lt;lambda&gt; |
| [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | 0.9194 | any_of |
| [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | 0.9194 | any_of |
| [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | 0.9091 | any_of |
| [cred::ui::CreateContractActions](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：30 | [cred::ui::CreateContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：97 | 0.8951 | contract, create |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：550 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：927 | 0.8919 | &lt;lambda&gt; |
| [cred::&lt;anonymous-namespace&gt;::ValidId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | 0.8824 | isalnum |
| [cred::&lt;anonymous-namespace&gt;::IsToken](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：27 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | 0.8741 | isalnum |
| [cred::json_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：32 | [cred::json_true](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：37 | 0.8553 | is_object, json |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：55 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：63 | 0.8475 | SameConfig, &lt;lambda&gt; |
| [cred::&lt;anonymous-namespace&gt;::ValidPlacementId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | 0.8409 | isalnum |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：59 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：63 | 0.8376 | SameConfig, &lt;lambda&gt; |
| [cred::ui::FeatureForPage](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：32 | [cred::ui::FeatureForCommand](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：36 | 0.8354 | AppFeatures, feature, for |
| [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | 0.8228 | isalnum |
| [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：19 | [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：47 | 0.8224 | action, has |
| [cred::&lt;anonymous-namespace&gt;::KnownKind](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：122 | [cred::&lt;anonymous-namespace&gt;::KnownCategory](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：129 | 0.8154 | known |
| [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | 0.8092 | field |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：400 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：492 | 0.7957 | &lt;lambda&gt; |
| [cred::ShutdownLog](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：159 | [cred::LogEnabled](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：166 | 0.7941 | log |
| [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | 0.7939 | field |
| [cred::&lt;anonymous-namespace&gt;::ValidId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | 0.7927 | isalnum, valid |
| [cred::read_audit_directory](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：139 | [cred::read_machine_alias](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：77 | 0.7818 | back, getline, pop_back, trim_text, read |

## 4. 后续顺序与维护

S02严格布尔读取及首批字段初始化已共享，实际状态见替换设计与实施回执。后续优先核对S11有限文件读取、S13唯一定位、S36其余字段定义和S42引用选择；修改前逐个确认类型、缺省、错误和调用者。S18/19/26/27/31/33涉及并发、授权及生命周期，不因结构分数高直接合并。

规则文件逐项指定文件与函数；删除／改名会使生成失败。输出记录源码指纹、调用者候选、规范、角色及未分组名单。执行CTest或只读检查时会拒绝源码／规则漂移后的旧报告，但自动重生成仍不等于人工审阅通过。

复现：先运行逐函数生成器，再运行`python scripts/dev/generate-function-similarity.py`；`--check`只读比较。检索是补漏工具，未分组函数和低于阈值的不同写法仍需后续审阅。没有全部语义相似函数已经找齐的保证。
