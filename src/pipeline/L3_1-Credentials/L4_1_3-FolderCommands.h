// Win32 控件/命令 ID 连接创建控件与消息分派，不是权限枚举、协议或数据库 ID。
// 修改数字要核对创建者与处理者一致；详情数组的下标另有范围检查。
#pragma once

namespace cred::ui {
constexpr int kFolderBack = 8001;
constexpr int kFolderSearch = 8002;
constexpr int kFolderTable = 8003;
constexpr int kFolderStatus = 8005;
constexpr int kFolderNavigation = 8007;
constexpr int kFolderOverview = 8008;
constexpr int kFolderAdd = 8010;
constexpr int kFolderEdit = 8011;
constexpr int kFolderDelete = 8012;
constexpr int kFolderHistory = 8013;
constexpr int kFolderRestore = 8014;
constexpr int kFolderRaw = 8016;
constexpr int kFolderShowDeleted = 8017;
constexpr int kFolderReload = 8018;
constexpr int kFolderNetwork = 8019;
constexpr int kFolderMore = 8020;
constexpr int kFolderTitle = 8021;
constexpr int kFolderPath = 8022;
constexpr int kFolderResults = 8023;
constexpr int kFolderDetailTitle = 8024;
constexpr int kFolderAiHttpAccess = 8025;
constexpr int kFolderServiceApi = 8026;
constexpr int kFolderResource = 8027;
constexpr int kFolderUndo = 8028;
constexpr int kFolderTool = 8029;
constexpr int kFolderShowHistory = 8030;
constexpr int kFolderProxyStart = 8031;
constexpr int kFolderGitScope = 8033;
constexpr int kFolderGitPreview=8034,kFolderGitApply=8035,kFolderGitRemove=8036;
constexpr int kDetailOpenResources = 8991;
// 详情控件分段编号，收到命令后仍须映射到当前字段数组，不能用数字直接访问任意字段。
constexpr int kDetailHostBase = 8990;
constexpr int kDetailLabelBase = 9000;
constexpr int kDetailEditBase = 9100;
constexpr int kDetailShowBase = 9200;
constexpr int kDetailCopyBase = 9300;
}  // namespace cred::ui
