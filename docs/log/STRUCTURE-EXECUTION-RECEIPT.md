# 结构优化执行回执

## 2026-11-26 早期测试候选9与公开整理

用户已自行调整英文README；本轮保留其职责表述和删除的提交限制段，仅将安装段的旧包说明更新为当前本地测试包版本。按请求由三个子代理处理公开隐私、许可／版本与UI超时，主代理整合、构建和验收。原开发仓库与原始历史保留，候选不含开发Git历史；未提交、推送或发布。

公开叙述中的个人路径、内网及个人云端地址、设备名称、邮箱已替换为示例。发生修改的历史资料标明公开导出版，不改变历史PASS／FAIL的含义；原文和替换映射留在仓外，不随公开仓库分发。旧辅助脚本不再预填个人服务端、凭证名称、用户路径，实际参数由调用者给出。合成验收使用 `-SkipLive`；真实验收必须显式提供目录与仓外用例。已有默认authority／issuer和迁移旧ID属于运行兼容数据，未凭文档整理擅自改写。四个测试文件的真实旧服务器地址改为同类合成CGNAT地址，URL／授权断言保留且对应测试通过。

图像检查发现凭证截图顶部含本机源码目录。已遮去该区域并写明“Demo workspace (local path redacted)”，对应GIF帧同步处理，图像来源说明登记该处理。未用图片编辑伪造产品功能或运行状态。原图留在仓外。

版本由 `scripts/build/version.json` 唯一管理：显示版本 `0.0.0-dev.20261126.9`、Windows数值版本 `0.0.0.9`。CLI、三个EXE资源、CPack、Inno与 `release-info.json` 一致；打包包装拒绝版本不符或缺少许可的载荷。增加nlohmann 3.12.0完整MIT、WIL原厂许可／第三方通知、实际npm依赖说明；Node 24.16.0及其同分发完整许可随包。上游vendor原始文件未改。

### 验证与环境边界

- 全部Release目标从候选源码构建成功。14项核心／Broker／Node定向测试、4项URL夹具测试、3项UI测试均通过。
- 原UI合并进程完整跑完耗时104.03秒，超过90秒限制。保留原布局测试名并另加 `cred_ui_feature_tests`，共同覆盖原断言，各自仍限90秒并串行使用桌面／剪贴板。Release布局11.46秒、功能23.74秒、双语冒烟0.52秒。
- 60项CTest分适用环境验证：普通上下文运行59项，其中56项通过；3项因继承的模块路径缺失而找不到Windows PowerShell命令，恢复系统模块路径后全部通过。独立网关生命周期在沙箱中能监听但无法读取TCP归属，申请所需元数据权限后20个生命周期断言通过。不得将这些结果写成单次完整运行60/60。
- 高权限上下文的完整运行曾出现原生窗口恢复差异；同一窗口显示用例在正常上下文通过。试过但无证据支持的产品改动和DWM修改已撤回，仅保留有界稳定状态检查。该环境限制仍记录，不通过删断言或放宽超时掩盖。
- `acceptance.ps1 -SkipBuild -SkipLive -SkipCTest` 的Broker拒绝／撤销／审计、演示计划／目录校验／列表及GUI启动通过；CTest明确标为另行执行的SKIP，不借此声称全量测试通过。
- 载荷160文件；ZIP每项SHA-256与载荷逐一相同。三个EXE、CLI和安装器版本核对一致；项目／依赖许可、Node与SOCKS嵌套运行文件完整，离线模块加载通过。未执行安装器；签名状态为NotSigned。

安装EXE、便携ZIP与SHA256SUMS作为本地早期测试附件交付。账号、ACL、provider与安装升级卸载不是本轮合成验证的结论，继续按需要实机验证。外部逐文件摘要、原始日志、失败调查和公开整理记录一起保留供本人审阅。

> 公开导出版：历史记录中的机器地址、用户路径和个人标识已替换为示例；历史验证结论仍仅对应当时执行。未替换的原始记录保留在仓外存档。

## 2026-11-26 英文README与提交说明更正

用户明确已有EXE只是尚不稳定，辅助与提交限制声明应放入英文README，字数接近参考仓库。现将原1127词英文README压缩为559词，参考README为502词；统计使用相同的空白分词口径，保留截图／幻灯片、图示、使用和构建入口。新增Development assistance，列出VSCode、Codex、ClaudeCode、Hermes、Gpt、Deepseek、GLM；Submission approval明确未经本人审阅与明确批准不得commit、push、submit或publish。不存在共同作者声明或Co-authored-by署名。已有不稳定安装EXE和ZIP与当前源码尚未重打包分别说明。

Git提交草稿参照参考项目的简短双语标题与Created by格式，辅助名单仅在README承载。原README备份和修订摘要存于开发工作区release-preparation，候选仅同步本轮明确文件。未构建、安装、提交、推送或发布。

## 2026-11-26 接续崩溃修复与独立仓库准备

接续中断的原会话，按AGENTS→中文入口→STATUS→发行手册读取，并按用户要求分派README、UI崩溃和发行审计三个子代理。只读 `git ls-remote origin refs/heads/main` 核对远端与本地HEAD均为 `23dda9ecd6a527e0a775b7132e0cae2a52e6a18a`；未再次拉取、提交或推送，工作树修改保留。

双语README增加醒目的早期测试提示：稳定性、可靠性和面向人的交互仍需优化，不建议生产部署；个人体验建议AI协助设置与操作。用户选定Apache-2.0，官方全文保存在 `docs/LICENSE-2.0.txt`，SHA-256为 `cfc7749b96f63bd31c3c42b5c471bf756814053e847c10f3eb003417bc523d30`，来源为 `https://www.apache.org/licenses/LICENSE-2.0.txt`。Windows集成TLS下载失败后，Node HTTPS取得原文，核对了版本、END标记和最终许可行。候选根LICENSE使用同一正文；第三方仍保留自身许可。

UI异常地址和符号定位到CurrentCredentialFolder：它在未核实窗口类时把主窗口GWLP_USERDATA解释成FolderViewState。现在先验证凭证视图窗口类，其他窗口返回空路径。OPT-02测试使用真实合成凭证视图，并断言主窗口被拒绝、正确视图返回夹具路径。测试异常仍以非零退出记录，不再等待系统错误弹窗。源码与测试摘要追加UIFIX03，历史审阅基线不覆盖。

- Debug受影响目标构建与OPT-02专项通过，专项221条断言；日志 `build/ui-crash-fix-build.log`、`build/ui-crash-fix-probe.log`。
- `ctest --preset debug -L ui-smoke --output-on-failure` 通过，4.21秒；日志 `build/ui-crash-fix-smoke.log`。
- 默认90秒的完整 `cred_ui_tests` 通过原崩溃阶段并到达Round31，但以超时结束（exit8）；日志 `build/ui-crash-fix-full-suite.log`。未修改CTest超时或删除断言，不能把专项通过表述为默认完整套件通过。

用户指定 `D:\Projects\PublicPreflight\assets\ToBeReleased`，候选子目录为 `cred-ledger`。父目录原约定为已认可冻结项目；按本次明确位置准备本地候选，不修改父索引、不冒称完成公开审核。开发历史保留；候选按Git已跟踪及未忽略新增文件加根白名单复制，包含三个必需新产品头文件，排除原.git、.vscode、build和本机配置。另建独立.git，无远端、无提交、无发布。

导出工具和外部清单位于 `D:\Projects\DeployTest\release-preparation`。清单记录每份文件SHA-256、排除项、有限秘密格式扫描和隐私审阅位置，不输出秘密值。未命中已知格式不等于安全审核完成；内部历史文档和机器专用脚本仍仅留在本地候选。公开前的文档整理、第三方声明、版本和当前Release验收见[发行准备说明](../manuals/CRED-RELEASE-PREPARATION.md)。

本轮更新函数索引、相似性报告、当前粗筛及HTML；冻结基线保留。最终检查与导出结果见外部清单和本轮执行日志。

## 2026-11-26 资源基本认可与集中修复验证

用户反馈除钥匙托盘图标右下角与齿形可进一步协调外，其余基本没问题，继续下一阶段。资源批次按19份记录基本认可，图标优化VIS-01进入后续清单，本轮ICO/SVG均保持原摘要。

按L5、L2、F、R已有发现分工：凭证代理负责历史恢复／只读／备份／数据投影与完整性；权限代理负责候选／重复／播种／placed交集及剪贴板／DPI回归；中转代理负责Node／Broker及L5回滚；主代理负责直接argv／Git错误判据、剪贴板／DPI／多选实现、资源文案、统一验证及教程。只在既有用户授权的本机合成范围工作，不操作真实凭证、账号、ACL、提供方或用户Git配置。

共修改29份产品代码与2份JSONL资源；产品仍221份、31,044物理行，较修复前30,751增加293行。新增反例与注释计入产品统计，不称为减行；一万行目标未达。完整源码迁移记入CRED-REUSE-IMPLEMENTATION的UIFIX02，旧基线、原修复记录与前后摘要保留。

### 实际构建与回归

- Debug核心目标构建exit0；UI首次命令误把CTest名cred_ui_locale_tests当构建目标，MSB1009，修正为CredLedger／cred_ui_tests／cred_workspace_contract_tests后构建exit0。fake_git仅有C4819编码警告，测试执行通过。
- 定向CTest 14/14通过：cred_tests、cred_grants_tests、cred_grant_write_tests、cred_ai_bindings_tests、cred_pipeline_tests、cred_network_view_tests、cred_entity_write_tests、cred_foundation_tests、cred_broker_tests、cred_broker_cli_tests、gateway_regression_tests、gateway_pipeline_tests、opencode_gateway_tests、gateway_reference_tests。
- Node虚构Git实验exit0：隔离USERPROFILE/HOME及GIT配置，真实git config写入临时仓库，git credential fill经实际POSIX helper调用cred.exe再移除；路径含空格、&、%、$、!、单引号，验证输出只在内存比较，不调用远端。
- 剪贴板／DPI／向导专项及同屏双语UI smoke通过，细项失败调查见下段。

### 调查与边界

剪贴板初测使用OpenClipboard(nullptr)未形成不同窗口占用，诊断显示platform_refused=false；改成持锁线程的隐藏窗口后保留全部断言并通过。DPI专项首次即通过。向导回滚初测误用底层helpers集合名，改为实际unscoped投影后继续排查模态等待，第2轮增加20秒独立watchdog及初始化消息钩子，仍在scenario1以124退出；第3轮改为窗口初始化后的timer驱动真实OK按钮并结束已知错误框，5场景127项全部通过（exit0），没有删除或放宽断言。卡住测试的停止先遇CIM访问限制，提权自动审批超时未作安全结论；改为沙箱内Get-Process核对唯一PID、精确路径和创建时间后仅停止本轮测试，不影响其他实例。

Shell COM部分失败尚未动态注入；真实多屏、账号／ACL、客户端、provider与最终Release包仍未验收。跨集合依赖并发、个人偏好比较替换窗口、开发空间删除缓存状态、Git协议／端口匹配及通用进程输出／等待上限继续保留，不以本轮修复宣称全部解决。没有提交、推送、更新安装包或建立独立仓库。

检查结果待收尾补记。

## 2026-11-26 L3/L4基本认可与产品资源集中核对

用户对L3/L4反馈“基本没问题，下一层”，按123份／19,048行记录该批基本认可。L0、L5、L1、L2、L3/L4全部221份／30,751行完成首轮代码分层讲解；L5、L2和F系列发现保留，不视为修复或发布验收。

读取AGENTS→中文入口／STATUS→assets索引、配置归属及JSONL契约→资源与相关消费者。当前非代码资源19份：16份JSONL共954行／951条，SVG 7行，两份ICO不按文本行计。资源共582,990字节，文本含10,427汉字、18,013英文词／标识符；这些是源码字符统计，不是token或工时。

临时检查脚本build/review-resources.cjs逐文件核对JSON解析、文件内ID唯一、已有双语标签／说明字段完整，未发现此范围错误；源码字面量引用初扫660项，6项为JSON路径、1项为动态前缀，排除后653项完整ID均存在，另核对12项动态状态键。未直接命中的条目不判定为无用。ICO头、所有帧尺寸及数据范围有效；经System.Drawing解码预览，盾牌与钥匙可区分。图标真实DPI／主题验收未执行。脚本与预览仅在忽略的build中，不纳入产品交付。

R-01记录setup-guide和开发空间帮助仍写终端APPLY／首次密码，与当前GUI原生确认和密码生成不同；R-02记录权限帮助举例设备／应用／游戏，但当前资源词表仅credential；R-03记录真实托盘英文分隔符问号；R-04记录保留的旧任务提示含私人称呼维护者。均为静态发现，未改资源或产品；HTTP收窄和剪贴板自动清理文案与既有F-08、F-03／L2-06一起处理。旧隔离表单与新原生模块默认不同按消费者解释，不误报为统一默认。

全部240份产品代码／资源相对本轮开始manifest摘要一致；19份资源按路径排序的[path,SHA256]紧凑JSON批次摘要为`6831f2db39730547c2c6d2396f3e5deaa1da2f24fabe361b8fe16e83df9fb8fa`。仅修改learning、guide索引、assets索引、STATUS、本回执及派生HTML／manifest。未构建或运行产品测试、修改真实凭证／账号／ACL／客户端／Git配置，未提交、推送或建立独立仓库。

收尾检查：node scripts/dev/generate-guide.mjs、--check、structure-check和git -c core.safecrlf=false diff --check均exit0；结构检查0错误／57历史或外部说明。生成HTML的集中审阅06锚点、19个唯一资源链接及两张图标引用均经本地解析核对存在。未打开浏览器或执行产品运行验收。

## 2026-11-26 L2基本认可与L3/L4功能层整批审阅

用户对L2反馈“基本没问题，下一层”，记为70份／7,682行基本认可，不视为缺陷解决。累计L0／L5／L1／L2为98份／11,703行；最后一批L3/L4共123份／19,048行，仍待用户讨论。19份产品资源保持单列。

沿AGENTS、中文入口、STATUS、功能索引和适用的JSONL／权限／Proxy-Git／开发空间契约读取。三个既有子代理分别覆盖Credentials 18／4,336、Permissions 30／4,129、Proxy 44／6,742；主代理覆盖Git 14／1,399、Preferences 4／169、Isolation 13／2,273，并复核主要发现的源码。所有123份相对本轮开始manifest的LF归一化SHA256均未变化。按路径排序的[path, SHA256]紧凑JSON批次摘要：`27adbe07a84efeb5f7b30b37352030f0b25e067a03dccf9585d87fbe96680515`。

学习页新增六功能流程、14组静态发现、并发及实机边界与全部123份文件索引。问题详情以讲义F-01至F-14为准；L5、L2旧问题继续保留。重点包括严格集合历史恢复、真实源只读、剪贴板追踪、备份碰撞、候选上限、未来授权重复、播种二次读取、placed资源列表、Host异常、截断标志、流帧、Node预算／超时、bearer默认及Git失败判据。本轮未动态复现，不把源码分析或现有测试源码当作测试PASS。

仅修改learning、guide索引、STATUS、本回执及派生HTML／manifest；不改产品、真实账号／ACL／provider／Git配置，不构建或运行产品测试，不提交或推送。下一阶段应先共同讨论本批，再集中修复与回归、核对资源和实机／发布边界，最后建立独立发布仓库。

收尾检查：指南生成exit0，只读--check exit0，structure-check exit0（0错误／57历史或外部说明），git -c core.safecrlf=false diff --check exit0。完整123份源码与批次开始manifest摘要一致。HTML章节锚点及123份文件索引另经本地解析核对；未运行浏览器或产品测试。

## 2026-11-26 L1基本认可与L2共享能力审阅

用户对L1反馈“基本没问题，下一层”，按16份1,069行记录该批基本认可。L0／L5／L1合计28文件4,021行；余193文件26,730行包括本批L2，产品总计仍221文件30,751行。原L5待复现项保留，认可不等于已修复所有代码或完成运行验收。

沿AGENTS、STATUS、配置归属与L2索引进行整层阅读。既有用户多代理授权范围内，数据子代理覆盖L2_1的21文件3,296行；平台子代理覆盖L2_2的12文件1,004行及两份资源代码23行；UI子代理覆盖15文件1,129行；主代理覆盖其余20个公共UI文件2,230行并整合。共70文件7,682行、16,105汉字、40,523英文词／标识符，源码相对前轮manifest全部未变。按路径排序后对[path, SHA256(LF归一化正文)]数组的紧凑JSON取SHA256，批次摘要为`e31abba25190d6d7a036247d6d7fb22bbfef4556589dcc8b64c8644ce8224b25`，单文件摘要在manifest.sourceFiles保存。

源码读取覆盖加载／契约／字段投影／修订写入，平台路径／日志／环境／进程／剪贴板，以及公共控件／主题／DPI／模态／草稿／引用／后台读取。对照相关现有测试源码，主代理复核各子代理发现的关键代码路径；测试来源只作覆盖定位，不作为本轮PASS。未提交任何产品修改。

### 本轮问题及证据等级

1. **L2-01，已复现命令解析错误。** GitConfig的Quote只因空格、Tab、双引号加引用；含&的普通路径原样流入ValidateRepo、ConfigPrefix等拼接，经Platform::capture_command中的cmd.exe /c执行。平台子代理在build/review-l2-ampersand/a&b空目录上执行纯echo：按现行引用规则时exit1，输出截到a，b被解释为命令；将整个路径包双引号时exit0、路径完整。使用ProcessStartInfo明确传递cmd参数复核，排除测试调用层的引号展示差异。共两次尝试，无Git、网络、凭证读取或实际配置修改。现有argv引用测试不覆盖cmd元字符；修复应同时审查命令构造边界，不能仅把临时echo修通当作产品修复。
2. **L2-02，聚合保护缺口。** collect_folder_entity复制首集合契约、合并后续secret_fields，但未合并hidden_fields；CLI默认list使用该聚合投影，后续集合隐藏字段可能被显示。控制流已确认，未执行动态反例。
3. **L2-03，嵌套网络保护缺口。** resource_links只检查父url/network，network_endpoints不接收契约；CommandNetwork也仅检查父级secret。将虚构/network/endpoints/0/url标为secret或hidden仍可走返回URL路径。已静态定位，未编译执行反例；现有网络测试仅覆盖父字段保护。
4. **L2-04，失败与边界处理。** load_file_rows循环后未检查输入bad状态；通用append_revision_unlocked对max_rev+1没有INT_MAX检查。相邻读取／元数据撤销路径存在对应保护。缺口已定位，中途磁盘故障和上限数据场景未执行。
5. **L2-05至07。** 多文件选择可跳过失败项后返回部分成功；剪贴板序号在开锁前比较存在竞争间隙；LabelProc绘制缺自身DPI作用域；外部字体替换未清原角色。条件分支或间隙已找到，COM故障、竞争时序、多屏DPI和具体字体调用未复现。

其他现有限制进入讲义：通用命令采集无总超时或容量上限、部分JSON读取无统一容量上限、UTF8零结尾转换遇嵌入NUL截断、部分FlushFileBuffers返回未处理、日志／导出不是跨任意写入者的完整事务、审计头仍有已删除轮换动作注释。以上均未在本轮修复；不以“已完成阅读”写成安全或行为验证通过。

### 教学与交付范围

HTML新增完整L2讲义，按“数据成为快照／草稿／修订”“系统接口与所有权”“公共UI与领域回调”解释，并列出全部70份文件和分组行数、明确问题编号与证据等级。更新顶部进度、L1认可状态和当前L2入口；下一批为L3/L4的123份19,048行，但L2自身仍待本轮讨论和问题处理。测试、工具、构建继续不列为必要人工逐文件审阅内容。

本轮只改教程、导航、STATUS及本回执，生成HTML／manifest。保留其他未提交内容；不执行产品构建或测试，不更改真实凭证、账号、ACL、Git helper或provider；未提交推送。仅echo复现留下忽略的build目录。文档收尾执行生成、只读漂移、结构／链接、差异和本批清单／摘要核对，实际结果见本轮工具输出。

## 2026-11-26 L5基本认可与L1整层阅读

用户在L5整层讲义后反馈“基本没问题，下一层”，按本层8份1,597行记录基本认可，不将该反馈作为ApplyGuide失败回滚风险已复现或修复。L0与L5合计12文件2,952行，余209文件27,799行包含当前待讨论L1。L5源文件相对上轮manifest摘要未变。

本轮沿AGENTS、STATUS、L1索引与权限目录契约，全文读取L1全部16份源码，共1,069物理行、3,750汉字、3,540英文词／标识符。读取当前授权判据／流脱敏测试及基础类型、代理状态相关用例片段，核对Broker、ProxyRuntime、模型输入与HTTP脱敏调用位置。仅静态阅读，不执行产品测试，不引用历史PASS替代本轮结果。

L1讲义包含16文件职责表；授权库／请求／政策三类输入；逐份完整授权匹配而非跨grant拼权；生效含下界、到期不含上界及撤销；当前诊断选择而非旧priority排序；严格UTC和模型字节格式；代理known／running／owned与意图区别；跨块脱敏、Finish／Abort及sink失败；Result取值、弱引用通知与HttpTransport端口。本轮未发现需立即修改的L1规则，保留明确限制：外层负责真实身份与加载验证，内存空模型与JSON空数组不同，格式规则不会自动施加到每个入口，同时间拒绝候选受遍历顺序影响，通知异常无自动重试，脱敏仅匹配给定字节模式且容器清空不承诺安全擦除。

L1所有源码摘要与上轮manifest一致。可复核批次摘要算法为：对该层源码路径字典序排序，构成[path, SHA256(LF归一化UTF-8正文)]数组，再对紧凑JSON文本取SHA256。L1批次摘要`9d9cec733f086bbf29f73a7977856838e1145f5b1f7cbbb37edd87c363967dab`；已基本认可L5同算法摘要`9900bd3c1eeb100cb8192db17417af0518c8d57f08e3f7e7b90295838a60914d`。单文件摘要在manifest.sourceFiles中可查；摘要不代表功能验收。

只更新学习页、导航、STATUS和本回执，生成HTML／manifest。L1仍待本批讨论；下层为L2共享能力，70份7,682行，同批内按数据、平台、UI分段组织。文档验证执行指南生成、只读漂移、结构／链接和差异检查，结果见本轮工具输出。未改产品、账号、ACL、凭证或真实服务，未提交推送。

## 2026-11-26 L0基本认可与L5整层阅读

用户在L0整批范围及直达链接之后反馈“基本没问题，下一层”。记录为L0四文件1,355行的批次基本认可，不倒写成此前已完成每个分支的人工逐行审计或测试。核对L0四文件相对前一manifest摘要未变；对应内容由当前manifest.sourceFiles固定。总产品221文件30,751行不变，已基本认可4文件1,355行，余217文件29,396行包含当前待讨论L5。

本轮沿AGENTS→中文入口所定路线／STATUS→共享工作区设计及L5索引，全文读取L5八份代码，并查阅WorkspaceSession、PageLayer／ToolLayer、ReadTask的接口与所有权；核对测试源中的唯一向导、取消、演示、保留已有数据、导航和代理状态案例。L5合计1,597物理行、2,062汉字、11,505英文词／标识符。代码摘要与本轮前manifest一致，未对产品文件作写入：

| 文件 | 行数 | LF归一化SHA256 |
|---|---:|---|
| L5-AppWindow.cpp | 880 | f771770ba25f4ea26c2ea7547b2ae906036e154896cb4f1fdf944fbf80e0f4fb |
| L5-AppWindow.h | 23 | 518650e6af94d441ddfe1b8c6e9c774c027fef26f45db296ab737afcca309996 |
| L5-InitializationGuide.cpp | 149 | 3071d4f31ad206dcd28e0d031b6146056c165d7d6120019a482a0bbeb30b9e5a |
| L5-InitializationGuide.h | 22 | c788f1960886a061bc745e8a9b1ed879d79f854d52214d131c6cfdcc4ed0e1d4 |
| L5-WelcomeUi.cpp | 337 | c5497aad7fc5be372ac195e62cd0b0f9f225580d8cf951f503f17856da748b21 |
| L5-WelcomeUi.h | 14 | abdf865cda721a4c6b41b8011bba3a9ef27e464a339168f3b44f5b0bdd9da5d2 |
| L5-WorkspaceSeed.cpp | 149 | f430f133de23d5f23e2fe906711f31e310a0f055287fe8faff7fe72544db63a1 |
| L5-WorkspaceSeed.h | 23 | b371bfad2c7b582a7084d0b15e1de77e8242f8e045c018e6e56eba7151e93b90 |

HTML新增整层讲义：8文件映射；L0→RunApplication→WM_CREATE→消息循环→关闭；AppState页面槽／feature／folder／凭证来源区别；候选页、返回历史和后台只读邮箱；向导值结果与完成状态；空白／演示／配套模板的真实写入；首页按钮、胶囊、托盘和代理生命周期。源码观察明确：初始化不是跨文件事务，部分创建后可能不能直接重试；并非所有磁盘I/O在后台；ApplyGuide在候选页面与导航完成前先改部分会话路径，失败缺少统一回滚。最后一项仅完成控制流定位，未做故障注入复现，保留为L5待复现项而非已验证故障或已修复。未运行产品测试，历史用例不作为本轮PASS。

只修改learning、STATUS、当前回执及指南导航并生成HTML／manifest；既有未提交代码保留不动。L5等待本批讨论，下一层为L1；不因全文读取自动标记人工认可。文档收尾检查采用指南生成、只读漂移、结构与差异检查，实际输出见本轮工具结果。无真实凭证、账号、ACL、provider、Git helper操作，未提交推送或创建独立仓库。

## 2026-11-26 分层审阅范围与工作量

用户询问剩余审阅项，明确要求改为一次一层，避免逐文件等待。本次仅调整审阅组织与教学材料，不新增仓库、不修改产品。沿AGENTS、STATUS、manifest及现有源码入口核对；读取manifest的sourceFiles逐项重读磁盘，统计221代码文件30,751物理行、56,113汉字、153,707英文词／标识符，另19份产品资源。汉字按Unicode Han字符计，词按字母／下划线开头的连续标识符计；物理行含注释空行，排除vendor、测试、工具和构建。

组织为5个大组，顺序L0→L5→L1→L2→L3/L4：分别4文件1,355行、8文件1,597行、16文件1,069行、70文件7,682行、123文件19,048行。L3内六功能分别18／4,336、30／4,129、44／6,742、14／1,399、4／169、13／2,273，L4属于功能内部阶段而非额外层。首批L0全部4份：Gui73、Cli1,083、AuthCli头39、实现160。按层合并人工讨论，助手仍需逐文件核对，完整清单与分段结果防止遗漏；跨层先查接口，后续再详读实现，不把概览等同全层通过。

教程新增当前分层统计、首批入口、集中提问方式及8–16.5小时的首轮概览／重点讨论假设。这不是全代码逐行审计或修复工时，须随首批校准。测试、工具、构建维持由助手验证，不重新列为必要人工审阅项。原20份文档大致审完结论保留；本轮只做盘点及部分入口预读，未声称L0或其他代码已审通过。同步STATUS、导航与HTML，按文档变更执行生成／漂移／结构／差异检查，实际结果见本轮工具输出；未运行产品测试、调用真实服务或提交推送。

## 2026-11-26 文档阶段收尾与L0阅读准备

用户在批量文档整理后表示文档大致审完，并询问下一步。按该措辞记录本轮16份核心＋4份配套、共20份主要文档的阶段性认可，不扩展为全仓历史／专项Markdown已逐行通过，也不等同于实现缺口、实机验收或发布批准。代码阅读路线继续按已有约定从L0进入，不重新要求用户逐篇确认文档。

本轮读取当前AGENTS、中文开发入口、STATUS、统一契约入口和源码地图，核对L0-Gui.cpp完整73行及L5的RunApplication位置。L0含StartupArgument与wWinMain两个函数；下一次共同阅读聚焦参数、DPI／COM、日志、启动模式、登录启动复核和退出清理，再进入L5主窗口装配，随后按实际操作跟入L3／L2／L1。已有L0讲义仍为预读，不标记代码通过。仅更新教程进度、来源标题、状态与回执；未改产品或执行构建、真实调用、提交、推送、建仓。指南和结构检查按文档变更执行，结果以本轮工具输出为准。

## 2026-11-26 文档批量更新与集中复核

用户要求列清剩余文档并一次完成更新，认为逐篇处理太慢。本轮沿AGENTS→中文入口／STATUS→现行契约及源码核对；三个子代理分别处理数据／配置、协议／执行、架构／交付各4份核心文档，主代理整理项目总览、中文用户手册及英文快速开始，数据组续作运维手册，架构组交叉复核三份使用说明。

原核心16份中AGENTS、英文README、中文README和设计阅读入口共4份保留用户基本认可记录；目录契约只保留此前第1–2节认可，不扩大为全文通过。余12份核心文档完成本批整理，另补4份配套说明。完整路径、行数、每份改动及待复核问题见[批量清单](../guide/learning.md#文档批量整理清单)。16份正文当前合计2,645物理行、54,092汉字、10,975英文词／标识符；汉字按CJK统一汉字逐字计，英文／标识符按字母或下划线起始的连续字母数字下划线计，不等同token。LF归一化来源摘要由本批生成的manifest保存；本地辅助盘点位于忽略的build/docs-batch-20261126/inventory.json，不作为发布材料。

本轮修订把当前Node单后端、配置路径与默认值、十五集合、十列权限投影、模型／引用语义、grant事件与普通修订、首页启停、Git可配置URL、原生开发空间Plan／Apply及账号／窗口状态写入现行文档。用户手册773→241行，移除多轮追加的重复叙事，保留按任务操作、秘密边界、两类恢复确认、备份、常见问题及接口入口；运维手册282→141行，移除私人固定地址、旧授权与失效命令，补齐三EXE、RunWorkspaces、独立审计、受保护启动资料及跨机SID边界。图示保留并注明2026-11-25来源，不把旧图作为当前实机验收。

交叉复核修正了用户手册的models歧义：grant未声明／null与显式空数组不同，后者被读取器拒绝；另补剪贴板倒计时的环境变量入口。主代理也修正接入说明中“GUI不使用子进程”的绝对说法，明确普通共享模块与受控脚本／CLI路径不同。保留未解决的Node／C++模型引用和校验差异、authority默认转换、目录读取非原子快照、个人偏好替换竞态、Broker流式拒绝映射／超时边界、审计非必达、发行版本源不一致及当前实机验证事项，未以文档修改宣称产品修复。

各组实际完成当前源码比对、本地链接检查及限定文件差异检查；数据组13个JSON示例和6段PowerShell语法通过，协议组19个JSON／JSONL示例通过，运维5段及用户手册1段PowerShell语法通过，仅解析未执行命令。架构组93个本地链接含锚点通过，数据组92个本地目标和运维8个链接通过；主代理最终用全仓结构检查覆盖更新后的链接。

首次结构检查exit1：四份设计文档缺少要求的版号／状态／来源，开发手册改标题导致旧锚点失效，指南尚未重新生成。限定修复元数据、保留既有模块职责锚点并生成指南后，node scripts/dev/generate-guide.mjs、node scripts/dev/generate-guide.mjs --check、node scripts/checks/structure-check.mjs（0错误／57历史或外部说明）、git -c core.safecrlf=false diff --check均exit0。日志落盘后再次刷新派生指南，保持来源一致。

HTML sources纳入全部16份本批正文并默认折叠；首页教学改为集中复核，旧单篇讲义明确保留为学习过程。同步两个导航文件。没有修改产品源码、运行产品构建／测试、使用真实凭证、调用provider或更改账号／ACL／Git helper；其他任务未提交改动保持原样。本轮未提交、推送、建独立仓库或公开发布。

## 2026-11-26 目录契约字段与修订审阅

用户在目录契约第1–2节讲解后反馈“基本可以，下一份”。本轮按上一段实际范围记录组织／关系部分基本认可，不将整份202行文档自动通过。原文未变，仍为LF摘要`88e31818539b2597c4fe627e3582f7431d2cb5b05e7cef2a514f4ac03d8624f3`。

沿AGENTS→学习页→目录设计第3–6节及统一契约第2节，补充字段声明职责、默认／必填、掩码／隐藏／只读边界、正整数编号项、同名model_id语义、引用摘要单源、修订冲突和不可执行教学链。当前讲解不要求人工审测试／工具实现；下一份统一契约仍待本段讨论后进入。只更新教程、状态及派生HTML，没有产品变更或实机操作，未提交推送。

收尾：指南生成、只读--check、结构检查（0错误／57历史或外部说明）、git diff --check均exit0；HTML包含字段／修订讲义及第1–2节基本认可的分节状态。原目录契约未修改。

## 2026-11-26 设计入口基本认可与目录契约审阅

用户在设计说明更新后表示“基本可以，下一份”。按当前阅读对象记录设计入口基本认可，而非将六份关联文档、源码或实机验收整体标为通过。设计入口58行版本LF SHA256为`64308bac540569be3ca6ec48146af0b79e337dcb3a582f41c106554e371339c9`。

下一份docs/design/data/CRED-FOLDER-CONTRACT-DESIGN.md为202物理行、3,887汉字、950英文词／标识符，LF SHA256为`88e31818539b2597c4fe627e3582f7431d2cb5b05e7cef2a514f4ac03d8624f3`。完整读取后分两段讲解；本次第1–2节说明凭证目录、集合、实体、ID和昵称的区别，十五集合五类用途、账号密码／共享凭证／API密钥的单源关系。第二段字段与修订留待共同讨论推进，未记录本文件通过。

只更新学习正文、来源编排和状态，HTML纳入目录契约原文。未改原文、产品或权限，没有执行部署、提交、推送。检查结果在本节收尾追加。

收尾：指南生成、只读--check、结构检查（0错误／57历史或外部说明）、git diff --check均exit0。额外核对HTML包含文档审阅03、基本认可状态及完整目录契约来源；未替用户确认本次目录设计。

## 2026-11-26 设计旧约定清理与当前配置补齐

用户要求及时更新设计中的旧设置。主代理负责设计入口、配置归属及教程，三个子代理分别核对中转工作流、共享工作区／目录契约、桌面配置；各自以当前生产源码和STATUS为依据，不修改产品或将历史通过当作本版实机验收。

修订六份设计文档：CRED-CONFIRMED-DESIGN改为当前原则与导航，移除AI作为唯一主要用法、待补中转启停、旧模态隔离入口；CRED-CONFIGURATION-OWNERSHIP补RunWorkspaces/ai_workspace和受保护启动资料，早期R67／OPT-04表明确历史。中转工作流修正2:1旧排期、4010历史值、当前进程控制链、首页开关与双状态，并保留Node引用路由与C++保存校验的差异。桌面规范明确原生流程、Plan绑定修订、Apply确认、默认选项、快捷方式时机、协议2、配置删除及失败边界，协议1和旧文案保留为历史。UI／数据设计修正templates用途、个人目录、三步中转编辑及回退、不同功能历史筛选与滚动验证证据。现有15集合、字段、ID及必填契约不变。

核对源码包括AppWindow／WorkspaceSeed、WorkspaceModule／Controller、IsolationApply／ManagedWorkspace／WorkspaceHost、GatewayProcess／GatewayEditor／GatewayConfig／Node入口、共享字段与权限／Git投影。未读取真实凭证、账号或ACL，未执行provider、系统配置或产品测试。原生账号／窗口实现与真实机器验证分开；旧desktop helper未复现不表述为根因已修复。

教程移除当前V2暂缓误导，初始工作量表标为历史规划，当前产品从manifest与源码重核为221文件30,751物理行、954打包JSONL行、240份完整产品清单。原125–270小时保留为最初假设，不当作新工期；本轮没有重盖产品审阅基线或自动批准设计。所有说明及派生HTML仅本地更新，未提交或推送。

收尾检查：六份文档的本地链接目标存在；15集合／字段／ID约束及桌面规范内部锚点由对应子代理核对。首次structure-check发现三份重写文档缺少项目要求的版号／状态／来源元数据，已补齐；随后指南生成、只读--check、结构检查（0错误／57历史或外部说明）和git diff --check均exit0。HTML含修订版设计入口与更新后的阅读提示。没有运行产品构建或实机测试，未把文档补齐当作功能或验收完成。

## 2026-11-26 入口文档基本完成与下一份设计审阅

用户反馈三份文档“基本完成”，并询问下一份、要求同步HTML。按原措辞记录本轮入口审阅完成，不推导源码、设计或发行验收通过。当前LF归一化SHA256：AGENTS.md（50行）`dbc57541b614c9cd1fe262edbe635daf337aa72991f6bb49e81d32b7f75dc37c`；README.md（118行）`dfde3bfaa4970683be7c0029d0df80363aa2bf0a2ca2820e8e6326e4d6ad82a1`；docs/README.zh-CN.md（61行）`58653c0e1b7aafce572167c69a5cf70f25240fc731c0bff3c59f991b3a882e05`。以后内容变化需针对变化复核，不把本次结论无限沿用。

下一份docs/design/CRED-CONFIRMED-DESIGN.md为51物理行、1,569汉字、173英文词／标识符，LF摘要`af04937cae977cb346f190e1ac3ccfd84fb8cee2b5bd6fc26cf88cc6b4d1424e`。仅预读，未修改原文或标记通过。重点依次为产品任务、设计分工、分层、GUI／CLI共享执行、简化边界。已列旧AI中心定位、过期“优先补代理启停”及隔离状态需校准；原文标题的历史“已确认”不代表本轮通过。

学习页更新当前阅读位置、三入口本轮状态、下一份讲义和后续契约路线；sources.json加入折叠的待审原文，HTML直接包含设计文档供阅读。未开始正式代码审阅，测试／工具／构建仍由编码助手验证。没有产品变更、构建、提交或推送；本轮生成及链接检查另记收尾。

收尾：指南生成、只读--check、structure-check（0错误／57历史或外部说明）、git diff --check均exit0；额外核对HTML含当前阅读位置、文档审阅02及完整待审设计来源。设计原文未变，三份入口摘要仍对应本次用户反馈时的版本。

## 2026-11-26 发布前下载语境修正

用户明确本轮是发布前审阅，私人Gitea不是公开下载渠道，不应将修正下载入口留到以后。公开README删除私人下载URL、.5/.8版本播报及内部包进度，安装段改为GitHub Releases的Assets安装器／便携ZIP说明，保留未有附件时的源码构建入口。没有虚构公开GitHub仓库地址，没有声称存在可下载的公开Release。中文开发入口同样面向发行说明；分发手册把旧私人附件标为历史，新增公开发行入口。AGENTS明确公开展示与内部状态的归属，教程原来的“以后换链接”说明同步改正。

本次只改文档，保留其他未提交工作；未创建公开仓库、上传包或运行产品测试。指南、链接／结构与公开入口内容检查的实际结果在本节收尾记录。

收尾：指南生成、只读--check、结构检查（0错误／57历史或外部说明）和git diff --check均exit0。公开README定向检查确认无私人主机、Gitea下载、内部版本播报或旧安装锚点；双语入口与七处图片引用保留。修改尚未提交。

## 2026-11-26 参考项目入口分工与文案整理

补充复核：用户指出缺少显式语言切换后，按用户要求派出三个独立子代理，各自完整读取参考项目三份入口，分别复核AGENTS、英文README和中文README。现在两份README均在标题下一行提供English／简体中文双向链接。英文保留全部七处图片引用，标明历史截图日期和已上传.5／本机.8区别；中文明确文档职责并保留11条任务路线；AGENTS补回初次精简遗漏的测试名称、Node阶段路径、上游资料保护、旧路径说明和失败重跑约定。不复制参考仓的产品范围或审批要求；本段后的原行数为初次整理记录，最终版本由下方收尾核对。

三代理整合收尾：最终AGENTS49行、英文README121行、中文README61行；两份README第3行均为语言切换，72个本地目标存在，原七处图片引用完整保留。首次HTML核对发现生成器将链接标签内的加粗符号原样输出，已改用普通链接标签并重新生成，HTML中的英文／中文标签和相对路径均符合预期。指南只读检查、结构检查及差异检查结果见本轮最终工具输出；没有提交或推送，也没有改动其他正在进行的产品实现。

用户指定只读参考D:/Projects/PublicPreflight/assets/ToBeReleased/ai-project-scaffolding-skills中的AGENTS.md、README.md、README.zh-CN.md，要求减少AI色彩并优化本项目三份入口。完整读取三份参考，吸收的是工作约定／英文展示／中文背景与导航的职责分工，不复制该项目的根骨架范围、档位机制、依赖要求或每次写入确认流程。未修改参考项目。

沿本项目AGENTS→中文入口／STATUS→guide与开发手册核对。AGENTS由144行9,034字符整理为48行6,720字符，保留源码归属、现有目标与协议、被删除实现范围、一万行预算、复用审阅与基线、注释要求、必要验证、真实凭证／系统操作边界及显式提交要求。中文README由116行7,765字符收敛到54行2,939字符，保留功能／配置／部署／复用／教学入口，具体状态交回STATUS和现有手册。英文README由115行8,762字符调整到113行7,879字符，保留全部图片与轮播、下载、虚构示例和构建入口；先讲产品场景，AI作为明确的客户端用途，去掉过期helper失败陈述并链接最新状态，不冒称真实机器验收通过。

编辑前三份文件的实际工作树副本和摘要保存在忽略的build/entry-docs-reference-20261126，保全此前未提交修改；同步学习页的本轮说明和HTML。未改产品代码、图片或构建脚本，未将文案修订记为人工审阅通过。本轮不提交其他正在进行的源码／复用工作，不运行无关产品测试。检查结果在本节追加。

收尾：指南生成及只读--check均exit0；structure-check exit0（0错误／57历史或外部说明）；git diff --check exit0。逐项核对英文README原有图片引用和对应文件均保留。三份入口没有复制参考项目的产品规则或新增审批要求；AGENTS仍保留不得削弱授权的约定。所有修改保持本地，未执行提交或推送。

## 2026-11-26 首页截图胶囊焦点框修正

用户指出README首页截图的胶囊开关存在日常使用未见的矩形红框。核对DrawWelcomeItem的DrawFocusRect与像素，确认截图保留了键盘焦点的异或矩形；反向还原其218个边框像素，范围x=1236..1320、y=470..495，其余PNG像素及文字不变。同步重建五帧product-tour.gif，解码核对其余四帧像素完全一致。修正后放大截图目视确认无矩形框、胶囊轮廓与状态文本保留。只改展示图片与来源记录，不改产品键盘焦点或其他正在进行的源码／文档工作。此次不需要产品构建；提交前图片尺寸／帧数和精确像素范围检查通过，git diff --check用于本次暂存变更。

## 2026-11-26 点击还原与滚动闪白修复

完成时间2026-11-26 01:30 CST（Asia/Shanghai）。用户确认“滚动时闪白、停下恢复”。沿AGENTS→中文入口／STATUS→L2共享控件／L5宿主索引→动态DPI与共享UI规范排查，未改变业务数据、授权或后台执行。

### 原因与修复

- `L5-AppWindow.cpp::Navigate`两条路径每次调用SW_RESTORE，最大化也被还原。新增统一RevealManagementWindow，仅恢复最小化或显示隐藏窗口，保留已显示主窗的最大化、尺寸与位置。
- `L2_3-UiControls.cpp::ChildLayout`原来每次移动均丢弃像素，再擦除父背景和全部子控件；文字和输入框稍后绘制，产生空白帧。纯平移现在保留像素、无预擦除补绘；尺寸／可见性变化仍完整刷新，带裁剪区标签不复制旧片段，固定页眉／页脚在旧行经过后单独补绘。FieldDialog明确使裁剪变化的标签失效。
- 原生列表有自身绘制／缓冲，因此比手工移动子控件的区域平顺。最终保留异步消息合并，没有逐行同步刷新。整体WS_EX_COMPOSITED试验导致两张初始帧不一致，已撤回；人工暂停后的GDI读屏与窗口合成不同，未用该试验作为最终通过证据。

### 验证与边界

1. 新增`--window-presentation`／CTest `cred_window_presentation_tests`：最大化切页、重复点击、最小化恢复、隐藏最大化恢复通过；正向校验擦除计数器后，主窗和公共模态纯平移的背景擦除由1次降为0。
2. `--folder-scroll`：详情、凭证编辑器、本地API中转详情与编辑器179项通过；34帧与全失效参考逐像素零差异，无同步WM_PAINT，控件句柄与草稿保留。
3. Debug构建及同屏双语smoke通过；Release全量构建成功。正式`acceptance.ps1 -BuildDir build/vs -Configuration Release -SkipBuild -SkipLive -CredFolder build/prerelease-20261126-8/unused-live-input`退出0，CTest **58/58**，114.46秒；Broker、审计、示例和GUI启动通过。原始目录`build/acceptance-20261126-012726`。
4. 6项索引／复用CTest和Python快照16项通过；UIFIX01独立登记修正原因、验证与逐文件迁移，旧审阅及R01–R08不重盖。指南、链接、结构及diff检查随后通过。

真实桌面连续手势、跨屏、安装／升级／卸载与账号／ACL仍须实测；审计符号链接夹具因权限明确SKIP，不把58个测试条目通过扩大到未执行场景。未上传、提交、推送或修改真实凭证。

### 本机.8产物

新载荷`build/prerelease-20261126-8/payload`含154文件，三个EXE与当前Release、脚本／模板与来源逐一匹配，Node24.16.0和许可证齐全。示例严格校验0错误／0警告，ZIP逐文件与CRC通过；Inno引擎6.7.4编译成功，安装器未签名。版本登记0.0.0.8，显示／文件名0.0.0-dev.20261126.8，旧.7保留。

| 文件 | 字节 | SHA256 |
|---|---:|---|
| CredLedger-0.0.0-dev.20261126.8-windows-x64-setup.exe | 25,837,494 | `4831D105D3F27796997927D25EAE42075B74A20B8B9DF3A8304E78011E6A362D` |
| CredLedger-0.0.0-dev.20261126.8-windows-x64-portable.zip | 36,890,819 | `43EE529512FEFFD3EB6588A8C6E876F29700F74E734649EAF2FAD88074FB6789` |
| payload/CredLedger.exe | 3,195,904 | `BEB390B42E2100B0BF05C7CC1654070EAF54B08D9ED65B46A6F0060514C67D7C` |

CLI与独立宿主未改，摘要同.7。产物及SHA256SUMS.txt位于本轮packages目录；package-evidence.json、payload-manifest.json、presentation-before/after.log、scroll-final.log及acceptance-report-final.txt保留证据。产品221文件／30,751物理行，较.7增加22行；索引2182项，1273命名定义、288lambda、9脚本块，共1570定义／匿名块。一万行目标未达，根目录仍15项。

## 2026-11-26 Release验收与.7本机打包

完成时间：2026-11-26 00:58 CST（Asia/Shanghai）。用户授权完成Release验收与新版安装器／便携包，保留既有未提交修改，不进行真实安装、账号／ACL／provider操作、提交、推送或上传。

阅读路线：AGENTS → 中文入口／STATUS → 测试与源码索引 → JSONL契约参考、Proxy／Git与Windows分发手册。产品源码未改；测试与现行契约的偏差由夹具修正，不恢复旧版行为。

### 失败定位与修正

| 现象 | 原因与处理 | 当前证据 |
|---|---|---|
| 完整UI失败 | 旧Round31夹具在凭证夹创建未登记grants文件、按旧绑定文件名操作、把授权目录当作全局尾；改为独立权限目录、实体标识和设备分区CAS。Human明确选已放置凭证；编辑器按动态控件与可见字段检查，首页保留内嵌代理开关及其他入口不重叠判据 | `ui-retest-1.log`至`ui-retest-10.log`保留逐阶段失败及最终通过，正式套件再次通过 |
| Git初始化失败 | 诊断获得`missing config value GIT_CONFIG_VALUE_0`：Windows PowerShell启动丢弃空环境值，宿主COUNT注入残留。CTest为该合成测试设置COUNT=0、独立空global配置及NOSYSTEM，不读取或修改真实全局配置 | `remaining-three-2.log`和正式套件通过，生产进程封装未改 |
| 两项导航偏好失败 | 初始窗口宽度受桌面约束；测试固定1200×900逻辑视口，验证300偏好扣除两边各12后的列表宽度276 | 工作区契约和编辑管线通过 |
| 代理start_failed但已监听 | 沙箱中Get-NetTCPConnection明确拒绝访问；允许系统查询后原脚本通过 | `gateway-unrestricted.log`及正式套件通过，未改变归属检查 |
| 第二轮56/57，复用摘要拒绝新测试 | R08摘要保护正确触发；新增独立`maintenance/REL07`测试维护与迁移链，不改原始审阅或早期摘要。维护入口只允许tests及CMake，不允许产品路径 | 6项索引／复用CTest及33项Python检查通过，含未验证维护／产品路径拒绝反例 |

日志位于`build/prerelease-20261126-7`。初始四项复验1/4，逐项定位后完整验收先后为54/57、56/57、最终57/57，失败证据均保留。

### 最终验证与分发

- `cmake --build --preset release --parallel 4`成功，见`release-build.log`；后续仅重建修改过的测试目标，并重配CTest合成Git环境。
- 正式命令：`powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -Configuration Release -SkipBuild -SkipLive -CredFolder build/prerelease-20261126-7/unused-live-input`。最终退出0，CTest **57/57**，115.04秒；Broker允许／操作拒绝／read_secret拒绝／撤销／审计、示例ai-plan四条、列表14集合、folder-check及GUI启动均通过。
- 原始CTest：`build/acceptance-20261126-005620/ctest.log`；独立副本：`acceptance-final.log`、`acceptance-report-final.txt`。前两次报告另存，不仅依赖下轮会覆盖的`build/acceptance-report.txt`。
- 审计符号链接夹具因Windows权限不足明确SKIP。57个CTest条目通过不等于该夹具、真实桌面／多屏、安装、账号／ACL、客户端登录或provider通过。
- HEAD仍为`cc03051f01a01f043332f594ae7bfc7798b54542`，包含既有未提交R01–R08成果；版本登记`0.0.0.7`，显示／文件名`0.0.0-dev.20261126.7`。从全新`build/prerelease-20261126-7/payload`暂存，Inno日志明确报告引擎**6.7.4**，编译退出0；Authenticode状态`NotSigned`。

| 文件 | 字节 | SHA256 |
|---|---:|---|
| CredLedger-0.0.0-dev.20261126.7-windows-x64-setup.exe | 25,841,901 | `750EA9ACDA3488490F10CFBB4146EDE25BBDACFB24FF8930E4F8010E183F779F` |
| CredLedger-0.0.0-dev.20261126.7-windows-x64-portable.zip | 36,890,808 | `0112581213C65F0D22CE8959C017D2D975BEE0E7B1BBD2455EE73C368D9D237E` |
| payload/CredLedger.exe | 3,195,904 | `06D8316596831902FF583E7D4B31D44C40DDB23861656D0276FEE9EC94CE86F1` |
| payload/cred.exe | 1,586,176 | `87515BA356A1A1BF6E1030E81D768E36924E90A67923542FEA256D642E0DA3D7` |
| payload/CredWorkspaceHost.exe | 501,760 | `9A74DAC4F2F814D9A5CACE3C0F30602BC140FDB0FDDF6EE16BE0B60AA40DA2E9` |

三个EXE逐一匹配本轮Release，154个载荷文件逐一匹配其构建或源文件，含全部运行脚本、五个隔离脚本、Node24.16.0和同分发许可证。ZIP文件集合、各文件摘要与CRC通过；载荷示例严格校验0错误／0警告。清单为`payload-manifest.json`、`package-evidence.json`及`packages/SHA256SUMS.txt`，暂存／编译日志保留。

包未上传或实际安装，线上仍为旧.5；后续真实安装／升级／卸载由用户测试。产品仍221文件、30,729物理行，去空白／纯注释后27,191行；未达到一万行目标。本轮根目录15项，未清理用户内容。文档更新后重生成指南并做只读漂移、结构／链接和diff检查。

## 2026-11-26 连续完成R03–R08及最终复核

用户明确要求余下步骤自行连续完成，不再逐阶段等待“继续”。沿既有执行路线与冻结设计实施R03–R08，每阶段完成构建与定向验证后登记源码迁移，再进入下一阶段。所有既有未提交改动保留；本地脚本及证据在build/reuse-run-20261126，R03早期副本在build/reuse-r03-20261126。

### 完成内容与边界

| 阶段 | 实际实现 | 验证 |
|---|---|---|
| R03 | ByteReadResult/status/phase与固定缓冲读取；偏好、代理、权限界面资源分别映射错误；契约/最大修订扫描拒绝坏流前缀；日志和审计共用单备份轮转 | 基础/管线CTest2/2、编辑器/偏好管线1/1；0、SIZE_MAX、原字节、容量、读中增长、打开失败、坏流和轮转边界通过 |
| R04 | WIL接管控制器及独立宿主句柄；唯一Lease归还并发计数；借用秘密清理；桌面JSON进程壳；ChildEnvironment不修改父环境；Capture区分采集失败和业务退出码 | 定向CTest8/8；假CLI7场景；真实合成cmd的子环境/非零退出与清零检查；throwing-move类型按static_assert编译拒绝 |
| R05 | 所有产品和测试RunModal调用迁移到ModalOptions，删除旧签名/类名登记；唯一消息循环；纯几何边界函数；代理配置选择复用现有文件选择器 | 双语/编辑器CTest2/2，引导字段51、代理引导99、权限表单/签发通过；负坐标显示器边界和几何保持测试通过 |
| R06 | 主表只调用adapter.visible；领域保留原history/scope/类型异常；共享file/id比较和公开标签判据，阻止秘密/隐藏昵称进入普通引用标签 | 基础/编辑器CTest2/2，模型服务85、权限96、Git19项；原始scope真值表、异常短路、同ID不同文件及隐私回退通过 |
| R07 | grant过程必须status=0且显式boolean allow；畸形结果固定拒绝，业务deny保留code；stream:null正常bad_input；C++/Node同读模型向量但分别记录现行差异 | HTTP策略/Broker HTTP/Node管线/grant CLI契约CTest4/4；共享11输入及独立解码反例通过，无上游请求 |
| R08 | 同文件SharedIcon；主题Card显式半径/物理线宽，首页Rounded委托，保留LR_SHARED与GDI恢复顺序 | 9张前后BMP逐字节一致并目视PNG；首页153项通过，6帧半屏高度/滚动重绘差异0 |

R04最终边界复核发现Broker HTTP用例不应包含整套Platform接口。已将ScopedSecretWipe声明收窄到L2_2-SecretWipe.h，实际清理仍由平台实现；从用例移除windows.h，仅在原白名单加入这一个窄接口。依赖检查及其反例通过，未放宽整个目录。最后重新构建GUI/CLI/相关测试并运行基础、Broker HTTP、假CLI、双语CTest4/4通过。

### 证据维护与修复记录

- R01前全量审阅及深审继续冻结。各阶段before/after链解释当前源码；同文件后续变化不重新盖章旧结论。阶段表8项均为已验证，首批FR/UI五项仍单独记录。
- 更新完整函数Markdown/HTML/JSON、职责映射、当前粗筛与各级索引；新增环境块及秘密清理窄头均已登记。新状态类型、移动约束和所有权方法已按实际消费者核对，未创建通用关系或进程框架。
- 共享桌面PowerShell提取时保留原UTF8 BOM；早期去掉BOM导致Windows PowerShell解析失败，已恢复并由假CLI测试通过，错误输出不算成功验收。
- 新接口的旧测试消费者同步迁移；所有初次编译错误均已修复后重建。负编译探针首次有测试项目路径/编码配置错误，修正后只接受明确的ReadTask static_assert诊断，不把任意编译失败算反例通过。
- R08绘图前已有首页测试失败：把两个代理实例塞进同一个仅允许单实例的配置文件。测试改为两份合法单实例文件，仍验证有歧义时不启动、不猜目标并打开配置页；产品导航未修改。9张视觉前后基线来自此测试到失败前的截图，逐文件摘要完全一致，修正夹具后完整首页测试通过。
- R05首次权限UI命令使用错误测试参数，未作为通过；改用既有`--permission-forms`后表单与签发回归通过。

### 当前规模与最终检查

完整自有产品221代码文件、30,729物理行、29,200非空行，排除空白和纯注释后27,191行；JSONL954行另列。相比R02增加2个窄头、56物理行及63个非空非纯注释行。函数索引240文件2180记录，定义/匿名块1568；新增类型/失败结果/所有权接口使定义数增加，不能将函数数增长当成重复实现增长。相同函数体候选11组，当前全量粗筛1166对涉及773定义、795定义零命中；这是检索材料，非1166项可合并结论。

最终检查：应用边界0错误、边界三反例、功能映射240/240通过；完整/深审/实施规格Python共27反例通过；6项索引/复用CTest通过；全部生成器只读漂移、指南、结构/链接和diff检查通过。最终文档派生物在本条更新后再生成。根目录仍15项；本地.gitconfig未读取，build与缓存保留，不删除用户文件凑数量。

本轮完成的是R01–R08约定范围，不是“所有相似代码归零”或“所有机器验收通过”。仍保留容量政策、Node模型严格解析与兼容性、完整关系引擎、代理子表object_name稳定身份迁移和更大声明式布局的集中设计讨论。未重建Release/安装器，历史四项Release失败未重跑；未操作真实账号/ACL/provider/安装或提交推送。下一轮可直接从当前已验证状态和集中讨论清单继续，无需重复前八阶段。

## 2026-11-26 R02字段限制与字面路径匹配

按用户继续授权，沿AGENTS、中文任务表、STATUS、源码索引、JSONL契约及最终规格执行R02。只抽取已存在的匹配表达式，不提前实施R03读取策略或R05界面宿主改造。原未提交工作保留。

### 改动与差异边界

- 在FolderModel.h声明、FolderProjection.cpp实现field_or_child_matches：原field_matches或字面`/pattern/`前缀。数字后缀星号和JSON Pointer转义字符串保持原义，secret-*不额外匹配/secret-1/x。
- 六处消费者移除重复表达式：is_secret_field、is_readonly_field、is_hidden_field、WorkspaceFields::Restricted、FieldDialog::CanRemoveField及NetworkView::field_is_web_link。后三者各自保留秘密检查、必填/只读前置或链接白名单。规格已列前四处，全文检索补齐后两处；没有增加新规则。
- PermissionProjection::Restricted仍只对hidden调用field_matches；system_field仍用精确字段名和原字面前缀，不将任意契约字段名当成通配模式。未更改显式敏感复制、授权、审计或修订逻辑。
- 5个产品文件新增13／删除6行，物理行净增7，非空非纯注释净增5；新增1个公共定义和1个声明，六份重复表达式替换为调用。不是减行成果，也不以压缩代码满足一万行目标。

### 测试与问题处置

| 实际命令／检查 | 结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_foundation_tests cred_workspace_contract_tests cred_ui_tests --parallel 4` | exit0；初始build.log及恢复后current-recompiled.log在build/reuse-r02-20261125 |
| `ctest --preset debug --output-on-failure -R '^(cred_foundation_tests\|cred_ui_locale_tests)$'` | 2/2通过；日志ctest.log |
| 新增基础字段匹配检查 | 27行真值表覆盖空值、相等、正整数/零/非数字后缀、字面星号、~0/~1、斜杠；另覆盖独立限制集合、7类派生只读、隐藏编辑字段和链接拒绝 |
| 工作区测试`--generic-editor` | 47项通过，字段增删及隐藏保护 |
| 工作区测试`--model-services` | 85项通过，嵌套引用只读、敏感复制确认、保存/取消及链接行为 |
| 工作区测试`--shared-passwords` | 61项通过，掩码/显式复制及单修订写入 |
| 工作区测试`--permissions-ui` | 96项通过，权限展示与引用导航 |
| Python complete/deep/execution-spec测试 | 7＋7＋13＝27项通过；多阶段源码迁移链和缺失中间阶段拒绝新增反例 |
| 6项索引/复用定向CTest | 6/6通过；日志maintenance-ctest.log |
| 函数索引/职责/候选/全量/深审/实施/替换报告生成器`--check` | exit0；冻结证据与当前源码按R01→R02链衔接 |
| function-map、指南生成/只读检查、结构/链接、diff检查 | exit0，文件覆盖238/238；结构0错误、57项历史/外部说明 |

模型服务UI最初在“引用查看窗口应为只读”失败，重复一次一致。第一次旧源码对照因Copy-Item保留旧修改时间未触发重编译，不作为基线证据；随后显式更新时间，日志确认重新编译旧实现，仍在同一断言失败。实际契约ID标题为“唯一标识 ID / Unique ID”，旧测试仅查英文ID开头。修正为核验引用窗所有EDIT控件只读且没有保存按钮，完整85项通过；产品只读逻辑未修改。

共享密码测试另有旧假设：强制SSH分组标题存在。当前type_view会省略非当前类型分组；改为核验SSH组未展开、私钥口令编辑控件不可见，完整61项通过。不把隐藏分组改成显示来迁就测试。失败日志和修正后日志均保留本地。

### 当前数量与后续

实际产品219文件30,673物理行、29,136非空行、27,128非空非纯注释行；打包JSONL954行另列。函数索引238文件2144记录＝1248命名定义＋602声明＋284lambda＋9脚本块＋1嵌入声明，共1541定义／匿名块。当前1,186,570次比较、1110候选、759个命中/782个零命中；50职责组增加本阶段具体消费者，覆盖430个不同定义、446成员记录。新增函数自然可能增加粗筛候选，候选数不是重复实现数。

旧全量初审/深审及R01摘要不改写；本轮新增5条已验证迁移，允许同文件再次变化。R01、R02已完成，剩6阶段，下一步R03。根目录15项，本地.gitconfig未读取，build和缓存保留。未重建Release/安装器、未处理历史四项Release失败、未真实账号/ACL/provider操作、未提交或推送。

## 2026-11-25 R01既有入口复用与审阅基线维护

用户继续授权推进。沿AGENTS→中文任务表→STATUS→源码索引→JSONL契约与最终实施规格执行R01，保留所有既有未提交工作。只做已明确等价的入口替换，未扩展到R02。

### 产品替换与语义

- Broker移除RequestId，BrokerAuth移除RequestString及迁移7处调用，统一使用已有json_string。缺失、非对象、非字符串不转换成文本；认证/授权顺序和错误码保留。
- AppContext::log_path委托DefaultLogPath；两者均来自cred_audit_dir，原环境来源优先级保留，不创建目录或打开文件。
- find_current_row借用find_unique_row扫描，继续使用field_raw(id)谓词。墓碑先参与唯一性，再决定是否返回；空ID保持旧行为，没有套用拒绝空ID的find_unique_id；返回地址仍属于原current_rows容器。
- 四份实施前副本保存在build/reuse-r01-20261125。逐文件对照为新增16、删除29，净减13物理行；删除2个命名辅助、新增1个lambda，定义／匿名块净减1。

### 审阅证据维护

原全量1111对候选／780个零命中与282条深审保留为R01前冻结基线。新增reuse-analysis-baseline.json存放原输入、源码摘要与历史行界；实施回执登记四文件before/after和已验证阶段。Python与Node共用各自的小校验器，拒绝未登记变化、未验证阶段、after与实施证据不匹配、当前内容不匹配以及基线摘要变化。生成报告同时记录基线、回执与校验器摘要。

当前索引／粗筛仍从实际源码生成：238文件、2142记录，1247命名定义、601声明、284lambda、9脚本块、1嵌入声明，共1540定义／匿名块；1,185,030次比较产生1109对候选，760个命中、780个零命中。相同体由14组变15组，新增一组是共享扫描器的局部ID谓词，不是扫描循环重复。更新函数说明、导航、阶段状态和离线指南。

### 实际检查

| 命令／检查 | 结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_foundation_tests cred_broker_tests cred_broker_auth_tests cred_broker_http_tests --parallel 4` | exit0，日志build/reuse-r01-20261125/build.log |
| `ctest --preset debug --output-on-failure -R '^(cred_foundation_tests\|cred_broker_tests\|cred_broker_auth_tests\|cred_broker_http_tests)$'` | 4/4通过；请求ID错类型、空ID、墓碑歧义及原容器地址反例在内；日志同目录ctest.log |
| `complete_reuse_review_tests.py`、`reuse_deep_review_tests.py`、`reuse_execution_spec_tests.py` | 7＋7＋11＝25项通过，exit0 |
| 定向CTest：function_inventory_view、function_similarity_view、reuse_review、complete_reuse_review、reuse_deep_review、reuse_execution_spec | 6/6通过；Node快照六场景含于实施规格检查 |
| function-inventory、function-similarity、reuse-candidates生成器`--check` | exit0，完整清单／职责／当前粗筛无漂移 |
| complete-reuse-review、reuse-deep-review、reuse-execution-spec、reuse-review生成器`--check` | exit0，旧基线与当前实施衔接一致 |
| `source-metrics.mjs`与语法注释扣除盘点 | 产品219文件30,666物理行；非空29,130，非空非纯注释27,123；JSONL954行另列 |
| `generate-guide.mjs`／`--check`、`structure-check.mjs`、`git diff --check` | exit0；结构0错误、57项历史／外部说明 |

维护中出现两项旧断言文本不符：源码漂移错误由“过期”改为明确的“源码指纹已变化”，旧“1058对待审”文字已改标历史专项余量；对应测试更新后通过。未放宽拒绝源码漂移或覆盖完整性检查。首次只读搜索使用Windows不展开的路径通配符，改为rg的glob筛选后完成核对。

根目录仍15项；原本地.gitconfig未读取，build与脚本解析缓存保留本地。原5项首批实施与本轮R01分开计量：8阶段已完成1个，剩余7个，下一阶段R02。未更新Release或安装器，历史四项Release失败未重跑／未宣称修复；未执行真实账号、ACL、provider、安装、提交或推送。

## 2026-11-25 统一接口与实施顺序定稿

用户继续要求推进。沿AGENTS、中文任务路线、当前STATUS、深审矩阵和五组提案，三位专项代理在现有消费者上定稿A/C、B/E、D接口，主代理合并实施顺序。本轮不再重复扩大全量检索，也未提前替换产品。

### 设计结果

- A/C规格8接口约定、8迁移、21向量；B/E规格6接口、16迁移、21向量；D规格7接口、15迁移、12向量。合计21接口/类型约定、39迁移记录、54个未来验收向量。记录包含类型、既有API或测试契约，不等于新增21个生产函数；同一文件可参与多个迁移。
- 使用小型ByteReadResult＋status/phase保存错误映射，失败bytes空、按固定缓冲读取，不按完整文件大小预分配；旧无上限消费者暂不强加上限。文件读取完整性和读中增长错误明确为correction。
- 字段匹配、WorkspaceAdapter.visible和ModalOptions保留现有边界；旧模态签名只作过渡桥，最终只有一个消息循环。FieldDialog仍按confirm_dirty_close选择Host/Dialog，不固定成某一模式。
- 引用先复用现有FileReferenceTarget及唯一查询；只统一is_public_label_field判据，不改变Nick/field_raw原本不同的类型转换。保护标签和稳定选择迁移明确单列修正。
- grant进程失败后的allow拒绝、stream:null正常bad_input拒绝分别设计测试；合法deny仍保留业务code。Node/C++模型差异先用共同向量记录，未声称运行接口已经统一。
- 资源owner、worker票据、私有桌面进程I/O保持分工；同步cmd可靠结果和ChildEnvironment改造另列correction。当前所有权语义不扩大成统一终止所有子进程。
- 8阶段覆盖10工作组：R01既有文本/日志/查询、R02字段匹配、R03读取、R04任务资源、R05模态/选择器、R06领域投影/引用、R07跨语言协议、R08局部绘图。R05不等待不相关环境块改造，只在共享任务接口变动时协调。

### 交叉核对与验证

UI专项交叉核对D，确认WIL traits、票据归还和模态无错误依赖；运行专项交叉核对A/C，确认业务deny保留，补显式phase映射：exists失败existence、类别/大小失败size、打开失败open、读中失败/增长read。源摘要只固定实际源码/测试；导航页等参考资料摘要保留在referenceSnapshot，不伪称导航新增链接改变了产品语义。

| 检查 | 结果 |
|---|---|
| `reuse_execution_spec_tests.py` | 5组反例通过：完整、依赖环、遗漏工作组、源码漂移、模糊行为类型 |
| `generate-reuse-execution-spec.py --check` | 五组接口、8阶段及实际源码摘要一致 |
| `reuse_execution_spec_tests.mjs` | 接口/迁移/向量、工作组覆盖和文档结构一致 |
| 既有全量/深审/实施回执检查、CMake配置及相关CTest | 只读检查通过，未构建或运行产品 |
| 指南生成/只读核对、结构与diff检查 | 最终通过 |

接口定稿不等于实施完成，54向量未作为生产行为测试运行。原5项已验证改动以既有回执为准，新8阶段均尚未执行。本轮没有真实账号/ACL/provider、安装器、提交或推送操作；产品源码摘要及219文件30,679物理行/1541定义计数保持原值。

首次结构检查将未围栏的PowerShell`[string[]]`签名识别为链接引用，报告1项失败；已修正生成器将全部接口签名放入代码围栏，随后重新生成并完成最终结构检查。未修改检查器放宽规则。

## 2026-11-25 未决项深审与统一接口提案

用户确认继续，保持先核对/统一设计后实施的顺序。本轮原282项（66对候选和216个零命中函数）分别进入事件、数据、运行专项，完整展开函数、lambda owner、关键调用者及共享入口，不再仅根据签名或片段作判断。产品源码不改，原5项已验证实施不回滚。

### 深审结果

- 事件片97项/28矩阵、数据片109项/24矩阵、运行片76项/16矩阵，合计282项/68矩阵。每个原未决ID唯一映射到含触发、读取、写入、副作用、生命周期、失败、公共部分和保留差异的矩阵。
- 87项shared-core只确认可以提取的明确片段；172项keep-domain保留有意义的领域分支；23项design-choice对应11个分片设计问题。不是87个独立重构任务，也不是所有逻辑已证明运行等价。静态深审完成后，实际实现仍需相应构建与反例验证。
- 用户集中设计清单归并为5组：有界I/O/完整读取结果、契约呈现/模态选项、跨入口输入/成功判定、进程任务与环境生命周期、稳定身份/引用选择。给出具体接口形状和建议边界，仍为提案，不声称用户已认可。
- 单独登记现行差异：ServiceApi对stream:null的预检查与后续value<bool>不一致；同步run_command_capture没有完整区分部分WinAPI失败；Node grantCheck不独立检查exit status而placementAllows会检查。另有load_contracts/max_rev_for_key未检查结束后的in.bad。均未做故障注入，不宣称已复现；不将改进错误处理混作纯等价重构。
- 主代理独立核对ReadTask、RunModal、ToolLayer、两类Controller、ServiceApi和Node授权链；使用MSVC编译`tests/integration/reuse_move_traits_probe.cpp`，确认当前四种Result<T>可无异常移动，throwing-move T的反例为false。只编译独立对象，不启动线程或链接/运行产品。未来T仍需类型约束或RAII worker票据设计；不能由此推导全部并发安全。
- 事件和数据专项交叉核对统一提案：补stat_failed；明确via一层、recursive无固定深度且visited防环、through按三元组防环；保护搜索/普通复制同时保留显式敏感复制的确认、审计和清理。修正文案而非改变产品行为。

### 实际验证

| 命令/证据 | 结果 |
|---|---|
| `python tests/integration/reuse_deep_review_tests.py` | 7组反例通过：缺项、矩阵错配、缺少具体余证据/设计选择、分支缺字段和坏源行 |
| `generate-reuse-deep-review.py --check`及Node深审检查 | 全部282ID和矩阵对应、输入/证据摘要及派生文件一致 |
| 独立type-probe配置/编译 | exit0；日志`build/reuse-deep-review-20261125/type-probe-build.log`。4种当前移动断言+1种反例，不是产品构建 |
| 主CMake重新配置＋5项索引/复用/全量/深审CTest | 5／5通过，全部为只读检查 |
| 指南生成/漂移、结构/链接、`git diff --check` | 最终通过 |

本轮未运行产品回归、实机账号/ACL/provider或更新安装器；不借用过去产品PASS声称验证新方案。原初审和60对历史回执仍保留，不重写旧快照。产品219文件30,679物理行、JSONL954行、1541定义/匿名块保持；根15项，一万行目标仍未达。下一阶段按五组提案收敛设计，再安排小批实现及对应测试。

## 2026-11-25 全量职责初审与统一设计顺序

用户指出应先完成整体核对，再做复用优化，以减少遗漏。本轮停止剩余9项产品替换，保留此前5项已完成改动。沿AGENTS→中文入口/STATUS→源码与JSONL契约→当前完整候选，三位专项子代理按文件对分片，核对完整当前1111候选和780个零命中函数，不使用前20对或top3截断。

### 结果与边界

- 三份当前快照初审JSON：foundation 357对/243函数、presentation 373对/278函数、runtime 381对/259函数，ID分工无重漏，所有记录含理由和源码对照。共同原因可以按族归并，但每个pair有独立记录。
- 候选初审为3 direct、273 partial、769 retain、66 uncertain；3 direct中两对关联同一个请求字段读取方向，不等于3个独立方案。零命中173 possible-reuse、391 distinct-role、216 needs-deeper-review。distinct-role表示本轮未确认需替换的对象，不是永久无复用价值。
- 282条明确需要深审，尤其大消息过程、事务内部和异步生命周期。代理只查看到职责/边界而不足以证明内部等价时，必须保留未决。全量记录覆盖不能当成全量逐行、全调用链、形式化或运行行为等价证明。
- 分片提出34个方向，统一清单无重漏归为10组：JSON/文本、字段路径、文件读取、日志审计、查询投影、窗口布局、选择器/路径、进程生命周期、跨语言政策、局部绘图。不是34个或10个已批准实施任务；先补深审再设计接口。
- 主代理抽查日志路径、RequestId、字符串替换、Contains、布局、审计读/导出及长Proc等记录。发现ReplaceAll仅为匿名命名空间私有实现，修正“已有公共接口”表述；微小Contains同义也不自动作为实质优化。缺少具体对照ID的possible-reuse被退回：有证据的补ID，4项找不到第二实现改待深审，不填无关对象凑覆盖。
- 零命中可引用公共接口声明作为关系证据，但声明不进入1541定义分母；验证器对此分别计数。当前5项实施回执和首轮60对历史证据均保留原快照，不重新盖章。
- `CRED-REUSE-DESIGN-DISCUSSION.md`继续积累用户设计议题。技术深审先由代理处理，只把确实需产品取舍的部分集中讨论；当前retain不是永久不可共享。

### 本轮验证

| 命令／对象 | 实际结果 |
|---|---|
| `python tests/integration/complete_reuse_review_tests.py` | 7组反例通过：缺项、重复、无效证据、缺少对照、源码漂移、未决保留、声明不增加分母 |
| `generate-complete-reuse-review.py`及`--check` | 当前1111/1111 pair与780/780零命中完整，输入摘要及派生物一致 |
| `complete_reuse_review_tests.mjs` | 快照、全部ID、计数、34方向/10组分区和文档一致，通过 |
| 既有索引/复用回执Node检查及生成器`--check` | 当前源码与原实施状态保持一致，通过 |
| CMake重新配置、相关只读CTest | 注册新完整核对检查；未构建或执行产品测试 |
| 指南生成及`--check`、结构检查、`git diff --check` | 最终通过；历史/外部链接说明不作失败 |

本轮只改审阅工具、文档和测试注册。产品源码摘要逐文件保持原样；不操作真实账号/ACL/provider，不重打安装器，不提交/推送。根15项，产品219代码文件30,679物理行，JSONL954行，1541定义/匿名块均保持。旧完整Release失败未解决。下一步先深审282项并完善10组共同设计，之后再按依赖实施，不继续边审边替换。

## 2026-11-25 首批直接复用实施与用户设计积累

用户同意进入下一步，并要求将暂不复用的相似项积累，之后集中请其提供设计。本轮沿AGENTS→中文入口／STATUS→对应分层索引→替换设计及JSONL/工作区契约，实施已交叉审查的5个direct方案；不将候选数量解释为已确认可替换数量。

### 实施范围

- FR01：L2 `json_true`取代WorkspaceController::Flag和WorkspaceModule::B；非对象／缺字段／非布尔为false，状态白名单及SuccessfulScript的code/exit_code仍留调用方。没有替换行为不同的obj.value布尔读取。
- FR02：State私有函数删除，CanStart/CanClose/Poll直接复用现有json_string；Poll非空state校验不变。
- FR03：PermissionDuration::FormatUtc供PermissionDialog和PermissionForms共用，删除两份Time；保留time_t转换、gmtime_s/strftime及原失败处理，不合并本地时间或严格解析器。
- FR04：Platform::path_exists_without_reparse取代Plain/PlainPath；仅当前路径GetFileAttributesW成功且无REPARSE位成立。目录边界／manifest／ACL等判定仍独立，不宣称全路径安全。
- UI-01：MakeEditableField只初始化key/label/type/access；代理导览和开发空间表单复用，required、applied只读、options和显示顺序仍由各自设置。
- 子代理只读复核新增调用链；另整理10项设计讨论积累（文件读取、秘密生命周期、标签保密、主表筛选、进程I/O、环境、跨语言模型、滚动、类型读取、日志审计）。每项保留具体例子、阻碍、替代方向和待集中讨论问题，均未标成用户已认可。

### 计量与追溯

首批从7个局部实现收敛为4个共享实现，定义净减少3个；源级定义／匿名块由1544变1541，含1249个命名定义、283lambda和9脚本块。新增3个声明，完整索引仍2143项、238文件。产品219代码文件由30,667变30,679物理行（+12），去空白/纯注释由27,127变27,135（+8）；JSONL仍954行。新增注释／声明与共享函数完整展开，因此本轮不能记为减行。一万行目标仍未达，根仍15项。

原审阅JSON保留当时成员、行号和结论。`reuse-review-baseline.json`保存首次候选与源码摘要；`CRED-REUSE-IMPLEMENTATION.json`单独登记当前实现和验证摘要。当前重新粗筛1541函数、1,186,570次比较、1111候选、761命中／780未命中。历史60对核对和1058待审属于首次1118候选基线，不机械转移结论或重新盖章旧评审。

### 实际验证

| 命令／证据 | 结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_pipeline_tests cred_workspace_contract_tests --parallel 4` | exit0，日志`build/reuse-direct-step-20261125/build.log` |
| `cred_pipeline_tests.exe` | 91项通过，含严格布尔的非对象/类型反例与普通文件／目录／缺失路径 |
| `cred_workspace_contract_tests.exe --guided-editor` | 99项通过，含字段默认值、双语、固定UTC闰日／2038后／3000年结果及实际代理二级流程 |
| `cred_workspace_contract_tests.exe --permissions-ui` | 96项通过 |
| `cred_workspace_contract_tests.exe --ai-workspace-module` | 17项通过 |
| 两种索引、粗筛及替换汇总的只读检查；Node视图/复用回执检查 | 通过，当前实现与冻结评审分别验证 |
| 应用边界／WorkspaceAdapter反例、文档指南和结构／diff检查 | 通过 |

此处路径查询只做合成普通文件／目录／缺失反例，未执行真实junction或ACL专项；没有将属性检查当作完整安全保证。未重打安装器、运行完整Release或修改真实账号／凭证／provider。历史四处Release失败仍开放。

## 2026-11-25 全量粗筛与分专业替换设计

用户提出“遍历全部列粗匹配→子代理核对→专业代理设计替换”的顺序。本轮据此完成全量自动粗筛和第一批源码核对／交叉设计，不把设计阶段冒称完成产品优化。

### 执行与证据

- `generate-reuse-candidates.py`对1544个定义／匿名块执行1,191,196次两两比较，原语法索引的声明不计入。粗筛通过名称、词组、调用交集及同语言结构；不设每函数top3截断。跨语言和PowerShell仅用名称／调用线索；C++头文件与实现同池。结果1118对、766个函数命中、778个未命中，942对在同一旧职责组之外。每个定义保留命中表或零命中状态，后者不是“无相似”证明。
- 三位专项子代理分别处理基础／存储／安全、UI／字段／投影、运行／授权／隔离。合计复核S01–S50，新增候选首批60对：7对partial、53对retain；其余1058对待逐对核对。职责组核对是阅读代表实现和消费者，不等于每组全部成员逐行批准。
- 形成14项可追踪设计：5项direct、8项partial、1项uncertain，全部`proposed-not-implemented`。每项包含具体对象、接口、归属、迁移／删除路径、保留语义、验证入口与依赖。设计合并度不能等同于函数数量或预估删行数。
- 交叉审查覆盖全部14设计。RT01补stdin重定向模式，RT02补先保存错误再释放句柄；UI-03保留invalid scope以及JSON类型错误，UI-02不扩大通配符与子路径。FR08仅借用字符串清零，不增加秘密副本。RT03环境块及UI-B01引用标签保护差异单列行为变更，不混为等价抽取。
- 三份独立JSON审阅保存源码／候选快照；汇总器拒绝失效快照。全量粗筛Markdown与机器JSON、汇总设计、各级INDEX和中文入口连接起来。产品源码和安装包本轮均未改。

### 索引修正与验证

扩展粗筛到PowerShell时发现原AST输出UTF-16字符偏移被当作UTF-8字节位置，中文前缀会使函数体切片失准。修正适配器为LF归一化源码的UTF-8字节偏移，含BOM；嵌入C#记录正文起点。新增中文／emoji／BOM及嵌入正文精确切片反例，函数数量仍为1544、索引总项仍2143。

首次粗筛发现统计使用defaultdict读取零命中项时误增键数，导致命中数错误地等于全部定义；在交付前改成只读get并加入2命中／1未命中的固定反例。最终766／778按实际每函数pairIds核对，不沿用首次临时数字。

| 本轮命令 | 实际结果 |
|---|---|
| `python tests/integration/function_inventory_tests.py` | 5组通过，包含扩展的中文／BOM定位反例 |
| `python tests/integration/function_similarity_tests.py` | 7组通过 |
| `python tests/integration/reuse_candidate_tests.py` | 4组通过：零命中、无截断、跨语言弱证据、常量保留 |
| 全索引、职责、粗筛、汇总生成器的`--check` | 最终派生物与输入一致，均exit0 |
| `function_inventory_view_tests.mjs`／`function_similarity_view_tests.mjs`／`reuse_review_tests.mjs` | 文件／函数覆盖、快照、计数、证据位置、候选和交叉审查一致，通过 |
| CTest仅筛选上述3个Node检查 | 3／3通过；没有运行产品或实机测试 |
| 指南`--check`、结构检查、`git diff --check` | 最终通过；历史外部链接仅说明，不作为失败 |

本轮没有重跑产品构建；未声称验证未实施的替换方案。前轮产品219代码文件30,667物理行（去空白／纯注释27,127）、JSONL954行仍适用，根15项。历史四处Release失败、旧安装器与真实账号／ACL验收仍未解决。下一批依照替换方案先处理5项小范围同义替换，同时继续核对剩余候选；不能直接批量合并1118对。

首次结构检查指出两份新生成设计文档缺少标准版号／状态／来源元数据，已修正生成器后重生成并复核；此记录保留首次失败，不将其混作通过。

## 2026-11-25 语义相似清单与首项合并

用户要求将相似性清单做得足够具体，避免只统计相同函数体而漏掉职责重复。沿已读取的AGENTS→中文入口／STATUS→分层索引→JSONL／工作区／桌面契约继续核对。此次不是安装包交付或全量人工语义审计。

### 交付与实际修改

- `function-similarity.json`维护50组明确成员，生成器输出职责Markdown、JSON和可搜索HTML。每组含具体函数位置／角色／规范、共同职责、差异、复用出口和验收重点；成员记录源码指纹、签名及调用者候选。分层列出1544个定义／匿名块中422个进入职责组、1122个未分组；共438条组成员。另列35对结构检索候选，不作为语义重复结论。全索引仍为238文件2143条：1252命名定义、598声明、283lambda、9脚本块、1嵌入C#声明。
- 结构检索在相同语言内比较标识符重命名后的token序列，保留常量／运算符，用名称或调用交集过滤；C++头文件与实现同池。它是正则启发式检索，不是完整语义等价证明。源码语法提取仍由原语法索引负责。
- 将`GatewayController::Quote`、`WorkspaceController::Quote`合并为L2平台层`quote_process_argument`。参数引用与进程所有权解耦；不同超时／析构策略保留。独立WorkspaceHost的链接边界及Git的cmd语义不强行合并。
- 新增Windows `CommandLineToArgvW`回读，覆盖空值、空格、尾反斜杠、引号及中文路径；无真实进程启动。新增7组生成器反例及Node职责检查；Node检查接入CTest，核对规则／源码／索引指纹、成员覆盖及全部未分组搜索。自动重生成不等于人工审核。
- 所有新文件进入所属INDEX，中文入口、源码入口、函数审阅及功能映射相互链接，离线指南同步生成。用户原有未提交修改保留。

### 本轮验证

下列命令使用本机Python3.11、Node及Visual Studio bundled CMake；每项退出码为0。

| 命令／入口 | 结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_pipeline_tests cred_workspace_contract_tests --parallel 4` | 三目标构建通过，日志`build/function-similarity-20261125/build-final.log` |
| `cred_pipeline_tests.exe` | 76项管线断言，含7个新增参数往返输入，通过 |
| `ctest --preset debug --output-on-failure -R '^(cred_pipeline_tests\|cred_proxy_runtime_tests\|function_inventory_view_tests\|function_similarity_view_tests\|function_map_check\|function_map_tests\|workspace_adapter_boundaries)$'` | 7／7通过，日志`build/function-similarity-20261125/ctest.log` |
| `python tests/integration/function_similarity_tests.py` | 7组反例通过：重命名结构、常量／运算符、失效／重复成员、覆盖集合、头文件跨实现候选 |
| 全索引／职责生成器`--check`及两份Node view检查 | 当前源码、提取器、职责规则及输出一致；离线搜索通过 |
| `function-map-check.mjs`／`function_map_tests.mjs` | 41业务组、238／238产品文件、缺失／重复／失效反例通过 |
| `application-boundaries.mjs`／`workspace_adapter_boundary_tests.mjs` | 应用边界及主表／L5三类回归反例通过 |
| `generate-guide.mjs --check`／`structure-check.mjs`／`git diff --check` | 最终同步和差异检查通过；结构检查的历史／外部说明不作失败 |

首次结构检查发生在指南重生成前，只报告`docs/guide/index.html`及`manifest.json`过期2项；同步后按上述最终检查确认，不将首次失败记为通过。已有四处完整Release失败本轮未重跑、未解决；本轮没有生成新安装器，也没有真实账号／ACL／provider操作。

### 规模与未完成范围

当前219产品代码文件30,667物理行；其中空白1,538、纯注释2,002，去除二者后27,127行（混合注释／代码行仍计一次，含预处理与括号）。JSONL另计954行，代码加数据31,621行；仍未达到少于一万物理行目标。根15项。14组相同函数体、50组职责对照和35对结构候选是不同口径，不能相加为“重复函数数”。下一步优先核对S02严格布尔读取、S11有限文件读取、S13唯一定位、S36字段定义和S42引用选择；1122个未分组函数仍须按分层名单继续审阅。

## 2026-11-25 总索引与主表初始化解耦

用户询问完整索引是否进入`Index_1-All.md`并明确要求开始真正整合复用。检查确认该文件此前不存在：前轮只有`docs/guide/function-index.html/json`与src索引入口。本轮按用户指定名称补生成完整Markdown，并实施主表与初始化两条调用链的解耦。沿AGENTS→中文入口／STATUS→分层索引→共享工作区／JSONL与配置规范→实际调用路径核对，不将清单生成当作代码已优化。

### 代码与索引

- `generate-function-inventory.py`现同步生成仓根`Index_1-All.md`、HTML、JSON，Markdown逐文件列完整签名和位置。当前238产品文件共2143条：1253定义、597声明、283lambda、9脚本块、1嵌入C#声明。原生隐式／动态生成代码不在源级枚举范围，名称匹配调用候选仍非类型解析后的调用图。
- 新增L2 `WorkspaceAdapter`窄接口：只传快照、路径、同步编辑上下文和运行展示值。权限／Git／中转分别实现自己的投影／编辑回调，L5选择并注入。FolderUi后台只复制project函数与来源路径，不捕获窗口或runtime；运行展示在UI线程执行。Controller不再调用三领域编辑器，窗口取消、CAS和刷新定位仍沿原流程。
- 保留同功能重复设置时的幂等，避免已分组快照二次投影。SSH密钥展示仍调用原SshKey安全读取模块，这是明确的凭证内容能力，未为消除依赖复制实现。
- `seed_grant_partitions`、`seed_git_configs`、`seed_gateway_configs`回到各L3模块；L5负责目录／模板与调用顺序。共享`seed_config_records`、`seed_text_file`、`workspace_seed_rows`和原文件名编码，保留存在即跳过、锁内重查、Git一文件多ID、原端口顺序和多路由语义。新手更严格的单路由候选未替代旧初始化逻辑。
- 新增边界规则拒绝主表回引三领域编辑／投影，拒绝L5直接写路由、授权分区及Git URL派生；三条独占副本反例验证规则确实拒绝。现有源码／根项检查允许用户指定的总索引，根仍小于16；并非删除文件凑数。

### 构建与验证

日志在`build/workspace-decoupling-20261125/`。第一轮编译在移除跨领域include时暴露SSH读取仍需要SshKey声明，恢复真实依赖后通过；新增seed测试曾缺FolderSupport include，补齐后通过。失败日志保留。最终Debug目标`CredLedger cred_ui_tests cred_workspace_contract_tests`构建exit0，未全仓Release或重编安装器。

| 检查 | 当前结果 |
|---|---|
| `--proxy-ui` | exit0，39项；显式适配器、取消、运行展示及重复设置幂等 |
| `--git-ui` | exit0，19项；领域适配与原编辑／writer |
| `--permissions-ui` | exit0，96项；权限适配及原关系／历史 |
| `--workspace-seed` | exit0，70项；数据关系／既有字节保留，加锁冲突、新文件、多ID与require-new反例 |
| `--guided-editor` | exit0，91项 |
| `--folder-scroll` | exit0，179项、34帧，changed_pixels全部0 |
| `node tests/integration/workspace_adapter_boundary_tests.mjs` | exit0，真实基线与三条禁止回退的反例 |

本轮没有改变JSONL／授权／网络协议，没有真实账号、ACL、provider或已安装Git修改；前轮Release四处失败保留。公共主表仍有按功能展示控件的分支，目录归属／全部人工语义审阅和C++／Node路由对等不是本轮已完成事项。产品219文件30,668物理行，比前轮增加64行用于显式接口和领域边界，不冒称通过挪文件达到缩减；JSONL954行，根15项。未提交／推送。最终相关CTest7／7（双语2.21秒、总4.43秒）；Python语法反例5组、总索引／指南只读漂移、结构及diff均exit0，结构0错误／56历史或外部说明。总索引与HTML／JSON逐条ID一致已检查。

## 2026-11-25 逐函数清点与复用实施

用户再次明确要求清单与规范对照后直接实施解耦／复用。先沿AGENTS→中文任务表／STATUS→源码索引→JSONL／共享UI／桌面规范读取，再从语法树提取函数和调用文本；不继续把上一轮41功能组／237文件登记当作逐函数结果。

### 交付与代码修改

- 新增`CRED-FUNCTION-AUDIT.md`说明，`docs/guide/function-index.html`可按名称／文件／类型／功能组搜索，完整JSON保留全部2121条。237产品文件全登记，217个C++／JS／PS代码文件解析，20资源文件另外登记；含PowerShell静态Add-Type里的1条C#声明。
- 1247命名定义、588声明、276匿名函数、9PowerShell脚本块、1C#声明。语法树保留C++条件编译分支、默认／删除定义与匿名回调；不枚举编译器隐式函数或动态生成代码。调用者／被调用者只列名称匹配候选，不冒充类型解析后的精确图。各条默认“未逐项人工审阅”，实际候选决策在说明中逐组列明。
- 对照原行为合并8处顶层字符串读取为`json_string`，不扩大成field_raw的数值／对象转换或JSON Pointer语义；合并4处权限摘要为`dialog::JoinValues`，保留空元素分隔行为。
- 共享`gateway_config_files`从有效目录快照收集非墓碑的唯一物理配置路径，首页和开发空间共用；修复后者多配置时自动取第一项的问题。保存、授权、实际启动和账号行为保持原有边界。
- 剩余14组相同函数体候选逐组记录保留理由：重载接口、局部谓词、领域阶段差异和秘密清零生命周期。近似实现不能靠哈希证明相同，公共主表领域依赖、L5配置生成、Node/C++路由对等仍待后续设计／行为核对。

### 解析工具与失败保全

Tree-sitter Python依赖安装在忽略目录`build/function-inventory-deps`，固定版本见`function-inventory-requirements.txt`，没有修改全局Python或产品运行依赖。PowerShell仅执行AST提取器，不执行被解析产品。最初提取器UTF8无BOM在Windows PowerShell5被错误读取，改工具自身为UTF8 BOM后解析成功；其余源码不改编码。C++的WINAPI/CALLBACK/APIENTRY按等宽空格处理，默认空初始化引起的52个已知grammar missing节点明确记下；其余解析ERROR/missing直接失败。

初次语法反例发现JS属性名未识别与测试未给PowerShell执行策略，已修正；离线页初次JS换行字符串语法错误已修正并加VM搜索过滤测试。首次产品构建因WorkspaceModule缺GatewayConfig声明失败，补显式include后构建通过。日志保留于`build/function-audit-20261125/`及前期`build/function-inventory-*.py`。仅删除本轮工具生成的精确pyc，路径核对在工作区内；测试禁止写字节码，未清理其他缓存。

### 当前验证

| 命令／检查 | 实际结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests cred_folder_validation_tests --parallel 4` | 最终exit0；原失败及修复后日志分别保留 |
| `cred_workspace_contract_tests.exe --guided-editor` | exit0，91项；包含严格读取复用、摘要空元素和代理来源去重／墓碑／坏快照 |
| `--permissions-ui` | exit0，95项；四处摘要复用后的实际权限页 |
| `--ai-workspace-module` | exit0，17项；新增多代理配置下的二级表单不得默认选第一项 |
| `--proxy-ui` | exit0，37项 |
| `cred_folder_validation_tests.exe` | exit0，新增字符串／非字符串／缺字段／非对象／Pointer不解析反例 |
| 相关CTest：双语、目录校验、功能清单、清单反例、函数索引 | exit0，5／5，总2.65秒；双语2.32秒。仅验证进程PSModulePath设Windows系统模块目录 |
| `python tests/integration/function_inventory_tests.py` | exit0，5组；C++重载／模板／默认删除／lambda／指针声明，JS方法，PS嵌套，C#原生声明和错误解析 |
| `python scripts/dev/generate-function-inventory.py --check` | exit0；源文件及提取器摘要、符号表相符 |
| `node tests/integration/function_inventory_view_tests.mjs` | exit0；完整文件／摘要、HTML与JSON一致、JS语法、搜索与功能／类型过滤 |
| `node scripts/checks/application-boundaries.mjs` | exit0，0错误 |

本轮没有运行完整Release／SkipLive、真实账号／ACL／provider或重编安装包；前轮四处完整验收失败不因此关闭。源码仍未提交／推送。产品218文件30,604物理行（从本轮前30,637减少33行），JSONL954行，根14项，一万行目标未达。收尾修正表达式体箭头函数的调用提取，并将PowerShell成员调用／动态命令标记纳入；重新生成后语法5组反例、索引摘要／搜索过滤均exit0。指南生成、只读漂移、结构与diff检查exit0，结构0错误／56历史或外部说明。不能以生成清单替代全部人工审计。

## 2026-11-25 功能规范与复用清单

用户要求按功能清单对照规范，减少复用／解耦遗漏。先核对AGENTS→中文任务入口→STATUS→L0–L5索引→已确认设计、JSONL／共享UI／目录关系／Proxy-Git／权限／桌面规范，再检查公开接口及实际消费路径。原INDEX并非没有任何功能说明，但多数按文件／层号登记，缺少系统的功能到规范与复用对应关系。

### 本轮交付与明确边界

- 新增`docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md`，41功能组含规范、公开入口、源文件模式、复用／保留边界和直接测试定位。扫描覆盖237／237自有产品文件，其中218代码文件、19项其他资料／资源；并非逐函数行为证明。
- 10条审阅决策记录实际复用、待解耦和应保留差异：共享主表跨领域依赖、L5派生业务、开发空间首个代理选择与专有布局、Node／C++模型路由不对等仍开放。普通修订、grant事件CAS、配置原字节CAS、语言间流处理和placement用途差异不能强行合并。
- 已完成D05：把中转新手UI的binding／身份／设备／凭证／模型候选筛选移入既有L3 `GatewayConfig`，公开`GatewayRouteChoice`和`gateway_route_choices(source,now)`。复用现有唯一当前行、UTC及模型规则，时间由调用方注入。L4 UI只保留安全昵称／摘要和表单转换，无新增生产模块，没有改变最终授权或保存校验。
- 已完成D10：只读`function-map-check.mjs`检查源文件唯一归属、空匹配、规范与测试引用；反例覆盖遗漏、重复、失效模式、缺引用、空清单、资源、只读及CLI非零失败。加入CTest及AGENTS常规命令。通配内新增文件只代表自动归组，仍需规范／行为审阅；生成指南继续追踪源码差异。
- 原入口INDEX／中文任务路线链接到新清单，离线指南加入清单章节。所有既有未提交改动保留；没有提交／推送、部署、重编安装器或操作真实账号／ACL／provider。

### 实际验证

日志：`build/function-reuse-20261125/`。本机VS附带CMake，三目标`CredLedger cred_workspace_contract_tests cred_ui_tests`的Debug构建exit0，新增CTest由构建自动重新配置。

| 命令 | 结果 |
|---|---|
| `cred_workspace_contract_tests.exe --guided-editor` | exit0，86项（通用42、中转44），新增无HWND领域候选／稳定引用无秘密／显式到期边界／坏快照／inactive设备 |
| `cred_workspace_contract_tests.exe --proxy-ui` | exit0，37项 |
| `ctest --preset debug -R '^(function_map_check\|function_map_tests\|cred_ui_locale_tests)$' --output-on-failure` | exit0，3／3；双语2.38秒，总3.08秒。仅本次进程PSModulePath设WindowsPowerShell系统模块目录 |
| `node scripts/checks/application-boundaries.mjs` | exit0，0错误 |
| `node scripts/checks/function-map-check.mjs` | exit0，41组、237／237文件、0错误 |
| `node tests/integration/function_map_tests.mjs` | exit0；全部合成反例按预期失败，临时目录经绝对路径边界核对后清理 |

本轮不重复无关Git／全量Release／SkipLive或上轮滚动帧矩阵；保留上轮证据和四处完整Release失败。清单与生成物检查不代表人工批准或全功能验收。产品218文件30,637物理行、JSONL954行，根14项，一万行目标未达。收尾指南生成／只读漂移、结构和diff均exit0，结构0错误／56历史或外部说明。检查器补充缺少结束标记的反例后，直接重跑清单及反例仍exit0；未重跑无关产品测试。Git仅报告既有行尾转换提示，无空白错误。

## 2026-11-25 中转新手二级窗口落地

用户认可Astra二级参考，明确已有统一主窗口不替换。沿AGENTS→中文入口／STATUS→源索引／JSONL契约§5与Proxy手册→L2字段／L3中转／主表调用路线实施。既有未提交工作和`.6`包全部保留。两位已有Astra代理分别贡献L2导览和L3选择逻辑，因代理预算中断后，主代理完成入口接线、审阅、测试及收尾；没有将代理未完成状态当作验证成功。

### 实现及设计差异

- 主表、详情、导航不变；FolderController把代理目录、凭证源、授权目录交给原GatewayEditor。新建生成唯一proxy文件，保存返回对应设备组和记录。
- L2只扩展可选FieldDialogGuide、昵称／稳定值映射、逐步校验、同窗高级折叠和返回，复用字段转换、ChildLayout、草稿关闭与保存回调。L3选择真实有效资料，构造普通强制授权direct路由；快照CAS、备份、登录入口同步、pending_restart仍沿用原模块。
- 标准契约及可匹配单路由简化编辑；多路由、桥接、定制契约／额外字段或失配旧引用保留完整编辑器，不丢信息。模型草稿、过期绑定不作为有效组合。
- HTML同窗补建资料和开发空间三步流程未实现。空资料解释缺口、保留表单、拒绝空路由。没有更改授权／JSONL校验，没有真实账号、ACL、provider请求、grant或代理启动。

### 实际验证

VS附带CMake：`cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel 4` exit0；新增测试后重建cred_workspace_contract_tests exit0。日志在`build/guided-editor-20261125/`，`build-tests.log`为最终测试目标构建。

| 命令 | 当前结果 |
|---|---|
| `cred_workspace_contract_tests.exe --guided-editor` | exit0，81项（通用42＋中转39）；步骤校验、返回保留、稳定值、高级折叠、最终保存、失败留草稿、新增／编辑取消、快照冲突、多路由／定制契约回退、空资料 |
| `cred_workspace_contract_tests.exe --proxy-ui` | exit0，37项；新增主表入口取消仍留在同一主窗口，原配置字节不变 |
| `cred_workspace_contract_tests.exe --git-ui` | exit0，18项 |
| `cred_workspace_contract_tests.exe --ai-workspace-module` | exit0，16项 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | exit0，1／1，2.29秒；仅本次验证进程PSModulePath设为系统WindowsPowerShell模块目录 |
| `cred_workspace_contract_tests.exe --folder-scroll` | exit0，179项／34帧，全部changed_pixels=0 |
| `node scripts/checks/application-boundaries.mjs` | exit0，0错误 |

已查看最后导览测试生成的`frames/proxy-basics.png`、`proxy-records.png`、`proxy-review.png`，确认输入／选择／摘要及固定底栏可见；合成呈现检查不冒称实机连续鼠标／DPI矩阵验收。早期结构检查报告生成指南2处漂移，属于源码改变后尚未生成，收尾重新生成及只读检查。

Debug GUI为9,460,736字节，`.6`安装器未重编，未运行完整Release／SkipLive，不覆盖前轮四处失败。产品218文件30,616物理行、JSONL954行，根14项，一万行目标未达；无新增产品模块，未提交／推送。收尾指南生成、只读漂移检查和git diff --check均exit0；结构检查exit0、0错误／56历史或外部说明。Git仅报告既有LF／CRLF提示，没有空白错误。

## 2026-11-25 滚动与复用修复及二级预览纠正

用户明确要求问题1／2交代理修复，问题3指出新增和编辑均必须是二级窗口，不能把整页HTML直接搬进产品。主代理沿AGENTS→中文入口／STATUS→统一工作区层级／JSONL契约→L1／L2／L3／L5实际调用路线组织三位Astra执行，不再停留只读建议。保留所有前轮未提交成果，未改凭据、真实账号／ACL、provider或安装目录。

原生修复分工：滚动代理修改L2 UiControls h/cpp、UiModal h/cpp、FieldDialog.cpp、L3 FolderUi.cpp及现有workspace_repaint_tests；复用代理修改L2 FolderModel h/cpp、L3 GatewayEditor h/cpp、GitConfig h/cpp、WorkspaceModule.cpp、L5 AppWindow.cpp及现有workspace_contract_tests。无新增生产模块，避免泛化框架和重复实现。主代理串行构建，代理不共享并发编译。

### 原生改动与行为边界

- L2 `ChildLayout`收集控件矩形／显隐变化，以DeferWindowPos批量提交，使用NOCOPYBITS／NOREDRAW避免逐控件复制旧像素，提交后将旧新覆盖区域与子窗异步重绘。详情、FieldDialog及一般UiModal共用。字段编辑保留固定操作区，一般模态保留整页滚动；不使用UPDATENOW强迫同步全屏重画。
- UiModal明确`ModalDraftOwner`。FieldDialog启用自己的字段值比较时，宿主不再按通知脏标记重复问一次；其余已有编辑器默认行为保留。测试确认放弃时仅一次提示、没有调用保存。
- L2 `save_config_record`集中原有配置持锁重读及append_create／update，领域可要求单记录占用错误；没有改变普通修订与grant事件链的区别。L3 Git保留同一文件多个helper ID，代理保留ID／配置校验、一文件一实例、成功保存后pending_restart。L5只装配两类回调。代理独立编辑器原有快照／备份路径保留，不强行改成同一接口。
- 开发空间提交根据当前实际生成的read_only字段重新验证，删除第二串应用后禁改名单。应用状态规则仍属于开发空间，不移入通用控件。新手创建交互未直接替换原生代码。

### 验证过程与实际结果

本机CMake路径为`C:/BuildTools/CredLedger/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/`。`cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel 4` exit0。后续仅测试源修正，重建cred_workspace_contract_tests exit0；不重复全仓Release与SkipLive。

| 当前验证 | 结果 |
|---|---|
| `build/vs/bin/Debug/cred_workspace_contract_tests.exe --git-ui` | exit0，18项；生产注入writer多ID、过期修订与保留新修订 |
| `build/vs/bin/Debug/cred_workspace_contract_tests.exe --proxy-ui` | exit0，35项；第二记录拒绝、失败无待重启副作用、成功编辑待重启及旧修订拒绝 |
| `build/vs/bin/Debug/cred_workspace_contract_tests.exe --ai-workspace-module` | exit0，16项 |
| 系统5.1模块目录环境下`ctest --preset debug -L ui-smoke --output-on-failure` | exit0，1／1，2.04秒 |
| `node scripts/checks/application-boundaries.mjs` | exit0，0错误 |
| `build/vs/bin/Debug/cred_workspace_contract_tests.exe --folder-scroll`，最终有效截图环境 | exit0，179项／0失败、34帧正常绘制与强制重绘均0差异 |

滚动初次无输出／无帧，主代理取消进程并记录exit1；修正测试前未创建临时父目录及入口缺少异常处理。其后测试输出34帧，但前10帧非空断言失败，exit1，截图实为全黑；另中转图下方黑带也不能视作有效内容。检查发现测试把窗口放到屏幕／外层裁剪区域外，并且GetDC受CLIPCHILDREN影响。未删除非空断言过关：按实际Monitor工作区定位、外层滚动把详情露出、确认整个客户区与九个点均由目标窗口或子窗口占据，以目标窗口GetDCEx／BitBlt采集真实GDI像素，逐行逐列拒绝黑带。最终才得到上述179项通过。保留初次日志、黑图和有效帧，主代理目视确认中转详情与编辑有效图片显示实际字段。

专项通过覆盖凭证及中转详情、共享字段编辑，连续滚轮反向、分页／边界、固定底栏、同一控件句柄和字段值、取消零修订及单次关闭提示。测试增加75秒watchdog、阶段输出和异常固定失败退出，避免运行库弹窗无限挂起。它证明本次合成消息与静止后帧一致，不能替代用户实际鼠标快速拖动的中间帧验收，也未证明所有DPI／多屏环境。

日志和截图位于`build/ui-repair-20261125/`：debug-build、git-ui、proxy-ui、ai-workspace-module、ui-smoke、folder-scroll-retry（无效图失败）、folder-scroll-visible（最终通过）、scroll-frames（失败证据）和verified-frames（最终帧）。当前Debug GUI 9,263,104字节，用户可从本地构建继续复测；`.6`Release安装器没有包含本轮修复，没有上传或安装新包。

### 二级窗口预览纠正

HTML v1误把创建当一级整页，与既有统一窗口设计不符；按用户指正改为默认一级列表及只读详情，新增／编辑共用原生HTML dialog。二级窗口固定头尾、正文滚动，背景inert；补建模型／使用环境／中转全部在同一个二级窗口内切换子步骤、保留草稿栈，最终保存返回列表选中记录。放弃整个窗口丢弃本次附属草稿；原型内存提交不宣称正式跨文件事务。旧版完整保留`index-v1.html`，新版`index.html`及说明在原目录。

Astra报告10组Node VM＋静态检查通过：一级只读首屏、共用二级、背景阻止操作、Escape／关闭提示、逐级返回／取消无写入、同窗嵌套空资料、保存选中、修订、双开关和窄窗正文滚动规则。主代理在共享Chrome先list_pages后另开一个新版内容页，保留用户正在使用的旧页，共3标签；结构读取确认新版默认列表和编辑入口。一次点击因用户同时操作超时，回读已进入开发空间列表且有用户新建记录，之后不再干扰。未截图或声称浏览器像素验收完成。页面路径仍为`file:///D:/Projects/DeployTest/cred-ledger/build/beginner-creation-preview-20261125/index.html`，无风控／网络接口／秘密访问。

本次收尾更新当前STATUS、设计v2、L2职责索引及离线指南；产品218文件30,242物理行、JSONL954行，根14项，一万行目标仍未达。完整底层复用并非本次全仓承诺，只落实上述有证据的职责与重复点。未提交／推送；历史四项Release失败仍保留为前轮未解决，不用本轮专项覆盖。指南生成、只读漂移、结构／链接及git diff --check均exit0，结构0错误／56历史或外部说明。主代理追加的HTML静态校验第一次因辅助脚本误写`.throw`发生语法错误，修正辅助命令后预览脚本语法、二级窗口结构、无网络／持久化接口检查exit0，未因此修改原型。测试进程均已退出。

## 2026-11-25 新手创建预览与复用抽查

用户反馈详情和二级窗口滚动残影、怀疑复用与解耦完整性，并明确要求Astra子代理先产出HTML交互预览；进一步定位最易复现为本地API中转详情与编辑窗口。主代理沿AGENTS→中文入口／STATUS→UI索引／统一窗口设计→JSONL及Proxy契约路线，三位Astra分别负责新手预览、跨层复用只读抽查和滚动只读诊断。没有把此前定向迭代追认为完整自底向上审计，没有改写已有产品或安装成果。

产物为`build/beginner-creation-preview-20261125/index.html`及同目录`preview.md`、`scroll-diagnosis.md`，正式设计为`docs/design/ui/CRED-BEGINNER-CREATION-PREVIEW.md`。新建流程统一基本信息、可读关系选择及确认保存，高级项默认折叠；支持已有／部分缺少／空工作区三场景、补建合成资料回到原草稿、开发空间转去新建中转再返回、保存后列表详情、编辑、取消／放弃提示、独立账号与窗口模拟开关及审阅反馈文本导出。字段关系区分模型值／目录ID、service／credential／binding／grant。缺grant不伪装成可用；默认强制授权开启、回环4011、不开登录自启、随管理器停止。实际端点／秘密录入、provider、任意多路由／桥接、CAS和系统应用均不模拟为已验证。

复用结论：L1授权判定、L2普通修订writer及共享字段编辑器有多个真实消费者，四核心使用同一FolderView；grant事件尾与普通记录rev保持不同语义。当前L3凭证主表依赖其他领域投影、L5包含部分校验和writer、开发空间字段规则与关闭判断仍有重复。建议先以中转新建为一条用例核对L1/L2，再明确L2滚动／草稿所有权、L3动态候选与领域保存，最后收敛L5装配，而非先大范围重构。

残影结论：详情、FieldDialog和一般UiModal有不同滚动路径；前两者已有明确重绘，不应统称忘记刷新。一般模态逐控件移动与仅父窗失效是较高风险路径，但仍需按用户场景实机复现。已有folder-scroll专项覆盖停稳后像素对比及字段编辑，不涵盖连续鼠标／拖动中间帧和所有二级窗口；本轮未执行原生测试，未宣称根因确定或修复。单独记录AI详情重设文本导致跳位与真正残影的区别。

实际验证：Astra在Node VM使用DOM替身报告九组合成交互通过、13个引用路径有效；主代理独立执行`node -`内联语法／静态ID／禁止网络和持久化接口扫描，exit0，1段脚本、9个唯一静态ID，无fetch/XHR/WebSocket/localStorage/sessionStorage。首次主代理校验命令因PowerShell引号解析失败，尚未执行脚本；改为单引号here-string后通过，未更改原型。

浏览器：先list_pages失败；按用户指定的共享Chrome启动脚本首次沙箱后台执行后仍不可达，第二次限定执行权限启动成功。没有自行构造Chrome命令或清理登录态。实际访问1个本地内容页，file:///D:/Projects/DeployTest/cred-ledger/build/beginner-creation-preview-20261125/index.html；保留原新标签页，总2页。读取首屏结构成功，输入控件的自动操作超时；回读时用户已进入有自填昵称的确认步骤，因此停止进一步操作，避免干扰。未提交表单、未导出反馈、未读取登录数据、无验证码／限流／登录墙。当前工具没有截图能力，未声明视觉像素验收通过，交付页保留供用户审阅。

本次没有运行产品构建或全套验收、没有提交／推送、没有更新安装包。继承此前未提交文件全部保留；旧43／47及实机边界仍属前轮证据。收尾指南生成、只读漂移、结构／链接及git diff --check均exit0，结构0错误／56历史或外部说明；根目录14项，产品仍218文件30,139物理行，JSONL954行，一万行目标未达。

## 2026-11-25 预发布测试包6构建与验收

用户要求补齐功能并打包，随后自行测试再开始预发布审阅；本轮继续完成Release和本地交付，未推断为安装、账号／ACL实测或外部发布授权。更新时间为2026-11-25 19:20 CST（Asia/Shanghai）。基线`cc03051f01a01f043332f594ae7bfc7798b54542`，保留上轮五份未提交文档；读取AGENTS→中文入口／STATUS→CC与Inno交接单→分发说明／构建索引，诊断按源码地图进入L5首页、L3代理及相关测试，接口继续遵守统一JSONL契约和桌面规范§9。

Release重新配置／构建：`scripts\build\build.bat Release` exit0；VS2022 17.14.37906.3、SDK10.0.26100.0、CMake3.31.6。保留fake_git.cpp的C4819及账号测试_wgetenv的C4996警告。完整Release CTest首轮43／47、exit8：旧UI菜单数、临时Git初始化、gateway_process、首页Tab。后续核对菜单已有六功能，更新测试并显式断言AI入口；真实产品修复首页中转标题到胶囊的Tab及反向路径，保留覆盖绘制Z序。定向Release代理runtime通过；Debug受影响GUI／UI目标也重建exit0。产品仅L5-WelcomeUi.cpp新增8行，没有改账号、授权或HTTP语义。

完整UI诊断还发现几处测试问题：未使用当前严格修订元数据的两个代理夹具、未回收的定时器会提前关闭后续工具、完整UI直接接收源码demo并生成子目录。相应修正tests/ui/cred_ui_tests.cpp、opt02_ui_tests.cpp、round29_tests.cpp，WorkspaceTestHost.h增加时间后缀防PID重用。最初对权限失败的PID重用假设不充分，后续证据确认源码demo中已生成含故意坏JSON的权限子目录，导致后续复制污染；没有将最初猜测记为唯一根因。

开始时源码demo无这些未跟踪目录；确认`git ls-files`为空并检查绝对路径后，将本轮生成的credential_proxy、git_assistant、permissions_management三个子目录移到`build/prerelease-20261125-6/synthetic-leftovers`保留。第一次174文件载荷及25,801,956字节安装器含这些测试副本，已隔离在原payload与superseded-packages，不作为交付。随后全新暂存clean-payload，154文件，源码demo恢复无新增目录；本轮未删除用户资料。后续完整UI只改自己的复制目录。

gateway_process首轮的start_failed由沙箱拒绝Get-NetTCPConnection引起：独立临时监听器也返回“拒绝访问”，并非Node未监听；获得该测试所需权限后exit0、1／1，12.82秒。Windows PowerShell仍使用本轮验证进程的系统5.1模块目录，不改系统环境。Git临时仓库专项曾在一次单项诊断中通过，但最后完整验收又失败，保留为未解决，不声称修复。完整UI推进后曾出现旧夹具、超时及Unicode转换异常；最后状态以如下验收为准，不把中间PASS合并成全仓通过。

最终正式命令：验证进程设置系统5.1的PSModulePath及CMake工具PATH后，`powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -Configuration Release -SkipBuild -SkipLive`，为合成TCP归属查询申请本次所需访问。**exit1**，CTest43／47、76.25秒，验收在CTest异常后提前结束，后续Broker／demo／GUI启动步骤未执行，不能声称14 PASS或2 live SKIP。四处失败：`cred_ui_tests`在TestOpt02发生Unicode到多字节码页转换异常；`cred_workspace_contract_tests`及`cred_editor_pipeline_tests`均在第94项导航宽度偏好断言失败；`cred_tests`临时Git初始化失败。该轮AI开发空间、账号、原生宿主、双状态、运行时、账号CLI、双语smoke、proxy runtime、gateway lifecycle等通过。原始日志：`build/acceptance-20261125-191713/ctest.log`，汇总复制到本轮目录。没有通过不断重跑掩盖四处失败，未把候选包称为预发布验收完成。

打包命令与结果：

| 命令／验证 | 本轮结果 |
|---|---|
| `cmake --install build/vs --config Release --prefix build/prerelease-20261125-6/clean-payload` | exit0，154文件的新载荷 |
| `build/prerelease-20261125-6/verify-payload.ps1` | exit0；三个EXE与Release同SHA256，五脚本与源码同SHA256；Node及LICENSE与本地官方24.16.0分发一致；源demo与包内demo文件数及字节一致 |
| 包内`runtime/node.exe --version` | v24.16.0 |
| 包内`cred.exe folder-check --folder <payload>/templates/demo --strict` | exit0，0错误／0警告 |
| `build-installer.ps1 -PayloadDir build/prerelease-20261125-6/clean-payload -ReferenceBinDir build/vs/bin/Release -Compiler <本机ISCC> -OutputDir build/prerelease-20261125-6/packages` | exit0，17.203秒；编译器横幅确认Inno Setup6.7.4，文件元数据0.0.0.0不当作引擎版本 |
| `verify-installer-guards.ps1` | 缺宿主拒绝release_payload_missing；旧宿主拒绝release_payload_outdated_CredWorkspaceHost.exe；未调用编译器或安装器 |
| `Compress-Archive`及ZIP逐项流式SHA256核对 | exit0，154个条目与clean-payload完全一致 |

包装脚本现在强制包含三个EXE和五个隔离脚本，ReferenceBinDir核对三个EXE。ISS的安装登记0.0.0.6、显示及文件名0.0.0-dev.20261125.6一致。新AI工作区定义为GUI内嵌资源211，配置契约首次保存创建；没有添加不存在的templates/workspaces/ai_workspace目录要求。安装器保持per-user、不自动启动、不静默执行系统Apply；没有改变卸载用户数据边界。

最终产物在`build/prerelease-20261125-6/packages`：

| 文件 | 字节 | SHA256 |
|---|---:|---|
| CredLedger-0.0.0-dev.20261125.6-windows-x64-setup.exe | 25,800,188 | CF5E44A8F4BFA57855DC3751426A1C36DC8389A977C047FA162FD884400129AA |
| CredLedger-0.0.0-dev.20261125.6-windows-x64-portable.zip | 38,151,034 | 69A07F11220BFAA056B79785A152CADB5FE60E64AE74A79D10F9630F7C384CA8 |
| clean-payload/CredLedger.exe | 3,079,680 | 09F1AEE0A6DE736B37BAFD2E769869F08C99AA25A3AC5353113282AC384720B1 |
| clean-payload/cred.exe | 1,577,472 | 9794201E8E78853CC2DE263AE915216EFDAE18EFFBC28ECA767345E3EA7A4306 |
| clean-payload/CredWorkspaceHost.exe | 479,232 | CA1BB7B2E51E7D4E1C20A4D8246D9DF106AA7CFC8C5DA43B25E9021833B87053 |

安装器为NotSigned，生成于19:14 CST；更新记录时间与产物时间分别保留。完整清单、SHA256SUMS、测试说明与验证脚本位于本轮build目录；三EXE来源是基线加本地未提交的首页改动，不冒充纯提交产物。没有发布到Gitea或更新旧.5下载地址，未执行安装／升级／卸载、真实账号、ACL、VS Code、快捷方式或提供方调用。用户可测试该候选，四处完整验收失败仍须处理。完整产品218文件30,139物理行、JSONL954行，根14项，一万行目标仍未达。

文档收尾：更新STATUS、Inno与分发说明，生成指南及只读漂移、结构／链接、git diff --check均exit0，结构0错误／56历史或外部说明。源demo没有新增目录，未留下测试UI进程。本轮变更保持本地，未提交；包附测试说明明确四项失败和实机边界。

## 2026-11-25 接续机Debug构建与合成验收

用户先要求更新并阅读CC交接单，随后要求继续，明确选择本轮仅完成构建与合成验收。接续设备标识为DeployTest本地Windows工作区；完整源码HEAD `cc03051f01a01f043332f594ae7bfc7798b54542`。`git pull --ff-only` exit0，从`616d911bef3572fc975a8d5179f174cae5771738`快进到该HEAD，拉取后tracked／untracked工作区干净，`git rev-list --left-right --count HEAD...origin/main` exit0、0／0。

读取路线：AGENTS → 中文入口／STATUS → manuals与测试／检查索引 → CC交接单、桌面规范§9 → src／pipeline／Isolation索引及相关运行时、账号helper与合成测试；诊断时对照统一JSONL契约参考。没有修改产品契约或实现，未把旧设备的PASS算成本机结果。工具为Windows 10 build19045、VS2022 Build Tools 17.14.37906.3、Windows SDK10.0.26100.0、CMake／CTest3.31.6-msvc6；外层PowerShell7.6.9，测试Windows PowerShell5.1.19041.7844。PATH中Node22.23.3，CTest实际使用CMake缓存指定的本地Node24.16.0。

本机CMake不在PATH，BAT通过vswhere发现工具；本次CTest实际程序为`C:\BuildTools\CredLedger\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\ctest.exe`。下表`ctest`均代表该程序，工作目录为仓根：

| 实际命令／范围 | 退出码与结果 |
|---|---|
| `scripts\build\build.bat Debug` | exit0，configure与Debug构建成功；同次构建输出含CredLedger.exe、cred.exe、CredWorkspaceHost.exe。保留fake_git.cpp的C4819、账号测试_wgetenv的C4996编译警告，不声称无警告 |
| `ctest --preset debug -R '^(cred_ai_workspace_module\|cred_desktop_account_tests\|cred_workspace_native\|cred_managed_workspace\|workspace_runtime_tests\|cred_desktop_account_cli_tests\|cred_editor_pipeline_tests)$' --output-on-failure -V` | 首轮exit8，5／7通过：原生宿主15项、双状态适配9项、原生模块16项、账号／引用34项、共享导航163项；运行时与账号CLI失败，原始日志保留 |
| 进程级模块路径修正后：`ctest --preset debug -R '^(workspace_runtime_tests\|cred_desktop_account_cli_tests)$' --output-on-failure -V` | exit0，2／2；运行时32项、账号CLI24项。合计七项专项均有本机通过证据，未将首轮改写成7／7 |
| 同一进程级环境：`ctest --preset debug -L ui-smoke --output-on-failure -V` | exit0，唯一同屏双语1／1，2.32秒；未运行尺寸／DPI矩阵 |
| 同一进程级环境：`powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1` | exit0，21项；只有虚构计划及Apply拒绝守卫，不执行真实Apply |
| 修改记录前：`node scripts/dev/generate-guide.mjs --check` | exit0，源码、生成器、模板及生成页一致 |
| 修改记录前：`node scripts/checks/structure-check.mjs` | exit0，0错误／56历史或外部说明 |

首次失败与诊断：运行时在第一个Status期望`stopped/no_session`时返回`unknown/runtime_unavailable`；账号CLI在helper的`store-0`阶段报`CommandNotFoundException`。先声明最多两轮定向诊断；两轮直接从PowerShell启动的诊断均未复现，其中运行时32项通过、密码转换函数也可用。随后针对启动链这一新差异做一次原生`cmd.exe → powershell`对照，复现两处缺命令；按异常类型、调用栈、行号及实际模块路径确认，前者缺`Get-FileHash`，后者缺`ConvertTo-SecureString`，且Windows PowerShell5.1加载了外层运行时的7版Management／Utility模块。未打印秘密、完整环境或账号记录。

解决限于验证进程：设置`$env:PSModulePath = Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\Modules'`，让CTest／Node子进程使用系统5.1模块；未改用户／系统环境、模块安装、账号、ACL或产品脚本。失败两项随后通过，不继续无变化重跑。直接启动与经原生程序启动的环境差异足以解释本轮失败；历史helper失败的根因仍不追认。交接单增加同问题的诊断及临时环境示例；本轮未观察到历史`0xe0434352`异常弹窗。

本机首轮与重跑证据保存在忽略的`build/handoff-validation-20261125/`：`focused-ctest.log`、`focused-retry-ctest.log`、`ui-smoke.log`、`isolation-plan.log`及两轮诊断日志／脚本。原生对照诊断的模块信息另见本次工具记录。构建输出与三EXE时间已核对；未使用旧Release判断更新。完整自有产品仍218文件30,131物理行，打包JSONL954行另列，一万行目标未达。本机根目录含隐藏项共14项，无本地.gitconfig；没有删除用户材料来降低数量。

本轮只补STATUS、本回执、CC任务单及派生指南，未改产品或新增测试。未进行真实账号／ACL／VS Code、快捷方式、重启、provider、Release、安装器或发布操作；未提交／推送。后续仍按交接单指定专用实机范围后验证。

文档收尾：`node scripts/dev/generate-guide.mjs`、`node scripts/dev/generate-guide.mjs --check`、`node scripts/checks/structure-check.mjs`、`git diff --check`均exit0，结构0错误／56历史或外部说明；生成文件的LF／CRLF提示不表示失败。实际改动仅五份文档／生成物，源码HEAD未改变，初始失败日志继续保留。

## 2026-11-25 CC接续、清理与跨机备份

用户明确授权删除可丢弃项、补齐CC实用文档并提交推送私人Gitea。路线为AGENTS → 中文入口 → STATUS → manuals索引 → JSONL契约参考及桌面规范§9；本轮只改文档和生成指南，不改变产品行为，不重复已完成的专项构建／测试。源码范围包含前一阶段已实现且已验证的原生开发空间、GUI账号准备及双状态宿主。

- 清理前核对绝对路径位于仓内、对象类型与内容；用PowerShell原生命令删除tests/__pycache__下1个、scripts/__pycache__下2个.pyc，未删除源代码或build。
- 逐条验证分支为main祖先后，`git branch -d`删除`chore/ai-workspace-shortcuts-20261115`、`fix/round29-gateway-security-20261115`、`integrate/p1-round29-20261115`、`perf/hazel-p0-20261115`、`refactor/hazel-p1-20261115`、`wip/round29-20261115`，均exit0。两个历史stash与备份／补丁／预览继续保留。
- 新增CC任务单，补Inno当前版路线、中文入口和手册索引；纠正旧.5安装包与当前源码、两个历史EXE校验与当前三个EXE要求的区别。原生宿主已由CMake安装规则纳入；包装脚本仍只自动比对GUI／CLI，任务单要求显式补验宿主，不宣称包装脚本已升级。
- 跨机必须重新构建并配置本机工具；Git不带build、真实凭证、账号、SID、ACL、快捷方式、stash或本地.gitconfig。没有访问其内容、修改真实系统、生成安装器或发布附件。

本轮`node scripts/dev/generate-guide.mjs`、`node scripts/dev/generate-guide.mjs --check`、`node scripts/checks/structure-check.mjs`及`git ... diff --check`均exit0；结构0错误／57历史或外部说明，清理两个缓存目录后说明数由59减少。对50条拟提交路径进行定向秘密模式检查，唯一命中是既有测试的虚构`example.com`认证URL，未发现真实密钥；这不是任意秘密的完备检测。默认沙箱fetch写FETCH_HEAD及Node子进程Git读取分别被拒，改用限定权限fetch和PowerShell直接只读检查成功，未改ACL。`git fetch origin` exit0，HEAD与origin/main差异0／0，基线616d911bef3572fc975a8d5179f174cae5771738。提交与推送结果完成后补记。前一阶段Debug、合成及UI结果见下节，不能当作本轮重跑结果。完整产品仍218文件／30,131物理行，JSONL954行另列，一万行目标未达；实际根15项。

第一次`git commit` exit1，被本地秘密检查钩子拦截6处。逐条核对：workspace_contract_tests.cpp:745是既有虚构example.com认证URL；DesktopAccount.cpp:16是字段映射`password="secret-1"`；WorkspaceModule.cpp:341只显示`password_action`状态；账号core测试49／64和CLI测试14为显式SYNTHETIC测试密码。无真实秘密，未改变这些代码来迎合扫描。钩子输出允许确认误报后单次跳过；最终实际命令为`git -c safe.directory=D:/Projects/cred-ledger -c core.hooksPath= commit -m "feat(workspace): add native dual switches and CC continuation guide"`，exit0。覆盖仅限该命令，不修改或卸载钩子，也不将此操作记为钩子PASS。最终暂存差异、指南及结构检查均另行exit0。

50条明确路径提交为`96d9d07be6631117cbc8587c0c89a86be9690d9c`；`git ... push origin main` exit0，远端由616d911快进至96d9d07，无force或merge。`git ... ls-remote origin refs/heads/main` exit0，与本地完整HEAD一致；`git ... status --short`仅`?? .gitconfig`。随后只更新STATUS、本回执与派生指南记录该结果，作为单独文档提交同步；源码不再变化。另一台机器按CC任务单保存本地改动后pull --ff-only，从AGENTS入口接续并本机构建。源码已备份不等于实机或安装包验收。

## 2026-11-25 原生 AI 开发空间与双开关

用户确认 HTML 后明确要求真实程序创建账号，并允许分配代理。阅读路线为 AGENTS → 中文入口 → STATUS → L3_6/L5 索引 → AI 桌面规范、双开关交互稿及 JSONL 契约；Astra 负责受管登录宿主与审查，两个 Sol 负责原生模块和 GUI 系统准备，主代理负责导航、引用 writer、资源、构建及文档。未提交、推送、安装或修改真实系统账号／ACL；原未提交资料和本地 .gitconfig 保留且未读取。

### 本次实现及契约差异

- 一级 AI 开发空间按选定凭证来源隔离配置；`RunWorkspaces/ai_workspace` 使用严格修订配置，契约 `identity:id`、业务行 `entity:ai-workspace`。新建、编辑、删除记录与系统 Apply 分开；原生胶囊读取真实运行结果，不把配置布尔当作 ON。
- `desktop-reference-prepare` 在确认后用共享 writer 准备缺失设备／AI 元数据；两集合预检、持锁重读，不恢复墓碑或发 grant。首次 GUI Apply 生成标准账号密码，通过已有 desktop-account 存储；先记录创建账号及 Users 组进度，任何失败保留实际回执。
- GUI Apply 隐藏 PowerShell 窗口，使用 UAC 与原生双语确认。直接脚本仍保留 APPLY；NonInteractive 不能执行 Apply。生成 `runtime_protocol:2` 清单，账号和窗口分开控制，成功开窗后才创建可选快捷方式。
- 真实 LSA `managed_logon` 与管理者共享交互桌面，不是独立 WTS／RDP 桌面。宿主核验账号 SID、登录 SID/LUID、PID 创建时间，管道验证管理方身份；账号 OFF 等待正常关闭与登录令牌释放，不强杀、不调用 WTS 注销。非秘密 `managed-logon-<SID>.json` 保留最后核验登录身份，避免宿主消失被误判已注销。
- 与确认稿的限制已显式写回规范：已应用快捷方式选项暂只读；正常导航／退出在 Apply 时等待，进程崩溃或强制关闭仍可能需按回执人工恢复关联。真实前台切换、保存取消、Windows 登录／ACL 与跨设备均未验收；没有将合成返回当作真实系统成功。

### 本轮实际验证与失败保留

| 命令／检查 | 实际结果 |
|---|---|
| `cmake --preset vs2022-x64` | 初次受限进程 exit1，生成目录写入被拒；同命令经限定构建权限运行 exit0，未修改 ACL |
| `cmake --build --preset debug --target CredLedger cred cred_ui_tests cred_workspace_contract_tests cred_desktop_account_tests cred_workspace_native_tests --parallel` 及修改后的相关目标增量构建 | exit0；保留既有 `_wgetenv` C4996 警告，无编译错误 |
| `ctest --preset debug -R '^cred_desktop_account_tests$' --output-on-failure` | exit0，34 项合成账号／引用断言 |
| `ctest --preset debug -R '^cred_workspace_native$|^cred_managed_workspace$|^cred_desktop_account_cli_tests$' --output-on-failure` | exit0，3/3；原生15、适配9、账号CLI24项 |
| `ctest --preset debug -R '^workspace_runtime_tests$' --output-on-failure` | exit0；旧运行适配32项 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1` | 代理最终 exit0，21项：首次 CredentialFolder 引用预览、只读 Plan 和 GUI 确认拒绝边界。早先一条错误测试调用触发 PowerShell 参数绑定未处理异常（用户看到0xe0434352），已停止错误调用并修正测试；没有执行真实 Apply |
| `cred_workspace_contract_tests.exe --ai-workspace-module` | 首次缺少合成账号集合导致表单未能保存，测试停止；有界重试发现新配置契约 identity 不符合既有严格 reader，记录 `config_revision_invalid` 后修为 id。随后 exit0，14项；加布局断言后注册 `cred_ai_workspace_module`，exit0，16项 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | exit0，唯一同屏双语1/1 |
| 原生截图 | `build/ai-workspace-module-preview/native-module.bmp` 已目视复核；修正编辑／更多被工具栏换行遮挡及底部动作布局 |
| `node scripts/checks/application-boundaries.mjs`、`git -c safe.directory=D:/Projects/cred-ledger diff --check` | exit0；仅换行转换提示 |

共享导航 `cred_editor_pipeline_tests` 最初在 Git 运行工具断言失败。限定两次诊断重试确认：选择凭证来源后，ApplyGuide 已切换会话工作目录，测试仍向旧 options 副本指向的目录写入。直接核心读同一合成文件成功，实际 UI 读取另一目录；仅修正测试夹具的当前目录来源，未修改 Git 产品行为。明确增加一次修正验证后，`ctest --preset debug -R '^cred_editor_pipeline_tests$' --output-on-failure` exit0，1/1通过（9.15秒）。首次结构检查仅报派生 guide 过期，最终文档生成后再验。未运行 Release、完整双配置或安装器；这不是发布验收。完整产品统计与最终检查以 STATUS 本次条目为准。

收尾：`node scripts/dev/generate-guide.mjs`、`node scripts/dev/generate-guide.mjs --check`、`node scripts/checks/structure-check.mjs` 均exit0；结构0错误／59历史或外部说明，未删除已有 `tests/__pycache__`、`scripts/__pycache__` 或本地 `.gitconfig`。最终 `git ... diff --check` exit0，仅文本换行转换提示。完整产品218文件30,131物理行，JSONL954行单列，根15项；一万行目标仍未达。图示为合成资料，未在真实用户项目或账号执行验收。

> 文件版号：v1 · 读者：人 / 设计会话 / AI · 状态：S0–S7 已实施；验证结果与未覆盖边界如下 · 来源：[执行计划](../design/engineering/CRED-STRUCTURE-EXECUTION-PLAN.md)；本轮实际命令。

## 基线与输入保护

HEAD：29b65b2；分支：fix/round29-gateway-security-20261115。开工时修改 docs/README.md，四份未跟踪设计文档（架构提案、目录提案、参考清单、执行计划）均作为输入保留并迁入 design/engineering；未 reset/clean/checkout。原始字节副本和摘要保存在忽略的 build/structure-work/original 与 baseline.json。初始实际根项 15；目标 14。

工具：CMake 3.31.6-msvc6（VS2022 自带）、Node v24.16.0、Windows PowerShell 5.1、MSVC v143。PATH 原无 cmake/python；CMake 使用 D:/Develop/Program_IDE/VisualStudio/2022/Community/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin 临时补入，未修改系统设置。Git 使用单条命令 safe.directory，不扩大全局信任。受限执行进程最初无法写 build，导致一次 configure exit=1（Cannot open cache）；使用仓内写权限执行后正常。第一次重定向日志失败时命令未运行，旧 LASTEXITCODE 不计为结果。

## 命令与阶段验证

| 阶段 | 实际命令 | 退出码 / 结果 |
|---|---|---|
| S0 | cmake --preset vs2022-x64 | 0 |
| S0 | cmake --build --preset debug --parallel | 0 |
| S0 | ctest --preset debug --output-on-failure | 0；23/23，含两项 Node |
| S0 | cmake --build --preset release --parallel | 0 |
| S0 | ctest --preset release --output-on-failure | 0；23/23，含两项 Node |
| S1 | cmake --preset vs2022-x64；cmake --build --preset debug --parallel | 各 0 |
| S3 | cmake --preset vs2022-x64；cmake --build --preset debug --parallel | 各 0 |

本机详细日志存 build/structure-work；最终结果在本回执后续更新。cmake 目标：cred_ui、cred_folder_core、cred_legacy，CredLedger/cred 与既有测试辅助均保留。nlohmann 实际被使用；Glad/GLFW/glm/ImGui/spdlog 历史保留不删除。

## 迁移映射

历史原话/命令中的旧路径按下表解释，当前导航链接已重定位。每个自有文件只有一份实现；第三方/资源按目录登记。

| 旧路径 | 新路径 | 调用者 / 引用 | 验证 |
|---|---|---|---|
| `cmake/CredFoundation.cmake` | `scripts/build/cmake/CredFoundation.cmake` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `build.bat` | `scripts/build/build.bat` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `docs/CRED-4B-LITE-USAGE.md` | `docs/manuals/CRED-4B-LITE-USAGE.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-4B-LITE.md` | `docs/manuals/CRED-4B-LITE.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ACCOUNT-SCHEMA.md` | `docs/design/data/CRED-ACCOUNT-SCHEMA.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ADMIN-MANUAL.md` | `docs/manuals/CRED-ADMIN-MANUAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-AI-MACHINE-MODEL.md` | `docs/design/access/CRED-AI-MACHINE-MODEL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-API-GATEWAY.md` | `docs/design/access/CRED-API-GATEWAY.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-APP-SERVICE-GRANT-MODEL.md` | `docs/design/access/CRED-APP-SERVICE-GRANT-MODEL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md` | `docs/design/engineering/CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-AUTH-BOUNDARY.md` | `docs/design/access/CRED-AUTH-BOUNDARY.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-BROKER-HTTP-RPC.md` | `docs/design/access/CRED-BROKER-HTTP-RPC.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-BROKER-v0.md` | `docs/design/access/CRED-BROKER-v0.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-CLIENT-MATRIX.md` | `docs/design/access/CRED-CLIENT-MATRIX.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-DATA-MODEL-v3.md` | `docs/design/data/CRED-DATA-MODEL-v3.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-DESIGN-GAPS.md` | `docs/design/engineering/CRED-DESIGN-GAPS.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-DESIGN-REFERENCE-CATALOG.md` | `docs/design/engineering/CRED-DESIGN-REFERENCE-CATALOG.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-DESIGN-v2.md` | `docs/design/data/CRED-DESIGN-v2.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-DEV-MANUAL.md` | `docs/manuals/CRED-DEV-MANUAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-DYNAMIC-DPI-PLAN.md` | `docs/design/ui/CRED-DYNAMIC-DPI-PLAN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ENTITY-RELATIONS.md` | `docs/design/data/CRED-ENTITY-RELATIONS.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ENTITY-SECRETS.md` | `docs/design/data/CRED-ENTITY-SECRETS.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-EXFIL-WHITELIST.md` | `docs/design/access/CRED-EXFIL-WHITELIST.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-FIELD-REVIEW-2026-11-13.md` | `docs/log/history/CRED-FIELD-REVIEW-2026-11-13.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-FIELD-UNIFICATION.md` | `docs/design/data/CRED-FIELD-UNIFICATION.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-FOLDER-MANAGER-v1.md` | `docs/design/data/CRED-FOLDER-MANAGER-v1.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GAME-SCHEMA-v1.md` | `docs/design/data/CRED-GAME-SCHEMA-v1.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GPT-RECEIPT-2026-11-13.md` | `docs/log/history/CRED-GPT-RECEIPT-2026-11-13.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GRANTS-BROKER-NEXT.md` | `docs/design/access/CRED-GRANTS-BROKER-NEXT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GRANTS-EVALUATOR.md` | `docs/design/access/CRED-GRANTS-EVALUATOR.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GRANTS-v1.md` | `docs/design/access/CRED-GRANTS-v1.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GRANTS-WRITER.md` | `docs/design/access/CRED-GRANTS-WRITER.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-GUI-IA-v2.md` | `docs/design/ui/CRED-GUI-IA-v2.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HANDOFF-2026-11-12.md` | `docs/log/history/CRED-HANDOFF-2026-11-12.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HANDOFF-2026-11-14.md` | `docs/log/history/CRED-HANDOFF-2026-11-14.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HANDOFF-2026-11-16.md` | `docs/log/history/CRED-HANDOFF-2026-11-16.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HAZEL-INTEGRATION-2026-11-15.md` | `docs/log/history/CRED-HAZEL-INTEGRATION-2026-11-15.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HERMES-MANUAL.md` | `docs/manuals/CRED-HERMES-MANUAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HERMES-RECEIPT-2026-11-14.md` | `docs/log/history/CRED-HERMES-RECEIPT-2026-11-14.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-HUMAN-AI-ISSUANCE-DESIGN.md` | `docs/design/ui/CRED-HUMAN-AI-ISSUANCE-DESIGN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-NATIVE-ENDPOINT.md` | `docs/design/access/CRED-NATIVE-ENDPOINT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-NETWORK-MODEL.md` | `docs/design/data/CRED-NETWORK-MODEL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-OPEN-DECISIONS-v2.md` | `docs/design/access/CRED-OPEN-DECISIONS-v2.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-OPEN-DECISIONS.md` | `docs/design/access/CRED-OPEN-DECISIONS.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-PLACEMENTS-AUDIT.md` | `docs/design/data/CRED-PLACEMENTS-AUDIT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-PLAYER-ACCEPTANCE-2026-11-16.md` | `docs/log/history/CRED-PLAYER-ACCEPTANCE-2026-11-16.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-PROJECT-OVERVIEW.md` | `docs/manuals/CRED-PROJECT-OVERVIEW.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-REPOSITORY-STRUCTURE-PROPOSAL.md` | `docs/design/engineering/CRED-REPOSITORY-STRUCTURE-PROPOSAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROADMAP-REMAINING-2026-11-16.md` | `docs/log/history/CRED-ROADMAP-REMAINING-2026-11-16.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-13-2026-11-14.md` | `docs/log/history/CRED-ROUND-13-2026-11-14.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-14-AI-PILOT-2026-11-14.md` | `docs/log/history/CRED-ROUND-14-AI-PILOT-2026-11-14.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-15-SERVICE-API-2026-11-14.md` | `docs/log/history/CRED-ROUND-15-SERVICE-API-2026-11-14.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-22-RECEIPT.md` | `docs/log/history/CRED-ROUND-22-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-22-UI-PLAN.md` | `docs/log/history/CRED-ROUND-22-UI-PLAN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-23-RECEIPT.md` | `docs/log/history/CRED-ROUND-23-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-23-UI-PLAN.md` | `docs/log/history/CRED-ROUND-23-UI-PLAN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-CODE-REVIEW-2026-11-15.md` | `docs/log/history/CRED-ROUND-29-CODE-REVIEW-2026-11-15.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-CONTINUE-RECEIPT.md` | `docs/log/history/CRED-ROUND-29-CONTINUE-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-FOLLOWUP-RECEIPT.md` | `docs/log/history/CRED-ROUND-29-FOLLOWUP-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-GATEWAY-SECURITY-RECEIPT.md` | `docs/log/history/CRED-ROUND-29-GATEWAY-SECURITY-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-PLAN.md` | `docs/log/history/CRED-ROUND-29-PLAN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-RECEIPT.md` | `docs/log/history/CRED-ROUND-29-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-29-UX-G-RECEIPT.md` | `docs/log/history/CRED-ROUND-29-UX-G-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-30-CODEX-HANDOFF.md` | `docs/log/history/CRED-ROUND-30-CODEX-HANDOFF.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-30-REMAINING-WORK.md` | `docs/log/history/CRED-ROUND-30-REMAINING-WORK.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-31-GPT-2H.md` | `docs/log/history/CRED-ROUND-31-GPT-2H.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUND-31-GPT-RECEIPT.md` | `docs/log/history/CRED-ROUND-31-GPT-RECEIPT.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUNDS-09-12-STATUS.md` | `docs/log/history/CRED-ROUNDS-09-12-STATUS.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-ROUTING-AUDIT-2026-11-13.md` | `docs/log/history/CRED-ROUTING-AUDIT-2026-11-13.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-SCHEMA-v2.md` | `docs/design/data/CRED-SCHEMA-v2.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-SECOND-MASTER.md` | `docs/design/access/CRED-SECOND-MASTER.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-SERVICE-API-CONFIG.md` | `docs/design/access/CRED-SERVICE-API-CONFIG.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-STATUS-2026-11-13.md` | `docs/log/history/CRED-STATUS-2026-11-13.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-STATUS-BOARD-2026-11-16.md` | `docs/log/history/CRED-STATUS-BOARD-2026-11-16.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-STRUCTURE-EXECUTION-PLAN.md` | `docs/design/engineering/CRED-STRUCTURE-EXECUTION-PLAN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-TARGET-ARCHITECTURE.md` | `docs/design/engineering/CRED-TARGET-ARCHITECTURE.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-TASKS-LINUX.md` | `docs/manuals/CRED-TASKS-LINUX.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-THREAT-MODEL-v2.md` | `docs/design/access/CRED-THREAT-MODEL-v2.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-UI-BILINGUAL.md` | `docs/design/ui/CRED-UI-BILINGUAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-UI-DEMO.md` | `docs/manuals/CRED-UI-DEMO.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-UI-DESIGN.md` | `docs/design/ui/CRED-UI-DESIGN.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/cred-ui-integration-receipt.md` | `docs/design/data/cred-ui-integration-receipt.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-UI-NETWORK-BACKLOG.md` | `docs/design/ui/CRED-UI-NETWORK-BACKLOG.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-USER-MANUAL.md` | `docs/manuals/CRED-USER-MANUAL.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-USER-QUICKSTART.en.md` | `docs/manuals/CRED-USER-QUICKSTART.en.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-UX-BACKLOG.md` | `docs/design/ui/CRED-UX-BACKLOG.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-V3-MIGRATION-2026-11-13.md` | `docs/log/history/CRED-V3-MIGRATION-2026-11-13.md` | 文档导航、设计引用 | 结构链接检查 |
| `docs/CRED-VALUE-STORE-v2.md` | `docs/design/data/CRED-VALUE-STORE-v2.md` | 文档导航、设计引用 | 结构链接检查 |
| `CredLedger/src/AiAccessTray.cpp` | `src/ui/AiAccessTray.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AiAccessTray.h` | `src/ui/AiAccessTray.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppActions.cpp` | `src/ui/AppActions.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppActions.h` | `src/ui/AppActions.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppCommands.h` | `src/ui/AppCommands.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppIcon.cpp` | `src/ui/AppIcon.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppIcon.h` | `src/ui/AppIcon.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppWindow.cpp` | `src/ui/AppWindow.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/AppWindow.h` | `src/ui/AppWindow.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAiBindings.cpp` | `src/core/CredAiBindings.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAiBindings.h` | `src/core/CredAiBindings.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAppContext.cpp` | `src/core/CredAppContext.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAppContext.h` | `src/core/CredAppContext.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAudit.cpp` | `src/legacy/CredAudit.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAudit.h` | `src/legacy/CredAudit.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAuditView.cpp` | `src/core/CredAuditView.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAuditView.h` | `src/core/CredAuditView.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAuthCli.cpp` | `src/host/CredAuthCli.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAuthCli.h` | `src/host/CredAuthCli.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAuthResolver.cpp` | `src/core/CredAuthResolver.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredAuthResolver.h` | `src/core/CredAuthResolver.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredBroker.cpp` | `src/adapters/CredBroker.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredBroker.h` | `src/adapters/CredBroker.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredBrokerAuth.cpp` | `src/adapters/CredBrokerAuth.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredBrokerAuth.h` | `src/adapters/CredBrokerAuth.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredCli.cpp` | `src/host/CredCli.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEditCommands.cpp` | `src/core/CredEditCommands.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEditCommands.h` | `src/core/CredEditCommands.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEntity.cpp` | `src/legacy/CredEntity.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEntity.h` | `src/legacy/CredEntity.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEntityWrite.cpp` | `src/core/CredEntityWrite.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEntityWrite.h` | `src/core/CredEntityWrite.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredEvents.h` | `src/core/CredEvents.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderAudit.cpp` | `src/core/CredFolderAudit.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderAudit.h` | `src/core/CredFolderAudit.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderMigrateV3.cpp` | `src/core/CredFolderMigrateV3.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderMigrateV3.h` | `src/core/CredFolderMigrateV3.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderModel.cpp` | `src/core/CredFolderModel.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderModel.h` | `src/core/CredFolderModel.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderRepository.cpp` | `src/core/CredFolderRepository.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderRepository.h` | `src/core/CredFolderRepository.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderSupport.cpp` | `src/core/CredFolderSupport.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderSupport.h` | `src/core/CredFolderSupport.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderValidation.cpp` | `src/core/CredFolderValidation.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredFolderValidation.h` | `src/core/CredFolderValidation.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGatewayConfig.cpp` | `src/core/CredGatewayConfig.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGatewayConfig.h` | `src/core/CredGatewayConfig.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGitConfig.cpp` | `src/adapters/CredGitConfig.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGitConfig.h` | `src/adapters/CredGitConfig.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGitCredential.cpp` | `src/adapters/CredGitCredential.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGitCredential.h` | `src/adapters/CredGitCredential.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGrants.cpp` | `src/core/CredGrants.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGrants.h` | `src/core/CredGrants.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGrantWrite.cpp` | `src/core/CredGrantWrite.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredGrantWrite.h` | `src/core/CredGrantWrite.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHelper.cpp` | `src/legacy/CredHelper.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHelper.h` | `src/legacy/CredHelper.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHostPolicy.cpp` | `src/core/CredHostPolicy.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHostPolicy.h` | `src/core/CredHostPolicy.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHttpTransport.cpp` | `src/adapters/CredHttpTransport.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHttpTransport.h` | `src/adapters/CredHttpTransport.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHumanGrant.cpp` | `src/core/CredHumanGrant.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredHumanGrant.h` | `src/core/CredHumanGrant.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredLedger.cpp` | `src/legacy/CredLedger.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredLedger.h` | `src/legacy/CredLedger.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredLog.cpp` | `src/core/CredLog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredLog.h` | `src/core/CredLog.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredMigrate.cpp` | `src/legacy/CredMigrate.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredMigrate.h` | `src/legacy/CredMigrate.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredModel.cpp` | `src/legacy/CredModel.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredModel.h` | `src/legacy/CredModel.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredModelPolicy.h` | `src/core/CredModelPolicy.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredNativeEndpoint.cpp` | `src/adapters/CredNativeEndpoint.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredNativeEndpoint.h` | `src/adapters/CredNativeEndpoint.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredNativeRequest.cpp` | `src/adapters/CredNativeRequest.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredNetworkView.cpp` | `src/core/CredNetworkView.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredNetworkView.h` | `src/core/CredNetworkView.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredPlacements.cpp` | `src/core/CredPlacements.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredPlacements.h` | `src/core/CredPlacements.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredPlatform.cpp` | `src/adapters/CredPlatform.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredPlatform.h` | `src/adapters/CredPlatform.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredResult.h` | `src/core/CredResult.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredRouteReadiness.cpp` | `src/core/CredRouteReadiness.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredRouteReadiness.h` | `src/core/CredRouteReadiness.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredServiceApi.cpp` | `src/core/CredServiceApi.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredServiceApi.h` | `src/core/CredServiceApi.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredSshKey.cpp` | `src/adapters/CredSshKey.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredSshKey.h` | `src/adapters/CredSshKey.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredStore.cpp` | `src/legacy/CredStore.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/cred/CredStore.h` | `src/legacy/CredStore.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredAiHttpDialog.cpp` | `src/ui/CredAiHttpDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredAuditDialog.cpp` | `src/ui/CredAuditDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredAuditDialog.h` | `src/ui/CredAuditDialog.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderCommands.h` | `src/ui/CredFolderCommands.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderController.cpp` | `src/ui/CredFolderController.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderDialogs.h` | `src/ui/CredFolderDialogs.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderLayout.cpp` | `src/ui/CredFolderLayout.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderLayout.h` | `src/ui/CredFolderLayout.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderPicker.cpp` | `src/ui/CredFolderPicker.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderPicker.h` | `src/ui/CredFolderPicker.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderUi.cpp` | `src/ui/CredFolderUi.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderUi.h` | `src/ui/CredFolderUi.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderViewLayout.cpp` | `src/ui/CredFolderViewLayout.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredFolderViewState.h` | `src/ui/CredFolderViewState.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredGatewayDialog.cpp` | `src/ui/CredGatewayDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredGatewayDialog.h` | `src/ui/CredGatewayDialog.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredGatewayEditor.cpp` | `src/ui/CredGatewayEditor.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredGatewayEditor.h` | `src/ui/CredGatewayEditor.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredGrantScopeDialog.cpp` | `src/ui/CredGrantScopeDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredGrantScopeDialog.h` | `src/ui/CredGrantScopeDialog.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredHistoryDialog.cpp` | `src/ui/CredHistoryDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredIssuanceNavigation.cpp` | `src/ui/CredIssuanceNavigation.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredIssuanceNavigation.h` | `src/ui/CredIssuanceNavigation.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredNetworkDialog.cpp` | `src/ui/CredNetworkDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionDialog.cpp` | `src/ui/CredPermissionDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionDialog.h` | `src/ui/CredPermissionDialog.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionDuration.h` | `src/ui/CredPermissionDuration.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionForms.cpp` | `src/ui/CredPermissionForms.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionForms.h` | `src/ui/CredPermissionForms.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionHelp.cpp` | `src/ui/CredPermissionHelp.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredPermissionHelp.h` | `src/ui/CredPermissionHelp.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredRawDialog.cpp` | `src/ui/CredRawDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredRecordDialog.cpp` | `src/ui/CredRecordDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredRouteRequirementDialog.cpp` | `src/ui/CredRouteRequirementDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredRouteRequirementDialog.h` | `src/ui/CredRouteRequirementDialog.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/CredServiceApiDialog.cpp` | `src/ui/CredServiceApiDialog.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/GatewayController.cpp` | `src/ui/GatewayController.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/GatewayController.h` | `src/ui/GatewayController.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/GitHelperUi.cpp` | `src/ui/GitHelperUi.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/GitHelperUi.h` | `src/ui/GitHelperUi.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/main.cpp` | `src/host/main.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/pch_core.h` | `src/core/pch_core.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/pch_ui.h` | `src/ui/pch_ui.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiControls.cpp` | `src/ui/UiControls.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiControls.h` | `src/ui/UiControls.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiDialogSupport.h` | `src/ui/UiDialogSupport.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiDpi.cpp` | `src/ui/UiDpi.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiFilePicker.cpp` | `src/ui/UiFilePicker.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiFilePicker.h` | `src/ui/UiFilePicker.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiLayers.h` | `src/ui/UiLayers.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiLocale.cpp` | `src/ui/UiLocale.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiLocale.h` | `src/ui/UiLocale.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiLocaleCatalog.inc` | `src/ui/UiLocaleCatalog.inc` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiModal.cpp` | `src/ui/UiModal.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiModal.h` | `src/ui/UiModal.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiReadTask.h` | `src/ui/UiReadTask.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiTheme.cpp` | `src/ui/UiTheme.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/UiTheme.h` | `src/ui/UiTheme.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/WelcomeUi.cpp` | `src/ui/WelcomeUi.cpp` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/src/WelcomeUi.h` | `src/ui/WelcomeUi.h` | CMake / PCH / RC / include | 构建 / CTest / 合成或静态路径检查 |
| `CredLedger/resources/CredLedger.ico` | `src/resources/CredLedger.ico` | CMake / RC / 图标生成路径 | 两配置构建与资源引用检查 |
| `CredLedger/resources/CredLedger.rc` | `src/resources/CredLedger.rc` | CMake / RC / 图标生成路径 | 两配置构建与资源引用检查 |
| `CredLedger/resources/CredLedger.svg` | `src/resources/CredLedger.svg` | CMake / RC / 图标生成路径 | 两配置构建与资源引用检查 |
| `CredLedger/resources/resource.h` | `src/resources/resource.h` | CMake / RC / 图标生成路径 | 两配置构建与资源引用检查 |
| `CredLedger/vendor` | `src/vendor` | CMake / PCH / RC / include | 目录内容保持，其内部不展开 |
| `scripts/acceptance.ps1` | `scripts/checks/acceptance.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/apply-ai-plan.mjs` | `scripts/setup/apply-ai-plan.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/broker-http.ps1` | `scripts/setup/broker-http.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/complete-account-fields.mjs` | `scripts/migrate/complete-account-fields.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/configure-codex.ps1` | `scripts/setup/configure-codex.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/configure-opencode.mjs` | `scripts/setup/configure-opencode.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/cred-bootstrap.ps1` | `scripts/setup/cred-bootstrap.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/cred-bootstrap.sh` | `scripts/setup/cred-bootstrap.sh` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/cred-gateway.mjs` | `src/adapters/gateway/cred-gateway.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/cred-git-helper.cmd` | `scripts/setup/cred-git-helper.cmd` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/cred.py` | `src/legacy/cred.py` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/gateway-model-policy.mjs` | `src/adapters/gateway/gateway-model-policy.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/gateway-response-redactor.mjs` | `src/adapters/gateway/gateway-response-redactor.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/generate-app-icon.py` | `scripts/dev/generate-app-icon.py` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/init-grants-tab.mjs` | `scripts/migrate/init-grants-tab.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/install-git-hooks.bat` | `scripts/dev/install-git-hooks.bat` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/make-demo-creds.mjs` | `scripts/dev/make-demo-creds.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/migrate-batch-a.ps1` | `scripts/migrate/migrate-batch-a.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/migrate-device-ids.mjs` | `scripts/migrate/migrate-device-ids.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/migrate-services-apps.mjs` | `scripts/migrate/migrate-services-apps.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/player-acceptance.ps1` | `scripts/checks/player-acceptance.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/project-fleet-public.ps1` | `scripts/setup/project-fleet-public.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/run-codex-bridge.ps1` | `scripts/setup/run-codex-bridge.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/run-gateway.ps1` | `scripts/setup/run-gateway.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/unify-fields.mjs` | `scripts/migrate/unify-fields.mjs` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/verify-fleet-public.ps1` | `scripts/checks/verify-fleet-public.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/verify-keys-acl.ps1` | `scripts/checks/verify-keys-acl.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/verify-repo-no-live-creds.ps1` | `scripts/checks/verify-repo-no-live-creds.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/write-opencode-config.ps1` | `scripts/setup/write-opencode-config.ps1` | 安装包装、脚本调用链与手册 | 构建 / CTest / 合成或静态路径检查 |
| `scripts/4b-lite/AiSessionSupport.ps1` | `scripts/setup/4b-lite/AiSessionSupport.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/GatewayControl.ps1` | `scripts/setup/4b-lite/GatewayControl.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/GatewayTaskSupport.ps1` | `scripts/setup/4b-lite/GatewayTaskSupport.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Install-AiExtensions.ps1` | `scripts/setup/4b-lite/Install-AiExtensions.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Install-AiShortcut.ps1` | `scripts/setup/4b-lite/Install-AiShortcut.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Install-GatewayTask.ps1` | `scripts/setup/4b-lite/Install-GatewayTask.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/launch-vscode-ai.cmd` | `scripts/setup/4b-lite/launch-vscode-ai.cmd` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Preview-CredFolderAcl.ps1` | `scripts/setup/4b-lite/Preview-CredFolderAcl.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Run-GatewayTask.ps1` | `scripts/setup/4b-lite/Run-GatewayTask.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Set-AiCodexConfig.ps1` | `scripts/setup/4b-lite/Set-AiCodexConfig.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Start-AiSession.ps1` | `scripts/setup/4b-lite/Start-AiSession.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Sync-AiExtensionsFromPlayer.ps1` | `scripts/setup/4b-lite/Sync-AiExtensionsFromPlayer.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/4b-lite/Test-AiIsolation.ps1` | `scripts/setup/4b-lite/Test-AiIsolation.ps1` | 会话/网关任务/快捷方式与 GUI 脚本查找 | PowerShell parse / AI session / gateway control；安装器仅静态核对 |
| `scripts/git-hooks/pre-commit` | `scripts/dev/git-hooks/pre-commit` | 已安装 hooksPath 薄壳 / 新安装器 / vendor 排除 | 路径审阅；未改实际 hooksPath |
| `tests/ai_session_tests.ps1` | `tests/integration/ai_session_tests.ps1` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_ai_bindings_tests.cpp` | `tests/core/cred_ai_bindings_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_auth_cli_tests.cpp` | `tests/integration/cred_auth_cli_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_broker_auth_tests.cpp` | `tests/integration/cred_broker_auth_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_broker_http_tests.cpp` | `tests/integration/cred_broker_http_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_broker_tests.cpp` | `tests/integration/cred_broker_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_edit_commands_tests.cpp` | `tests/core/cred_edit_commands_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_entity_write_tests.cpp` | `tests/core/cred_entity_write_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_folder_audit_tests.cpp` | `tests/core/cred_folder_audit_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_folder_validation_tests.cpp` | `tests/core/cred_folder_validation_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_foundation_tests.cpp` | `tests/core/cred_foundation_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_git_tests.cpp` | `tests/integration/cred_git_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_grants_tests.cpp` | `tests/core/cred_grants_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_grant_write_tests.cpp` | `tests/core/cred_grant_write_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_network_view_tests.cpp` | `tests/core/cred_network_view_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_placements_tests.cpp` | `tests/core/cred_placements_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_placement_write_tests.cpp` | `tests/core/cred_placement_write_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_py_tests.py` | `tests/legacy/cred_py_tests.py` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_ssh_tests.cpp` | `tests/integration/cred_ssh_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_tests.cpp` | `tests/legacy/cred_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_ui_tests.cpp` | `tests/ui/cred_ui_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/cred_v3_migration_tests.cpp` | `tests/core/cred_v3_migration_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/fake_git.cpp` | `tests/fixtures/fake_git.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/fleet_projection_tests.ps1` | `tests/integration/fleet_projection_tests.ps1` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/gateway_control_tests.ps1` | `tests/integration/gateway_control_tests.ps1` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/gateway_loopback_transport.mjs` | `tests/fixtures/gateway_loopback_transport.mjs` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/gateway_security_cases.mjs` | `tests/fixtures/gateway_security_cases.mjs` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/gateway_synthetic_ledger.mjs` | `tests/fixtures/gateway_synthetic_ledger.mjs` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/opencode_adapter_tests.mjs` | `tests/integration/opencode_adapter_tests.mjs` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/opencode_gateway_tests.mjs` | `tests/integration/opencode_gateway_tests.mjs` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/p2_ui_tests.cpp` | `tests/ui/p2_ui_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/round23_tests.cpp` | `tests/ui/round23_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/round29_tests.cpp` | `tests/ui/round29_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/round31_ui_tests.cpp` | `tests/ui/round31_ui_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/UiTestWait.h` | `tests/ui/UiTestWait.h` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/ui_dpi_tests.cpp` | `tests/ui/ui_dpi_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/ui_dpi_tests.h` | `tests/ui/ui_dpi_tests.h` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |
| `tests/ui_support_tests.cpp` | `tests/ui/ui_support_tests.cpp` | CMake、共享夹具与相对 import | 构建 / CTest / 合成或静态路径检查 |

## 兼容与验收边界

构建包装由根 build 输出统一到 build/vs，README、VS Code、helper 与手册随之修正。仓外引用需要操作员迁移，见[操作表](../manuals/STRUCTURE-DEPLOYMENT-MIGRATION.md)。旧 scripts/git-hooks/pre-commit 保留无业务转发壳。未修改已安装 helper/core.hooksPath、任务、ACL、真实 client home、live 凭证；未部署或发 provider 请求。未使用 DevelopmentExample 全量工作流，跨仓文献为可选阅读，不联网抓取。

## 后续设计输入

共享 AccessService、纯策略抽取、审计失败策略、跨文件一致性、缓存、native 并发/取消、Node 替代和独立进程仍属于 D1–D5，未借搬迁实现。暂无需要改变已定结构方向的重大冲突。

## 最终验证与修复过程

| 实际命令 / 操作 | 退出码 / 结果 |
|---|---|
| S3 / S4：ctest --preset debug --output-on-failure | 各 0；23/23，含 Node |
| S4：cmake --preset vs2022-x64；cmake --build --preset debug --parallel | 各 0 |
| S5：node scripts/checks/structure-check.mjs | 0；正常结构通过，历史字面路径/可选外部文献/本机缓存单列 |
| S5/S6：node tests/integration/structure_checks_tests.mjs | 0；根预算、登记缺失、断链、层号、生成漂移、元数据六类反例均 exit=1 且规则匹配；中文/转义/本地链接/引用定义与只读漂移验证通过 |
| S6：node scripts/dev/generate-guide.mjs；node scripts/dev/generate-guide.mjs --check | 各 0；摘要包含来源/生成器/模板/实际源码 |
| S6：Chrome --headless --disable-gpu --disable-background-networking --no-first-run --user-data-dir=build/structure-work/browser-profile --screenshot=build/structure-work/guide.png --window-size=1440,1200 file:///.../docs/guide/index.html | 本地页面成功渲染，107227 字节截图；已查看中文/导航/表格；未做人工点击或真实桌面验收 |
| S7：cmake --preset vs2022-x64 | 0 |
| S7：cmake --build --preset debug --parallel；ctest --preset debug --output-on-failure | 各 0；25/25 |
| S7：cmake --build --preset release --parallel；ctest --preset release --output-on-failure | 各 0；25/25 |
| S7：从 C:/Windows/Temp 调用 scripts/build/build.bat Debug | 0；无 PATH CMake 时 vswhere 回退，输出 build/vs/bin/Debug |
| S7：powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | 0；demo 之外无 credentials.jsonl/live folder |
| S7：powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/ai_session_tests.ps1 | 0；服务/任务均为 mock |
| S7：powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/gateway_control_tests.ps1 | 0；临时配置与 mock，未控制真实任务 |
| S7：powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/fleet_projection_tests.ps1 | 0；临时虚构投影 |
| 文件盘点（build/structure-work/audit.mjs，本机执行辅助） | 0；354 个基线文件无丢失，309 条文件/目录迁移；2227 vendor blobs 一致；104 个 C++ 文件仅路径/注释变化，业务差异 0 |

首次结构检查暴露本机 __pycache__、旧 creds/README 失效引用、生成产物未登记与层号诊断遗漏；已按真实原因修复，未删除缓存或伪造空目标。旧 creds/README 已改为明确的历史路径说明；普通历史链接仍参与检查。检查器区分 source/generated/optional external/historical literal，并保持检查只读。

合成 acceptance 首次 exit=1：我新增 WindowStyle 与原有隐藏参数重复，已移除重复。第二次 exit=1：UTF-8 无 BOM 的新中文注释在 Windows PowerShell 5.1 按 GB2312 解码，吞掉下一行，使临时副本目标为空。已将自有 PS1 明确为 UTF-8 BOM/CRLF 并更新 .gitattributes；这也是必要的平台兼容修复。该失败尝试生成的根 creds-demo 副本已在确认绝对路径均在仓内后移入 build/structure-work/failed-acceptance-demo，未删除用户材料。第三次 CTest 正确拦截这个额外根项，exit=1；移入生成目录后重跑。所有失败和修复留于 build/structure-work/final-acceptance*.log，不合并为“从未失败”。

当前文档更新了构建与脚本路径；旧命令原话仅在历史域保留。开工前已修改的 docs/README 导航保存在 history/DOCUMENT-NAVIGATION-BEFORE-STRUCTURE.md 冻结输入，当前完整清单由各域 INDEX 维护。现有未提交设计提案仍在 engineering 下，不曾 reset 或覆盖为另一个方案。

## 偏差、未验证与设计交接

结构方向无重大偏差。按职责将 apply-ai-plan.mjs 放 setup，作为调用 cred 的操作包装；旧实现未复制。增加 PS5.1 BOM/CRLF 与 GUI GatewayControl 查找路径修复；构建包装取消 pause，便于同一入口自动化调用，Debug/Release/run 语义保留，输出统一 build/vs。

实际根项 14（包括 .git、.vscode、build）；旧 CredLedger 与根 cmake 均无剩余有效源码。缓存未清理。Python/Pillow 不在当前环境，legacy Python 与图标生成未运行；两项 Node 测试已注册且实际运行。审计 symlink 子分支仍因 Windows 权限 SKIP，其他相关 C++ 合成通过。headless 本地浏览已验证，不等于真实桌面/多屏或人工交互。live placement/SSH、provider、client home、真实任务/helper/ACL 均未验收或修改；操作员迁移表已交付。

交回设计会话：本批结构、双语入口、分域导航、模板、结构反例检查与离线页已实施；无新增重大结构决策。建议 D1–D5 继续按计划分别明确 AccessService/策略接口、HTTP parity、审计失败与跨文件一致性、并发生命周期以及 Native/Node 部署能力矩阵，确认后再单独实施；本批不提前改变这些语义。

最终 acceptance：powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive，exit=0；14 PASS、2 SKIP（live placement / live SSH），其中 CTest 25/25；临时 demo 的 ai-plan/folder-check/list 与隐藏 GUI 启动通过。最终成功日志：build/structure-work/final-acceptance-clean.log；报告：build/acceptance-report.txt。所有验收数据仅在 build/acceptance-20261117-141818，未操作真实 provider。

最终核对补充：生成 HTML 的本地 href/src 也逐项检查；当前结构检查 0 错误，58 条历史/可选外部/本机缓存说明。原始导航已冻结，目录清单没有被缩小来隐藏问题。此前 PowerShell 注释解码引起的重跑失败属于本批兼容修复；最终合成成功不抹去这些记录。

## 现有测试名与输入归档补充

S0 实际注册并运行的 23 项名称：

```text
cred_ui_tests
cred_ui_locale_tests
cred_tests
cred_edit_commands_tests
cred_git_tests
cred_ssh_tests
cred_auth_cli_tests
cred_v3_migration_tests
cred_grants_tests
cred_grant_write_tests
cred_placements_tests
cred_folder_audit_tests
cred_broker_tests
cred_placement_write_tests
cred_entity_write_tests
cred_broker_http_tests
cred_broker_auth_tests
cred_ai_bindings_tests
cred_folder_validation_tests
cred_network_view_tests
cred_foundation_tests
opencode_gateway_tests
opencode_adapter_tests
```

2026-11-17 设计审阅补录：以上名称取自 build/structure-work/baseline-debug-test.log，补齐原空代码块，不代表重新执行测试。后续设计队列原 D1–D5 改称 ARCH-D1～ARCH-D5，详见当前状态板；本回执历史原话保留。

最终新增 repository_structure_check、repository_structure_tests，共 25 项；既有名称未删除或改名。baseline 记录保存在 build/structure-work/baseline-*-test.log，最终双配置完整日志 final-debug-test.log / final-release-test.log；末轮改动仅涉及检查工具和文档，已再跑两配置 repository_structure_*，均 exit=0。git diff --check exit=0；最终无 live 凭证夹检查 exit=0。

原 docs/README.md 的导航职责迁至 docs/INDEX_1.md 与下级域索引；原内容冻结至 docs/log/history/DOCUMENT-NAVIGATION-BEFORE-STRUCTURE.md，旧 README 只保留短跳转。自有 resources、4b-lite 与 hook 已在主映射逐文件展开；仅 vendor 按目录登记。354 个基线项中未移动的编辑器/根配置/示例/本机字节码分别保持原位置，不作为遗漏。

## 2026-11-17 B2／D2 设计文档补录

本次只交付 `CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md`，同步工程索引、D1/D2/结构计划的后续入口、STATUS 与离线生成页。计划包含 H0–H3 共 14 项未执行任务、必要 D3 契约与 D5 后续定位；没有修改产品代码或把历史构建结果当作本次验证。后续实现另建 B2 执行回执，本节不更改 S0–S7 历史证据。

| 实际命令 / 检查 | 退出码 / 结果 |
|---|---|
| `node scripts/dev/generate-guide.mjs`（沙箱内首次） | 1；写入已有 index.html 时 EPERM |
| 同一生成命令（工具批准的沙箱外重试） | 0；仅更新 index.html 与 manifest.json |
| `node scripts/checks/structure-check.mjs` | 0；0 errors、59 historical/external notes |
| `node scripts/dev/generate-guide.mjs --check` | 0；来源/模板/输出一致，未写入 |
| `node tests/integration/structure_checks_tests.mjs`（沙箱内首次） | 1；子进程没有返回退出码，unknown-root 断言得到 null；不能算反例检查通过 |
| 同一反例测试命令（工具批准的沙箱外重试） | 0；根预算、未知项、目录/链接/深度、漂移、元数据、中文渲染与只读检查通过 |
| `git -c safe.directory=D:/Projects/cred-ledger diff --check -- docs/design/engineering docs/log/STATUS.md docs/log/STRUCTURE-EXECUTION-RECEIPT.md docs/guide` | 0；Git 使用本次进程参数，未修改任何 Git 配置；新文件另由结构检查及文本检查覆盖 |
| 根直接子项与待办核对 | 根 15 项；14 项未勾选；未删除本机材料 |

未运行产品构建、CTest 或 live 验收；本次没有实现应用服务、共享 HTTP 编排、审计策略统一或并发一致性。没有提交、部署或修改真实凭证/安装配置。

## 2026-11-17 AIDM-S1 设计文档补录

新增 `CRED-AIDM-S1-PROJECTION-PLAN.md`，P0–P4 共 18 项未执行任务；同步工程索引、结构计划队列、STATUS 与离线生成页。只读核对 AIDM 请求/冻结契约及 CloudConnectivity 离线消费实现；本次没有修改投影脚本、测试或外仓文件。执行回执及实际 fixture 摘要由后续执行会话产生。

| 实际验证 | 退出码 / 结果 |
|---|---|
| `node scripts/dev/generate-guide.mjs` | 沙箱首次 1（已有 index.html 写入 EPERM）；工具批准后同命令重试 0，更新 HTML/manifest |
| `node scripts/checks/structure-check.mjs` | 0；0 errors、59 historical/external notes |
| `node scripts/dev/generate-guide.mjs --check` | 0；来源、模板与输出一致 |
| `git -c safe.directory=D:/Projects/cred-ledger diff --check -- docs/design/engineering docs/log/STATUS.md docs/guide` | 0；仅提示仓内既有 LF/CRLF 属性转换，没有空白错误 |
| 新计划严格 UTF-8 / 行尾空白 / 复选框 / 根项 | 通过；18 项未勾选，实际根 15 项 |

未重跑产品构建/CTest、投影测试、跨仓消费测试或 live；上述检查仅是本次设计文档交付证据。未提交、推送、发布或发送跨仓消息。

## 2026-11-18 OPT-01 设计交付补录

新增 `CRED-OPT-01-FOUNDATION-AND-CONSUMERS-PLAN.md`，O0–O4 共 16 项未执行任务；同步工程索引、结构队列、STATUS 和离线生成页。只读核对 Native proxy 重复、请求限额及当前人类/AI 说明，未修改产品代码、测试、UI 或外仓文件。用户与设计会话继续讨论主窗口/托盘，Sol 后续执行规则整理和文档批。

本次实际检查：`node scripts/dev/generate-guide.mjs` 沙箱首次 exit=1（已有 index.html 写入 EPERM），工具批准后同命令重试 exit=0；`node scripts/checks/structure-check.mjs` exit=0（0 errors、59 historical/external notes）；`node scripts/dev/generate-guide.mjs --check` exit=0。新计划严格 UTF-8/无行尾空白检查通过，16 项未勾选，根 15 项。`git -c safe.directory=D:/Projects/cred-ledger diff --check -- docs/design/engineering docs/log/STATUS.md docs/guide` exit=0，仅有既有 LF/CRLF 转换提示。

本次仅设计文档交付，没有运行产品构建、CTest、接口或 live 验收；没有提交、推送、部署或切换服务。实际执行另建 OPT-01 回执，不改写此前各批历史证据。

## 2026-11-18 OPT-02 设计交付补录

交付 `CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md`，U0–U5 共 24 项未勾选待办；更新两份 UI 决策、工程/UI 直接父索引、STATUS 与离线页。记录用户确认的管理盾牌/代理钥匙双托盘、运行才有代理托盘、统一工作区与编辑层级，并补齐运行对象、草稿、关闭/退出、失败恢复和 Sol 执行指令。只读核对 AppWindow、AiAccessTray、GatewayController、WelcomeUi、相关编辑器及资源；首次索引层级/PowerShell 通配路径定位错误已改用实际路径，没有算作验证成功。

实际检查：生成前结构检查 exit=1，仅报告 HTML/manifest 两项漂移；`node scripts/dev/generate-guide.mjs` 沙箱首次 exit=1（EPERM），工具批准的同命令重试 exit=0。随后 `node scripts/checks/structure-check.mjs` exit=0（0 errors、59 historical/external notes），`node scripts/dev/generate-guide.mjs --check` exit=0；`git -c safe.directory=D:/Projects/cred-ledger diff --check -- docs/design/engineering docs/design/ui docs/log/STATUS.md docs/guide` exit=0，只有既有换行转换提示。待办计数 24，实际根项 15；未删除本机材料。

本次仅设计/交接，产品代码与测试未修改，没有启动 Sol 或运行产品构建、CTest、桌面/live 验收。没有提交、发布、部署或改真实任务/服务/凭证。实现事实由后续 OPT-02 执行回执记录，本补录不将设计写成已实施。

## 2026-11-22 初始化模块结构补录

实际新增L3_6-Isolation功能分支，按目录深度登记INDEX_3及结构注册；L5加入初始化向导文件，assets加入setup-guide.jsonl，各直接父索引已同步。没有创建空L3_7或额外阶段目录。产品实现、聚焦构建／检查、失败与未执行真实账号／ACL的边界见[OPT-04回执§51](OPT-04-EXECUTION-RECEIPT.md#51-首页初始化向导与可选隔离模块)。初次结构检查exit1（注册、锚点与指南漂移共5项），收尾结果由该回执补记；当前状态仍只维护STATUS。

## 2026-11-22 VS Code启动修复补录

只修改既有.vscode任务／设置，将F5构建复用原BAT包装、关闭后台自动配置，未新增根项／源码目录。当前实际前置构建exit0、真实Debug入口／首页／退出exit0；错误证据、探针误报与未验证的真人调试器边界见[OPT-04回执§52](OPT-04-EXECUTION-RECEIPT.md#52-vs-code启动前构建时间戳错误修复)。传统安装／卸载仅在STATUS登记后续待办，不阻塞本轮。

## 2026-11-22 可移植分发补录

共享路径／运行资源定位仍归L2；Proxy／Git／Isolation阶段复用，没有新增层级。scripts/setup新增proxy-connection.mjs、manuals新增Windows分发说明，直接父索引均登记。CMake install／CPack在build内生成Release ZIP，不增加根项。实现、失败、定向检查与备份状态见[OPT-04回执§54](OPT-04-EXECUTION-RECEIPT.md#54-windows可移植路径审查与分发基础)。


可移植分发补充：scripts/build新增Inno安装定义与包装，在直接父INDEX_2登记；没有新增产品层或根项，构建脚本不计产品行数。安装定义未编译／安装，编译器跨账号读取限制、子代理65项工作区检查修正及限定Gitea备份见同一OPT-04回执§54。

## 2026-11-22 AI桌面配置结构补录

账号解析和写入仍归L3_6，新增DesktopAccount模块及DesktopRuntime共享脚本，文件使用L4阶段前缀；不新增阶段目录。运行脚本由既有CMake install规则随包，当前未重编安装EXE。账号及启动器合成检查、工程设计／手册均在实际深度父索引登记；README与中文入口同步。真实命令、失败、备份及未验收系统边界见[OPT-04回执§55](OPT-04-EXECUTION-RECEIPT.md#55-ai桌面配置契约账号与可信启动链)。根项15，不删除本地配置或历史材料；离线指南按完整工作树及限定备份候选分别生成检查。

## 2026-11-23 Windows部署首轮实测

目标是先形成可重复安装／运行的Windows体验，再继续现代化和易用性迭代。基线d32659a，工作树起初无改动；根实际14项（含本轮build），未删除用户材料，未提交／推送／发布。完整自有产品208文件、26,359物理行，打包JSONL818行；少于一万行目标仍未达。

### 实施与运行边界

- 使用微软官方、Authenticode有效的VS2022 Build Tools引导程序，安装C++工具、CMake与Windows SDK至`C:\BuildTools\CredLedger`，安装exit0；当前工具为MSVC19.44、SDK10.0.26100、CMake3.31.6。未重启系统。Inno使用当前用户已有的有效签名6.x编译器，未另装Inno；官方下载尝试的超时不计成功。
- 修复`Get-Command`在多个Node／ISCC路径时返回数组的问题，遵从PATH顺序选首个；仅改当前代理／投影／安装入口，未触碰历史4b-lite已安装任务。隔离计划不要求Desktop目录已存在即可解析其配置路径，GUI用DONT_VERIFY取路径；预览不建目录或账号。指南检查归一化CRLF，新增Windows克隆的只读回归，同时保留真实漂移反例。
- 测试修正为当前契约identity、歧义ID拒绝语义、真实示例文件名、11个代理列；没有恢复删除的兼容行为。代理生命周期CTest显式传入当前配置GUI／CLI路径，消除Release误用Debug。
- Release包显式捆绑同一Node22.23.3分发的node.exe／LICENSE，`CRED_PACKAGE_EXAMPLES=OFF`；最终用户无需构建工具或另装Node。本地开发包版本仍0.0.0-dev、未签名。
- 安装目标为`build/deployment-test/Installed CredLedger`，验证没有既有CredLedger安装登记／快捷方式后才执行。安装和卸载均最低用户权限；外部工作区、审计和虚构数据均在build/deployment-test下，未读取真实凭证或调用provider。安装EXE／ZIP在build/packages，日志与合成安装测试脚本在build/deployment-test。

### 当前执行证据

| 命令／检查 | 实际结果 |
|---|---|
| `scripts/build/build.bat Release`（初始环境） | exit1：CMake not found；缺失VS工具链 |
| `node scripts/checks/structure-check.mjs`、`node scripts/dev/generate-guide.mjs --check`（初始） | 各exit1；生成输出CRLF被误报；摘要实际一致 |
| `node tests/integration/gateway_pipeline_tests.mjs` | exit0 |
| `node tests/integration/opencode_adapter_tests.mjs` | exit0；临时配置与DACL保全 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1` | 初始exit1（paths_invalid，沙箱中Desktop路径不可用）；修复后exit0，18项。后续非沙箱可读取该Desktop路径，因此初次“目录不存在”的推断已更正 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolated_client_tests.ps1` | exit0，3项 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | exit0；此守卫仅证明其扫描规则，不等于秘密全面审计 |
| `node tests/integration/structure_checks_tests.mjs` | exit0；CRLF只读通过且真实漂移仍失败 |
| `node scripts/checks/application-boundaries.mjs` | exit0 |
| `cmake --preset vs2022-x64 -DCRED_PACKAGE_EXAMPLES=OFF -DCRED_BUNDLED_NODE=C:/Users/ExampleUser/tools/node/node.exe -DCRED_NODE_LICENSE=C:/Users/ExampleUser/tools/node/LICENSE` | exit0；使用VS附带CMake绝对路径 |
| `cmake --build --preset release --parallel 4` | exit0；完整Release构建 |
| `ctest --preset release --output-on-failure` | exit8；31/40通过；完整原始日志保留为release-ctest.log |
| 定向重建`cred_ui_tests cred_workspace_contract_tests cred_foundation_tests cred_git_tests` | exit0；在一次诊断／修复批后只重建相关目标 |
| `ctest --preset release --rerun-failed --output-on-failure` | exit8；原9个失败项中5个通过，4个剩余；release-retest.log保留。仅此子进程使用Windows PowerShell模块路径，避免Codex的PowerShell7模块污染Node启动的PS5.1 |
| `powershell ... tests/integration/gateway_process_tests.ps1 -CredPath <Release/cred.exe> -HostPath <Release/CredLedger.exe>`（工具批准的非沙箱） | exit0，20项；沙箱的start_failed来自Windows进程查询限制，不放松生产进程身份验证 |
| `cmake --install build/vs --config Release --prefix build/deployment-test/payload` | exit0；从生产安装规则收集资源 |
| `cpack --config build/vs/CPackConfig.cmake -C Release -B build/packages` | exit0；ZIP包含Node与许可，不带教学记录 |
| `powershell ... scripts/build/build-installer.ps1 -PayloadDir build/deployment-test/payload -Compiler <current-user Inno/ISCC.exe>` | exit0；最后一次编译14.375秒 |
| 安装EXE／Windows登记／开始菜单／GUI首次启动／正常退出 | 安装exit0。首次测试错误断言4个默认工作区而exit1；实际只有permissions_management／credential_proxy／git_assistant三份，凭证夹应由用户选择／创建。纠正测试断言后通过，没有修改产品使其迁就错误测试 |
| 临时安装后专项、同版重装、卸载、外部工作区SHA256保全 | exit0，20/20；重装／卸载exit0，登记和开始菜单快捷方式已清除，合成用户数据保留 |
| 分发目录`runtime/node.exe --version`、`cred.exe --help` | 均exit0；Node v22.23.3 |

### 未通过／未验证

`cred_ui_tests`仍报“Valid catalog human grant rejected”；`cred_workspace_contract_tests`继续到响应式矩阵后报“Primary list/details must follow actual responsive geometry”；`fleet_projection_tests`使用已改布局的示例输入时生成失败，直接入口为`FAIL code=file_unavailable`。上述三项保留，不把安装专项通过写成整套产品验收通过。测试截图亦显示窄窗口标题与导航存在截断，后续易用性迭代应优先处理响应式布局。

没有执行正式acceptance SkipLive、Debug全量、真实隔离Apply、真实凭证／provider、已有旧版本升级、跨设备、系统重启登录自启或签名／SmartScreen验收。仅证明本机新装／同版重装／卸载、安装GUI启动和相应合成检查。安装测试已卸载；构建工具保留供后续迭代。
收尾检查：结构exit0（0 errors／56历史或可选引用说明）、指南--check exit0、git diff --check exit0；ZIP内六项关键资源与暂存payload的SHA256一致，未包含产品examples／keys目录，上游SOCKS教学文档保留。最终包大小和SHA256见build/packages/deployment-test-manifest.json。首次ZIP扫描把上游examples文档误作产品样例，收窄至包根产品examples后通过，未删除vendor材料。

## 2026-11-23 桌面快捷方式专项实测

用户追问正常安装／卸载及桌面快捷方式。本轮不改产品／安装器代码，继续使用SHA256为DF22ED839906946F73AF9B9A1112BCE8941C06B1CB9C3C0B4374F5B417ED6F67的同一setup EXE。

先以工具批准的非沙箱测试脚本核对无既有CredLedger用户／系统登记、桌面／开始菜单快捷方式及目标安装目录，然后用`/CURRENTUSER /TASKS=desktopicon`安装到`build/deployment-test/Desktop Shortcut Test`。验证真实桌面的CredLedger.lnk存在、TargetPath与WorkingDirectory指向该次安装、无意外参数；实际从该桌面快捷方式启动GUI，传入独立合成工作区，确认主窗口／工作区初始化并正常退出。随后执行该次安装的unins000.exe，验证桌面与开始菜单快捷方式、Windows登记和程序均移除，安装目录外的合成工作区保留。

`powershell -NoProfile -ExecutionPolicy Bypass -File build/deployment-test/test-desktop-shortcut.ps1`：exit0，16/16检查通过。日志为build/deployment-test/desktop-shortcut-smoke.log，结构化结果为desktop-shortcut-results.json，安装／卸载日志为desktop-install.log和desktop-uninstall.log。测试副本已卸载，没有留下应用或桌面入口。

桌面选项默认unchecked；正常交互安装时选择“Create a desktop shortcut”即可创建。初始沙箱对Desktop的Test-Path返回拒绝访问，不能据此证明目录不存在；本轮非沙箱确认可用，修正前轮回执的环境描述。三个既有产品回归的未通过状态、未签名开发包和跨设备／旧版升级未验证边界保持，不把此专项扩展成全产品验收通过。
## 2026-11-23 桌面默认开启与回归修复

按用户要求，问题在本仓内直接修复并验证；回执用于记录证据，不把已定位的修复工作转回原开发者。`scripts/build/CredLedger.iss`移除desktopicon的unchecked标记，安装页默认勾选，仍允许用户取消。此前“默认unchecked”记录只描述上一版安装包。

### 已实施与验证

- 公共Folder布局入口补充窗口DPI作用域，避免从消息处理器外选择集合时误用系统DPI；Release `cred_workspace_contract_tests`通过（最终全量中5.39秒）。完整自有产品208件、26,360物理／24,858非空行；打包JSONL818行另列，vendor／测试／工具／构建排除，一万行目标仍未达。根实际14项，无新增根文件或删除用户材料。
- fleet投影改按契约identity解析device／ai-identity／service来源，支持改名与多份文件；跨物理文件重复ID拒绝，全部声明源纳入输出覆盖保护；secret-*按契约扫描。新增改名、重复ID与通配秘密泄漏反例。Node契约313项、212个负例exit检查通过；PowerShell投影专项通过。固定夹具JSON／JSONL以.gitattributes约束LF，目录内行尾规范化、manifest文件／生产器摘要同步；fleet.synthetic.json仍为2134字节、SHA256 7dc6c7c370f60b5dcfd0ff95a5de3e824f869e38f8cf9f01016d99defd29e9fa，不改变冻结依据的历史摘要。
- UI测试修正为当前共享导航、动态编辑控件、由顶层宿主传播DPI以及以物理像素创建合成模态；人类授权使用真实的合成placement关系并明确选择已部署凭证。仅凭证资源检查替换已删除的Game资源假设，不恢复旧功能；历史／原文查看按identity重新覆盖。权限专项`--permission-forms examples/creds-demo` exit0，包含取消／确认／修订冲突／模型收窄与人类签发，日志iteration11-permission.*.log。
- 代理生命周期测试规范化Windows可执行路径，等待端口监听后的可验证归属状态，避免GUI启动持有控制锁时用固定500ms误判。保持原进程路径／创建时间／命令行验证，不放松归属规则；最终CTest gateway_process_tests通过（8.66秒）。所有代理仅合成输入、本机临时端口，旧4010不操作。

### 安装包与桌面默认专项

`cmake --install build/vs --config Release --prefix build/deployment-test/payload`、`cpack --config build/vs/CPackConfig.cmake -C Release -B build/packages`及`powershell ... scripts/build/build-installer.ps1 -PayloadDir build/deployment-test/payload -Compiler <current-user ISCC.exe>`均exit0，包含本轮布局代码及Node22.23.3／许可，不带产品教学示例；此后只修改测试／文档／仓库工具，没有再改产品二进制或包内脚本。

`powershell -NoProfile -ExecutionPolicy Bypass -File build/deployment-test/test-default-desktop-shortcut.ps1` exit0，16/16。预检无既有用户／系统安装或同名桌面／开始菜单快捷方式；不传/TASKS安装至`build/deployment-test/Default Shortcut Test`，默认创建桌面入口，目标与工作目录准确、无额外参数；实际从.lnk启动GUI并初始化独立合成工作区，正常关闭exit0。卸载exit0，两处快捷方式、登记与程序移除，外部工作区保留，测试安装已清除。证据default-desktop-shortcut-smoke.log、default-desktop-shortcut-results.json及default-desktop-install／uninstall.log。

当前setup SHA256 `9B669232A70C0D88C400E33F18EB2D962442C158F55444A783C41DB98A4EFADB`；ZIP SHA256 `99F0ED67AA365107243544FC1C7A5FA9B4E54A2F06D51701886713F1E2216D98`；字节数与完整状态见build/packages/deployment-test-manifest.json。0.0.0-dev未签名，没有提交／推送／发布。

### 回归过程与开放项

保留iteration2至iteration13的原始日志。分阶段定向构建均exit0；修复一个可定位失败后继续到下一个阶段，没有删除失败断言来冒充通过。一次`ctest --preset release --output-on-failure` exit8，37/40（iteration7-release-ctest.log），含唯一双语ui-smoke 1/1。该次三个失败为UI90秒超时、代理归属查询时序及生成指南漂移；权限超时后来以有效placement选择修正并在专项通过，代理最终定向CTest通过，指南在收尾更新后独立复查。

最终`ctest --preset release -R '^(cred_ui_tests|gateway_process_tests)$' --output-on-failure`为1/2，代理通过；UI继续通过权限与Round23审计／模型／人类表单，再暴露旧Game资源断言。修正为当前credential-only后，仅重跑`cred_ui_tests`仍exit8（13.90秒），已经过历史／原文窗口，失败为`Gateway UI was not checked`。另一次中间运行曾在OPT-02阶段报Unicode到本机多字节编码转换异常；后续运行未再次出现，根因未确认，不标记已修复。此轮定位预算到此保留开放UI回归，不把分发专项或各项后续通过合并冒称全量40/40。

未做正式SkipLive、Debug全量、真实账号／ACL Apply、真实provider、跨设备、旧版本升级和签名／SmartScreen验收。收尾仅重新生成离线指南并执行结构、指南只读与空白检查；实际结果记于收尾日志。
收尾结果：结构最终exit0（0 errors／56历史或可选引用说明）、指南--check exit0、git diff --check exit0。首次结构复查发现25秒超时的权限专项在仓根遗留`round22-permission-test-10464`；确认属于本轮合成测试后，核对源／目标绝对路径均在仓内，将整份证据移至`build/deployment-test/failed-permission-fixture-10464`，未删除内容或用户资料，根恢复14项，再查通过。非沙箱只读复核Windows安装登记、桌面及开始菜单入口均不存在；暂存GatewayProcess脚本摘要与当前源一致。未重复全量套件，最终开放项仍以本节为准。
## 2026-11-23 首次使用与兼容示例

用户要求新手默认可用、错误逐段中文在上英文在下、首次引导仅在成功创建自己的配置或明确跳过后完成。本轮直接实施并构建，所有既有未提交改动保持，未提交／推送／发布，也未替换用户现有安装。

### 行为与状态

- 用户原来选择的D:/Projects/AIDevelop/cred-ledger/examples/creds-demo仅有旧ui-contract.jsonl，没有当前folder-contract.jsonl。只读确认原因，原目录不修改、不自动迁移；当前随包demo严格校验0错误／0警告。首页“体验示例”复制已校验的契约与声明集合到独立可写目录；不复制keys或额外文件，不覆盖已有编辑，不启动服务。
- 正常wWinMain入口启用首次检查，实际RunApplication消息循环在可交互后打开向导；代理专用启动不显示。默认第一项“直接创建”，第二项先体验、第三项明确跳过。创建按位置、生成预览、使用教学顺序解锁，提供默认个人目录；演示顶部有操作提示与创建继续入口，随可用宽度换行布局。
- 独立onboarding.jsonl不更改严格的两项user_config格式。程序生成v=1、kind=onboarding、generator=CredLedger及status。开始pending，完成自己的空白目录及关联工作区并成功打开才completed，明确跳过才skipped；关闭／失败record_failed。缺失、损坏、未完成或写入失败均不能抑制下次引导，原子替换前使用现有独占锁。用户数据与状态位于安装目录外，重装不重置完成记录。
- 目录错误显示发生／原因／下一步与所选路径，每段中文后换行显示对应英文；只用固定原因，不拼入解析异常或凭证内容。模板及状态写入失败也提供解释和恢复步骤。现有五步快速指南及可选隔离保留；系统账号、ACL、真实provider、旧4010均不操作。

### 构建与验证

`cmake --build --preset release --target CredLedger cred cred_workspace_contract_tests cred_ui_tests --parallel 4` exit0（onboarding-package-build.log）；末次错误分段断言及测试可见性修复分别定向构建exit0，不改变已打包产品代码。

原始初始化向导断言错误地假定所有桌面均为宽窗；150%DPI环境实际为堆叠布局，改为按实际逻辑宽度验证左置或上置且无重叠。早期combined测试在验证错误弹窗时超时，用户看到的D:/Temp/cred-r67-contract-.../legacy-demo弹窗是本轮故意构造的旧格式夹具，不是用户真实demo再次失败。消息框自动关闭回调不可靠，改为WorkspaceOptions注入错误呈现器，仍经真实导航失败路径校验实际消息、原文件和当前页面，产品默认仍显示原生MessageBox。保留onboarding-focused／diagnostic／repair／trace／final等失败与超时日志。

`ctest --test-dir build/vs -C Release -R '^(cred_onboarding_tests|cred_ui_locale_tests)$' --output-on-failure`最终exit0、2/2（onboarding-verified-tests.log，3.29秒）；随后新增逐段换行断言及按提示长度布局，最终以仓外分发完整验证为准。一次重链接撞到尚未结束的测试进程，LNK1104原日志demo-progress-build.log保留；测试结束后重建exit0。另一次手工CMake路径多写一层导致命令未找到，立即更正，不算产品失败。

将Release安装资源暂存到仓外但仍位于测试workspace的D:/Projects/DeployTest/CredLedger-onboarding-20261123，命令`cmake --install build/vs --config Release --prefix <stage>` exit0。打包完成后才将两个测试exe放入暂存目录，测试工具不进入ZIP／setup。以TEMP为工作目录运行暂存cred_workspace_contract_tests.exe --initialization-guide：exit0，119项（旧指南40、示例到51、生命周期到119）；包括真实消息循环自动触发、completed／skipped不再触发、代理专用不触发、损坏／不可写记录、默认创建、演示继续、取消、失败保护、空白数据及重复演示编辑保留。证据onboarding-portable.stdout／stderr.log。

仓外同屏双语smoke首次被隐藏启动器的窗口可见性假定阻断（Changed proxy state...），测试明确显示窗口后定向重建并仅重跑该专项exit0（onboarding-portable-smoke-final.stdout.log）。没有重复尺寸／DPI矩阵。暂存cred.exe folder-check --folder <stage>/examples/creds-demo --strict --json exit0，0错误／0警告（onboarding-portable-check.json）。onboarding-start／create／demo截图已查看，入口默认、逐段双语与继续按钮可读。暂存与构建GUI SHA256均EC4BF80B72505DDBBB8476FFB540075AAE49AC3F991D2B99377B3CF762DDB2B6。

### 产物与边界

CPack及Inno编译均exit0，使用CRED_PACKAGE_EXAMPLES=ON，携带Node22.23.3与同分发许可。产物：

| 文件（build/packages） | 字节 | SHA256 |
|---|---:|---|
| CredLedger-0.0.0-dev-windows-x64-setup.exe | 24736538 | 18B4F0248DF217FA9A1B34DE56219B611B906760AC86EDEF2C083F0F4828A113 |
| CredLedger-0.0.0-dev-windows-x64.zip | 35395632 | E3D9CA1497434858718FB4461E38CF64899E31904DDA8C4ACC8669888E7C8C78 |

保持桌面快捷方式默认勾选。当前新包未重新执行安装／卸载，也未覆盖D:/测试待删/CredLedger的既有安装；上轮16/16为历史证据，不能冒称本包同项已验。0.0.0-dev未签名；跨设备、旧版升级、正式SkipLive、真实provider／账号／ACL及历史广域UI失败仍开放。

完整自有产品代码为src/pipeline内cpp／h／mjs／ps1／rc共208件26,577物理行；产品JSONL853行单列，SVG／ICO、索引、第三方、测试、工具及构建不混入代码行。一万行目标未达。根实际14项，无新增根项或删除用户材料。收尾指南生成、只读漂移、结构与git diff --check结果补于下方。

收尾实际结果：指南生成exit0、--check exit0，结构exit0（0错误／56历史或外部引用说明）、git diff --check exit0。对应onboarding-guide-generate／guide-check／structure-check及diff-warnings日志保留；产物摘要写入build/packages/onboarding-test-manifest.json。没有以本轮专项覆盖历史全量失败。

## 2026-11-23 私人Gitea备份

用户明确要求将本项目推送到私人Gitea。当前分支main，已配置origin为http://192.0.2.14:3000/player/cred-ledger.git，未更换远端或凭据、未操作浏览器登录态。

- `git fetch origin --prune` exit0；`git rev-list --left-right --count HEAD...origin/main`为0／0，起点d32659a。没有合并、强推或重写远端历史。
- 审阅未提交修改，仅将.gitattributes、CMake、产品源码、合成测试及文档共43个显式路径写入build/deployment-test/gitea-backup-paths.nul后使用`git add --pathspec-from-file=... --pathspec-file-nul`暂存。其余显示为修改的合成夹具经Git行尾规范化确认没有内容差异，未制造额外修改。build、安装器、个人设置、真实凭证及仓外旧示例不入库。
- 新增内容高置信密钥／令牌／URL内凭据模式扫描无命中，仅记录类别与路径，不输出匹配值。首次路径筛选把scripts/build误认成根build，修正为根目录锚定并人工复核后通过；不是发现真实秘密。`git diff --cached --check` exit0；指南--check exit0；结构exit0（0错误／56历史或外部说明），日志gitea-backup-structure.log。
- `git commit -m "feat: improve Windows onboarding and deployment testing"` exit0，生成60ae6644790aef02a46e29ffe72debb47bb46c45，43文件711新增／129删除。`git push origin HEAD:refs/heads/main` exit0，远端由d32659a更新到60ae664；随后`git ls-remote --exit-code origin refs/heads/main`完整hash与本地HEAD一致。

本节及STATUS为实际成功推送后的文档补记，另行正常提交并推送。没有额外修改产品或重跑已通过的产品测试；上一轮仓外119项、双语smoke和严格demo校验，以及历史广域UI开放项仍按原事实记录。完整自有产品208件26,577物理行／JSONL853行单列，根14项，一万行目标未达。未部署、发布安装包或修改用户现有安装。

## 2026-11-23 私人Gitea安装包下载

用户要求Gitea项目像现代项目一样提供EXE安装器。此前Git推送只保存源码，build与二进制一直排除；本轮使用仓库版本附件提供下载，不将安装器硬塞进源码历史。

确认origin仓库player/cred-ledger仍为private，当前账号具备push权限，原来没有版本。使用Git凭据助手的现有凭据，只在进程内存中发送到已配置的同一私人Gitea；不输出或保存口令／令牌。没有使用浏览器、读取cookie或更改访问权限。

发布版本：[v0.0.0-dev.20261123](http://192.0.2.14:3000/player/cred-ledger/releases/tag/v0.0.0-dev.20261123)，名称CredLedger Windows Preview — 2026-11-23，prerelease=true、draft=false。先创建草稿，附件校验后公开给有权限的仓库用户。标签通过git ls-remote及Gitea API核对为3ca0c0b13d82e26d319786f65b451a35b1f1503e，与本次预览的产品源码一致；本轮仅补下载文档，不改变产品二进制。

附件EXE为24,736,538字节、SHA256 18B4F0248DF217FA9A1B34DE56219B611B906760AC86EDEF2C083F0F4828A113；ZIP为35,395,632字节、SHA256 E3D9CA1497434858718FB4461E38CF64899E31904DDA8C4ACC8669888E7C8C78。另附212字节SHA256SUMS.txt，摘要06B74354020825231D5683FC09781854FDE46584104BBA7A98C95D0BB2813F12。三项均完整下载并核对字节数／摘要通过，不以上传响应或服务器文件大小代替内容核验。

首轮校验下载较慢，最初被当成上传停滞；更换原生HTTP请求并复用已成功校验的安装器，随后完整ZIP下载与摘要也通过。过程log保留于build/deployment-test/gitea-release-upload.log、gitea-release-native-upload.log及gitea-release-verified-upload.log；标签API返回数组，首次最终检查误报release_tag_commit_mismatch，git ls-remote确认实际标签正确，修正读取形状后finalize exit0，没有重建标签或重复上传附件。结构化结果build/packages/gitea-release-receipt.json，最终日志gitea-release-finalize.log。上传脚本与凭据均不进入源码，脚本本身也不含凭据。

README、中文入口及Windows手册添加EXE／版本页下载链接，登录后可下载。此为未签名开发预览；沿用仓外119项、双语smoke和demo严格校验，不重新宣称安装／卸载、跨设备、升级、真实provider或历史广域UI已验收。完整自有产品208件26,577物理行，JSONL853行单列，根14项，一万行目标未达。未覆盖用户当前安装。文档生成与检查后，仅提交下载说明与生成指南并正常推送main；不强推。

## 2026-11-23 用户选择工作区与模板合并

用户先要求把creds-workspaces放进程序目录并区分模板，随后提出同级CredLedgerWorkspaces，最终明确为“首次创建或选择已有凭证的工作区，此后每次启动选择对应工作区，不写死路径”。本节以最后要求为准。

### 当前行为

- 正常GUI启动显示创建／打开工作区窗口，用系统文件夹选择器选任意可写位置；取消退出，不偷选默认目录。创建后逐步教学，成功前保持未完成状态；打开有效已有工作区后进入对应凭证页。代理专用启动不弹窗，用户显式--folder／--workspace仍可用于自动化。
- 外层工作区支持creds与RunWorkspaces子目录；每次选择外层目录即可。为便于使用已有凭证，也接受直接含folder-contract.jsonl的目录。权限、代理与Git配置从本次选定的RunWorkspaces读取，切换工作区时三者一起切换，不借用前一工作区。不会覆盖已有配置、自动签发或启动服务。
- 模板仅在程序templates/workspaces与templates/demo，旧的顶层workspaces与examples不再进入新分发。界面拒绝把模板当个人数据打开，提示创建／体验入口。演示副本在选定工作区/demo内，仍按creds／RunWorkspaces区分虚构凭证与配置；模板本体不修改。
- 安装升级仅在文件与新模板SHA256完全相同时清理旧workspaces／examples模板；用户改过的旧文件保留。用户数据不作为安装文件登记，卸载保留用户选择的目录。

### 构建与验证

受影响Release产品／CLI／工作区与UI测试构建均exit0；中间固定路径方案及后续选择器构建日志workspace-layout-*、workspace-sibling-*、workspace-picker-*保留，不把它们混作同一最终实现。新包install阶段只含exe、runtime、templates，不包含个人目录或测试exe；测试工具在打包后另拷入仓外stage。

最终仓外D:/Projects/DeployTest/CredLedger-workspace-picker-20261123，以TEMP为工作目录：cred_workspace_contract_tests --initialization-guide exit0，共178项（原指南44／示例57／完成状态130／选择器169／会话内切换178）；包含不同任意名称目录、每次启动重新选、已完成后仍可新建、取消无默认路径、模板拒绝、演示继续与真实异步切换各功能配置。cred_ui_tests --bilingual-smoke exit0；cred folder-check --folder <stage>/templates/demo --strict --json exit0，0错误／0警告。日志workspace-picker-portable-onboarding／bilingual.stdout.log及workspace-picker-demo-check.json。

安装专项使用从真实ISS仅替换AppId与快捷方式名称的隔离副本，不改真实安装登记：安装、同版重装、清理与新模板相同的旧目录、保留修改过的旧文件、卸载清除程序并保留所选外部工作数据，共14/14，workspace-picker-install-smoke.log。产品ISS使用同样代码，Inno最终编译exit0。早期固定目录阶段也做过独立14项验证，实际结果按各日志区分。

本轮文档编辑曾因脚本未统一CRLF导致用户手册差异错误扩大；在暂存前由diff --numstat发现，从本轮起点HEAD恢复该手册后只重做相关段落，全文保留，未把截断文件提交或发版。JSONL路径转义也在解析检查时发现并修正，未进入构建产物。未将这些编辑错误冒充产品失败或隐藏。

### 本机安装与数据保护

在用户最初要求下曾将D:/测试待删/creds-workspaces移入程序内，8文件摘要不变并完整备份，日志workspace-layout-installed-update.log。用户随后自己整理出D:/测试待删/CredLedgerWorkspaces/creds及RunWorkspaces，本轮只读取文件名／长度／摘要核对，不输出凭证值。最终使用选择器版本更新D:/测试待删/CredLedger：安装exit0，GUI摘要195BCFE9846CE72B7A398EFC44140A3F1C9AF4C1B4D56D06BB35A145CCCC7476与stage一致；外部用户工作区38文件数量／摘要全部不变。中间程序内空白creds-workspaces确认与旧快照8文件一致后移动到build备份，未覆盖用户整理的RunWorkspaces。

证据workspace-picker-installed-update.log、workspace-picker-installed-backup/result.json，完整旧程序与中间目录均保存在build备份；无递归删除用户材料。当前程序顶层只保留runtime／templates及可执行文件，业务数据通过启动选择器指定。未代用户打开真实凭证工作区、启动provider、修改ACL／账号／任务或旧4010。

新setup位于build/packages/workspace-picker/CredLedger-0.0.0-dev-windows-x64-setup.exe，24,731,531字节，SHA256 AA5C91A0721F1CDF2E357239564904EC457729DBFF02698F49DF39AD7A7E03EE。本轮产品代码208件26,670物理行，JSONL861行单列，根14项；一万行目标未达，历史全量UI等开放项不被本轮专项覆盖。用户最新授权不再要求固定目录，文档与最终产物均按可选路径记录。

### 私人Gitea同步与最终收尾

最终源码27路径在新增秘密高置信模式扫描无命中、暂存空白检查与指南／结构检查通过后提交81828c239f90724f1c5c312b448b40a959c1ed6a，正常推origin/main并ls-remote核对一致。用户真实工作区、build备份、测试exe及安装器均未加入源码。随后发布私人预览v0.0.0-dev.20261123.2，tag指向81828c2，prerelease=true／draft=false；只提供本轮EXE与109字节SHA256SUMS.txt，不把上一轮ZIP冒称本轮产物。

安装器与校验文件均完整下载并核对字节数／SHA256后才解除草稿。setup摘要AA5C91A0721F1CDF2E357239564904EC457729DBFF02698F49DF39AD7A7E03EE，校验文件摘要4ACEA0EA2322F5DCAD23AAE208B71DA1CFF5B5EA00F87C1D25295C2E3B117D70。下载较慢，持续等待到实际完成；日志gitea-workspace-preview-upload.log、结构化build/packages/workspace-picker/gitea-release-receipt.json。凭据只在内存中传给原私人Gitea，不读浏览器登录态或写出认证值。

另以合成回归捕获并查看工作区选择器截图，创建／打开／取消按钮及中英说明可读，178项再次通过（workspace-picker-preview-tests.log）；没有改产品或重复矩阵。指南重新生成及--check exit0，结构0错误／56历史说明，git diff --check exit0。README及当前手册下载入口更新到本版；这些文档与生成指南另行正常提交推送，保留产品tag不移动。

## 2026-11-23 外层容器与安装器同步修复

用户明确要求：选择的目录是外层容器，creds与RunWorkspaces必须创建在它的内部；每次源码改变也重建安装器，真实卸载／安装由用户自己操作。用户随后删除了D:/测试待删/CredLedger，代理停止锁定调查，不再创建该安装目录、关闭用户程序或替用户安装。

### 根因与源码行为

调查时仅比较安装目录与构建目录GUI摘要：当时安装GUI为EC4BF80B72505DDBBB8476FFB540075AAE49AC3F991D2B99377B3CF762DDB2B6，与上轮工作区选择器构建195BCFE9846CE72B7A398EFC44140A3F1C9AF4C1B4D56D06BB35A145CCCC7476不同，证明当时运行的安装副本较旧；没有证据认定用户运行了哪个安装器。外层工作区缺少顶层folder-contract.jsonl本身正常，契约应保留在creds中。

旧首页创建及首次向导“更换位置”仍可能把所选目录直接作为凭证目录；当前改为保留明确的外层workspace结果，凭证目标总是selected/creds，关联配置目标总是selected/RunWorkspaces。共享CanCreateWorkspace校验所选容器，允许程序生成的已知子目录续办，拒绝覆盖已有凭证或无关文件。首页凭证入口、已有关联、已有目录向导及预选外层目录先统一解析到creds，再进入既有加载与编辑流程；提示文字也明确可选择外层容器。原修订、CAS、授权和代理操作边界保留。

### 当前验证

早期本轮`outer-workspace-tests.log`为exit8：双语smoke通过，工作区测试在“Canceling workspace selection must exit without silently choosing a default”失败。只读进程检查发现用户另有真实CredLedger窗口，旧测试使用全局FindWindowW误把它当作测试窗口；回归窗口定位改为EnumThreadWindows，仅检查本测试线程并保留标题匹配，不关闭用户进程。原失败日志保留。

源码代理随后完成Release CredLedger、cred_workspace_contract_tests及cred_ui_tests构建exit0；定向CTest为2/2、exit0（source-agent-tests.log，5.87秒），包含202项累计断言：指南44、示例57、完成状态130、选择器170、切换179、外层入口202。新增验证启动与首页创建都只在所选容器内生成creds及RunWorkspaces、已有外层目录所有入口都可打开，以及不移动或修改凭证契约。GUI冻结摘要8EA90EDCB0D24DFB33A69C3A9997286D3E1930509F701B47C8411E5B80590119。源码冻结与日志见source-agent-status.txt、source-freeze-for-installer.txt、source-agent-build.log及source-agent-tests.log。

### 交付与边界

安装定义使用AppVersion 0.0.0.3，显示版号0.0.0-dev.20261123.3和独立文件名CredLedger-0.0.0-dev.20261123.3-windows-x64-setup.exe。构建脚本新增可选ReferenceBinDir，本机构建打包时逐项比较暂存GUI／CLI与刚完成Release构建的SHA256，拒绝旧暂存二进制。外部分发者仍可提供独立已审查PayloadDir，不强制依赖本机目录。

本轮尚不把安装器编译等同真实安装验收；用户明确自行测试安装／卸载。代理不读取或修改用户真实凭证、不创建账号／ACL／计划任务、不启动provider。build中的旧安装器与失败日志保留，最新交付用版本化文件名和摘要区分。完整自有产品208件26,683物理行，产品JSONL861行单列，根14项，一万行目标未达，历史广域UI开放项保持。

### 本轮最终安装器

安装器代理在源码冻结后重新执行Release暂存并以ReferenceBinDir核对构建／暂存二进制，Inno编译exit0。最终文件：D:/Projects/DeployTest/cred-ledger/build/packages/outer-workspace-fix/CredLedger-0.0.0-dev.20261123.3-windows-x64-setup.exe，24,731,249字节，SHA256 05F52384ED0925DE447D7DB8BE7D6C51E9750AA1EF947EC5EB821ECEE50DCC08。构建GUI与暂存GUI的SHA256均为8EA90EDCB0D24DFB33A69C3A9997286D3E1930509F701B47C8411E5B80590119；产物记录build/packages/outer-workspace-fix/manifest.json及installer-agent-status.txt。

manifest准确记录起点提交7705e66816a9a7a65941c180411a59b3e0cb3b23加本轮尚未提交的修复，不把该提交hash当作完整产物来源。当前.3仅本地生成，没有上传Gitea、提交、推送、安装或卸载。用户删除的安装目录不由代理恢复，真实测试结果由用户后续反馈；.2的已发布附件和历史验收原样保留。

最终收尾：安装器代理另以旧GUI暂存副本验证ReferenceBinDir防旧包检查，按预期拒绝并返回release_payload_outdated_CredLedger.exe，日志installer-agent-stale-guard.log；manifest记录stalePayloadGuardVerified=true。文档代理重新计算完整产品总量、直接核对最终安装器摘要，指南生成及--check exit0，结构exit0（0错误／56历史说明），git diff --check exit0。当前源码与文档保持未提交，未启动Gitea上传；本地版本化安装器交由用户真实测试。

## 2026-11-23 Gitea .3源码与安装器同步

用户指出Gitea仍下载旧安装器。本轮把源码、版本标签、实际附件和当前下载入口一起同步，未运行安装／卸载或访问真实工作区。

审阅当前16路径，包括外层容器修复、合成回归、唯一.3安装器名称、旧暂存GUI／CLI摘要拒绝及已有文档；新增内容高置信秘密模式扫描0命中，指南--check与结构检查exit0，暂存git diff --check exit0。fetch确认main与origin/main差异0／0，提交2289fccd5039a512ea2e2548c6c3b0b3607e0d36后正常推送并ls-remote核对完整hash一致。只暂存显式审阅路径，build、安装器、个人数据和认证信息全部排除。源码就绪证据build/deployment-test/gitea-source-ready.json，发布代理据此创建标签，不再用旧7705e66标记新的安装器。

私人版本[v0.0.0-dev.20261123.3](http://192.0.2.14:3000/player/cred-ledger/releases/tag/v0.0.0-dev.20261123.3)的release ID为50，source commit为2289fcc，prerelease=true、draft=false，仓库保持private。EXE完整文件名CredLedger-0.0.0-dev.20261123.3-windows-x64-setup.exe，24,731,249字节，下载SHA256 05F52384ED0925DE447D7DB8BE7D6C51E9750AA1EF947EC5EB821ECEE50DCC08，与本地已验证安装器相同；120字节SHA256SUMS.txt完整下载摘要C3A18ADFF35288006774624803756F28AE6E28C8AA7FF71CE153636081D5F0B6。发布代理在下载验证完成后解除草稿，保留凭据仅在进程内存中；过程与最终结果见gitea-upload-agent-status.txt及相应发布日志。

旧v0.0.0-dev.20261123与.2标题／说明明确标为SUPERSEDED by .3，保留原附件和历史，不删除、不覆盖旧产物。README、中文项目入口与Windows分发手册改为新的唯一文件名直链，避免当前用户再次从主入口取得旧包。链接文档只在发布代理确认PUBLISHED AND VERIFIED后才提交推送；更新后重新生成指南并检查漂移、结构、空白。源码／打包既有202项、CTest2/2、哈希同步及旧载荷拒绝保持原证据，不重复广域测试、不宣称已做真人安装／卸载。

完整产品208件26,683物理行，产品JSONL861行单列，根14项；一万行目标及历史广域UI开放项不变。下载链接与此实际回执以单独文档提交收尾，产品.3标签固定，不移动。

## 2026-11-23 单一向导与两目录复用

用户要求只保留一个引导，只创建一次所选容器内部的creds和RunWorkspaces；没有完成、跳过或成功选中已有目录时，在JSONL注释字段记录原因，首次点击核心功能才自动提示。本轮主会话负责沟通，源码、验证和交付由子代理分别承担，不触碰真实工作区或用户已删除的安装目录。

### 行为与状态

正常启动先显示首页，唯一设置向导同时承接直接创建、已有目录、体验及明确跳过；旧启动选择器、旧首次向导和独立快速指南实现已删除，首页只保留一个手动向导入口。未完成的首次核心功能点击进入同一个向导。创建成功后路由到原点击功能；成功打开已有工作区写existing_selected，创建写completed，明确跳过写skipped，三种结果结束自动提示。取消、关闭或失败写pending／record_failed及非空note，不能当作完成；旧版四字段终结记录继续有效，下次写入时补note。

个人容器只创建creds与RunWorkspaces，切换功能复用这对目录，保留已有编辑；中断创建可复用已存在creds并补缺失配置。演示在个人设置目录旁的demo内独立生成，不在个人容器增加第三目录，保留继续教学入口。没有固定业务盘符路径，没有授权、服务或Git应用的隐式副作用。

### 本轮构建与验证

Release定向构建exit0，测试代理只修改tests/ui的受影响验证。首次cred_onboarding_tests在第182项因测试把合法JSONL锁文件当作多余输出而失败；修正断言为不生成creds／RunWorkspaces，测试目标重建exit0，最终251项通过。cred_ui_locale_tests同屏双语smoke通过，未跑语言、DPI或广域矩阵。证据single-guide-build.log、single-guide-tests-attempt1.log、single-guide-build-repair1.log及single-guide-tests-attempt2.log，源码冻结source-freeze-for-installer.json。没有把历史202项当作本轮结果。

构建GUI摘要0C7C5916C26696CC1EBF07F762255E7F5E7B6A03D91C311C1F4EAE71048B0B68。交付代理在FINAL BUILD READY后CMake install到全新single-guide-final-payload，并用ReferenceBinDir逐项匹配GUI／CLI；旧.3暂存被预期拒绝exit2，错误release_payload_outdated_CredLedger.exe，日志single-guide-stale-payload-check.log。新包Inno编译exit0，AppVersion0.0.0.4，唯一名称CredLedger-0.0.0-dev.20261123.4-windows-x64-setup.exe，位于D:/Projects/DeployTest/cred-ledger/build/packages/single-guide，24,732,805字节，SHA256 08133AFAB0DECF467BC997B381B44AA525EFCB30E78D5E49E00933F67205C9C3。完整manifest保留起点87a2f19加未提交修复的事实，不把起点hash当作新产物完整来源。CLI摘要DA34029454C020C2855743DBFB1695CFC6FB3CB7AD5A4DA361834025F7AEA387。

本轮未运行安装器、安装或卸载，真实测试由用户执行；未签名开发预览，跨设备、旧版升级和历史广域UI开放项不被本轮专项覆盖。完整自有产品208件26,627物理行，产品JSONL867行单列，根14项，一万行目标未达。手册及离线指南按最终行为更新；指南首次结构检查发现旧向导标题锚点失效，已修正相关设计文档链接，后续结果在同步收尾中记录。当前下载入口暂保留已核验.3，.4发布校验后再切换。
### 私人Gitea .4同步与收尾

fetch确认main与origin/main差异0／0；审阅18个显式路径，新增内容高置信秘密模式扫描无命中，指南生成／漂移检查及结构检查exit0（0错误／56历史说明），暂存空白检查exit0。正常提交4340a3177de312a7ebb097b279e43b3258dc2777并推送main，ls-remote核对完整hash一致。build、二进制、个人设置与用户数据未进入源码；没有强推或重写历史。

发布私人预览[v0.0.0-dev.20261123.4](http://192.0.2.14:3000/player/cred-ledger/releases/tag/v0.0.0-dev.20261123.4)，release ID51，tag指向4340a31，private=true、prerelease=true、draft=false。唯一.4 EXE完整下载为24,732,805字节，SHA256 08133AFAB0DECF467BC997B381B44AA525EFCB30E78D5E49E00933F67205C9C3；120字节SHA256SUMS.txt完整下载SHA256 B240EC17F7B5C167FAF00B7EA691954E433AD7638B3281FE0F22ACB0554BACD3。两项内容验证通过后才解除草稿；凭据仅从现有Git助手取入进程内存并发给同源私人Gitea，不使用浏览器或复制登录态。完整证据single-guide-publish.log、single-guide-release-status.json及build/packages/single-guide/gitea-release-receipt.json。

base、.2、.3三版保留历史附件，标题／说明明确标为SUPERSEDED by .4并链接新版本。确认PUBLISHED AND VERIFIED后才把README、中文入口和Windows手册指向唯一.4安装器；当前状态与此回执记录最终实际结果，离线指南随源文档重新生成并检查。此轮仅文档正常提交推送，不移动产品tag，不重复已通过的构建或专项测试，也不宣称真实安装／卸载通过。

## 2026-11-23 Gitea同步与原生首页落地

用户先确认继续将首页设计实现到程序，随后要求首先拉取私人Gitea。本轮以实际工作区接续，不读取其他会话聊天；没有委派子代理。当前HEAD由d32659a4f5a809e690c60de3f6248dcf5c48e97c快进至3ca0c0b，分支main，远端origin/main相同。远端两个提交为60ae664（Windows初始化／部署测试）与3ca0c0b（备份文档）。没有创建本轮提交、push、非快进合并、部署或更换远端配置。

保全与同步：

- `git status --short --branch`确认5个tracked设计／文档修改及未跟踪.gitconfig；仅本次命令使用`git -c safe.directory=D:/Projects/cred-ledger`，不改全局信任或读取本机.gitconfig。
- 普通`git fetch origin`因.git/FETCH_HEAD拒绝写入而exit1；经工具权限批准后相同fetch exit0，origin/main前进2提交，差异0／2。build备份目录首次普通写入也被ACL拒绝，未据此清理用户材料。
- 显式5路径`git stash push -m credledger-local-design-before-gitea-sync-20261123 -- ...` exit0；提升权限后从stash的父树与stash保存`build/gitea-sync-20261123/local-before-pull.patch`，exit0。`git merge --ff-only origin/main` exit0，43文件724新增／129删除。
- `git stash apply stash@{0}` exit1，只在docs/guide/index.html及manifest.json产生冲突；设计源、OPT-04原回执及STATUS自动恢复。按合并后的源和更新后的生成器运行`node scripts/dev/generate-guide.mjs`及`--check`均exit0；显式5路径`git restore --staged -- ...` exit0，冲突消除，恢复原先未暂存状态。原stash与补丁继续保留，.gitconfig保留未跟踪。

实现：L5-WelcomeUi替换旧首页排版，采用“连接无界，授权有界。”、自然英文副标与“凭证管理”定位，左侧向导／快速指南／示例，右侧凭证／权限／本地API中转／Git／ACL开发空间。页脚三个可点击说明复用已有修订、恢复、契约和CLI事实，并保留历史不等于独立备份、恢复不撤销外部操作等边界。首页和导航盾牌沿SVG几何去掉深色底，系统窗口ICO资源沿用。固定文字仍来自原同屏双语JSONL目录；中转导航和托盘相关名称同步。

中转胶囊：没有显式所选实例且未设置凭证来源时进入现有初始化向导；已有关联工作区时，枚举当前配置，恰好一个且经原校验通过才交给ProxyRuntime。多个／缺失配置不猜选，进入配置并说明原因。已有实例继续使用原StartSelected／StopSelected、停止确认、异步邮箱、待定状态与钥匙托盘。标题继续仅浏览配置；Enter路由扩展至首页所有实际按钮。没有改变Node授权、审计、revision/CAS、HTTP或退出码。

开发空间：L3_6在原配置入口旁增加已配置启动资料选择；只在当前用户配置目录的isolated-launchers下列出当前凭证夹对应、完整且非重解析点的管理清单。没有匹配资料时使用原ShowIsolationSetup。已有资料时明确点击启动，调用原受保护Start-Client.ps1及manager.json；原脚本仍负责读取账号凭证、切换SID、加载客户端资料。界面ShellExecute成功只表示派发启动，不作为账号登录或客户端兼容验收。新界面不创建第二套账号／ACL引擎，不在命令行传递密码。

实际验证（日志及截图均在`build/gitea-sync-20261123`）：

| 命令／检查 | 实际结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel` | 首次exit1，WelcomeUi的LONG／int参与std::max类型不符；修正显式类型后exit0，后续实际布局／路由修改后同目标home-build-3.log exit0 |
| `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 新测试首次exit1，enum与int混用initializer-list；显式int后exit0。测试编译失败日志独立保留 |
| `cred_workspace_contract_tests.exe --homepage` | 首轮18项exit0；随后补停止确认、显式临时启动器和多配置反例。第二轮在隐藏owner的提示框等待，窗口探针确认#32770／CredLedger，定向停止本轮PID19860，进程exit=-1；没有记为通过 |
| 修正提示框观察后，30秒上限内运行`--homepage` | exit0，23项；home-actions-3.stdout／stderr.log。覆盖五个可达键盘按钮、无配置向导、标题不启动、唯一配置启动、真实停止确认、配置字节保全、其他凭证夹／不完整启动器排除、取消不写／不启动、明确启动临时无副作用脚本、多个中转配置不猜选 |
| `ctest --preset debug -R '^cred_onboarding_tests$' --output-on-failure` | exit0，1/1，6.17秒测试时间；保留新拉取的创建／演示／跳过生命周期 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | exit0，1/1，1.31秒测试时间；只运行一次同屏双语smoke，不跑分语言／尺寸／DPI矩阵 |
| 截图审阅 | 首张客户区935×961显示标题过高与页脚需滚动；修正双语标题层次和测量，最终通过测试DPI显式给定窗口得到1424×901客户区，homepage-native.bmp已实际查看，五入口、指南与页脚完整显示。此为合成来源，不代替真实用户桌面验收 |

排查预算预先声明为10分钟内修正编译和首页路由；测试等待仅在该预算内定位隐藏owner提示框，随后给重验加30秒进程上限，未扩大到全仓矩阵。固定文字第一次通过PowerShell管道送入Node时中文被默认输出编码替换为问号；已从明确UTF-8文件恢复，实际截图与资源解析确认中文正常。一次apply_patch试图同补丁删除／重建相同路径被拒绝，随后删除也因ACL失败，没有丢文件；经工具批准以UTF-8写回实现。若干只读定位使用不存在的旧路径／PowerShell通配字符串返回错误，随后按实际文件定位；未据此恢复已删实现。

完整自有产品208文件／26,660物理行，较拉取后26,577基线净增83；含全部自有UI、适配和宿主，打包JSONL880行另列且不计预算；第三方、测试、工具与构建排除。一万行目标仍未完成。实际根15项，额外本地.gitconfig保留且不读取内容。原5条tracked用户修改、原stash、补丁、独立HTML预览、src/vendor及本地生成材料保留。源索引和设计说明同步；最终指南／结构／差异检查结果补记于本节末。

真实Apply、账号登录、ACL隔离、客户端／扩展兼容、跨设备、安装包重编及正式SkipLive均未在本轮执行；不重用历史PASS冒充当前验收。未触及旧4010、真实密钥、任务、客户端home或provider。

收尾实际结果：修正旧导航断言后只定向重建cred_ui_tests，final-test-build.log exit0，没有重复已通过的smoke。指南生成及--check exit0；结构exit0（0错误／59历史或外部说明，含额外本地.gitconfig登记）；git diff --check exit0。一次PowerShell收尾包装将Git的LF／CRLF警告提升为异常而exit1，改按Git实际退出码判断，警告继续保留在日志。HEAD与origin/main仍为0／0，无unmerged路径，原5份本地输入继续未暂存；stash与补丁继续保留。

## 2026-11-23 第二轮Gitea拉取与本地整合

用户再次要求先拉取私人Gitea更新。本轮起点main=3ca0c0b，`git fetch origin` exit0，远端新增7提交至7ae0f78。Git命令均使用本仓绝对路径的命令级safe.directory，不修改全局Git配置。操作前将29份tracked改动与未跟踪tests/integration/ai_codex_config_tests.ps1保存到build/gitea-sync-second-20261123的补丁、测试副本和路径清单，并建立stash `credledger-all-local-before-second-gitea-sync-20261123`；本地.gitconfig不纳入stash、不读取或修改。

`git merge --ff-only origin/main` exit0，main快进7提交；`git stash apply stash@{0}` exit1并产生8处冲突，没有丢弃stash。远端已经收敛为单一初始化向导及所选容器下的creds／RunWorkspaces，模板使用WorkspaceTemplateFolder。整合保留该流程，恢复本地原生首页、开发空间、中转开关与其余未提交工作；单一向导专项以远端新版实现为基础加入本地首页专项。日志／状态保留双方证据，UI文案按ID合并并检查JSONL可解析及ID唯一，生成指南按最终源重新生成。首页只保留一个初始化按钮，并修正删除旧入口后遗留的半列宽度及旧标签高度测量。

预先声明15分钟冲突排查预算。首轮定向构建exit1，本地中转逻辑仍引用远端已删除的DefaultWorkspaceFolder；改用所选工作区及WorkspaceTemplateFolder，不恢复删除API。build.log保留原失败，修复后的build-2.log exit0。最终按钮布局修正后build-layout.log exit0。

| 实际命令／检查 | 本轮结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel` | 首轮exit1；修复后exit0，布局收尾重建exit0；日志均在build/gitea-sync-second-20261123 |
| 30秒进程上限内运行 `cred_workspace_contract_tests.exe --homepage` | exit0，23项；homepage.stdout／stderr.log，包含合成中转适配器与临时无副作用启动脚本 |
| `ctest --preset debug -R '^cred_onboarding_tests$' --output-on-failure` | exit0，1/1，8.73秒；onboarding.log，当前远端单一向导专项 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | exit0，1/1，1.48秒；ui-smoke.log，仅一次同屏双语检查 |
| `git rev-list --left-right --count HEAD...origin/main` | exit0，0／0；HEAD=7ae0f78，无unmerged路径 |
| 未跟踪测试保全 | stash恢复仅转换了LF／CRLF，规范化文本一致；随后从原备份恢复，SHA256同为FA672F058A3D9B2627F377FFDBBBD3ECA2EF6F4070430F8A4444A56201D499E8 |

路径清单最初包含未跟踪文件，解除暂存命令因此失败；第二次清单误含空路径仍失败，随后改为29份tracked专用NUL清单后exit0。未重置或清理用户材料。一次Node行数统计因PowerShell原生命令引号传递失败exit1，改用.NET按实际文件读取；只读合并标记／文本搜索无命中时rg返回1，不代表产品失败。

完整自有产品src/pipeline内cpp／h／mjs／ps1／rc共208件26,714物理行，包含UI、适配器与宿主；产品JSONL895行单列，第三方、测试、工具及构建排除，一万行目标仍未达。实际根15项，额外本地.gitconfig保留。两份stash、原始补丁和build内证据均保留；其余本地Codex配置／脚本改动按原样恢复，未执行真实部署、账号／ACL／任务修改、客户端home写入或provider请求。没有commit／push／发布、安装包重编、Release全量或正式SkipLive；历史远端安装包验证不冒充本轮本地组合验收。

收尾实际结果：指南生成exit0、只读`--check` exit0；结构检查exit0，0错误／59条历史或外部引用说明；`git diff --check` exit0，仅保留LF／CRLF提示。对应guide-generate／guide-check／structure-check／diff-check.log保存于本轮build目录；回执收尾后再生成指南并检查漂移。当前修改均未暂存，stash继续保留。

## 2026-11-23 Astra首页视觉还原

用户指出原生首页没有达到build/homepage-design-preview/index.html的预期，明确要求调用Astra完善。重启前的两次委派因任务正文传递故障未实施，随后按用户要求暂停；用户重启并要求继续后，新Astra代理读取仓内TASK.md完成实现。主代理负责最终截图复核、当前状态和本回执，未将委派启动等同完成。

本轮实现仅修改L5-WelcomeUi.cpp、ui_text.jsonl及L5直接父索引。原生首页使用1144逻辑像素内容上限及居中两列，按预览配色与留白绘制；局部字体缓存按DPI区分，中文用Microsoft YaHei UI、英文用Segoe UI，区分标语、标题、正文和译文。恢复01–04步骤卡片及可选05开发空间说明，五项功能使用浅绿圆角图标，保留真实中转状态、键盘可达按钮及弱化页脚。没有改变全局字体、原命令分发、授权／修订／协议、中转运行器或可信启动器。当前单一初始化向导优先于预览中的旧快速指南入口；预览标识和主题按钮不进入产品。

证据均保存于build/astra-homepage-20261123，初始源码／资源副本保留。主代理以仓内独立Chrome临时配置打开本地HTML生成html-reference.png，已实际查看；第一次受沙箱限制未生成，按权限机制重试后成功，stdout／stderr保留，未借用用户浏览器配置。Astra及主代理均查看最终homepage-native.bmp，原生客户区1424×901，源于既有首页专项的96DPI、1440×960外窗；五入口、单一向导、流程卡片及页脚完整可见。早期截图英文裁切及步骤标题换行已定位修正，原截图保留。不宣称浏览器与GDI像素一致。

| 实际命令／检查 | 本轮结果与证据 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel` | 初次exit1，三处GDI句柄auto声明类型不一致；预先限定最多两轮编译修复，首轮修复exit0。build-debug.log及build-debug-repair1.log保留 |
| 截图驱动的相同定向构建 | 字体／静态标签修正后exit0（build-debug-visual1.log）；卡片标题与箭头收尾后exit0（build-debug-final.log） |
| `cred_workspace_contract_tests.exe --homepage`，显式CRED_UI_PREVIEW_DIR及30秒子进程上限 | 最终精确子进程exit0、23项；homepage-final.stdout／stderr.log及exit.txt。初次包装未正确取得子进程ExitCode，仅记录包装exit0，后两次以保留的进程句柄取得精确exit0，不以空值冒充通过 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 最终构建后仅运行一次，exit0，1/1，测试1.33秒／总计1.34秒；ui-smoke.log及exit.txt |
| 受影响三路径 `git diff --check` | exit0，仅LF／CRLF提示；全部文档收尾后再检查整体差异 |

一次资源更新脚本未跳过原JSONL空行而exit1，C++写入已完成、资源未写入；单独修正资源阶段后继续，原脚本作为证据保留，不作为可重跑的工具。默认备份／构建写入受限时，经工具批准使用限定提权操作；未修改ACL或全局Git配置。完整实现与命令交接见本轮build目录HANDOFF.md。

完整自有产品208件26,833物理行，涵盖全部UI、适配器与宿主；产品JSONL15件903行另列，排除第三方、测试、工具及构建，一万行目标仍未达。根实际15项，额外本地.gitconfig保留且不读取。既有未提交工作、同期其他会话改动和新增测试均保留，不用旧备份覆盖。本轮无commit／push／发布、Release或安装器重编、部署、真实账号／ACL／任务／客户端home及provider操作；只做当前必要Debug专项，不重复历史全量结果。

收尾实际结果：首次指南日志重定向被沙箱拒绝，Node未运行，包装exit0不能作为生成成功；按权限机制重试后指南生成exit0。只读指南漂移检查exit0，结构检查exit0（0错误／59历史或外部说明），整体`git diff --check` exit0；无暂存修改，HEAD与既有origin/main引用仍差异0／0，本轮未联网更新远端引用。本回执收尾后再生成指南并只读检查，最终截图另存PNG便于查看。

## 2026-11-23 首页伸缩交互与透明程序图标

用户指出窗口扩大后留白过多、左侧快速开始缺少悬停反馈、右侧功能行图标／说明／空白无法直觉点击，并明确要求委派代理修复及移除程序图标的黑色底。Astra首页代理与图标代理分别实施，主代理负责整合、实际嵌入图标核对、截图审阅和最终双语冒烟。保留既有未提交工作及其他会话同期改动；HTML参考页不变。

首页移除1144逻辑像素上限，宽屏使用按窗口计算的边距和双列比例，额外高度分配给功能行并下移页脚，窄屏保留纵向堆叠和外层滚动。五个功能各由一个原生owner-draw按钮绘制图标、双语标题、说明和箭头，完整行承接同一命令；可访问名称包含标题与说明。初始化向导有不同的悬停／按下配色、手型及焦点框，01–04卡片复用现有向导，支持Tab、Space和Enter。中转胶囊保持独立兄弟按钮及命中区域，pending禁止重复启停；行点击仍导航。未改变全局主题、授权、修订、CAS、审计、HTTP或退出码语义。实现与直接父索引位于L5；现有workspace、opt02及locale测试同步控件契约，没有新增第二套实现。

程序SVG与ICO移除深色外框，保留透明底绿色盾牌；正常Python生成器同步相同几何与透明DIB设置。本机无Python／Pillow，本轮未安装依赖，由build内System.Drawing工具以8倍采样生成16、20、24、32、40、48、64、128、256共9个尺寸。不同栅格器的字节一致性不作承诺。每尺寸已验证alpha、透明角、抗锯齿与AND mask一致；实际Debug EXE只作为资源文件读取，9项RT_ICON均逐字节匹配源ICO。已查看embedded-light-dark.png，白／灰背景均无黑底。代理钥匙图标未改。源ICO SHA256为60FE8FFCCCAA9D77E5CC6BC0B15F5F23FE7C35A9154353DA2631C8095A2E2982。

证据统一保存在build/homepage-interaction-20261123：

| 实际命令／检查 | 当前结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel` | exit0，build-debug.log；包含更新后的程序图标资源 |
| 首页夹具修正后的`cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | exit0，最后为build-final-fixture.log；中间构建与失败日志保留 |
| `cred_workspace_contract_tests.exe --homepage`，30秒进程上限、独立预览目录 | 最终exit0，实际87项，3.59秒；homepage.stdout／stderr.log。此前摘要中的90项为误读，已更正；歧义中转警告为合成分支预期 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File build/homepage-interaction-20261123/icon/verify-icon.ps1 -Executable D:/Projects/cred-ledger/build/vs/bin/Debug/CredLedger.exe` | 限定提权重试exit0；icon/embedded-verification.json的9项资源字节及mask检查均通过，预览已实际查看 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 初次exit8，旧locale断言仅期望标题；ui-smoke-failure-1.log保留。适配标题加说明后只重建cred_ui_tests，build-smoke-repair.log exit0；最终主代理复验exit0，1/1，测试1.38秒／总计1.39秒，ui-smoke-final.log |
| 截图审阅 | 已查看1440×960普通、向导悬停、功能整行悬停及1920×1200扩大截图；-review.png为阅读缩略图，原始BMP保留。来自同一原生控件，不是HTML重画 |

首页几何检查初期受后台桌面限制，顶层窗口被裁剪成窄屏，预设宽屏点位落到控件外。最初两轮修复预算未解决，后又声明5分钟定位，实际累计保留5次失败；最终改用独立原生宿主直接设置首页子窗口尺寸，避免修改产品的窗口跟踪／DPI约束。原真实应用用例继续检查向导、运行时启停及开发启动器。初次进程包装未先取得Handle，shell误报exit0但stderr明确失败，不计通过；后续以保存的句柄取得准确退出码。已通过的首页专项未再重复。首次最终smoke日志写入被沙箱拒绝、包装exit8；限定提权后才得到上述真实通过。主代理一次补丁因代理已同步修改断言而未匹配，没有覆盖其内容。

完整自有产品src/pipeline内cpp／h／mjs／ps1／rc共208件26,860物理行，含全部UI、适配器和宿主；产品JSONL15件903行另列，第三方、测试、工具及构建排除，一万行目标仍未达。实际根15项，额外本地.gitconfig保留且未读取。未修改ACL、真实凭证、账号、计划任务、客户端home、Git helper或provider；未修改Explorer图标缓存、安装目录或快捷方式。Release、安装器和Gitea均未更新，没有commit／push／发布。未重复全量Debug／Release、DPI或分语言矩阵、正式SkipLive；合成截图及检查不代替真实桌面验收。详细代理交接与原始副本保留于本轮build目录。

收尾实际结果：指南生成exit0；只读`node scripts/dev/generate-guide.mjs --check` exit0；`node scripts/checks/structure-check.mjs` exit0（0错误／59历史或外部说明）；`git diff --check` exit0，仅保留LF／CRLF提示，无unmerged路径。本段补记后再同步指南并检查漂移，不重复已通过的产品专项。

## 2026-11-23 首页纵向伸展及半屏重绘

用户反馈左列上下拖动未充分伸展，并询问是否有界等比例缩放；另报告半屏上下拖动刷新残影。核对确认上一轮仅横向自适应，纵向余量主要给右侧，左列尺寸／间距固定。按已有代理授权由原Astra首页代理修改WelcomeUi及父索引，主代理修改AppWindow、现有测试与文档，定位实施预算10分钟；未扩大到业务模块或全局主题。

宽屏宽度至少960逻辑像素时，按实际可用高度减文字最小高度的余量计算stretch=min(24,extra/10)。左列介绍、向导、流程和可选开发区逐级增加间距；向导高64–88、步骤卡增加0–48、可选区增加0–72，左列底部总增长不超过240且不超过余量。向导宽度使用列宽四分之三，约束340–480并受列宽限制，流程区上限由560增至680。字体与图标不等比拉大；窄屏仍按文字需要纵向堆叠，不分配额外伸展高度。截图homepage-tall.png已实际查看，按钮文字与卡片居中。

两处重绘修正：LayoutWelcome在全部控件定位后异步失效父与全部子控件，并禁止额外背景擦除；父窗口具有WS_CLIPCHILDREN，仅使父失效不足以保证子控件重画。AppWindow原先仅在内容矩形变化时刷新，但半屏纵向调整可仅改变裁剪范围，现比较原窗口region的边界，内容移动或裁剪变化均刷新可见页及子控件；相同裁剪不重复设置region。共享theme::Move实际已仅用SWP_NOCOPYBITS，任务文件最初关于NOREDRAW的假设不准确，代理读取后更正且未修改共享主题。没有引入全局composited、同步逐控件绘制或业务行为变化。

实际证据位于build/homepage-resize-20261123：

| 命令／检查 | 当前结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel` | exit0，build-debug.log |
| `cred_workspace_contract_tests.exe --homepage`，30秒进程上限、独立预览目录 | exit0，约4.13秒；首页88项，新增相同宽度仅增加高度时左列按钮／卡片确实增高的断言；homepage.stdout／stderr.log |
| 同一首页入口追加半屏正常重绘对照 | 固定800外窗宽度，纵向600／740／560／680及下滚／回顶，共6帧，正常WM_PAINT后BitBlt与完整失效参考逐像素差异均0，偏好文件未创建；不是PrintWindow对照。首帧受既有启动DPI／桌面约束为935×961，后续宽度767、可见高662／482／602，确实覆盖半屏伸缩。原始normal／reference BMP均保留 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 当前构建后仅一次，exit0，1/1，1.39秒；ui-smoke.log |
| 整体`git diff --check` | exit0，仅保留LF／CRLF提示 |

原任务目录首次由apply_patch创建被沙箱拒绝，未写入；限定提权创建build内TASK后正常委派和构建，没有修改ACL。产品专项本轮没有失败或重复运行；不使用上轮结果代替本轮。测试沿用既有workspace_repaint_tests实现正常帧／强制重画对照，未执行原R8尺寸／DPI矩阵。半屏regrow的正常帧已实际查看，合成路径未检出旧像素；真实桌面连续边缘拖动的瞬时观感仍需用户验证，不据此声称所有显示环境完成验收。

完整自有产品208件26,873物理行，包含全部UI、适配器及宿主；产品JSONL15件903行另列，第三方、测试、工具和构建排除，一万行目标未达。根15项，额外本地.gitconfig保留且未读取。原用户与其他会话未提交工作保留。未commit／push／发布、更新Release／安装器，未操作真实账号、ACL、凭证、计划任务、客户端home、Git helper、provider或图标缓存。状态及离线指南按本轮事实同步；指南生成及只读漂移检查exit0，结构检查exit0（0错误／59历史或外部说明），整体差异检查exit0。本段补记后仅再生成指南并只读检查，不重复产品专项。

## 2026-11-23 首页移除返回与顶部占位

用户指出进入凭证夹后点击顶栏首页，右上角返回按钮导致首页整体下移，要求首页不再提供返回。修改L5-AppWindow：首页ContentTop始终0、返回按钮仅在功能页定位显示；体验提示和继续向导同样仅在功能页显示，避免移除顶部空间后覆盖首页。保留历史记录及功能页原返回行为，不修改授权／编辑／导航拦截语义。直接父索引同步职责。

现有cred_ui_tests双语冒烟分支加入两次真实命令往返：进入凭证夹检查返回可见，点击顶栏首页检查首页可见、返回隐藏、映射到主窗口的顶部坐标为0。没有新增测试目标或执行尺寸／DPI矩阵。

| 实际命令／检查 | 本轮结果 |
|---|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests --parallel` | exit0，build-debug.log；补齐体验提示仅在功能页显示后同目标build-final.log exit0 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 最终构建后一次，exit0，1/1，2.13秒；ui-smoke.log |

证据均在build/homepage-no-back-20261123；本轮没有产品检查失败，不沿用上一轮PASS代替当前结果。完整自有产品208件26,875物理行，含UI／适配器／宿主；JSONL15件903行另列，第三方、测试、工具及构建排除，一万行目标未达。根15项，额外本地.gitconfig保留且未读取；其他会话及用户改动保留。未提交、推送、部署或更新Release／安装器，未触及真实凭证、账号、ACL、任务、客户端home、Git helper或provider。离线指南生成及只读漂移检查exit0，结构检查exit0（0错误／59历史或外部说明），整体差异检查exit0，仅LF／CRLF提示；本段补记后再同步指南并检查漂移。

## 2026-11-24 最新Release载荷与CC安装器交接

用户要求更新安装包、更新并推私人Gitea，授权本轮提交及推送。随后针对原Inno编译器不可访问，明确要求写完整链接的交接单，由有权限的CC编译；主代理据此完成可直接编译的载荷及交接，继续处理源码推送。旧编译任务保留在同一CRED-INNO-COMPILE-HANDOFF.md的历史节，顶部新增当前.5完整路径、命令、SHA256、发布及回填要求。CredLedger.iss升至0.0.0.5及带.5的安装器文件名，不覆盖旧.4；未编译／上传前保留当前下载链接。

证据在build/release-homepage-20261123。本轮`git fetch origin` exit0，HEAD与origin/main差异0／0；非强制push dry-run exit0。Release命令`cmake --build --preset release --target CredLedger cred cred_ui_tests cred_workspace_contract_tests --parallel 4` exit0。`ctest --preset release -L ui-smoke --output-on-failure` exit0，1/1，0.99秒。Release `cred_workspace_contract_tests.exe --homepage`在30秒上限内exit0：首页88项，6帧正常重绘／完整失效差异均0、偏好文件未创建；第一启动帧受桌面／DPI约束，后续固定767客户宽度的纵向伸缩及滚动均覆盖。没有将此前Debug PASS代替Release结果，也未执行全量矩阵。

`cmake --install build/vs --config Release --prefix build/release-homepage-20261123/payload` exit0，仅仓内暂存。GUI 2,933,248字节、SHA256 CC72697ECB098B20199024B2F459EE5ABE2659968BD2B48C26D69194055741E9；CLI 1,548,800字节、SHA256 0A5447C4C3621F450853B6AEF8139F0742F7B7F094AD56B1350D2CBDF8721E19，均与构建输出一致。载荷仅程序、runtime及templates；官方Node24.16.0 ZIP与SHASUMS256核验一致，node.exe与同分发LICENSE加入runtime，不改变系统Node。编译交接显式传ReferenceBinDir，防止旧载荷混编。

原ISCC已知路径及当前用户／系统候选路径均不可访问；没有修改ACL或安装软件。为查找便携工具读取官方Inno及npm元数据、下载innosetup-compiler6.3.1压缩包，SHA512与registry声明一致；列内容经Select-Object提前截断导致tar包装exit-1，不将其计作编译成功。用户随后安排CC编译，未解压或执行候选编译器。Gitea API无认证只读返回403；尝试现有Git credential fill未取得凭据，脚本exit1，不输出或保存秘密。Git自身fetch及push预检成功，源码推送与附件发布分别记录。交接让CC复用其账号认证上传版本化EXE／SHA256SUMS／说明并完整下载核验后才切换README下载入口；本轮不声称附件发布完成。

本轮提交范围仅首页、图标、必要开发入口、相关测试及设计／状态／交接，其他会话Codex配置、脚本、CMake测试注册、客户端矩阵及UX待办保留工作区。禁止将本地.gitconfig、真实配置／凭据或build载荷入Git。完整产品208件26,875物理行，JSONL15件903行另列，根15项，一万行目标未达。没有真实安装／卸载、部署、修改账号／ACL／任务／客户端home或provider操作。实际源码提交及远端核验结果在收尾补记。

源码交付实际结果：28条显式审阅路径提交f39721768291cdadad3e54d7730b3db9df93fac1，`git push origin HEAD:refs/heads/main` exit0，main由7ae0f78前进到f397217；`git ls-remote origin refs/heads/main` exit0，完整hash一致，未force。build、本地.gitconfig及其余13项本地工作未提交。首次commit被仓内pre-commit的url-userinfo规则拦截于workspace_contract_tests.cpp既有example.com反例；`git show HEAD:...`核对该字面量历史已存在，用于拒绝含用户信息的URL，并无真实秘密。按钩子说明仅该次命令使用临时core.hooksPath绕过，未改已安装钩子／全局配置，成功提交。首次结构检查因新中文交接锚点不匹配exit1，限定修正为文档路径链接后，指南生成／只读漂移、结构（0错误／59说明）及暂存差异检查均exit0，没有重复产品专项。

载荷收尾：151文件生成payload-manifest.json，核对无本地keys、配置及lock。使用复制到本轮build目录的只读资源核验工具，实际payload/CredLedger.exe内9项RT_ICON逐字节匹配透明源ICO，alpha及AND mask全部通过，exit0；未启动安装器、未清理图标缓存。CC交接单补入源码完整提交号、SHA256、151件清单及官方Node许可证说明。最后只提交交接／状态／本回执及派生指南的核验结果补记，产品源码及载荷不再改变。

## 2026-11-24 Gitea最新同步

用户要求拉取Gitea最新版本。执行`git fetch origin` exit0，新获取v0.0.0-dev.20261123.5标签；`git rev-list --left-right --count HEAD...origin/main` exit0，0／0。随后`git pull --ff-only origin main` exit0，Already up to date，main保持6e7e5f30dd9500b5bfdc8b5ad3ff37217f46b036。标签指向首页源码f39721768291cdadad3e54d7730b3db9df93fac1；本轮没有HTTP附件下载核验，不能把标签存在等同安装器上传、签名或真实安装成功。

原11份tracked改动、未跟踪测试与本地.gitconfig均保留，无冲突、stash、reset、clean或全局Git配置操作。产品及构建输出未变，不重复产品构建／测试；没有提交／推送或安装部署。完整产品仍208件26,875物理行、JSONL903行另列，一万行目标未达；根15项，本地.gitconfig未读取。仅更新同步记录并重新生成离线指南，执行只读漂移和结构检查。

## 2026-11-24 跨设备开发补充备份

用户盘点未备份文件后，明确要求提交并推私人Gitea，以便跨设备开发。本轮审阅剩余15份tracked改动及新增tests/integration/ai_codex_config_tests.ps1，共16条开发／文档路径；本地.gitconfig不读取、不暂存，build生成物不入库，两个历史stash继续保留，不把历史快照当作当前源码上传。此前首页／图标源码已推送，本轮没有恢复或修改其实现。

改动包括：Codex连接参数从所选代理JSONL路由解析，启动链写入受控连接中间文件，再由AI账号入口生成配置；配置生成器合并管理字段，保留reasoning、features、项目trust及其他Windows配置，字段未变不重写；可显式选择沙箱及不生成wrapper。配套客户端说明、扩展版本待办、测试索引和CMake注册随代码一并备份，绝对本机路径作为既有部署说明保留，不作为新设备自动部署承诺。未调用真实启动链或修改客户端／系统配置。

实际检查：`git fetch origin` exit0，起点HEAD与origin/main差异0／0。`ctest --preset debug -R '^ai_codex_config_tests$' --output-on-failure` exit0，1/1，2.23秒，build/cross-device-backup-20261124/codex-config.log；该测试只对临时目录验证路由更新、幂等、备份、非法输入拒绝及原有配置保留。`powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/ai_session_tests.ps1` exit0，服务／任务／端口调用均为mock，包含启动器脚本解析。无产品C++修改，不运行UI／全量Debug或Release矩阵，也不重复已通过检查。指南生成、只读漂移、结构与暂存差异在提交前检查。

全部自有产品208文件26,875物理行，JSONL15件903行另列；第三方、测试、工具及构建排除，一万行目标未达。根15项，额外本地.gitconfig保留。提交仅显式清单，不执行git add全部、不force push、不merge、不改Git全局配置或已安装helper。未上传真实凭据、安装包、日志及截图；真实客户端home、账号／ACL／计划任务和provider保持未操作。源码备份成功与安装包发布／真实跨设备验收分别记录。

交付实际结果：指南生成及只读漂移exit0，结构exit0（0错误／59历史或外部说明），暂存差异exit0；正常仓内钩子通过，无需绕过。16路径提交2210dcdef01c66d9443c8656492cf2c136da0a2e；`git push origin HEAD:refs/heads/main` exit0，远端main由6e7e5f3前进至2210dcd；`git ls-remote origin refs/heads/main` exit0，完整hash一致。`git status --short`仅余未跟踪.gitconfig，开发成果无剩余未提交项。本次补记仅更新状态、同一回执和派生指南，并单独提交推送，不再次运行已通过的产品／脚本专项。

## 2026-11-24 JSONL接口规范与AI阅读路线

用户要求核对规范是否当前／完整，特别是四核心功能 JSONL 应如何查阅、扩展、调用、准备输入与执行；要求仿 DevelopmentExample 从 AGENTS 经索引自然进入专用文档。本轮先读本仓 AGENTS、中文说明、源码地图和 STATUS，再按文档／源代码定位凭证、授权、代理、Git 的实现及相关测试；参考仓只读 AGENTS、README 展示页及 docs/i18n/README.zh-CN 的入口／任务路由，不复制其裁审制度、确认门或根项档位。

初始状态 HEAD 为84eb2d8a9a36b45a02c3c9008f9cdf94ec405d99，工作区仅未跟踪本地.gitconfig；该文件不读取、不编辑、不暂存。现有文档已覆盖大量字段，但缺少可直接执行的跨功能契约阅读入口，且当前说明混有早期事实。本轮新增 CRED-JSONL-CONTRACT-REFERENCE.md 作为查阅／输入／输出／扩展参考，详细领域规则继续由原专用规范维护；AGENTS 只管理 AI 执行边界，中文入口独占任务阅读表，各级 INDEX 保持直接子项，源码／测试定位按需展开。此路线提高可查阅性，不宣称链接检查能强制模型阅读或理解。

| 核对发现 | 本轮处置 |
|---|---|
| 接入 list 示例仍指 credentials.jsonl，说明也称默认该文件 | 改为实际 L0_2-ServiceKeys.jsonl；说明默认汇总 credential 实体，输出为字符串投影，秘密掩码／hidden省略，不作为回写原文 |
| Proxy／授权／配置来源文档仍称 Debug 自动绑定 examples、GUI 默认 exe旁workspaces | 核对 L0-Gui／L5-AppWindow 后修正为首页、唯一向导、个人creds／RunWorkspaces及显式选定路径；配置来源顶部增加当前表，历史段保留 |
| 旧 gateway JSON／Native、ui-contract、迁移命令与历史 live PASS 易误用 | 在相关模型、秘密、gateway、service.api 文档顶部加历史用途与现行入口；索引注明性质，不改写历史证据 |
| 三类版本、普通投影与 strict_revisions 易混淆 | 统一参考区分 folder-contract v1、资料v3、配置严格修订、grant schema1、UI definition；说明 folder-check strict 只将警告计失败，不是全字段 schema |
| Node model_service_id 引用路由已支持，C++专用保存仍要求普通service_id／credential_id | 作为现存实现差异公开记录，引用实际两侧消费者；本轮不修改产品或伪称完全一致 |
| 新字段／集合／API行为的扩展步骤缺少连续说明 | 加字段安全／类型、同实体集合、消费者修改、输入／输出／权限／CAS／审计、副作用、调用方／测试／索引同步步骤；新增无凭证无网络的可执行app分类示例 |

实测范围只涉及文档与合成 CLI：从新文档提取其完整 PowerShell 示例，首次创建 build/contract-doc-demo 被沙箱拒绝 exit1；限定一次提权重跑原例成功。示例契约与单条draft app数据用UTF-8无BOM首次写入独占目录，folder-check --strict exit0、0错误0警告，list exit0且id/name正确。示例脚本遇已存在目录即拒绝覆盖，不把重复运行当更新。仓内 creds-demo 严格检查exit0、0错误0警告，修正文件名的list exit0、8项；没有显示真实秘密。

| 实际命令／检查 | 本轮结果 |
|---|---|
| `cred.exe folder-check --folder build/contract-doc-demo --strict --json`、`list --folder build/contract-doc-demo --file L1_6-ResearchAccounts.jsonl --json` | 当前Debug现有程序，均exit0；新增集合读取成功，不代表GUI或执行能力验收 |
| `cred.exe folder-check --folder examples/creds-demo --strict --json`、`list --folder examples/creds-demo --file L0_2-ServiceKeys.jsonl --json` | 均exit0；0错误／0警告，list8项 |
| `node tests/integration/cred_grant_cli_contract_tests.mjs build/vs/bin/Debug/cred.exe` | 沙箱内spawnSync EPERM exit1；限定相同命令一次提权重跑exit0，4项通过：允许、模型拒绝、默认拒绝、usage及秘密哨兵不回显 |
| 本轮契约／Proxy-Git／AI接入的JSON或JSONL围栏逐对象JSON.parse | exit0，3对象；PowerShell中的两对象由实际CLI示例另行覆盖 |
| `checkRepository` 仅排除尚待生成的GENERATED_STALE | exit0，链接／锚点／索引0错误，59历史／外部说明；首次node -e因Windows参数引号丢失exit1，改stdin here-string一次成功，非产品失败 |
| `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 文档阶段exit0；最终指南生成后的结果收尾补记 |

文档新增到 manuals 直接索引、中文任务表、接入及设计入口；离线guide/sources.json纳入统一参考。随后生成页面并运行只读漂移、完整结构和差异检查，实际最终结果在本节收尾补记；未沿用历史PASS。本轮无产品源码修改，不重编Debug／Release，不跑UI／尺寸／DPI矩阵或官方SkipLive。无真实凭证／授权、账号、ACL、任务、client home、Git helper、代理启停或provider操作。产品仍208件26,875物理行、打包JSONL15件903行，完整一万行目标未达；根15项，包括未读本地.gitconfig，未新增根项。文档变更未提交／推送，本轮不将先前备份成功当作新文档已备份。

收尾实际结果：`node scripts/dev/generate-guide.mjs` exit0；`node scripts/dev/generate-guide.mjs --check` exit0；`node scripts/checks/structure-check.mjs` exit0，0错误／59历史或外部说明；`git -c safe.directory=D:/Projects/cred-ledger diff --check` exit0，仅文本LF／CRLF提示。生成清单再次确认产品208文件26,875物理行、JSONL903行，根15项；23条文档／导航／派生文件路径变更，本地.gitconfig继续未读未跟踪。本段补记改变指南输入STATUS以外的回执文件，不需再次生成页面；最终只读漂移和差异检查用于确认交付没有新增漂移，不重复产品专项。


## 2026-11-24 本机 .5 编译与私人Gitea发布完成

原机器提交了源码，build载荷不会随Git pull传输。按用户授权，在当前机器从产品提交f39721768291cdadad3e54d7730b3db9df93fac1（本地基线6e7e5f30dd9500b5bfdc8b5ad3ff37217f46b036）做必要的局部Release重建；产品及打包源码与已提交版本一致。没有修改产品代码、测试或编译包装，没有复用旧.4二进制。

| 当前实际检查 | 结果 |
|---|---|
| Release配置、CredLedger／cred及聚焦UI目标构建 | exit0；证据build/deployment-test/homepage5-local-configure.log及homepage5-local-build.log |
| Release同屏双语smoke | exit0，1/1；homepage5-local-bilingual.log |
| Release首页专项 | exit0，88项；半屏6帧正常重绘与完整重画逐像素差异均0，未创建偏好文件；homepage5-local-homepage.stdout.log／stderr.log |
| 全新暂存 | exit0，build/release-homepage-local-20261124/payload共151文件；homepage5-local-stage.log |
| Inno编译 | exit0，15.266秒；编译器C:/Users/ExampleUser/AppData/Local/Programs/Inno Setup 6/ISCC.exe，横幅为Inno Setup 6；文件版号0.0.0.0，未冒称原机器6.7.4；homepage5-local-installer.log |
| 安装器 | D:/Projects/DeployTest/cred-ledger/build/packages/homepage-5-local/CredLedger-0.0.0-dev.20261123.5-windows-x64-setup.exe；25,682,067字节；NotSigned |
| 安装器SHA256 | 9E73EC85B8A14D51034151FCDB1CD519DD1BACF8755AD218FF27F9F571F4E8CD |
| 私人Gitea | [.5版本](http://192.0.2.14:3000/player/cred-ledger/releases/tag/v0.0.0-dev.20261123.5)，标签指向f39721768291cdadad3e54d7730b3db9df93fac1；private=true、prerelease=true、draft=false |
| 上传核验 | EXE与SHA256SUMS.txt均完整下载后核对大小及SHA256；普通发布下载链接HEAD通过；旧.4／.3／.2及初版保留附件并明确标为被.5替代 |

暂存GUI为2,934,784字节、SHA256 408253DD484FD1CE1E45FB745D474327DBA1CFA4D125D5D8860EB35421C8ABC2；CLI为1,548,800字节、SHA256 DA34029454C020C2855743DBFB1695CFC6FB3CB7AD5A4DA361834025F7AEA387，分别与本轮构建完全一致。与原机器工具链生成的摘要分别记录，不混称同一载荷。捆绑官方Node24.16.0及同分发LICENSE；ZIP的官方SHA256为edaca9bd58ec8e92037dac4e877d52f6b8f430b81c18b57e264b4e2fb111cd56，node.exe为B3094D0B49F9AD602262A9921551737BB97637C05DD357A06AE98188D7290AA3，许可证为8EFDACDC1CFA3460AEB7FE98E3C54337B971D5DA70E6EEE292B73B981ACB220C。没有修改系统Node。

原始编译清单见build/packages/homepage-5-local/manifest.json，发布与完整下载核验回执见同目录gitea-release-receipt.json；上传进度及保留日志在build/deployment-test/homepage5-release-progress.json与homepage5-upload-retry.log。仅复用Git现有凭据于内存认证，未输出或落盘秘密；首次生成的上传helper语法检查失败，修正并通过语法检查后才执行网络写入，原日志保留。README、中英文入口及分发手册只在附件完整核验后切换.5。

完整产品208件26,875物理行，产品JSONL15件903行另列；实际根14项，一万行目标未达。没有运行setup或卸载程序，没有修改已安装目录、真实凭证／工作区、ACL、账号、计划任务、客户端home、Git helper或provider。真实卸载／安装由用户完成；合成首页及重绘检查不替代所有显示环境的真实连续拖动验收。产品专项通过后未重复全量矩阵。下方历史交接和原机器摘要保留追溯。

文档收尾：首次指南生成、只读漂移及差异检查exit0；结构检查exit1，发现HEAD已存在的STATUS→UX backlog §4.6失效锚点（当前backlog无该节），仅改为现有文件链接。限定修正后重新生成指南并检查；实际终态见本轮收尾。未改产品或重复已通过产品测试。


## 2026-11-25 设计思想吸收、架构与审阅教程

### 范围、输入与方法

用户明确要求：拉取Gitea；从DevelopmentExample吸收适用的架构思想、设计点和工程方法，改进代码、文档与HTML教程；随后共同逐文件审阅和修正；以确认快照建立独立提交历史的新仓库，减少追审旧提交的压力，再准备GitHub、博客及简历展示。本轮明确授权多个子代理。三代理分别负责设计吸收、Broker架构、教程／生成器，主代理统一整合共享状态、说明和派生物。子代理核查和自动测试都不是用户人工审阅结论。

开始实质工作前沿 AGENTS → 中文任务表 → STATUS → 源码／工程／guide索引读取，产品改动继续核对统一契约参考的Broker终态语义和实际实现／调用者／测试。参考仓位于 D:/Projects/AIDevelop/DevelopmentExample，仅本地读取入口、思想注册、经验、吸收和代码审阅导引；没有外部检索或向参考仓写入，不需要新增检索记录。采用的是可验证适配、薄入口／共同判据、单一可编辑源、调用链／覆盖地图和发布快照分工，不复制脚手架档位、额外审批或旧Native方案。

同步基线：当前开发仓 D:/Projects/DeployTest/cred-ledger，origin为私人Gitea，main从6e7e5f3快进至3f4dd88（三提交），HEAD与origin/main为0／0。首次ff因本地重叠文件被Git拒绝；原8份文档改动用codex-preserve-before-gitea-update-20261125 stash保存，ff后apply产生STATUS／回执／两派生指南冲突。两个正文保留两边记录，派生页从合并源重新生成，所有冲突清除；8份工作恢复为未暂存，恢复stash仍保留。后续新增变更未提交，不删除、重写或迁移当前Git历史。

### 实际改动

- 设计参考清单、结构计划增加2026-11-25当前决定与吸收落点；保留2026-11-17旧例外原文，明确N-10原“尚无独立仓需求”的前提被新用户决定替代。经验EXP-03补记本任务的并行授权，历史顺序协作选择保留。
- L0-Cli从1,524到1,009物理行（-515），保留唯一argv解析和分派；新L3_3-Proxy/L4_3_2-BrokerCli.h/.cpp承接serve／call／sign、管道和帧适配。新L2_2-CliSupport.h/.cpp唯一承载原Options、整数校验和JSON对象文件读取，避免L3反向依赖L0或复制解析器。仍编入既有cred_folder_core，不宣称新链接隔离。
- 唯一行为修复：stream在没有end／error终态前遇ERROR_BROKEN_PIPE或零字节读取，不再返回成功，退出2并报告“broker 流缺少终态帧”。正常end、error退出码和其他现有诊断保留；已输出部分内容不能撤回，不自动重放操作。手册／统一契约补记该边界。新增cred_broker_cli_tests.cpp以实际独占合成命名管道覆盖10场景。
- L0／L1索引补职责、输入输出、依赖和拒绝边界；L2／Proxy登记新模块。source-metrics功能归属表登记BrokerCli，避免只报层总计而漏报新模块。
- learning.md由4个泛化短节扩展为四功能流程、设计理由／代价、调用链、审阅问题、阶段和测试定位；纠正已删除Native后端和N-10暂缓描述。中文入口同步本轮顺序。
- HTML由同一Markdown源生成，学习路线首先呈现，长篇背景／状态／参考按需折叠；章节锚点加来源前缀。manifest升级v2，在原来源／代码／JSONL摘要之上生成全部230件自有产品文件的清单／行数／SHA256及产品集合摘要，含二进制资源；排除vendor和导航INDEX。文本LF归一化、二进制按原字节；不自动创建人工审阅状态。工具／测试／构建／文档的审查另由教程安排，产品集合摘要不冒充完整发行包确认。

### 实际验证、失败与边界

本机CMake不在PATH，经vswhere找到 C:/BuildTools/CredLedger，以下cmake／ctest使用其 Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin 下可执行文件，工作目录均为当前仓根。

| 实际命令 | 本轮结果 |
|---|---|
| cmake.exe --preset vs2022-x64 | exit0 |
| cmake.exe --build --preset debug --target cred cred_broker_cli_tests cred_broker_tests cred_broker_http_tests cred_broker_auth_tests --parallel | 首次exit1，提取后缺base64_decode的ServiceApi.h显式声明；补include后同命令exit0 |
| ctest.exe --preset debug -R '^(cred_broker_cli_tests\|cred_broker_tests\|cred_broker_http_tests\|cred_broker_auth_tests\|cred_grant_cli_contract_tests\|cred_desktop_account_cli_tests)$' --output-on-failure | exit1，4/6通过：既有broker／http／auth／grant CLI通过；新测试期望与desktop helper失败如下 |
| cmake.exe --build --preset debug --target cred_broker_cli_tests --parallel；ctest.exe --preset debug -R '^cred_broker_cli_tests$' --output-on-failure | 构建exit0；修正测试JSON键序比较后暴露主动DisconnectNamedPipe的233错误，改为模拟进程退出的直接CloseHandle，覆盖原误报成功的109断管路径。最终CTest exit0，1/1，10场景，0.26秒 |
| node tests/integration/cred_desktop_account_cli_tests.mjs build/vs/bin/Release/cred.exe | 未修改旧Release同样exit1，失败仍为最后PowerShell Unicode helper断言；之前CLI记录／stdin／审计断言通过。CTest配置Node24.16.0，PATH Node22.23.3；未进一步确定原因，不把结果归因于某个版本 |
| node tests/integration/structure_checks_tests.mjs | 首次exit1，fixture先生成后建索引导致新职责链接不一致；fixture改为索引后重新生成。最终exit0，覆盖完整代码／数据／二进制清单、增删／内容／资源漂移、CRLF、vendor排除、章节锚点、折叠与原反例、只读check |
| node scripts/checks/application-boundaries.mjs | exit0，0错误；仅既有源码规则检查，不替代完整依赖／调用图证明 |
| node scripts/dev/source-metrics.mjs --features | 首次exit1，新增BrokerCli未登记功能归属；补准确归属后exit0，结果保留build/design-absorption-metrics-20261125.json |
| node scripts/dev/generate-guide.mjs；node scripts/checks/structure-check.mjs | 初次生成exit0，结构exit1，教程3个测试链接误指core；改为实际integration路径后再生成／结构exit0，0错误／56历史或外部说明 |
| git diff --check | exit0；只有LF／CRLF提示 |

早期失败输出在本会话工具记录中；没有另外保存构建／失败日志。CTest默认LastTest.log已被最终单项通过覆盖，不能将它称为早期失败完整证据。未修改的Release仅用于对比desktop旧失败，没有Release重建或发布验收。核心修复由新Debug和真实合成管道验证；没有GUI／UI／真实provider、账号、ACL、安装、已装helper或客户端home操作。既有本地安装交接文档保留，不据其历史PASS推断当前产品全测通过。

实际规模：产品代码212件26,933物理／25,428非空行，比26,875基线净+58；JSONL15件903行，合计27,836。职责提取改善审阅边界，没有总量减少；小于一万行目标未达。HTML完整产品清单230件，含15件JSONL及3件其他资源；根14项，原8份未提交文档输入完整保留。共同逐文件人工审阅尚未进行，尚未创建独立仓或GitHub发布。本轮改动保持本地，未commit／push。

最终来源变动后由主代理重新生成指南，执行只读漂移、结构及差异收尾；实际结果在下方追加，不重复已经通过的产品专项。

收尾实测：最终STATUS与正文更新后重新生成指南exit0；`node scripts/dev/generate-guide.mjs --check` exit0；`node scripts/checks/structure-check.mjs` exit0（0错误／56历史或外部说明）；`git diff --check` exit0，仅LF／CRLF提示。HEAD与origin/main仍0／0，无未解决合并项。本回执不在guide输入中，补记不引入派生页漂移。HTML已做生成结构／链接／锚点检查，未进行浏览器视觉验收。


## 2026-11-25 V2范围确认与第一份文件审阅准备

用户确认桌面账号／ACL隔离暂不阻塞正式发布前的当前工作，并要求继续。按既有对话语境将其后续V2范围写入桌面设计当前补充、STATUS及学习路线；保留源码与已知helper失败，未删除、隐藏或伪称通过。正式发布前重新核对实际纳入范围、修复和实机验收。本轮不调查或重跑该失败。

阅读路线为AGENTS→中文任务表／STATUS→L1索引→统一契约及设备授权规范→GrantTypes／GrantEvaluation声明与实现→Grants加载器、CLI／Broker调用者及相关测试。第一份共同阅读材料是src/pipeline/L1-Core/L1-GrantTypes.h：102物理行，LF归一化SHA256为91c815e9939090091cc0c51b75effdb6e06184757ced20d47fbe5cb1890f59c5。正文没有修改；对应讲解并入既有docs/guide/learning.md，不新增独立讲义或第二份进度台账。

已解释／待用户阅读的范围：七个类型（约束、事件、重放结果、加载快照、请求、策略、结果），event_id／grant id／资源修订区别，默认拒绝，时间由入口提供，可信管理标志不构成认证，字符串不自动校验／脱敏。核对Broker构造时固定trusted_management_entry=false，本地grant-check由显式参数提供；字段值不证明调用方身份。加载器／判定器／执行入口仍按各自职责负责合法性与副作用。未发现需要在本轮改变该头文件的具体问题；不据此标记人工通过。

| 审阅对象 | 内容摘要 | 当前状态 | 下一跳 |
|---|---|---|---|
| src/pipeline/L1-Core/L1-GrantTypes.h | 91c815e9939090091cc0c51b75effdb6e06184757ced20d47fbe5cb1890f59c5 | 讲解已准备，待用户阅读；未获逐文件人工确认 | GrantEvaluation.h接口，然后GrantEvaluation.cpp实际判定顺序 |

实际验证：使用C:/BuildTools/CredLedger/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe执行 --build --preset debug --target cred_grant_policy_tests --parallel，exit0；同目录ctest.exe --preset debug -R '^cred_grant_policy_tests$' --output-on-failure，exit0，1/1（0.26秒）。这次构建当前策略目标和已有测试，未新增测试、未跑UI／全量／真实账号操作。测试通过只证明其覆盖的输入／结果，不证明入口认证、JSONL加载和实际执行均已验收。产品代码及规模没有新增变化；未commit／push／建仓／发布。

更新说明源后重新生成离线指南并运行漂移、链接／结构和差异检查，结果在下方收尾记录。

本节收尾：指南生成exit0、只读漂移exit0、结构exit0（0错误／56历史或外部说明）、git diff --check exit0。只改当前说明与讲解材料，产品快照摘要未变；人工逐文件确认仍待用户。


## 2026-11-25 面向新维护者的全面代码注释

### 授权、覆盖与组织

用户指出注释不足以帮助初学者／开源新维护者理解，要求先全面补强注释，再共同审阅。本轮调整既有顺序：不继续逐文件讲解，不自动登记人工通过，不把说明改进扩成产品重构。此前明确的多子代理分工继续适用于此批；三个子代理覆盖核心／存储／凭证／权限、Proxy／Git、UI／工作区／偏好／V2隔离，再分担测试与配置迁移脚本；主代理负责CLI入口／平台／日志、生成检查工具、构建及最终集成。

沿本仓AGENTS、中文入口、STATUS与各源索引进入实际实现、声明和调用者；相关授权／Broker／配置契约用来核对注释，而不是只按文件名生成套话。自有执行源码清单先保存到build/comment-baseline-20261125.json（每路径原字节base64），不读取真实配置或秘密。第三方vendor、数据JSONL、二进制图像、历史文档不强塞代码注释；生成HTML只重建。另纳入实际源码中的extensionless hooks、安装ISS和HTML/CSS模板，最终基线321文件。所有改动保持在当前工作区并保留先前修改；未commit/push。

| 范围 | 文件数 | 本轮前物理行 | 本轮后物理行 |
|---|---:|---:|---:|
| 自有产品src | 212 | 26,933 | 28,342 |
| tests：core／integration／fixtures／ui | 57 | 13,911 | 14,349 |
| scripts：检查／构建／配置／迁移／生成／hooks／安装定义／HTML模板 | 51 | 4,497 | 4,738 |
| 根CMakeLists | 1 | 520 | 527 |

321份逐份检查并补说明；文件开头提供职责与阅读路线，复杂公开类型／函数解释输入、结果、借用／拥有关系，实现重点解释校验顺序、失败、资源释放、异步和副作用。不是每行翻译，也不宣称注释足以替代语言学习或源码审阅。英文标识保持原样，解释主要中文；BAT保持ASCII英文以兼容cmd。

### 实际改进与纠错

- 授权类型解释metadata／operation／model／revision空值差异；grant id、event id、单授权rev及prev_event_id与文件物理尾CAS分开。纯判定与可信入口认证分工明确，默认拒绝及错误码不以诊断候选ID替代。
- 存储与写入说明快照借用、持锁重读、预期修订比较、备份／提交／失败恢复顺序；不声称跨文件原子事务。修复旧后端／路径、FileContract auth字段未使用、缩限不改时间等过时描述。
- Proxy／Broker说明模型／身份／HMAC／防重放、授权与凭证准备、流终态／跨块脱敏／背压、异步实例所有权。修正WinHTTP统一总时限、Node引用不含秘密等过强注释；配置行可能包含敏感值的边界写明。
- Git／SSH注明预览、真实应用、多步写配置、密钥路径检查、实际文件读取与继承ACL的边界，纠正“模块完全不读私钥”“已经收紧DACL”等旧描述。
- UI／工作区说明HWND、HICON、字体／GDI与回调寿命，UI线程／邮箱、取消只丢弃结果、DPI逻辑坐标、模态消息泵、草稿保留及配置乐观冲突窗口。密集公共头文件做第二遍逐项契约说明。
- CLI／平台／日志说明参数分词和业务白名单不同、stdout协议、秘密来源和清零限制、日志不是业务审计。发现Platform旧注释写_popen但实际使用CreateProcess，改为实际行为；最终独立抽查再修正相对file仍用cwd以及日志异常吞掉不等于所有错误都禁用流的注释。
- 工具／测试说明默认与显式执行、旧4b-lite本机参数、临时夹具、回环／模拟依赖和成功／异常清理边界。纠正explicit无placement仍允许的过期测试注释；说明未被main调用的网络helper不构成当前覆盖。

模块级明细分别保留在build/comments-core-storage-features-report.json、comments-proxy-git-report.json、comments-ui-workspace-report.json、comments-parent-product-report.json、comments-parent-tools-report.json、comments-setup-migrate-report.json、comments-core-tests-report.json、comments-integration-fixtures-report.json、comments-ui-tests-report.json。最终完整路径／前后行数与执行内容对比覆盖见build/comments-complete-report-20261125.json；这些是本机证据，不是新的任务状态源。

### 验证方法与实际结果

本轮主要改注释，运行语义应保持。C++／RC用保留字符串／原始字符串的词法材料比较；JavaScript用Node内置Acorn8.16.0 tokenizer区分正则／模板字符串；PowerShell用Parser原生token和错误数对比（保留here-string内容）；Python用tokenize；BAT／shell／CMake／ISS／HTML模板按相应注释语法比对其余内容。忽略正常换行归一化，不忽略字符串、标识符、断言或指令。共321文件无执行内容差异，未发现新注释插入已有宏续行。该静态证据不替代编译，因此补相关构建与有限运行检查。

| 实际命令／检查 | 结果 |
|---|---|
| build/verify-comment-tokens.py | 236 C++／头／RC文件非注释词法材料一致 |
| node build/verify-comment-js.cjs | 37 JavaScript文件token一致，正则／模板字面量未变 |
| build/verify-comment-powershell.ps1 | 37 PowerShell文件token一致，解析错误均0 |
| 其他语言／模板检查 | 11文件一致；合计321，无漏比较文件 |
| Node逐文件 --check | 37/37通过，仅解析不执行脚本 |
| cmake.exe --build --preset debug --target CredLedger cred --parallel | exit0；实际可执行来自当前注释版本，日志build/comments-debug-build-20261125.log |
| cmake.exe --build --preset debug --target cred_ui_tests cred_grant_policy_tests cred_broker_cli_tests --parallel | exit0；日志build/comments-focused-tests-build-20261125.log |
| ctest.exe --preset debug -R '^(cred_ui_locale_tests\|cred_grant_policy_tests\|cred_broker_cli_tests)$' --output-on-failure | exit0，3/3；同屏双语smoke2.68秒、流测试0.27秒、授权判定0.27秒；日志build/comments-focused-tests-20261125.log |
| node tests/integration/structure_checks_tests.mjs | exit0，原有反例、文件／二进制漂移、CRLF、锚点和只读检查通过；日志build/comments-guide-tests-20261125.log |
| node scripts/checks/application-boundaries.mjs | exit0，0错误；只验证既有静态规则 |

编译器路径仍为C:/BuildTools/CredLedger/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin。初期静态比较发现两个原BOM被前置注释推到include前、ISS的BOM也在增补时出现相同问题，已恢复到文件起点或UTF8无BOM；未通过忽略内部BOM伪造一致。早期简化JavaScript词法器会把正则内引号误当字符串，导致跨行误报；改用Node内置Acorn后确认真实token一致。没有因此改动原代码。最终补查只修注释事实，不重跑已通过完整构建／产品专项。

范围限制：未跑Release全量、真实provider／账号／ACL／安装器或跨机测试；V2桌面账号PowerShell既有失败仍按用户决定不阻塞且不复测。注释增加的1,409产品物理行全部计入预算，现28,342物理行，JSONL903行另列，合计29,245；一万行目标仍未达。注释不解决已明示的实现限制，不宣称无缺陷或已完成开源发布审计。

共同逐文件人工审阅尚未确认任何文件；此前GrantTypes讲解摘要被注释变更更新，不能沿用旧文件hash作为新版本已审证据。更新AGENTS的注释维护规则、开发说明及学习路线后重新生成指南和manifest，最终检查另在本节收尾记录。

本节最终收尾：更新正文及模板后 generate-guide exit0、只读 --check exit0、structure-check exit0（0错误／56历史或外部说明）、git diff --check exit0。产品清单230件与代码212件保持；实际根14项。复核语言覆盖为C++／头／RC236份、JavaScript37份、PowerShell37份、其他11份，合计321份无执行内容差异。新源码注释与生成清单可供下一轮共同审阅；未标任何文件为人工已通过。


## 2026-11-25 L0入口阅读与教程经验积累

用户同意从L0开始共同阅读，并要求审阅顺序作为开发／教学经验进入HTML。学习页的旧L1优先表改为L0-Gui启动→L5主窗口→具体操作和L3／L2／L1依赖→CLI及剩余清单；原GrantTypes讲解保留为遇到授权时的补充材料。新增L0-Gui从include、匿名namespace、StartupArgument、wWinMain参数、DPI／COM、启动选项、--startup早退、RunApplication与计时、后台读取／日志／COM收尾的完整讲义。经验库EXP-13记录原因、代价、适用边界，具体顺序仍唯一维护于学习页；结构计划和STATUS指向它，不复制另一套教程。

实际核对L0-Gui.cpp、AppWindow声明与RunApplication实现、AppContext和ReadTask：L0-Gui为73物理行，LF SHA256 0592a917a0bca20d7e357fa5d04d437c4e56f2b50e4ab2d2abc01696ed5daaf6。源码未修改。解释明确include是编译期声明、参数解析只支持完整独立选项／后续值、日志与COM部分失败未在入口终止、startup返回0可能只是无需启动、计时覆盖整个RunApplication而非首屏、Drain可等待真实I/O，最外层没有通用异常收尾保证。现有边界按代码如实列出，未在讲解中改行为或宣称用户已确认。

第一条生成修改脚本因JavaScript模板字符串未转义代码围栏而在解析阶段失败（exit1，无文件写入）；改用Python文本编辑完成，未改产品或运行真实配置。只变文档，故不重建或重复产品测试。生成与链接／结构／差异检查结果在本节收尾登记。V2仍非阻塞，未建仓、提交或发布。

L0教程收尾：生成exit0、只读漂移exit0、结构exit0（0错误／56历史或外部说明）、diff --check exit0；生成HTML包含新顺序与L0-Gui讲义，旧“第一份L1”已改为补充材料。未做浏览器视觉验收，未标记人工审阅通过。


## 2026-11-25 审阅前全貌与讨论顺序

用户补充人工审阅方法：先明确整体范围、主要审查重点、内部逻辑及文件／代码行／文字量／预期工时；理解后讨论，问题解决或明确安排并由用户确认，才正式从文档背景进入代码入口。先前L0／L1讲解现在作为预读，未记录正式人工通过。学习页第0节唯一维护总览和估算，HTML首页路线改为先总览讨论，EXP-13及结构计划记录方法演进，STATUS记录当前阶段。

本轮以文件系统读取生成build/review-preflight-metrics-20261125.json：产品212件28,342物理行；测试57件14,349行；工具／构建52件5,265行（包含根CMake、ISS、模板与hooks）；16件明确列名的首轮参考文档2,549行；产品18件额外资源分为15 JSONL+1 SVG共910文本行和2 ICO。无vendor读取，无真实凭证配置读取。物理行含注释／空行；文字量逐组分别计算Unicode汉字与英文词／代码标识符出现次数，另存非空白字符数；不是自然语言分词、token数或工作量实测。历史回执、旧设计、全部索引及上游源码默认按问题查阅，不含于首轮逐行工时。

估算公开假设：有C++／Win32／Node经验者，产品150–300物理行/小时、测试400–800、工具200–400、文档500–900；总览讨论2–4小时、资源与交付核对4–8小时，再加20%–30%问题复核余量。粗估170–360人工专注小时，不是承诺或日历工期；初学者可能更久，正式开始后以实际时间校准。当前不自动开展下一份代码审查，也不把用户尚未回应当作确认。

仅编辑教程、模板、经验、计划与记录；产品未改，不重复构建或产品测试。重新生成HTML后执行指南漂移、结构／链接与差异检查，实际结果见收尾。

审阅总览收尾：指南生成exit0、只读漂移exit0、结构exit0（0错误／56历史或外部说明）、diff --check exit0。生成HTML包含范围／主逻辑／数字口径／工时假设／理解讨论顺序；未开始下一份正式代码审阅。


## 2026-11-25 必要人工范围缩减

用户明确考虑AI能力与人工负担，将测试、工具、构建移出必要人工审阅清单。学习页分工、统计标签、阶段表、证据链接说明及工时估算同步调整；不要求人工审测试矩阵／夹具／系统脚本。HTML模板明确分工，EXP-13、参考清单当前补充和结构计划说明其替代历史广义人工安排。源码未删，验证职责交AI，不将范围缩减解释为测试已通过。

原工时包含测试18–36小时、工具13–27小时；移除后保留总览2–4、文档3–6、产品95–190、资源与交付4–8，小计104–208，再加20%–30%复核余量，取整为125–270人工小时。继续沿用未实测的阅读速度假设，不作为承诺。文件／行数背景仍可查看，但不计被排除项目的人工作时。当前停留总览讨论，未开始下一份正式代码审查。

本节收尾：指南生成、只读漂移、结构检查（0错误／56历史或外部说明）、git diff --check均exit0。仅改文档与模板，无产品构建或测试重复执行。

## 2026-11-25 原创项目概览与审阅地图

按用户要求研究开源展示方法，并把项目全貌做成便于理解和公开展示的图。新增docs/images中的credledger-overview与credledger-review-map，各提供SVG可编辑源和PNG导出；第一张画四项同级能力、Node direct请求与共享基础，第二张画产品规模、人工估算及阅读顺序／人机分工。README、中文项目入口与学习正文引用同一份图源；HTML随Markdown重建，未修改产品源码或浏览器模板。

目标：让首次读者看懂项目职责与当前审阅安排，同时提供可用于博客／简历材料的原创插图。路径：顺序读取Infisical、authentik、OAuth2 Proxy三个官方公开README，通过shell直连raw.githubusercontent.com，无登录态、无浏览器操作。结果：采用价值说明→功能展示→简化调用关系的组织方法，不复制第三方图像或据文本声称看过图片细节；实时获取日期2026-11-25，非网页存档。风控：无。来源与各自采用点见[插图说明](../images/README.md)，其中链接三个官方仓库README；本机原始文本保存于忽略的build/overview-references-20261125。

图示核对统一契约、Gateway、GatewayAuthorization、GatewayPreparation：限定direct+enforce_auth示例；不把兼容路由称为全授权，不把proxy桥接称为本地秘密解析，不把Broker画作第二个Native网关；明确真实凭证用于目标服务认证。V2隔离仍另行规划，测试／工具／构建仍不属于必要人工审阅。当前仅总览讨论，图和自动检查不产生人工通过结论。

使用本机Sharp渲染两份SVG为1600×1192和1600×1050 PNG，并读取图片检查汉字、边距、文字容纳与箭头。先前脚本参数／键名错误发生于忽略的build辅助材料，修正后导出完成；SVG为正式可编辑源，不新增生产工具依赖。首轮16份参考文档重算为2,558物理行、46,956汉字、12,322英文词／标识符；产品仍212份28,342行，125–270人工小时假设不变。新增文档插图不算产品代码或产品资源。更新图片索引、维护说明与EXP-13。

本轮仅文档／插图变更，不重建产品、不重复运行产品专项；实际指南、链接／结构和差异检查结果在本节收尾追加。未提交、推送、建仓或发布，既有工作全部保留。

本节收尾：generate-guide exit0；只读--check exit0；structure-check exit0（0错误／56历史或外部说明）；git diff --check exit0（既有LF／CRLF提示不影响检查）。两张PNG成功渲染并完成图片目视检查，HTML含正确的相对图片引用；未通过浏览器验证页面布局。README为展示图入口，统计和边界说明仍由学习正文与STATUS维护。

## 2026-11-25 正式文档审阅01：README

用户明确要求开始审阅文档，现从总览讨论进入正式文档审阅。DOC-01选择根目录README.md（未来GitHub首页），随后中文项目说明、已确认设计及契约／开发说明；代码仍按已约定从L0进入。没有把用户允许开始推断为文件已通过，也未继续第二份文件的正式讲解。

README基线：46物理行，UTF-8文本按LF归一化SHA256为`c72cd48db464e827ee80c1f4016b16487a1e1471f05b9f3d3a38115bed8edd9e`。本轮未改该文件。阅读路线为AGENTS→中文入口／STATUS→指南与手册索引→README，对照已确认设计、统一契约的既有边界；未重新运行安装、账号、provider或产品测试。人工不必通读测试／工具／构建实现。

讲义已写入学习页“文档审阅01”：逐段说明四功能、JSONL／稳定ID／契约、GUI与CLI共享模块、保存与执行区别、安装和开发入口、向导、V2隔离与示例／加密边界。登记待讨论项：首句先用途后技术栈；英文首页清理中文混排；安装与源码要求分开；optional桌面隔离明确V2；私人下载地址在公开发布时替换。它们是本轮AI审阅意见，尚非用户确认的修订要求。未发现仅凭首页即可认定的新产品行为缺陷，不能据此声称代码无问题。

当前状态为“讲解／讨论中，未人工通过”。STATUS新增当前条目，学习页替换过期阶段描述；审阅图底部与可访问描述改为文档审阅阶段，重导PNG，其数字与阅读顺序不变。后续对README的修改必须以新摘要记录，不能沿用本次未批准的基线作为通过证明。仅维护文档和对应插图；本节收尾记录实际生成、漂移与结构检查。

收尾：指南生成exit0，--check exit0，structure-check exit0（0错误／56历史或外部说明），git diff --check exit0。更新后的审阅PNG经本机渲染并目视检查，文字容纳正常。README原文未改，产品源码未改，未执行产品构建或测试；DOC-01等待本次共同讨论结果。

## 2026-11-25 README读者分工与ACL接续澄清

用户明确英文README主要用于人类展示，图片／演示可充分展开，AI日常无需读、不以token为篇幅约束；中文README服务开发者与AI，应精简背景和导航。更新AGENTS的默认阅读边界、中文入口简短说明和DOC-01讲义；英文README原文尚未改，讨论仍未记录为人工通过。

针对ACL是否仅待标记或实际已实现的问题，只读核对桌面配置设计、4b-lite历史验收、L3_6索引／IsolationSetup／IsolationApply及L5-WelcomeUi／AppWindow。确认首页已有开发空间命令并调用ShowDevelopmentWorkspace；无匹配管理清单进入配置，已有资料供选择启动。生产链有Plan／明确Apply、账号创建、目录ACL、可信启动器与独立客户端。历史文档报告2026-11-15的旧机器账号／三个根ACL／AI VS Code／Codex→4010验收；本轮未重新验证该机器。不能把旧部署成功等同新集成版实机验证，也不能把此前V2暂缓写成全部未实现。

当前仍有desktop-account最后PowerShell Unicode helper失败且根因未定，先前新Debug与未修改旧Release均复现。已交付桌面配置第8节的接续说明：建议已有部署机器对比版本，复用现有链路补实际缺口、修复helper、区分合成与实机结果，按用户安排提交私人Gitea后提供SHA及改动清单。本机未跨会话发消息、未pull／commit／push，未操作账号／ACL／provider。工作量须在差异核对后评估，不预设重写或声称很小。

本次没有改变原产品范围或把V2标为通过；只是纠正“范围暂缓／已有实现／实际验收”的混淆。记录时工作区351项未提交／未跟踪条目，后续合并必须保留当前注释、架构和文档修改，不能重置。检查结果在本节收尾记录。

收尾：指南生成、只读--check、结构检查（0错误／56历史或外部说明）和git diff --check均exit0。重算首轮16份参考文档为2,584物理行、47,945汉字、12,435英文词／标识符；产品代码与现有工时假设不变。本轮只维护说明，没有产品构建或实机测试。

## 2026-11-25 真实UI展示与私人Gitea同步

用户要求英文README补真实项目截图，并将本轮更新提交到私人Gitea。目标为英文展示：首页截图→四功能画廊→可操作的虚构demo→架构和源码入口。一个子代理只负责README与公开参考研究，主代理负责图片、教程／状态、检查和Git。参考LocalSend、Bruno、Hoppscotch官方README；公开shell顺序读取，无浏览器认证或第三方图片复制，来源和采用点见docs/images/README.md。

新增product-home／credentials／permissions／proxy／git五张PNG与product-tour.gif，均由当前Debug生产UI与同版资源在独立宿主中渲染。只注入build下的偏好、工作资料、日志与虚构凭证目录，不改生产UI或真实配置。权限页另外加入一个序列化的虚构grant，README说明它不由初始demo自动签发；代理未启动、Git未应用。轮播是五张图的导览，不声称实时操作录像。五图均经目视检查，PNG为1424×826，GIF宽1000；未将示意图冒作产品截图。

截图过程：先尝试computer-use的原生窗口捕获，未能取得目标窗口；临时宿主初次遗漏templates/workspaces，弹出workspace_definition_missing，已补齐且未涉及用户凭证／ACL。编译时匹配现有静态Debug运行库，临时宿主改用同版生产窗口及既有PrintWindow渲染方式导出；中间截图文件名与页面号对应已纠正，最终权限／Git各对应实际功能。相关源和原始BMP保留于忽略的build/showcase-host。本轮辅助进程已按实际路径核对后结束，未关闭其他应用。

同步范围包含先前Broker CLI职责提取及缺终态返回2的修复、321份自有代码／辅助文件的注释、学习路线／契约／生成器与完整产品清单、原有本轮安装交接说明，以及新增图解和真实UI展示。原8份文档输入保留且归入同一项目更新，不删除stash。用户明确授权提交／推送；不是GitHub发布，也不建立独立历史。推送前fetch确认HEAD与origin/main均为3f4dd88、0／0，未发现远端新提交或合并冲突。build、本机.gitconfig、私人配置与凭证不在提交范围。

产品执行代码未因截图再修改，不重复此前已完成的构建和定向测试；前轮当前代码Debug构建与UI双语／Broker CLI／授权3项通过的日志仍属前轮证据，desktop-account的PowerShell Unicode helper失败保留。本轮另检查指南生成／漂移、结构／链接、待提交清单与敏感内容，具体结果和提交SHA在收尾补记。

推送前实际检查：指南生成exit0，--check exit0，structure-check exit0（0错误／56历史或外部说明），verify-repo-no-live-creds exit0，git diff --check exit0。按当前显式路径清单收集357项变更：仅AGENTS、README、根CMake及docs／scripts／src/pipeline／tests；无未解决合并项，无build／本机.gitconfig／个人配置。高置信访问令牌模式扫描无命中，截图已目视确认虚构内容；这些有限检查不等于完整秘密审计或人工代码批准。原架构／注释／教程与本轮展示一起提交，不遗漏保留的同项目文档输入。

提交与远端结果：`git commit -F build/publish-message.txt` exit0，主提交`3b9ff2587549ff4a7464a69e5c2e2da3ff6dbbeb`，357文件、5,921新增／998删除行；`git push origin main` exit0，从3f4dd88正常推进到3b9ff25。随后`git ls-remote origin refs/heads/main`返回相同完整SHA，主提交后`git status --short`为空。截图、架构、全面注释和教程已在Gitea可见；本段及STATUS完成状态作为文档补记追加正常提交，不改变产品。stash未删除，build及本机配置未提交。

## 2026-11-25 本机拉取Gitea最新源码

用户要求更新并拉取私人Gitea最新版本。本轮按AGENTS→中文入口→STATUS→log索引核对；开始时main为3f4dd88b015a260307c32b02a93e6b4817a7d831，上轮契约文档已经提交，tracked工作区干净，仅未跟踪本地.gitconfig，未读取其内容。未使用stash、reset或clean；两个既有历史stash保留。

首次`git fetch origin`在沙箱内无法写.git/FETCH_HEAD，exit1；针对同一命令限定一次提权重跑exit0，取得3b9ff25与616d911两个提交。`git pull --ff-only origin main` exit0，357路径快进，无合并提交或冲突。新HEAD为616d911bef3572fc975a8d5179f174cae5771738；`git rev-list --left-right --count HEAD...origin/main` exit0、0／0；`git ls-remote origin refs/heads/main` exit0并返回相同完整SHA。

拉取内容包括Broker CLI职责提取／终态修正、源码维护注释、真实UI截图及英文README、学习指南、安装交接说明等；未启动产品或安装器。已读取新AGENTS及入口／状态说明，指南`--check` exit0，structure-check exit0（0错误／59历史或外部说明）。当前生成清单统计212件自有产品28,342物理行、打包JSONL903行另列，根15项；一万行目标仍未达。本次仅验证仓库同步与导航一致性，不把另一设备的构建／测试当成本次验收，也不对已有本机EXE宣称已更新。

按交付契约更新STATUS和本回执，随后重生成离线指南并检查漂移／结构／差异；这些同步记录本轮只留本地，不新增提交、推送、发布或部署。没有修改真实凭证、账号、ACL、任务、client home或Git helper。最终检查结果在本节追加。

收尾：指南生成、只读漂移、完整结构／链接及git diff --check均exit0，结构0错误／59历史或外部说明；仅LF／CRLF提示。剩余本轮改动为STATUS、本回执、guide/index.html与manifest.json四份同步文档，另有原未跟踪.gitconfig；产品源码没有本地改动。

## 2026-11-25 开发空间配置结果与会话管理

用户授权将既有 ACL／隔离账号能力补为可操作的程序模块，并允许 Sol／Astra 协作。读取路线为 AGENTS → 中文入口／STATUS → src／pipeline／Isolation 索引 → 统一 JSONL 契约参考与桌面配置设计第5—8节 → 实现、L5调用方和聚焦测试。没有创建另一套权限引擎、HTTP 服务或 AI skill。此前同步文档、旧 stash 和未跟踪本地.gitconfig保留；没有读取其内容。

实际修改：新增 WorkspaceController 异步固定操作与 WorkspaceRuntime 会话适配，扩展原 IsolationSetup 窗口，接入 Plan／Apply 真实结果、Start／Status／Close 和定时状态观察。配置继续要求原管理员／APPLY 确认；运行时不改账号或 ACL，关闭仅请求目标编辑器主窗口正常退出，保存提示保留，管理窗口销毁不结束编辑器。会话登记 PID／创建时间／SID／用户资料目录／程序路径，逐次核对；状态不可确认时禁用操作。

旧部署兼容：显式 Start 校验既有 manager 父目录 ACL，将当前三份脚本追加到内容摘要命名的受保护子目录，继承原权限并校验现有副本字节，不覆盖旧脚本、不调用 Set-Acl。凭证夹来源复用原账号取密与切换链，在目标账号查询和请求关闭；跨账号 WMI 不可见不冒充 stopped。未登记同资料窗口拒绝接管。Prompt 来源不在后台弹出凭据框，返回 unknown/query_requires_login，原交互入口仍可启动；此模式暂不提供 GUI 会话闭环。超时不强杀，晚到的辅助进程／结果可能保留用于诊断。

文档／源码差异已显式处理：原界面只确认 ShellExecute 成功后退出，不能证明编辑器已运行；当前源码与设计补齐结果和会话观察。旧 V2 不扩展决策标为历史，保留未验收边界。原 Unicode helper 失败在新构建和增强夹具中未复现，仅补充汉字、emoji、引号、反斜杠、CRLF、修订／审计不泄漏检查，没有修改账号核心或声称根因修复。

实际构建与检查（工作目录为仓根；CMake／CTest 使用本机 Visual Studio 2022 附带程序）：

| 命令／范围 | 当前结果 |
|---|---|
| `cmake --build --preset debug --target cred --parallel 4` | exit0，新 CLI（先前本轮执行） |
| `node tests/integration/cred_desktop_account_cli_tests.mjs build/vs/bin/Debug/cred.exe` | exit0，24 checks；首次沙箱 EPERM 与历史 helper 失败分开，授权后执行通过 |
| `cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel 4` | exit0，最终源码构建通过 |
| `build/vs/bin/Debug/cred_workspace_contract_tests.exe --development` | exit0，73项；仅临时数据和模拟会话，不启动真实脚本／编辑器 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | exit0，最终1/1，2.13秒，同屏双语 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/workspace_runtime_tests.ps1` | exit0，32项；模拟账号、ACL读取、CIM、窗口和凭据切换，含真实参数解析函数的边界检查 |
| `ctest --preset debug -R '^workspace_runtime_tests$' --output-on-failure` | exit0，1/1，0.92秒，确认新CTest注册 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolated_client_tests.ps1` | exit0，5项，不执行真实账号切换 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1` | exit0，18项，三客户端及拒绝边界，结果文件与stdout一致；未调用Apply |

失败与调查边界：新增UI首次在第64项失败，限定一次定位，发现测试把合法 state 字符串 running 当作错误类型；拆分根对象／字段类型夹具后通过。运行时初次写入夹具失败，代理限定三次诊断，修正 PowerShell 5.1 对无BOM中文注释的解析问题后通过。Astra只读复核发现并修正四点：已证明属于其他账号的不可读进程干扰、固定原生进程句柄后再核对关闭、慢查询完成后再计轮询间隔、结合退出码及结果对象判断成功。最终静态复核未发现该范围的新必修项；不将静态审查称为实机验收。

未执行 Release／完整套件／安装包制作或发布；没有真实账号、ACL、计划任务、客户端home、provider、代理服务或Git helper变更；没有commit／push。自有产品总计215文件28,853物理行，打包JSONL925行另列，不排除注释或通过搬文件缩小统计；一万行目标仍未达。根实际15项，额外本地.gitconfig不入库。桌面登录、旧机器目录权限、VS Code保存提示与跨设备使用仍待在实际部署机器验证。

导航收尾：首次指南写入被沙箱拒绝，针对同一命令提权重跑exit0；只读漂移检查exit0。首次structure-check发现本轮STATUS新链接的章节锚点错误（1错误／59说明），限定一次定位并修正为专用设计文档链接。最终重新生成指南后执行 `node scripts/dev/generate-guide.mjs --check`、`node scripts/checks/structure-check.mjs`、`node scripts/checks/application-boundaries.mjs` 和 `git diff --check`，结果分别为exit0、exit0（0错误／59历史或外部说明）、exit0和exit0；LF／CRLF提示不表示检查失败。最终结果若发生变化应更正此段，不引用旧批次PASS替代。

## 2026-11-25 AI开发空间模块交互预览

用户明确需求是与本地API中转／凭证代理相同的程序内新建、配置列表、选中详情、开关控制，要求先由Astra设计HTML，确认后再实现到程序。本轮由两个Astra分别核对当前模块与设计交互、制作独立HTML；主代理核对浏览器行为与截图。读取AGENTS → 中文任务路线／STATUS → UI与工程索引 → 共享JSONL工作区、统一窗口层级、代理首页决策及桌面部署设计；针对接口边界参考统一契约与现有代理／隔离调用链。仅设计和本地预览，不扩展当前产品。

新增 `docs/design/ui/CRED-AI-WORKSPACE-MODULE-PREVIEW.md`，状态明确为提案／未确认／未实现；UI索引登记，桌面设计§9链接此候选而不覆盖历史说明。差异核对：现有开发空间仍使用RunModal扫描manager清单，无共享主表、可持久编辑草稿或删除配置；现有Apply拒绝已有profile。因此提案把配置管理列为待实现，已应用运行字段暂只读，另存新配置不能绕过冲突；不宣称原地更新已存在。

本地交付：`build/ai-workspace-module-preview/index.html`、`preview.md`，模拟数据仅保存在页面内存，刷新恢复；无第三方依赖、网络请求或真实系统操作。列表每项有独立开关，详情有同一配置的开关；新建／编辑为二级表单；首次准备和启动分开，停止保留账号／ACL，未保存提示可取消，状态未知禁用启停。其他模块导航只展示位置。此HTML不是原生产品实现，也不是新版安装包。

验证：内联JS语法、静态ID与图标引用检查exit0。首次无头Chrome检查发现SVG搜索图标与输入框同ID导致首次渲染失败，Astra为全部图标增加icon前缀后修复；随后检查脚本自身选择器引号错误导致exit1，仅修正本地检查脚本，不改产品。最终 `node build/ai-workspace-module-preview/check-preview.mjs` exit0，15项通过、运行异常0，覆盖初始两配置、首次准备不自动启动、显式开启、保存等待／取消／退出、未知状态禁用及恢复、新建／编辑／删除、桌面横向溢出。浏览器只使用独立build内用户资料与文件URL，并通过Browser.close正常退出。生成五张PNG，目视核对主表／详情、运行状态和新建表单。创建build子目录首次受访问限制，定向授权后成功，未更改ACL。所有截图和检查脚本保存在build，不入库。

产品源码、真实账号、ACL、客户端、provider及安装状态未改动；没有运行原生构建或重复产品测试，未commit／push。产品仍215文件28,853物理行，JSONL925行另列；根15项，额外本地.gitconfig未读取，一万行目标未达。接下来只等待用户确认预览方向；实际模块接线、配置schema和相应测试均留给确认后的实施。

收尾：指南生成与只读漂移均exit0，structure-check exit0（0错误／59历史或外部说明），git diff --check exit0；换行格式提示不影响结果。HTML已在独立浏览器打开和交互验证，没有为用户启动可见窗口。

## 2026-11-25 双胶囊预览修订

用户明确要求两个独立胶囊：VS Code窗口开启后置前，按选项创建快捷方式且默认开启；关闭窗口自动回OFF但账号不注销；ACL账号开启建立会话，关闭则注销并联动同账号全部窗口OFF。本轮仍只设计预览，用户检查效果后才实施。阅读路线沿用AGENTS→中文入口／STATUS→UI索引→共享工作区与现有桌面契约。两位Astra分别修订HTML与交互稿，主代理负责独立浏览器检查；没有更改产品源码或真实账号、ACL、客户端、快捷方式。

交付沿用 `build/ai-workspace-module-preview/index.html` 和 `preview.md`；设计文档升为v2并更新UI索引。HTML中两种状态独立建模、同账号共享登录状态；加入非模态模拟窗口的置前／最小化／X关闭，以及账号OFF时开窗口先确认联动、注销影响清单与保存等待。新建快捷方式选项默认true；打开模拟窗口时按选项创建，关闭或注销不删除。保留配置创建／编辑／删除、首次准备与未知状态；所有操作仅浏览器内存模拟。

文档与当前产品差异已明确：已有Start／Status／Close只管理编辑器，不证明具有可独立注销的Windows登录会话；窗口置前、账号登录／注销、同账号会话范围和快捷方式新默认／创建时机待实施。确认预览后的技术验证需区分账号SID、Logon SID、Session ID，不得把结束编辑器当注销，或误注销管理者。当前不改已有Apply或默认值，也不宣称真实Windows流程通过。

导航收尾：离线指南生成exit0，`node scripts/dev/generate-guide.mjs --check` exit0，`node scripts/checks/structure-check.mjs` exit0（0错误／59历史或外部说明），`git diff --check` exit0；仅既有换行格式提示。用户尚未确认新版页面效果，实施保持未开始。

实际检查：Astra执行内联JavaScript语法、静态ID与禁止网络／存储接口扫描通过。主代理运行 `node build/ai-workspace-module-preview/check-preview.mjs`，exit0，28项通过、JS运行异常0；独立临时Chrome资料、文件URL加载，Browser.close正常退出。覆盖双胶囊初值、准备不登录不开窗口、单独登录／注销、账号OFF开窗确认与取消、窗口置前及默认快捷方式、X关闭不注销、未保存时取消和继续注销、同账号两个窗口联动且其他账号不受影响、快捷方式关闭选项、新建／编辑／删除及未知禁用。生成 `preview-dual-main.png`、`preview-dual-setup.png`、`preview-dual-running.png`、`preview-dual-save-prompt.png`、`preview-dual-create.png`、`preview-dual-account-signout.png` 六张图片，目视核对主页面、置前窗口与注销清单。所有浏览器工具与图仅在build，未启动真实编辑器。没有重跑原生构建／产品套件或提交推送；产品仍215文件28,853行，JSONL925行另列，根15项含未读取的本地.gitconfig，一万行目标未达。
