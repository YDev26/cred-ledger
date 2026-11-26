# scripts/dev 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

图标、demo、hook 与离线页生成辅助。生成页来源保持在 Markdown；--check 只检查漂移。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [source-metrics.mjs](source-metrics.mjs) | 只读规模盘点；product_budget 含全部自有产品（含 UI/adapters/host/legacy、inc/rc），排除第三方/测试/工具/构建；--features 按功能唯一归属，--all-owned 另列测试/工具等、不计入一万行预算 |
| [generate-app-icon.py](generate-app-icon.py) | 用 Pillow 从透明盾牌几何生成程序多尺寸 ICO；不绘制深色外框 |
| [generate-guide.mjs](generate-guide.mjs) | generate-guide.mjs |
| [generate-function-inventory.py](generate-function-inventory.py) | Tree-sitter逐函数提取、规范映射及离线索引，--check只读核对漂移 |
| [generate-function-similarity.py](generate-function-similarity.py) | 职责组解析、分层覆盖、结构候选和完整未分组名单；--check只读检查漂移 |
| [function-similarity.json](function-similarity.json) | 逐组指定具体函数、公共职责、差异、复用位置和验收关注 |
| [generate-reuse-candidates.py](generate-reuse-candidates.py) | 全定义两两粗筛、全量候选和零命中记录；无top3截断 |
| [generate-reuse-review.py](generate-reuse-review.py) | 从独立专项JSON汇总核对、交叉意见及未实施替换设计 |
| [generate-complete-reuse-review.py](generate-complete-reuse-review.py) | 校验全部候选/零命中分工和逐项记录，汇总初审、明确未决与跨模块设计方向 |
| [generate-reuse-deep-review.py](generate-reuse-deep-review.py) | 将初审未决ID与具体分支/错误/所有权矩阵对应，保留设计问题和实际验证缺口 |
| [generate-reuse-execution-spec.py](generate-reuse-execution-spec.py) | 校验五组定稿接口、源码摘要与阶段依赖并生成实施规格 |
| [reuse_snapshot.py](reuse_snapshot.py) | Python审阅基线读取与已验证源码迁移校验，不重写历史结论 |
| [reuse-snapshot.mjs](reuse-snapshot.mjs) | Node检查共用的审阅基线、摘要及实施证据校验 |
| [function-inventory.ps1](function-inventory.ps1) | 原生PowerShell AST解析适配，不执行被解析脚本；提取静态嵌入C# |
| [function-inventory-requirements.txt](function-inventory-requirements.txt) | 安装到build目录的固定解析器依赖，不进入产品 |
| [git-hooks/](git-hooks/INDEX_3.md) | 预提交凭证检测实现；安装状态未改。输出仅规则与位置，vendor 排除兼容新旧布局。 |
| [guide-template.html](guide-template.html) | guide-template.html |
| [install-git-hooks.bat](install-git-hooks.bat) | install-git-hooks.bat |
| [make-demo-creds.mjs](make-demo-creds.mjs) | make-demo-creds.mjs |
| [open-guide.bat](open-guide.bat) | open-guide.bat |
| [generate-proxy-icon.cjs](generate-proxy-icon.cjs) | OPT-02：合成验证／可复现资源 |
