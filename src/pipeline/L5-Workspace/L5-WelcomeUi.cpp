// 原生首页只呈现学习步骤和四功能/可选开发空间入口，命令转交主窗口。
// Measure 统一计算文字换行与布局，绘制和 HWND 位置复用同一结果；运行胶囊由宿主事实更新，点击不自行乐观切换。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L5-Workspace/L5-WelcomeUi.h"
#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-AppActions.h"
#include "pipeline/L2-Common/L2_3-AppIcon.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include <algorithm>
#include <array>
#include <map>
#include <tuple>
#include <commctrl.h>
#include <initguid.h>
#include <oleacc.h>

namespace cred::ui {
namespace {
constexpr wchar_t kWelcomeClass[]=L"CredLedgerWelcomeView";
constexpr int Exit=7002,Intro=7010,History=7011,Restore=7012,Benefits=7013,StepFirst=7030;
constexpr COLORREF Background=RGB(245,247,244),Ink=RGB(24,54,46),Muted=RGB(105,121,111);
constexpr COLORREF Green=RGB(23,107,82),Line=RGB(220,228,220),Soft=RGB(231,238,229),Surface=RGB(252,253,251);
using theme::Box;

// 首页字体独立于应用全局角色，按实际 DPI 缓存并在进程结束时释放。
HFONT Font(int size,int weight=FW_NORMAL,bool chinese=false){
    struct Fonts {
        std::map<std::tuple<int,int,int,bool>,HFONT> items;
        ~Fonts(){for(const auto& item:items)DeleteObject(item.second);}
    };
    static Fonts fonts;
    auto& font=fonts.items[{theme::Dpi(),size,weight,chinese}];
    if(!font)font=CreateFontW(-theme::Px(size),0,0,0,weight,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,chinese?L"Microsoft YaHei UI":L"Segoe UI");
    return font;
}
// GDI 的 Segoe UI 中文回退可能落到宋体；中文采用已安装的无衬线回退。
HFONT TextFont(const std::wstring& text,int size,int weight=FW_NORMAL){
    return Font(size,weight,std::any_of(text.begin(),text.end(),[](wchar_t c){return c>=0x2e80;}));
}
struct Copy {std::wstring primary,translation;};
Copy Split(const std::wstring& text){
    auto at=text.find(L'\n');
    if(at==std::wstring::npos)at=text.find(L" / ");
    if(at==std::wstring::npos)return {text,L""};
    return {text.substr(0,at),text.substr(at+(text[at]==L'\n'?1:3))};
}
Copy Text(const wchar_t* id){return Split(locale::Text(id));}
int Height(const std::wstring& text,int width,int size,int weight=FW_NORMAL){
    return text.empty()?0:static_cast<int>(theme::MeasureText(text,TextFont(text,size,weight),std::max(1,width)).cy);
}
int CopyHeight(const Copy& text,int width,int primary,int translation,int gap=4,int weight=FW_NORMAL){
    return Height(text.primary,width,primary,weight)+(text.translation.empty()?0:gap+Height(text.translation,width,translation));
}
void DrawText(HDC dc,const std::wstring& text,int x,int y,int width,int size,COLORREF color,int weight=FW_NORMAL){
    theme::Text(dc,text,Box(x,y,width,Height(text,width,size,weight)),TextFont(text,size,weight),color,DT_WORDBREAK|DT_NOPREFIX);
}
void DrawCopy(HDC dc,const Copy& text,int x,int y,int width,int primary,int translation,
              COLORREF color=Ink,COLORREF secondary=Muted,int gap=4,int weight=FW_NORMAL){
    DrawText(dc,text.primary,x,y,width,primary,color,weight);
    DrawText(dc,text.translation,x,y+Height(text.primary,width,primary,weight)+gap,width,translation,secondary);
}
void Rounded(HDC dc,RECT rect,COLORREF fill,COLORREF border,int radius){
    theme::Card(dc,rect,fill,border,radius,theme::Px(1));
}
struct Feature {int command;const wchar_t* title;const wchar_t* copy;};
const std::array<Feature,5> Features{{
    {IDM_OPEN_CRED_FOLDER,L"ui.home_credentials",L"ui.home_credentials_copy"},
    {IDM_PERMISSIONS,L"ui.home_permissions",L"ui.home_permissions_copy"},
    {IDM_GATEWAY,L"ui.home_relay",L"ui.home_relay_copy"},
    {IDM_GIT_HELPER,L"ui.home_git",L"ui.home_git_copy"},
    {kWorkspaceDevelopment,L"ui.home_development",L"ui.home_development_copy"}
}};
const std::array<const wchar_t*,4> Steps{{L"ui.home_step_folder",L"ui.home_step_credentials",L"ui.home_step_permissions",L"ui.home_step_relay"}};
// 由首页 HWND 的 WM_CREATE/WM_NCDESTROY 成对创建释放；running/pending 是宿主提供的显示快照。
struct WelcomeState {HWND tooltip=nullptr;std::wstring text;bool running=false,pending=false;};
struct Layout {
    int left=0,width=0,left_width=0,right=0,right_width=0,hero_y=130,intro_y=0,intro_height=0;
    int guide_y=0,guide_width=0,guide_height=64,steps_y=0,flow_width=0,card_height=0,development_y=0,development_height=0,footer_y=0,height=0;
    bool wide=false;
    std::array<int,5> row_y{},row_height{},title_height{},copy_height{},copy_width{};
};
// width/height 均为逻辑单位。先按真实字体测量最小内容高度，再分配视口余量，外层负责窄屏滚动。
Layout Measure(int width,int available_height=0){
    Layout c;
    c.wide=width>=960;c.left=c.wide?std::clamp(width/24,40,96):24;c.width=width-2*c.left;
    const int gap=c.wide?std::clamp(width/16,42,112):0;
    c.left_width=c.wide?(c.width-gap)*44/100:c.width;
    c.right=c.wide?c.left+c.left_width+gap:c.left;c.right_width=c.wide?c.width-c.left_width-gap:c.width;
    const auto headline=locale::Text(L"ui.home_headline");
    const auto split=headline.find(L'\n',headline.find(L'\n')+1);
    const Copy title{headline.substr(0,split),headline.substr(split+1)};
    c.intro_y=c.hero_y+CopyHeight(title,c.left_width,43,20,13,FW_SEMIBOLD)+18;
    c.intro_height=CopyHeight(Text(L"ui.home_intro"),c.left_width,14,12,7);
    c.guide_width=std::min(c.left_width,c.wide?std::clamp(c.left_width*3/4,340,480):340);
    c.guide_y=c.intro_y+c.intro_height+18;c.steps_y=c.guide_y+c.guide_height+20;
    c.flow_width=std::min(c.wide?680:560,c.left_width);
    const int card_width=(c.flow_width-3*27)/4;
    for(const auto* step:Steps)c.card_height=std::max(c.card_height,CopyHeight(Text(step),card_width-10,12,11,5,FW_SEMIBOLD)+44);
    c.development_y=c.steps_y+28+c.card_height+28;
    c.development_height=CopyHeight(Text(L"ui.home_step_development_copy"),c.flow_width-26,11,10,3)+72;
    int y=c.wide?201:c.development_y+c.development_height+100;
    for(size_t i=0;i<Features.size();++i){
        c.row_y[i]=y;c.copy_width[i]=c.right_width-69-(i==2?112:28);
        c.title_height[i]=CopyHeight(Text(Features[i].title),c.copy_width[i],18,12,4,FW_SEMIBOLD);
        c.copy_height[i]=CopyHeight(Text(Features[i].copy),c.copy_width[i],12,11,4);
        c.row_height[i]=std::max(112,c.title_height[i]+c.copy_height[i]+26);y+=c.row_height[i];
    }
    c.footer_y=std::max(y,c.development_y+c.development_height)+24;
    const int footer_width=c.wide?c.width-550:c.width;
    c.height=c.footer_y+CopyHeight(Text(L"ui.home_data"),footer_width,11,10,4)+(c.wide?40:110);
    // 仅分配视口已有的余量；窄屏仍由外层滚动，不能反过来抬高内容最小高度。
    const int extra=std::max(0,available_height-c.height);
    // 宽屏左列按余量的十分之一伸展，最多使用 240 逻辑像素；字形与窄屏最小高度不变。
    const int stretch=c.wide?std::min(24,extra/10):0;
    c.intro_y+=stretch;c.guide_y+=2*stretch;c.guide_height+=stretch;
    c.steps_y+=4*stretch;c.card_height+=2*stretch;
    c.development_y+=7*stretch;c.development_height+=3*stretch;
    const int row_extra=std::min(32,extra/5);
    for(size_t i=0;i<Features.size();++i){c.row_y[i]+=static_cast<int>(i)*row_extra;c.row_height[i]+=row_extra;}
    c.footer_y+=extra;c.height+=extra;
    return c;
}
Layout Measure(HWND hwnd){RECT r{};GetClientRect(hwnd,&r);return Measure(theme::Logical(r.right),theme::Logical(r.bottom));}
void LayoutWelcome(HWND hwnd){
    RECT area{};GetClientRect(hwnd,&area);if(area.right<=0||area.bottom<=0)return;
    const auto c=Measure(hwnd);
    theme::Move(GetDlgItem(hwnd,Intro),c.left,c.intro_y,c.left_width,c.intro_height);
    theme::Move(GetDlgItem(hwnd,kWorkspaceSetup),c.left,c.guide_y,c.guide_width,c.guide_height);
    const int card_width=(c.flow_width-81)/4;
    for(int i=0;i<4;++i)theme::Move(GetDlgItem(hwnd,StepFirst+i),c.left+i*(card_width+27),c.steps_y+28,card_width,c.card_height);
    for(size_t i=0;i<Features.size();++i){
        theme::Move(GetDlgItem(hwnd,Features[i].command),c.right,c.row_y[i],c.right_width,c.row_height[i]);
        if(i==2)theme::Move(GetDlgItem(hwnd,kProxyToggle),c.right+c.right_width-101,c.row_y[i]+(c.row_height[i]-32)/2,91,32);
    }
    SetWindowPos(GetDlgItem(hwnd,kProxyToggle),HWND_TOP,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
    const int actions_y=c.wide?c.footer_y+14:c.footer_y+CopyHeight(Text(L"ui.home_data"),c.width,11,10)+24;
    const int actions_x=c.wide?c.left+c.width-498:c.left;
    for(int i=0;i<3;++i)theme::Move(GetDlgItem(hwnd,History+i),actions_x+i*123,actions_y,115,38);
    theme::Move(GetDlgItem(hwnd,Exit),c.left+c.width-80,c.wide?actions_y:actions_y+42,80,34);
    // 全部控件定位后统一失效；父窗口裁剪子窗口，单独重画父背景无法刷新自绘按钮的旧像素。
    RedrawWindow(hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN|RDW_NOERASE);
}
void AccessibleStatus(HWND button,bool on,bool pending){
    auto* state=reinterpret_cast<WelcomeState*>(GetWindowLongPtrW(GetParent(button),GWLP_USERDATA));if(!state)return;
    const auto text=locale::Text(L"ui.open_credential_proxy_current_state")+(on?L"ON":L"OFF")+(pending?L" · "+locale::Text(L"ui.proxy_toggle_pending"):L"");
    if(state->text==text)return;state->text=text;
    TOOLINFOW tool{sizeof(tool)};tool.uFlags=TTF_IDISHWND|TTF_SUBCLASS;tool.hwnd=GetParent(button);tool.uId=reinterpret_cast<UINT_PTR>(button);tool.lpszText=state->text.data();
    if(!state->tooltip){state->tooltip=CreateWindowExW(WS_EX_TOPMOST,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_ALWAYSTIP,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,GetParent(button),nullptr,GetModuleHandleW(nullptr),nullptr);SendMessageW(state->tooltip,TTM_ADDTOOLW,0,reinterpret_cast<LPARAM>(&tool));}
    else SendMessageW(state->tooltip,TTM_UPDATETIPTEXTW,0,reinterpret_cast<LPARAM>(&tool));
    IAccPropServices* service=nullptr;
    if(SUCCEEDED(CoCreateInstance(CLSID_AccPropServices,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&service)))){service->SetHwndPropStr(button,OBJID_CLIENT,CHILDID_SELF,PROPID_ACC_NAME,state->text.c_str());service->Release();}
}
void Arrow(HDC dc,int x,int y,bool down=false,COLORREF color=Muted){
    const auto pen=CreatePen(PS_SOLID,theme::Px(1),color); const auto previous=SelectObject(dc,pen);
    const auto point=[&](int a,int b){return POINT{theme::Px(x+(down?b:a)),theme::Px(y+(down?a:b))};};
    const POINT points[]={point(0,0),point(10,0),point(6,-4),point(10,0),point(6,4)};
    Polyline(dc,points,5);SelectObject(dc,previous);DeleteObject(pen);
}
void FeatureIcon(HDC dc,int x,int y,int kind){
    Rounded(dc,Box(x,y,51,51),Soft,Soft,14);
    const auto pen=CreatePen(PS_SOLID,theme::Px(2),Green);
    const auto old_pen=SelectObject(dc,pen),old_brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
    const auto line=[&](int a,int b,int c,int d){MoveToEx(dc,theme::Px(x+a),theme::Px(y+b),nullptr);LineTo(dc,theme::Px(x+c),theme::Px(y+d));};
    const auto circle=[&](int a,int b,int radius){Ellipse(dc,theme::Px(x+a-radius),theme::Px(y+b-radius),theme::Px(x+a+radius),theme::Px(y+b+radius));};
    if(kind==0){
        const POINT points[]={{14,20},{14,16},{22,16},{25,20},{34,20},{34,34},{14,34},{14,20},{34,20}};
        POINT scaled[9]{};for(int i=0;i<9;++i)scaled[i]={theme::Px(x+points[i].x),theme::Px(y+points[i].y)};
        Polyline(dc,scaled,9);line(27,28,31,28);
    }else if(kind==1){
        const POINT points[]={{25,14},{34,18},{33,29},{30,34},{25,37},{20,34},{17,29},{16,18},{25,14}};
        POINT scaled[9]{};for(int i=0;i<9;++i)scaled[i]={theme::Px(x+points[i].x),theme::Px(y+points[i].y)};
        Polyline(dc,scaled,9);line(21,24,24,27);line(24,27,30,21);
    }else if(kind==2){circle(21,21,5);line(25,25,34,34);line(28,28,31,25);line(31,31,34,28);
    }else if(kind==3){line(18,20,18,32);line(18,28,27,25);line(27,25,31,20);circle(18,17,3);circle(18,35,3);circle(32,17,3);
    }else{
        const auto monitor=Box(x+14,y+15,23,16);RoundRect(dc,monitor.left,monitor.top,monitor.right,monitor.bottom,theme::Px(3),theme::Px(3));
        line(25,31,25,37);line(20,37,30,37);line(22,19,19,23);line(19,23,22,27);line(29,19,32,23);line(32,23,29,27);
    }
    SelectObject(dc,old_brush);SelectObject(dc,old_pen);DeleteObject(pen);
}
void PaintWelcome(HWND hwnd,HDC dc){
    RECT area{};GetClientRect(hwnd,&area);theme::Fill(dc,area,Background);const auto c=Measure(hwnd);
    DrawAppIcon(dc,Box(c.left,27,44,52));
    DrawText(dc,L"CredLedger",c.left+57,29,300,22,Ink,FW_SEMIBOLD);
    const auto brand=Text(L"ui.home_brand");
    DrawText(dc,brand.primary+L" / "+brand.translation,c.left+57,62,c.width-57,11,Muted);
    theme::Fill(dc,Box(c.left,105,c.width,1),Line);
    const auto headline=locale::Text(L"ui.home_headline");const auto split=headline.find(L'\n',headline.find(L'\n')+1);
    DrawCopy(dc,{headline.substr(0,split),headline.substr(split+1)},c.left,c.hero_y,c.left_width,43,20,Ink,Muted,13,FW_SEMIBOLD);
    const auto flow=Text(L"ui.home_steps");
    DrawText(dc,flow.primary,c.left,c.steps_y,c.left_width,12,Ink,FW_SEMIBOLD);
    const int heading_width=static_cast<int>(theme::MeasureText(flow.primary,TextFont(flow.primary,12,FW_SEMIBOLD)).cx);
    DrawText(dc,flow.translation,c.left+heading_width+9,c.steps_y+1,c.left_width-heading_width-9,11,Muted);
    const int flow_width=c.flow_width,card_width=(flow_width-81)/4;
    for(size_t i=0;i<Steps.size();++i){
        const int x=c.left+static_cast<int>(i)*(card_width+27),y=c.steps_y+28;
        if(i<3)Arrow(dc,x+card_width+8,y+c.card_height/2);
    }
    Arrow(dc,c.left+flow_width-47,c.development_y-20,true);
    Rounded(dc,Box(c.left,c.development_y,flow_width,c.development_height),Surface,Line,8);
    const int development_padding=(c.development_height-CopyHeight(Text(L"ui.home_step_development_copy"),flow_width-26,11,10,3)-72)/3;
    DrawText(dc,locale::Text(L"ui.home_step_optional"),c.left+13,c.development_y+10+development_padding,flow_width-26,10,Green);
    DrawText(dc,Text(L"ui.home_development").primary,c.left+13,c.development_y+28+development_padding,flow_width-26,12,Ink,FW_SEMIBOLD);
    DrawCopy(dc,Text(L"ui.home_step_development_copy"),c.left+13,c.development_y+48+development_padding,flow_width-26,11,10,Muted,Muted,3);
    DrawText(dc,L"VS Code · Codex / Claude / OpenCode",c.left+13,c.development_y+c.development_height-20,flow_width-26,11,Green);
    DrawCopy(dc,Text(L"ui.home_features"),c.right,c.row_y[0]-71,c.right_width,18,11,Ink,Muted,4,FW_SEMIBOLD);
    const int note_x=c.right+c.right_width-122;
    DrawCopy(dc,Text(L"ui.home_feature_note"),note_x,c.row_y[0]-68,122,11,11,Muted,Muted,4);
    theme::Fill(dc,Box(c.right,c.row_y[0],c.right_width,1),Line);
    theme::Fill(dc,Box(c.left,c.footer_y,c.width,1),Line);
    DrawCopy(dc,Text(L"ui.home_data"),c.left,c.footer_y+16,c.wide?c.width-550:c.width,11,10,Muted,Muted,4);
}
bool DrawWelcomeItem(const DRAWITEMSTRUCT* item){
    if(!item)return false;
    if(item->CtlType==ODT_STATIC){
        theme::Fill(item->hDC,item->rcItem,Background);
        const int width=theme::Logical(item->rcItem.right-item->rcItem.left);
        const bool intro=item->CtlID==Intro;
        DrawCopy(item->hDC,Split(controls::ReadText(item->hwndItem)),0,0,width,intro?14:12,intro?12:11,intro?Ink:Muted,Muted,intro?7:4);
        return true;
    }
    if(item->CtlType!=ODT_BUTTON)return false;
    const bool primary=item->CtlID==kWorkspaceSetup;
    const bool pressed=(item->itemState&ODS_SELECTED)!=0;
    const bool disabled=(item->itemState&ODS_DISABLED)!=0;
    const bool hover=!disabled&&GetPropW(item->hwndItem,L"CredHover");
    const bool focused=(item->itemState&ODS_FOCUS)&&!(item->itemState&ODS_NOFOCUSRECT);
    const COLORREF feedback=pressed?RGB(212,227,212):Soft;
    const int width=theme::Logical(item->rcItem.right),height=theme::Logical(item->rcItem.bottom);
    theme::Fill(item->hDC,item->rcItem,Background);
    if(primary)Rounded(item->hDC,item->rcItem,pressed?RGB(13,73,56):hover?RGB(29,128,97):Green,Green,9);
    else if(hover||pressed)Rounded(item->hDC,item->rcItem,feedback,feedback,5);
    const auto label=controls::ReadText(item->hwndItem);
    const auto feature=std::find_if(Features.begin(),Features.end(),[&](const auto& value){return value.command==static_cast<int>(item->CtlID);});
    if(feature!=Features.end()){
        const int index=static_cast<int>(feature-Features.begin()),copy_width=width-69-(index==2?112:28);
        const int title_height=CopyHeight(Text(feature->title),copy_width,18,12,4,FW_SEMIBOLD);
        const int copy_height=CopyHeight(Text(feature->copy),copy_width,12,11,4);
        const int y=std::max(10,(height-title_height-copy_height-8)/2);
        FeatureIcon(item->hDC,0,(height-51)/2,index);
        DrawCopy(item->hDC,Text(feature->title),69,y,copy_width,18,12,Ink,Muted,4,FW_SEMIBOLD);
        DrawCopy(item->hDC,Text(feature->copy),69,y+title_height+8,copy_width,12,11,Muted,Muted,4);
        if(index!=2)Arrow(item->hDC,width-24,height/2);
        theme::Fill(item->hDC,Box(0,height-1,width,1),Line);
    }else if(item->CtlID>=StepFirst&&item->CtlID<StepFirst+4){
        Rounded(item->hDC,item->rcItem,hover||pressed?feedback:Surface,hover||focused?Green:Line,8);
        const auto copy=Text(Steps[item->CtlID-StepFirst]);
        const int padding=std::max(0,(height-CopyHeight(copy,width-10,12,11,5,FW_SEMIBOLD)-44)/2);
        DrawText(item->hDC,L"0"+std::to_wstring(item->CtlID-StepFirst+1),8,10+padding,width-16,10,Green);
        DrawCopy(item->hDC,copy,5,31+padding,width-10,12,11,Ink,Muted,5,FW_SEMIBOLD);
    }else if(item->CtlID==kProxyToggle){
        const auto* state=reinterpret_cast<WelcomeState*>(GetWindowLongPtrW(GetParent(item->hwndItem),GWLP_USERDATA));
        Rounded(item->hDC,item->rcItem,disabled?Soft:hover||pressed?feedback:Surface,hover||focused?Green:Line,16);
        Rounded(item->hDC,Box(11,13,6,6),state&&state->running?Green:Muted,state&&state->running?Green:Muted,3);
        theme::Text(item->hDC,label,Box(23,0,width-27,height),TextFont(label,10),disabled?Muted:Green,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX);
    }else if(primary){
        const auto copy=Split(label);const int padding=(height-64)/2;
        DrawCopy(item->hDC,copy,56,(height-CopyHeight(copy,width-90,14,11,4,FW_SEMIBOLD))/2,width-90,14,11,RGB(255,255,255),RGB(213,232,223),4,FW_SEMIBOLD);
        const auto pen=CreatePen(PS_SOLID,theme::Px(2),RGB(255,255,255)); const auto previous=SelectObject(item->hDC,pen);
        POINT points[]={{28,22},{31,29},{38,32},{31,35},{28,42},{25,35},{18,32},{25,29},{28,22}};
        for(auto& point:points){point.x=theme::Px(point.x);point.y=theme::Px(point.y+padding);}Polyline(item->hDC,points,9);
        SelectObject(item->hDC,previous);DeleteObject(pen);Arrow(item->hDC,width-33,height/2,false,RGB(255,255,255));
    }else if(item->CtlID>=History&&item->CtlID<=Benefits){
        DrawCopy(item->hDC,Split(label),2,2,width-4,11,10,Green,Muted,4);
    }else if(item->CtlID==Exit){
        theme::Text(item->hDC,locale::Text(L"ui.home_exit"),item->rcItem,TextFont(label,11),Muted,DT_SINGLELINE|DT_VCENTER|DT_CENTER|DT_NOPREFIX);
    }else DrawCopy(item->hDC,Split(label),0,0,width,18,12,Ink,Muted,4,FW_SEMIBOLD);
    if(focused){
        RECT focus=item->rcItem;InflateRect(&focus,-theme::Px(3),-theme::Px(3));DrawFocusRect(item->hDC,&focus);
    }
    return true;
}
LRESULT CALLBACK WelcomeButtonProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR){
    if(msg==WM_SETCURSOR&&LOWORD(lp)==HTCLIENT&&IsWindowEnabled(hwnd)){SetCursor(LoadCursorW(nullptr,IDC_HAND));return TRUE;}
    // 胶囊为覆盖行按钮而置于最前，Z序与键盘阅读顺序不同；只修正这一对控件的相邻Tab路径。
    const int control=GetDlgCtrlID(hwnd);const bool reverse=(GetKeyState(VK_SHIFT)&0x8000)!=0;
    const bool paired_tab=(control==IDM_GATEWAY&&!reverse)||(control==kProxyToggle&&reverse);
    const auto target=paired_tab?GetDlgItem(GetParent(hwnd),control==IDM_GATEWAY?kProxyToggle:IDM_GATEWAY):nullptr;
    if(paired_tab&&IsWindowEnabled(target)&&IsWindowVisible(target)){
        if(msg==WM_GETDLGCODE&&wp==VK_TAB)return DefSubclassProc(hwnd,msg,wp,lp)|DLGC_WANTTAB;
        if(msg==WM_KEYDOWN&&wp==VK_TAB){SetFocus(target);return 0;}
    }
    if(msg==WM_KEYDOWN&&wp==VK_RETURN&&IsWindowEnabled(hwnd)){SendMessageW(hwnd,BM_CLICK,0,0);return 0;}
    if(msg==WM_NCDESTROY)RemoveWindowSubclass(hwnd,WelcomeButtonProc,id);
    return DefSubclassProc(hwnd,msg,wp,lp);
}
LRESULT CALLBACK WelcomeProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    theme::DpiScope dpi(hwnd,msg);
    switch(msg){
    case WM_CREATE:{
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(new WelcomeState));CreateAppActions(hwnd);
        controls::Button(hwnd,kWorkspaceDevelopment,locale::Text(L"ui.home_development"));
        for(const auto& feature:Features){const auto button=GetDlgItem(hwnd,feature.command);controls::SetText(button,locale::Text(feature.title)+L"\n"+locale::Text(feature.copy));SetWindowLongPtrW(button,GWL_STYLE,GetWindowLongPtrW(button,GWL_STYLE)|WS_CLIPSIBLINGS);}
        controls::Create(hwnd,L"STATIC",locale::Text(L"ui.home_intro"),Intro,WS_VISIBLE|SS_OWNERDRAW);
        for(const auto item:{std::pair<int,const wchar_t*>{kWorkspaceSetup,L"ui.setup_wizard"},{History,L"ui.home_history"},{Restore,L"ui.home_restore"},{Benefits,L"ui.home_benefits"},{Exit,L"ui.exit"},{kProxyToggle,L"ui.proxy_toggle_off"}})controls::Button(hwnd,item.first,locale::Text(item.second));
        for(int i=0;i<4;++i)controls::Button(hwnd,StepFirst+i,locale::Text(Steps[i])+L" · "+locale::Text(L"ui.setup_wizard"));
        for(auto child=GetWindow(hwnd,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))if(GetWindowLongPtrW(child,GWL_STYLE)&WS_TABSTOP)SetWindowSubclass(child,WelcomeButtonProc,701,0);
        // 每行保留一个原生按钮及完整双语可访问名称；中转启停为独立兄弟按钮。
        AccessibleStatus(GetDlgItem(hwnd,kProxyToggle),false,false);LayoutWelcome(hwnd);return 0;
    }
    // 只有运行事实改变才重写文本和失效按钮；pending 禁止重复点击，不把用户点击当作启停已经成功。
    case kWorkspaceRefresh:{
        auto* state=reinterpret_cast<WelcomeState*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));if(!state)return 0;
        const bool running=wp!=0,pending=lp!=0;if(state->running==running&&state->pending==pending)return 0;
        state->running=running;state->pending=pending;const auto toggle=GetDlgItem(hwnd,kProxyToggle);
        controls::SetText(toggle,locale::Text(pending?L"ui.proxy_toggle_pending":running?L"ui.proxy_toggle_on":L"ui.proxy_toggle_off"));EnableWindow(toggle,!pending);AccessibleStatus(toggle,running,pending);InvalidateRect(toggle,nullptr,FALSE);return 0;
    }
    case WM_SIZE:LayoutWelcome(hwnd);return 0;
    // 完整背景由 PaintWelcome 统一绘制；不另擦背景以减少拖动重绘闪烁，WM_PRINTCLIENT 复用同一绘制路径。
    case WM_ERASEBKGND:return 1;
    case WM_PAINT:{PAINTSTRUCT ps{};const auto dc=BeginPaint(hwnd,&ps);PaintWelcome(hwnd,dc);EndPaint(hwnd,&ps);return 0;}
    case WM_PRINTCLIENT:PaintWelcome(hwnd,reinterpret_cast<HDC>(wp));return 0;
    case WM_CTLCOLORSTATIC:{static const auto brush=CreateSolidBrush(Background);SetTextColor(reinterpret_cast<HDC>(wp),Muted);SetBkColor(reinterpret_cast<HDC>(wp),Background);return reinterpret_cast<LRESULT>(brush);}
    case WM_DRAWITEM:if(DrawWelcomeItem(reinterpret_cast<DRAWITEMSTRUCT*>(lp)))return TRUE;break;
    case WM_COMMAND:{
        const int id=LOWORD(wp);
        if(id>=StepFirst&&id<StepFirst+4){PostMessageW(GetParent(hwnd),WM_COMMAND,kWorkspaceSetup,0);return 0;}
        if(id>=History&&id<=Benefits){MessageBoxW(hwnd,locale::Text(id==History?L"ui.home_history_detail":id==Restore?L"ui.home_restore_detail":L"ui.home_benefits_detail").c_str(),locale::Text(id==History?L"ui.home_history":id==Restore?L"ui.home_restore":L"ui.home_benefits").c_str(),MB_OK|MB_ICONINFORMATION);return 0;}
        if(id==kProxyToggle){const auto* state=reinterpret_cast<WelcomeState*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));if(state&&!state->pending)PostMessageW(GetParent(hwnd),kProxyToggle,0,0);return 0;}
        if(id==Exit){PostMessageW(GetParent(hwnd),WM_COMMAND,IDM_EXIT,0);return 0;}
        if(id==kWorkspaceSetup||id==kWorkspaceQuickGuide||id==kWorkspaceDemo||id==kWorkspaceDevelopment){PostMessageW(GetParent(hwnd),WM_COMMAND,wp,0);return 0;}
        if(ForwardAppAction(hwnd,wp))return 0;break;
    }
    case WM_NCDESTROY:delete reinterpret_cast<WelcomeState*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);break;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
int WelcomeContentHeight(int width){return Measure(width).height;}
HWND CreateWelcomeView(HWND parent){
    static bool registered=false;if(!registered){WNDCLASSEXW wc{sizeof(wc)};wc.lpfnWndProc=WelcomeProc;wc.hInstance=GetModuleHandleW(nullptr);wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.lpszClassName=kWelcomeClass;if(!RegisterClassExW(&wc))return nullptr;registered=true;}
    return CreateWindowExW(WS_EX_CONTROLPARENT,kWelcomeClass,L"",WS_CHILD|WS_CLIPCHILDREN|WS_CLIPSIBLINGS,0,0,0,0,parent,nullptr,GetModuleHandleW(nullptr),nullptr);
}
}
