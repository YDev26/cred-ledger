# docs/guide 导航

> 文件版号：v2 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划及当前逐文件审阅安排。

离线表达层：Markdown 来源经 scripts/dev/generate-guide.mjs 编排，index.html 与 manifest.json 为派生物。教学解释、架构定义和当前状态分别归原正文维护；自动产品清单不记录人工结论。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [learning.md](learning.md) | 文档批量清单、分层进度、代码和资源基本认可记录、集中修复结果、剩余边界与钥匙齿形后续优化；独立仓库从共同确认的快照建立 |
| [sources.json](sources.json) | 来源顺序、标题与默认折叠状态；不复制正文 |
| [function-index.html](function-index.html) | 可搜索的逐函数定义／声明／匿名回调、规范与调用候选；不是人工批准 |
| [function-index.json](function-index.json) | 完整语法索引、文件及提取器摘要、解析状态与相同函数体候选 |
| [function-similarity.html](function-similarity.html) | 可搜索职责对照、结构候选与全部未分组函数；搜索覆盖分页外记录 |
| [function-similarity.json](function-similarity.json) | 职责组具体成员、分层覆盖、源码指纹及完整未分组名单 |
| [reuse-candidates.json](reuse-candidates.json) | 全定义逐对粗筛候选、证据通道、每函数命中／零命中记录 |
| [reuse-review-baseline.json](reuse-review-baseline.json) | 首次专项审阅的冻结候选、位置和源码摘要；实现变化不重写历史结论 |
| [reuse-analysis-baseline.json](reuse-analysis-baseline.json) | R01实施前全量／深审的输入快照、源码摘要和历史行界；当前变化须有已验证实施记录 |
| [reuse-complete-assignment.json](reuse-complete-assignment.json) | R01前全量候选及零命中函数的唯一分工和输入指纹 |
| [reuse-complete-review.json](reuse-complete-review.json) | R01前候选逐对初审、零命中职责初审、设计方向和明确未决项 |
| [reuse-deep-assignment.json](reuse-deep-assignment.json) | 282条初审未决项的唯一深审分工与输入摘要 |
| [reuse-deep-review.json](reuse-deep-review.json) | 逐项深审结果、分支矩阵、设计选择与具体余证据 |

| [index.html](index.html) | 从 Markdown 生成的教学页，含按真实分支归组的完整产品文件清单及来源内目录 |
| [manifest.json](manifest.json) | v2：保留来源／代码／JSONL摘要，增加包含二进制资源的产品 reviewFiles 与 reviewSnapshot；文本摘要按 LF 归一化、二进制按字节，未计入人工结论 |
