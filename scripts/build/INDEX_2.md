# scripts/build 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

构建包装与 CMake 辅助；统一共享 presets 与 build/vs 输出。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [build.bat](build.bat) | build.bat |
| [build-installer.ps1](build-installer.ps1) | 使用明确Release分发目录与可访问的ISCC编译安装器，不执行安装 |
| [CredLedger.iss](CredLedger.iss) | per-user安装／卸载、开始菜单和可选桌面入口，不删除外部用户数据 |
| [cmake/](cmake/INDEX_3.md) | 保留现有 foundation 目标装配，不新增领域库。 |
| [version.json](version.json) | CLI、EXE资源、CPack和Inno共用的早期测试版本。 |
