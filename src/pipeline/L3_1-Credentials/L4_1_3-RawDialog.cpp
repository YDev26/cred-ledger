// 只读展示原始 JSONL/私钥，可能含明文秘密；只读控件不是隔离边界。
// 清理本地字符串也不保证系统控件、编码转换和剪贴板里的所有副本消失。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include <fstream>
#include <iterator>

namespace cred::ui {
namespace {
using namespace dialog;

// ---------------- raw file dialog ----------------

struct RawDialogState {
    std::wstring text;
    std::wstring warning;
    bool sensitive = false;
};

constexpr wchar_t kRawClass[] = L"CredLedgerCredRawDialog";
constexpr int kRawEdit = 13102;
constexpr int kRawClose = 13101;

LRESULT CALLBACK RawProc(HWND hwnd, UINT msg, WPARAM wParam,
                         LPARAM lParam) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<RawDialogState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        auto* created = reinterpret_cast<RawDialogState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        state = created;
        const HINSTANCE instance = GetModuleHandleW(nullptr);
        const std::wstring warning_text =
            state->warning.empty()
                ? cred::ui::locale::Get(L"ui.contains_plaintext_secrets_read_only_with_local_copy_cleared_when_closed")
                : state->warning;
        HWND warning = CreateWindowExW(
            0, L"STATIC", warning_text.c_str(),
            WS_CHILD | WS_VISIBLE | SS_LEFT, 10, 8, 800, 20, hwnd, reinterpret_cast<HMENU>(13103),
            instance, nullptr);
        HWND edit = CreateWindowExW(
            0, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_MULTILINE | ES_READONLY |
                ES_AUTOVSCROLL | WS_VSCROLL,
            10, 32, 860, 480, hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kRawEdit)), instance,
            nullptr);
        HWND close = CreateWindowExW(
            0, L"BUTTON", cred::ui::locale::Get(L"ui.close_05751c61"), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            780, 520, 90, 26, hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kRawClose)),
            instance, nullptr);
        SetWindowTextW(edit, state->text.c_str());
        const HFONT font = theme::Body();
        for (HWND control : {warning, edit, close}) Font(control, font);
        theme::Button(close);
        return 0;
    }
    case WM_SIZE: {
        RECT rc{};
        theme::ClientRect(hwnd, &rc);
        const int w=theme::Logical(rc.right),h=theme::Logical(rc.bottom);
        theme::Move(GetDlgItem(hwnd,kRawClose),w-116,h-40,100,28);
        theme::Move(GetDlgItem(hwnd,13103),16,12,w-32,36);
        HWND edit = GetDlgItem(hwnd, kRawEdit);
        if (edit) {
            theme::Move(edit,16,56,w-32,h-112);
        }
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == kRawClose || LOWORD(wParam) == IDCANCEL || LOWORD(wParam) == IDOK) {
            DestroyWindow(hwnd);
            return 0;
        }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
// 只擦本 State 拥有的敏感文字，不能宣称消除系统所有秘密副本。
    case WM_DESTROY:
        if (state) {
            if (state->sensitive) {
                SecureZeroMemory(state->text.data(),
                                 state->text.size() * sizeof(wchar_t));
            }
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        }
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void ShowTextDialog(HWND owner, const std::wstring& title,
                    const std::wstring& warning, const std::string& content,
                    bool sensitive) {
    RawDialogState state;
    state.text = W(content);
    state.warning = warning;
    state.sensitive = sensitive;
    RECT rc{};
    GetWindowRect(owner, &rc);
    RunModal(owner, kRawClass, RawProc, title.c_str(), &state, cred::ui::ModalOptions{{theme::Px(900), theme::Px(600), rc.left + 40, rc.top + 40}, true, 0, 320, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}

}  // namespace

using dialog::W;

// 读取整份原文件，不用表格掩码；只应由明确人工查看操作进入，内容不得进入诊断日志。
void ShowRawText(HWND owner, const std::filesystem::path& path,
                 const std::string& file_name) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        MessageBoxW(owner, cred::ui::locale::Get(L"ui.cannot_read_the_current_file"), cred::ui::locale::Get(L"ui.raw_jsonl"),
                    MB_OK | MB_ICONERROR);
        return;
    }
    const std::string content((std::istreambuf_iterator<char>(in)),
                              std::istreambuf_iterator<char>());
    const std::wstring title =
        cred::ui::locale::Get(L"ui.raw_jsonl_contains_plaintext_secrets") + W(file_name);
    ShowTextDialog(owner, title,
                   cred::ui::locale::Get(L"ui.contains_plaintext_secrets_displays_all_raw_jsonl_in_the_current_file_re"), content,
                   true);
    if (!content.empty()) {
        SecureZeroMemory(const_cast<char*>(content.data()), content.size());
    }
}

void ShowSecretText(HWND owner, const std::wstring& title,
                    const std::string& text) {
    ShowTextDialog(owner, title, cred::ui::locale::Get(L"ui.contains_a_plaintext_private_key_the_local_copy_is_cleared_when_closed"),
                   text, true);
}

}  // namespace cred::ui
