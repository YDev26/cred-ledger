# examples 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

体验数据与客户端配置样例。开发Debug程序默认读取creds-demo并初始化下列三个本机工作区；凭证示例使用15份编号JSONL、五个账号大类以及应用使用形式/模型服务组合目录，当前147条虚构记录（含服务密钥、SSH、独立／共享口令及实际引用示例）。L0仅保留独立/共享凭证与服务密钥两份文件，账号密码保存在账号记录，AI应用实例复用执行绑定，模型及API入口共同编辑，见其README。生成目录已被Git忽略，保存后不会在重启时覆盖。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [creds-demo/](creds-demo/README.md) | 编号分类与关联字段教学示例 |
| [opencode-draft.json](opencode-draft.json) | opencode-draft.json |
| [permissions_management/] | 程序生成：按devices.id分文件；只保留来源已有授权事件，不自动签发 |
| [credential_proxy/] | 程序生成：按binding关联API凭证与placement的代理配置草稿 |
| [git_assistant/] | 程序生成：按code-host服务关联凭证的helper草稿；repo由用户填写 |
