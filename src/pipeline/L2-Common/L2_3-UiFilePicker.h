// 文件路径选择接口；save 仅决定系统对话框类型和扩展名，真正写入仍由调用方负责。
// 返回 false 时不承诺清空已有输出；多选成功后一次性替换 paths。
#pragma once
#include <windows.h>
#include <filesystem>
#include <vector>
namespace cred::ui {
bool PickDataFile(HWND owner,const wchar_t* title,std::filesystem::path& path,bool save=false,const wchar_t* extension=L"json",const wchar_t* filter_name=L"JSON / JSONL",const wchar_t* pattern=L"*.json;*.jsonl",bool include_all=true);
bool PickDataFiles(HWND owner,const wchar_t* title,std::vector<std::filesystem::path>& paths);
}
