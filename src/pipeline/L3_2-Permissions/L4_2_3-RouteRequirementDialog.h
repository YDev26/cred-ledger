// 手填路由需求的编辑与范围说明；只收元数据，不收 placeholder、token 或完整网关配置。
// 此页提供对照问题，不发请求或签发授权。
#pragma once
#include <windows.h>
#include "pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h"
namespace cred::ui {
// 按静态范围结果返回说明；Ready 不能描述为在线验收成功。
std::wstring DescribeRoute(const cred::GrantEvent& event,const cred::RouteRequirement& requirement);
// 用局部草稿编辑，取消保留 requirement；成功返回后也只得到用户声明的需求。
bool EditRouteRequirement(HWND owner,cred::RouteRequirement& requirement);
}
