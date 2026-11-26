// 共享页面装饰、主表/详情布局和离开草稿确认；功能页复用呈现逻辑，业务保存由回调执行。
// 布局以逻辑单位推导，绘制边框时将子控件屏幕矩形映射回父客户区像素。
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-AppIcon.h"
#include <commctrl.h>
#include <algorithm>
namespace cred::ui {
// 空间达到阈值才并排，否则上下堆叠；最低内容尺寸由外层视口滚动承接，避免压缩字段到不可用。
PrimaryPanelLayout PrimaryPanel(int width,int height,int left,int top,int bottom){
    const int available=std::max(240,height-top-bottom),content=std::max(240,width-left-24);PrimaryPanelLayout layout{};layout.beside=content>=860;
    if(layout.beside){const int detail=std::min(400,content*2/5);layout.list={left,top,left+content-detail-20,top+available};layout.details={layout.list.right+20,top,left+content,top+available};}
    else{const int table=std::max(120,(available-20)/2);layout.list={left,top,left+content,top+table};layout.details={left,layout.list.bottom+20,left+content,top+available};}return layout;
}
void LayoutPrimaryPanel(HWND page,HWND list,HWND details,int top,int bottom){
    RECT client{};GetClientRect(page,&client);const auto layout=PrimaryPanel(theme::Logical(client.right),theme::Logical(client.bottom),24,top,bottom);
    auto move=[](HWND control,RECT area){theme::Move(control,area.left,area.top,area.right-area.left,area.bottom-area.top);};move(list,layout.list);auto detail=layout.details;InflateRect(&detail,-12,-12);move(details,detail);
    SetPropW(page,L"CredPrimaryList",list);SetPropW(page,L"CredPrimaryDetails",details);
    // 布局后使子控件同步失效；仅擦父背景不足以刷新详情文本的折行。
    RedrawWindow(page,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}
void PaintPrimaryPanel(HWND page,HDC dc){
    RECT client{};GetClientRect(page,&client);theme::Fill(dc,client,theme::Background);
    for(const auto property:{L"CredPrimaryList",L"CredPrimaryDetails"})if(const auto control=static_cast<HWND>(GetPropW(page,property))){RECT area{};GetWindowRect(control,&area);MapWindowPoints(HWND_DESKTOP,page,reinterpret_cast<POINT*>(&area),2);InflateRect(&area,theme::Px(wcscmp(property,L"CredPrimaryList")==0?1:12),theme::Px(wcscmp(property,L"CredPrimaryList")==0?1:12));theme::Card(dc,area);}
}
void PaintNavigationLabel(HDC dc,const std::wstring& text,RECT area,COLORREF color){
    const auto split=text.find(L" / ");
    if(split!=std::wstring::npos&&theme::Px(static_cast<int>(theme::MeasureText(text,theme::Body()).cx))>area.right-area.left){
        auto chinese=area;chinese.top+=area.bottom-area.top>=theme::Px(60)?theme::Px(5):0;chinese.bottom=chinese.top+theme::Px(20);auto english=area;english.top=chinese.bottom;english.bottom-=theme::Px(2);
        theme::Text(dc,text.substr(0,split),chinese,theme::Body(),color,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
        theme::Text(dc,text.substr(split+3),english,theme::Small(),color,DT_LEFT|DT_WORDBREAK|DT_NOPREFIX);
    }else {
        // 英文文件名没有空格，普通按词折行会直接裁掉；按实际字宽补充换行。
        std::wstring wrapped;size_t offset=0;
        const auto old=SelectObject(dc,theme::Body());
        const int width=std::max(1,static_cast<int>(area.right-area.left));
        while(offset<text.size()){
            int fit=0;SIZE size{};
            GetTextExtentExPointW(dc,text.data()+offset,static_cast<int>(text.size()-offset),width,&fit,nullptr,&size);
            const auto count=std::min(text.size()-offset,static_cast<size_t>(std::max(1,fit)));
            if(!wrapped.empty())wrapped+=L'\n';
            wrapped+=text.substr(offset,count);offset+=count;
        }
        SelectObject(dc,old);
        theme::Text(dc,wrapped,area,theme::Body(),color,DT_LEFT|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX);
    }
}
void PaintWorkspaceNavigation(HDC dc,int width,int height,const std::wstring& feature){
    theme::Fill(dc,theme::Box(0,0,width,height),theme::Sidebar);DrawAppIcon(dc,theme::Box(18,22,34,34));
    theme::Text(dc,L"CredLedger",theme::Box(64,20,width-72,26),theme::Strong(),theme::Surface);
    theme::Text(dc,feature,theme::Box(18,62,width-32,42),theme::Small(),theme::SidebarMuted,DT_LEFT|DT_WORDBREAK);
}
void WorkspaceFeedback(HWND parent,int id,const std::wstring& text){controls::SetText(GetDlgItem(parent,id),text);}
// “是”返回 save 的实际结果，“否”显式丢弃，“取消”留在原页；默认取消，避免回车误提交。
bool ResolveWorkspaceDraft(HWND owner,bool dirty,const std::function<bool()>& save,const std::function<void()>& discard){
    if(!dirty)return true;
    const int answer=MessageBoxW(owner,locale::Text(L"ui.unsaved_changes_save_before_leaving_yes_save_no_discard_cancel_stay").c_str(),
        locale::Text(L"ui.unsaved_draft").c_str(),MB_YESNOCANCEL|MB_ICONQUESTION|MB_DEFBUTTON3);
    if(answer==IDYES)return save();if(answer==IDNO){discard();return true;}return false;
}
namespace {
LRESULT CALLBACK PageStyle(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR){
    theme::DpiScope dpi(hwnd,msg);
    switch(msg){
    case WM_PAINT:if(GetPropW(hwnd,L"CredPrimaryList")){PAINTSTRUCT paint{};auto dc=BeginPaint(hwnd,&paint);PaintPrimaryPanel(hwnd,dc);EndPaint(hwnd,&paint);return 0;}break;
    case WM_ERASEBKGND:if(GetPropW(hwnd,L"CredPrimaryList")){PaintPrimaryPanel(hwnd,reinterpret_cast<HDC>(wp));return 1;}break;
    case WM_DPICHANGED:theme::UpdateDpi(hwnd,HIWORD(wp),reinterpret_cast<const RECT*>(lp));return 0;
    case WM_DRAWITEM:if(theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp)))return TRUE;break;
    case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:case WM_CTLCOLORBTN:return theme::ControlColor(reinterpret_cast<HDC>(wp),reinterpret_cast<HWND>(lp));
    case WM_NCDESTROY:RemoveWindowSubclass(hwnd,PageStyle,id);break;
    }return DefSubclassProc(hwnd,msg,wp,lp);
}
}
// state 仅透传给 WM_CREATE，具体窗口过程自行约定谁释放；此工厂只创建子窗口与主题子类。
HWND CreateWorkspacePage(HWND parent,const wchar_t* name,WNDPROC proc,void* state){
    WNDCLASSEXW wc{sizeof(wc)};wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandleW(nullptr);wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hbrBackground=theme::SurfaceBrush();wc.lpszClassName=name;
    if(!RegisterClassExW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return nullptr;
    const auto window=CreateWindowExW(WS_EX_CONTROLPARENT,name,L"",WS_CHILD|WS_CLIPCHILDREN,0,0,0,0,parent,nullptr,wc.hInstance,state);
    if(window)SetWindowSubclass(window,PageStyle,180,0);return window;
}
} // namespace cred::ui
