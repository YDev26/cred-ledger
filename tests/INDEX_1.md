# tests 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

测试地图：保留既有 CTest 名称与期望。运行 cmake/ctest presets；Node 回环测试使用临时虚构凭证夹，C++ 要求 Windows/MSVC。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [core/](core/INDEX_2.md) | 模型、编辑、授权、写入、审计、foundation；含临时文件 I/O，不等同纯函数。 |
| [fixtures/](fixtures/INDEX_2.md) | 假 Git、回环 transport、虚构 ledger 和共享安全用例；不能用于 live。 |
| [integration/](integration/INDEX_2.md) | CLI、Git/SSH、broker、Node gateway/adapter 与 PowerShell 合成协作；临时数据和回环网络。 |
| [legacy/](legacy/INDEX_2.md) | 旧产品专项已删除；仍适用的 JSONL 用例迁入 core。 |
| [ui/](ui/INDEX_2.md) | 隐藏窗口、DPI、locale、状态、焦点与交互回归；不代替真实桌面/多屏验收。 |

本机可能存在 __pycache__ 字节码缓存；检查器单独报告，克隆无需复制，未删除现有缓存。
