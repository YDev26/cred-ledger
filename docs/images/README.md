# 手册插图来源

2026-11-26公开导出隐私处理：`product-credentials.png`顶部的本机源码目录已覆盖为“Demo workspace (local path redacted)”，对应幻灯片帧同步处理。仅遮去路径区域，不修改记录、权限或运行状态。原图保存在仓外审阅存档；此处继续按原日期的虚构示例截图使用，不作为当前构建的实机证据。

2026-11-26截图修正：`product-home.png`中胶囊开关捕获到的矩形键盘焦点框已移除。按原生DrawFocusRect的异或绘制还原边框上的218个像素，保留胶囊轮廓、状态文字与其余画面；不是修改产品焦点行为。`product-tour.gif`同步更新首页帧，其余四帧解码像素完全一致。当前首页PNG为1392×845；下方1424×826为最初生成批次的尺寸记录。

## 当前原生产品截图（2026-11-25）

`product-home.png`、`product-credentials.png`、`product-permissions.png`、`product-proxy.png`、`product-git.png`来自当前Debug生产UI库和同版资源，覆盖首页与四项核心功能。临时宿主只注入build/showcase-host/session中的偏好、工作区和日志路径，调用真实CreateAppWindow与现有演示／导航流程；未重绘或伪造控件。通过现有UI验证采用的PrintWindow客户区渲染方式取得位图，再用Pillow转PNG。每张1424×826像素；不是用户真实工作区或操作系统桌面的截屏，也不代表live验收。

凭证数据来自仓内虚构demo的独立副本；权限页额外加入一个虚构grant，使用生产grant_event_json序列化，便于展示授权详情，未向真实目录签发。原始BMP、本机宿主和测试数据留在忽略的build/showcase-host；仓库只存已检查无个人凭证的图片。没有启动代理、调用provider、安装Git helper或修改真实账号／ACL。`product-tour.gif`将五张PNG缩到1000像素宽顺序轮播，属于界面导览，不声称录制了点击过程或服务响应。更新时应重新捕获同版UI及虚构资料，不能用旧图证明当前功能。

此次英文README展示顺序另外参考了三个官方公开README（2026-11-25，顺序直连读取，无浏览器／认证／风控）：[LocalSend](https://github.com/localsend/localsend/blob/main/README.md)先截图再下载和架构；[Bruno](https://github.com/usebruno/bruno/blob/main/readme.md)以首页及功能配图展示；[Hoppscotch](https://github.com/hoppscotch/hoppscotch/blob/main/README.md)分开功能、演示、使用和开发入口。只借鉴内容组织，没有复制它们的图片。英文展示页可以充分使用图片与演示，中文入口仍以精简导航为主。

## 原创项目概览与审阅地图（2026-11-25）

`credledger-overview.svg`表达四项同级能力、启用`enforce_auth`的Node `direct`请求路径及共享基础；`credledger-review-map.svg`表达本轮产品规模、人工估算和阅读路线。两份SVG为可编辑源，PNG分别为同尺寸导出（1600×1192、1600×1050）。它们是文档插图，不是产品截图；日期、范围和估算均为快照。更新时先核对[学习正文](../guide/learning.md)和[STATUS](../log/STATUS.md)，再更新SVG与PNG，重新生成HTML。图片使用本地字体栈Microsoft YaHei／Noto Sans CJK SC／sans-serif；跨平台字体可能略有差异，需固定呈现时使用PNG。

2026-11-25通过公开、无需认证的官方README研究以下表达方法；没有读取登录态或调用产品服务，没有复制第三方图片、图标或商标设计，也未声称已实测阅读收益：

| 项目与官方来源 | 在README中观察到的组织方法 | 本项目适配 |
|---|---|---|
| [Infisical](https://github.com/Infisical/infisical/blob/main/README.md) | 开头用一句话描述价值，随后放产品展示图并分组说明能力 | 先给一句用途，再并列四项功能；不堆叠目录清单 |
| [authentik](https://github.com/goauthentik/authentik/blob/main/README.md) | What is authentik说明后使用应用／管理界面展示，并分开后续入口 | 第一屏解释产品，再把教程与审阅入口分开 |
| [OAuth2 Proxy](https://github.com/oauth2-proxy/oauth2-proxy/blob/master/README.md) | 角色说明后引用Simplified Architecture，再进入Get Started | 用有方向的示例请求解释角色边界；不把功能卡片误当调用顺序 |

研究依据是README正文及图片引用结构，未据此评价第三方图片的视觉细节。实际路径为三个官方raw.githubusercontent.com README，实时获取日期2026-11-25，非存档；无风控提示。源码核对Gateway／GatewayAuthorization／GatewayPreparation及统一契约，明确授权可配置、direct／proxy不同、Broker独立，未把未来V2隔离画成已交付能力。图中无真实凭证或个人数据。

SVG是唯一绘图源；用任意支持SVG的编辑器修改。可用现有Node环境中的Sharp导出PNG，例如（本机需自行安装或配置可用的`sharp`）：

```powershell
node -e "const sharp=require('sharp'); sharp('docs/images/credledger-overview.svg').png().toFile('docs/images/credledger-overview.png').catch(e=>{console.error(e);process.exit(1)})"
```

审阅图同样替换文件名导出。主图用于公开介绍，审阅图用于本轮教学沟通；PNG不要求用户运行脚本即可使用。两图均已在本机渲染后检查字形、边界与箭头，无浏览器视觉验收。

## 历史产品截图

- 日期：2026-11-14；当前代码基线：`93e9582`。
- **注意：`overview.png` / `collection.png` 是早期截图（8 集合、UTC 时间）；当前 demo 为 9 集合、本地时间显示。重截前只作历史参考。**
- 数据：仓库内 `examples/creds-demo`，均为虚构示例；Git 助手插图为未配置的初始表单。
- 方法：本机进程内隐藏测试窗口通过 `WM_PRINT` 渲染为位图，再用 Pillow 缩放为 PNG；不是用户真实桌面的截图。
- 对应：`welcome.png` 欢迎页、`overview.png` 概览、`collection.png` 集合详情、`git-helper.png` 助手表单。
- 原始本机渲染辅助材料位于忽略的 `build/`，不作为 fresh clone 构建依赖。
- 图中没有真实凭证，不能用这些示例值进行生产认证；更新插图时仍只能使用虚构数据。
