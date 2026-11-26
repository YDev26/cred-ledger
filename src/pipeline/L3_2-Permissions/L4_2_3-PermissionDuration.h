// 授权表单的期限选择与上限裁剪：预设时长/自定义→截止时间→额外永久确认。
// 时间值由调用者提供，永久表示采用传入 cap，绝不绕过绑定到期或系统可表示上限。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#pragma once
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include <ctime>

namespace cred::ui::permission_duration {
// 保留两处权限表单原有UTC秒格式及CRT失败处理；不参与时间解析或期限裁剪。
inline std::string FormatUtc(int64_t epoch) {
    time_t raw = static_cast<time_t>(epoch);
    tm utc{};
    gmtime_s(&utc, &raw);
    char text[32]{};
    strftime(text, sizeof(text), "%Y-%m-%dT%H:%M:%SZ", &utc);
    return text;
}
inline const wchar_t* labels[] = {cred::ui::locale::Get(L"ui.15_minutes"),cred::ui::locale::Get(L"ui.1_hour"),cred::ui::locale::Get(L"ui.4_hours"),cred::ui::locale::Get(L"ui.8_hours"),cred::ui::locale::Get(L"ui.12_hours"),
    cred::ui::locale::Get(L"ui.1_day"),cred::ui::locale::Get(L"ui.3_days"),cred::ui::locale::Get(L"ui.7_days"),cred::ui::locale::Get(L"ui.14_days"),cred::ui::locale::Get(L"ui.30_days"),cred::ui::locale::Get(L"ui.90_days"),cred::ui::locale::Get(L"ui.1_year_365_days"),
    cred::ui::locale::Get(L"ui.permanent_binding_limit_applies"),cred::ui::locale::Get(L"ui.custom_hours"),cred::ui::locale::Get(L"ui.custom_days")};
// 下拉顺序与 Expiry 的索引表配套；改变文案顺序时不能只调整 UI。
inline void Populate(HWND hwnd,int combo,bool binding_cap=true) {
    for(int i=0;i<15;++i) {
        const auto* label=i==12&&!binding_cap?cred::ui::locale::Get(L"ui.permanent_timestamp_limit_year_3000"):labels[i];
        SendDlgItemMessageW(hwnd,combo,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(label));
    }
    SendDlgItemMessageW(hwnd,combo,CB_SETCURSEL,5,0);
}
inline void Update(HWND hwnd,int combo,int custom) {
    const int index=static_cast<int>(SendDlgItemMessageW(hwnd,combo,CB_GETCURSEL,0,0));
    EnableWindow(GetDlgItem(hwnd,custom),index==13||index==14);
}
// 成功输出大于 now 且不超过 cap 的 expiry；permanent 表示选择意图而非无限时间。
// 失败时不要继续使用 expiry/permanent 的部分输出；这里不写事件、不签发。
inline bool Expiry(HWND hwnd,int combo,int custom,int64_t now,int64_t cap,int64_t& expiry,bool& permanent) {
    const int index=static_cast<int>(SendDlgItemMessageW(hwnd,combo,CB_GETCURSEL,0,0));
    permanent=index==12;
    if(permanent){expiry=cap;return expiry>now;}
    constexpr int64_t seconds[]={900,3600,14400,28800,43200,86400,259200,604800,1209600,2592000,7776000,31536000};
    int64_t duration=0;
    if(index>=0&&index<12)duration=seconds[index];
    else if(index==13||index==14) {
        const auto text=controls::ReadText(GetDlgItem(hwnd,custom));
        if(text.empty()||text.size()>8||text.find_first_not_of(L"0123456789")!=std::wstring::npos)return false;
        try{duration=std::stoll(text)*(index==13?3600:86400);}catch(...){return false;}
        if(duration<=0)return false;
    }else return false;
    expiry=std::min(now+duration,cap);return expiry>now;
}
// 需要单独确认永久意图，返回 false 时调用者停止提交；不是运行权限批准本身。
inline bool ConfirmPermanent(HWND hwnd,bool binding_cap=true) {
    const auto* prompt=binding_cap?cred::ui::locale::Get(L"ui.permanent_requests_still_respect_the_binding_expiry_limit_and_are_record"):
        cred::ui::locale::Get(L"ui.permanent_requests_use_the_existing_timestamp_limit_of_year_3000_and_are");
    return MessageBoxW(hwnd,prompt,
        cred::ui::locale::Get(L"ui.confirm_permanent_validity"),cred::ui::controls::ConfirmWarning)==IDOK;
}
}
