# 网络端点 UI 完成记录与后续方向

> 路径：`docs/design/ui/CRED-UI-NETWORK-BACKLOG.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-UI-NETWORK-BACKLOG.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 核对：2026-11-15；初始实现基线 `93e9582`。本页记录 UI 现状与后续方向。操作步骤见 [用户手册](../../manuals/CRED-USER-MANUAL.md#10-网络端点)。

## 1. 已实现

- `CredNetworkView` 从 `network.endpoints[]` 解析端点，派生 VALUE。
- 选中未删除且有网络信息的记录，通过 `更多 → 网络(Network)` 或详情的 `网络(View)` 打开独立窗口；只有 hostname/domains 的记录也能打开。
- 列表显示 KIND / LABEL / VALUE / SCOPE / EXPOSURE / SOURCE / OBSERVED AT。
- Copy 复制选中端点的派生 VALUE；Copy All 按行复制当前筛选结果的 VALUE。
- 选中有效 HTTP(S) URL 时可用 `打开 URL`，交给系统默认浏览器；其他协议和无效 URL 不会执行。
- 普通网络信息复制不走秘密确认 / 倒计时 / gui_reveal 审计。
- 主表格的 `network` 列显示 `主端点(Endpoint)` 摘要；详情显示相同摘要并提供结构化窗口入口。
- 主摘要优先顺序：URL → IP/address → domain → host:port/service；同类取记录中第一项，无 endpoint 时回退 hostname → domains 第一项；无值留空。
- 网络窗口支持 address / host / domain / url / port / service / label / source / observed_at 的专用匹配和 kind 筛选；匹配忽略大小写，字段与类型条件同时生效。
- 选中端点显示缩进 JSON 详情，可展开/收起；展示网络 schema 字段，不展示未知嵌套对象或 secret/auth_key。
- 顶层 hostname、domains 分开展示并有 Copy 按钮；domains 按行复制，不伪造 endpoint 行。
- 展示顶层和端点 source / observed_at；端点未定义时继承顶层来源/观测时间，列表时间按本机时区显示并带偏移；详情保留原值。窗口明确标注记录值并非实时探测。
- 详情面板的每个普通字段都有 Copy，复制原值（对象/数组为 JSON、时间为存储值）；秘密字段仍走原有确认、倒计时与审计。
- 主页面普通搜索仍匹配非秘密字段的序列化文本；网络窗口提供独立的结构化筛选。

代码：`CredLedger/src/cred/CredNetworkView.*`、`CredLedger/src/CredFolderDialogs.cpp`、`CredLedger/src/CredFolderUi.cpp`；回归：`tests/cred_network_view_tests.cpp`。

## 2. 已完成：本轮五项

1. 主表格 endpoint 摘要列及明确优先顺序。
2. network 子字段结构化展示、详情折叠和字段/kind 筛选。
3. 顶层 hostname/domains 单独展示与复制。
4. source / observed_at 展示与继承。
5. 普通字段统一 Copy 入口。

验证：MSVC Debug 构建；`cred_network_view_tests` 覆盖优先顺序、来源继承、专用字段匹配、Unicode、未知秘密字段不进入详情；`cred_ui_tests` 覆盖筛选映射、空结果动作禁用、折叠、摘要列、普通 Copy 控件及只有顶层信息的窗口。全部使用虚构数据。

## 3. ROUND-29 资源动作（已实现）

- 详情与更多菜单提供“官网 / SSH host 动作”。HTTP(S) 只使用显式 `url` 和 `network.endpoints[].url`；SSH 只使用 `kind=service`、`service=ssh` 的显式 `host`，复制 host，不执行 SSH。端口 22、顶层 hostname、domain、IP 或 ssh URL 均不用于推导 SSH host。多资源先选择，尊重契约 secret/hidden 字段。

## 4. 实现约束

不新增独立 endpoint 文件，不硬编码 Game / device / app 字段，不把网络地址当实体主键。保留秘密字段掩码与审计路径；普通 endpoint 复制不误记为秘密操作。所有新增能力按 demo 和模型测试验证，不以历史 live 端点数量作通用断言。

相关：[网络模型](../data/CRED-NETWORK-MODEL.md) · [UI 设计](CRED-UI-DESIGN.md) · [开发说明书](../../manuals/CRED-DEV-MANUAL.md) · [最新交接](../../log/history/CRED-HANDOFF-2026-11-14.md)
