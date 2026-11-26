# tests/ui 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

隐藏窗口、DPI、locale、状态、焦点与交互回归；不代替真实桌面/多屏验收。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [cred_ui_tests.cpp](cred_ui_tests.cpp) | 分离布局与 --feature-suite 功能回归；保留原断言，分别受90秒截止约束 |
| [p2_ui_tests.cpp](p2_ui_tests.cpp) | p2_ui_tests.cpp |
| [round23_tests.cpp](round23_tests.cpp) | round23_tests.cpp |
| [round29_tests.cpp](round29_tests.cpp) | round29_tests.cpp |
| [round31_ui_tests.cpp](round31_ui_tests.cpp) | round31_ui_tests.cpp |
| [ui_dpi_tests.cpp](ui_dpi_tests.cpp) | ui_dpi_tests.cpp |
| [ui_dpi_tests.h](ui_dpi_tests.h) | ui_dpi_tests.h |
| [ui_support_tests.cpp](ui_support_tests.cpp) | ui_support_tests.cpp |
| [UiTestWait.h](UiTestWait.h) | UiTestWait.h |
| [opt02_ui_tests.cpp](opt02_ui_tests.cpp) | OPT-02：合成验证／可复现资源 |
| [UiTestFind.h](UiTestFind.h) | OPT-02：合成验证／可复现资源 |

OPT-02 R4/R5：UiTestFind 仅匹配已显示目标；ui_dpi_tests 记录失败阶段与消息次序，并确定性驱动 WM_CREATE 重入。opt02_ui_tests 验证状态导航、历史/草稿、权限夹隔离/刷新、二级编辑、双语布局及可访问名称；CRED_UI_PREVIEW_DIR 可选输出离屏 BMP。真实桌面另验，见[回执](../../docs/log/OPT-02-EXECUTION-RECEIPT.md)。

双语追加：两种旧环境均验证同屏中英文；测试标题使用共享词汇表匹配。cred_ui_tests 具有仅测试使用的 --abort-probe，预期 exit=134，确认异常不会阻塞于运行库弹窗。原焦点间歇失败及官方验收失败仍见同一回执，不因诊断运行通过关闭。

| [WorkspaceTestHost.h](WorkspaceTestHost.h) | R67：配置工作区 |
| [workspace_contract_tests.cpp](workspace_contract_tests.cpp) | R67：配置工作区 |

| [workspace_repaint_tests.cpp](workspace_repaint_tests.cpp) | 正常 WM_PAINT 后 BitBlt 多帧与失效参考帧比较；首页专项包含固定半屏宽度的纵向伸缩／滚动残影回归，原R8设置重绘工具保留；不代替真实桌面验收 |

R8 workspace contract 增加二级 root/模态、返回历史保护、偏好保存/取消/无效/外部冲突/锁定失败、Git 会话保存/取消、五页几何及滚动帧检查；两个旧语言环境均输出同屏双语预览。

快速开发：cred_ui_locale_tests 保留原测试名，改为 --bilingual-smoke（ui-smoke 标签），单进程核对同屏中英文目录、入口、Back、权限和设置；不跑尺寸/DPI 矩阵。原 --locale-en 及完整 UI/矩阵保留为手动回归。日常命令：ctest --preset debug -L ui-smoke --output-on-failure。

OPT-04 聚焦入口：cred_ui_tests --pipeline-runtime 运行原状态/工作槽/晚到邮箱/托盘用例；cred_workspace_contract_tests --pipelines 运行真实编辑器/偏好/切夹/取消与失败留稿，跳过尺寸/DPI/重绘矩阵。CTest 名为 cred_proxy_runtime_tests / cred_editor_pipeline_tests；原完整入口保留。

权限表单复用专项：cred_ui_tests --permission-forms examples/creds-demo 复用既有 scope/模型/Human/签发/撤销/CAS 用例；--jsonl-editors 同夹具只验证记录/API 编辑，不默认跑 DPI 矩阵。

窗口状态与平移专项：cred_workspace_contract_tests --window-presentation 验证最大化保持、隐藏／最小化恢复及纯平移不预擦除内容；--folder-scroll 保留原有像素、边界、控件与草稿回归。新增CTest入口为cred_window_presentation_tests。

完整UI原单进程在当前Debug合成诊断用时104秒，超出原90秒预算；现将功能块分到 `cred_ui_feature_tests`（`--feature-suite`），`cred_ui_tests` 保留集合、详情、网络/密钥编辑和响应布局。两项都要运行；单独一项通过不等于原完整范围通过。共享初始化重复，但功能和布局断言不删除。
