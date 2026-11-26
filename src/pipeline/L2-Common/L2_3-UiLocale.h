// 界面固定文本目录接口；Get 返回借用的稳定指针，Text 返回调用方拥有的副本。
// 未登记 ID 原样返回传入指针，因此调用者必须保证该 ID 的生命周期足够长。
#pragma once

#include <string>

namespace cred::ui::locale {
enum class Language { Chinese, English };
Language Current();
bool English();
std::wstring Text(const wchar_t* id);
// JSONL 中的固定文本始终同屏双语；English 不控制文字隐藏。
// 参数为文本资源 ID；不翻译用户数据、业务标识或路径。
const wchar_t* Get(const wchar_t* id);
bool CatalogValid();
}
