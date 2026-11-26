# CredLedger UI Demo（给 GPT/设计师）

> 示例数据：`examples/creds-demo/`
> **全部虚构，不含真实凭证。** 见 demo 内 `README.md`。
> 用途：GUI/UI 设计评审、截图、交互原型；不要用于生产。

## 1. 怎么打开

```powershell
.\build\vs\bin\Debug\CredLedger.exe
```

选择：

```text
examples\creds-demo
```

当前示例按使用区、账号大类、服务、身份和关系组织，共13份编号JSONL。L0为独立/共享凭证与服务密钥两份文件；账号专用密码直接保存在账号记录。账号大类为通信、娱乐、生活服务、生产力、基础设施，具体文件和引用规则见[示例说明](../../examples/creds-demo/README.md)。不据此推断仓外真实目录的结构。

## 2. 示例内容

17个账号覆盖邮箱、社交、社区、游戏、视频、音乐、购物、金融登录、旅行、办公、教育、AI工具、开发平台、云和设备登录。密码统一由credential_id关联；不重复在账号里保存主密码。设备为Host-1、Laptop-1、CloudServer-1、GameConsole-1、EdgeDevice-1。保留两份AI身份、四份placement和两份执行绑定；没有新增授权事件。

域名使用example.com子域，IP使用TEST-NET，秘密使用DEMO，keys/demo_id内容为DEMO-ONLY。服务目录不含秘密。

## 3. 当前 UI 能力

- 侧栏文件导航、概览统计卡片、表格/详情/搜索
- 新增/编辑主操作，其余功能位于更多菜单；宽窗口右侧详情、窄窗口上下分栏
- 新增/编辑/删除/恢复/历史/原始文本/重载
- secret 掩码、显示/复制、剪贴板倒计时
- placements tab
- AI 身份/AI 绑定 tab
- 设备 `网络(Network)` 对话框：
  - endpoint 列表
  - 逐项复制 / 复制全部
  - 点击跳转未实现

## 4. 后续 UI 改进方向

已实现的视觉与布局调整见 [CRED-UI-DESIGN.md](../design/ui/CRED-UI-DESIGN.md)。

- 凭证表格字段仍多，可继续优化列选择与视图偏好。
- `network` 在详情里仍是 JSON；只有对话框能分项看。
- 普通字段没有通用复制按钮。
- AI 身份/AI 绑定只是通用表格，没有“AI × 机器”矩阵。
- placements 只有原始 tab，没有“某凭证在哪台机可用”的汇总。
- audit 没有查看界面。
- 时间已按运行机器本地时区显示并标 `(UTC±HH:MM)`；Raw 仍显示 UTC。
- 没有主 endpoint 列、没有 URL 点击跳转。
- 没有批量操作/列排序/列宽持久化。

## 5. 希望 GPT 输出什么

请给出可落地的 Win32/Common Controls 设计建议：

1. 信息架构：
   - 顶部动作区怎么减负；
   - 表格主列/次列；
   - 详情分层（概览、账号、网络、AI、历史）。
2. 复制/跳转：
   - 普通字段复制；
   - URL 打开；
   - IP/域名复制；
   - 不泄露 secret。
3. 多机/AI：
   - AI × 机器矩阵；
   - placement 汇总；
   - 冲突/过期/缺失提示。
4. 视觉：
   - 字号/间距/分组；
   - 窄窗口；
   - 可访问性。
5. 不要：
   - 不要建议引入需要管理员权限的框架；
   - 不要建议把 live secret 放进 demo；
   - 不要要求改 JSONL 数据格式才能做 UI。

## 6. 文件

```text
examples/creds-demo/
  folder-contract.jsonl
  Game.jsonl
  services.jsonl
  apps.jsonl
  identities.jsonl
  ai-identities.jsonl
  ai-bindings.jsonl
  grants.jsonl
  devices.jsonl
  credentials.jsonl
  placements.jsonl
  keys/demo_id
  README.md
```

生成：

```powershell
node scripts/dev/make-demo-creds.mjs
```

脚本复制权威示例到build/demo-creds；可用--out指定新目录，不覆盖既有文件，不读取live。
