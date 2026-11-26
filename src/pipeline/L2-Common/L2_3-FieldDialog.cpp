// 所有普通字段复用的二级编辑器：契约生成控件 → 控件转换为完整草稿 → 必填校验 → 调用业务保存回调。
// 界面控制分组/遮罩/滚动，不替代 writer 的授权、锁与修订校验；失败保留窗口和草稿。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"

namespace cred::ui {
namespace {
using namespace dialog;

// 配置字段共用同一个编辑窗口、滚动与保存流程。

// 此状态由 ShowFieldDialog 栈持有，HWND 仅借用；JSON 快照和字段数组归状态所有。
// 控件向量按同一字段下标对齐，building/laying_out 用于阻止同步通知重入。
struct FieldDialogState {
    nlohmann::json result;
    std::vector<ContractField> fields;
    cred::FileContract layout;
    cred::FolderLoad source;
    nlohmann::json draft;
    std::vector<cred::FileFieldGroup> groups;
    std::vector<HWND> headers,add_buttons,remove_buttons;
    std::vector<HWND> copy_buttons,show_buttons,view_buttons,open_buttons,select_buttons;
    std::vector<bool> shown;
    std::map<std::string,bool> collapsed;
    int next_control=13000;
    FieldGenerator generate_callback;
    std::vector<HWND> labels;
    std::vector<HWND> edits;
    std::vector<HWND> paste;
    std::vector<int> row_top, row_height;
    std::vector<int> header_top,add_top;
    int layout_width=0,layout_height=0,label_width=0;
    HWND save = nullptr;
    HWND cancel = nullptr;
    HWND generate = nullptr;
    HWND add_field = nullptr;
    int generate_index = -1;
    int scroll = 0;
    int content_h = 0;
    EditorSave save_callback;
    nlohmann::json initial;
    bool confirm_dirty_close=false;
    bool prompt_on_close_even_clean=false;
    bool success = false;
    bool read_only=false;
    bool building=false;
    bool laying_out=false;
    bool settling_scrollbar=false;
    const FieldDialogGuide* guide=nullptr;
    size_t step=0;
    int field_top=0;
    bool guide_touched=false;
    HWND back=nullptr, step_title=nullptr, step_description=nullptr;
};

bool Operation(const FieldDialogState& state,const char* name){
    if(state.guide)return false;
    const auto operations=state.layout.ui.find("operations");
    if(operations==state.layout.ui.end())return true;
    return std::find(operations->begin(),operations->end(),name)!=operations->end();
}

void LayoutFieldDialog(HWND hwnd, FieldDialogState* state,bool measure=true);
void BuildFields(HWND hwnd,FieldDialogState* state);
constexpr UINT kRefreshTypeView=WM_APP+147;

void RefreshGroups(HWND hwnd,FieldDialogState* state){
    for(auto header:state->headers)if(header)DestroyWindow(header);
    state->headers.clear();
    if(state->guide){
        const auto& step=state->guide->steps[state->step];
        state->groups={{"step","",step.fields,false}};
        if(!step.advanced_fields.empty())
            state->groups.push_back({"advanced-"+std::to_string(state->step),"高级选项 / Advanced options",step.advanced_fields,true});
    }else{
        std::vector<std::string> keys;for(const auto& field:state->fields)keys.push_back(field.key);
        state->groups=cred::folder_field_groups(state->layout,keys,&state->draft);
    }
    for(const auto& group:state->groups){
        state->collapsed.try_emplace(group.id,group.collapsed);
        state->headers.push_back(group.label.empty()?nullptr:controls::Button(hwnd,state->next_control++,W(std::string(state->collapsed[group.id]?"▶ ":"▼ ")+group.label)));
    }
}

constexpr wchar_t kRecordClass[] = L"CredLedgerCredRecordDialog";
constexpr int kRecordSave = 12001;
constexpr int kRecordCancel = 12002;
constexpr int kRecordGenerate = 12003;
constexpr int kRecordEditBase = 12200;
constexpr int kRecordPasteBase = 12400;
constexpr int kRecordLabelBase = 12600;
bool ReadDraft(HWND hwnd,FieldDialogState* state,nlohmann::json& result,bool feedback=true);
bool StepContains(const FieldDialogStep& step,const std::string& key){
    return std::find(step.fields.begin(),step.fields.end(),key)!=step.fields.end()||
           std::find(step.advanced_fields.begin(),step.advanced_fields.end(),key)!=step.advanced_fields.end();
}
bool CanRemoveField(const FieldDialogState& state,const std::string& key){
    const auto protected_field=[&](const std::string& field_key){
        if(cred::is_required_field(state.layout,field_key)||cred::is_readonly_field(state.layout,field_key))return true;
        for(const auto& hidden:state.layout.hidden_fields)if(cred::field_or_child_matches(hidden,field_key))return true;
        for(const auto& field:state.fields)if(field.key==field_key&&(field.required||field.access=="read_only"))return true;
        return false;
    };
    if(protected_field(key))return false;
    if(state.layout.ui.contains("repeatable"))for(const auto& repeat:state.layout.ui["repeatable"]){
        const auto last=repeat["fields"].back().get<std::string>();if(!cred::field_matches(last+"-*",key))continue;
        for(const auto& base:repeat["fields"])if(protected_field(base.get<std::string>()+key.substr(last.size())))return false;
    }
    return true;
}

bool AddCustomField(HWND owner,FieldDialogState* state){
    nlohmann::json draft;if(!ReadDraft(owner,state,draft))return false;
    std::vector<ContractField> fields;
    for(const auto& item:std::vector<std::pair<std::string,const wchar_t*>>{{"key",L"ui.custom_field_key"},{"type",L"ui.custom_field_type"},{"value",L"ui.custom_field_value"}}){
        ContractField field;field.key=item.first;field.label={cred::wide_to_utf8(locale::Text(item.second)),""};field.type="string";field.access="editable";
        if(field.key=="type"){field.type="enum";field.options={"string","number","boolean","object","array","null"};}fields.push_back(std::move(field));
    }
    const nlohmann::json initial={{"key",""},{"type","string"},{"value",""}};nlohmann::json result,value;
    if(!ShowFieldDialog(owner,locale::Text(L"ui.add_custom_field"),std::move(fields),&initial,result,[&](const auto& candidate){
        const auto key=candidate.value("key",std::string());
        if(!cred::folder_custom_field_key_valid(state->layout,key))return std::string("invalid_or_declared_field_key");
        if(std::any_of(state->fields.begin(),state->fields.end(),[&](const auto& field){return field.key==key;})||draft.contains(key))return std::string("field_already_exists");
        if(!cred::folder_field_removable(state->layout,key))return std::string("protected_field");
        const auto type=candidate.value("type",std::string()),text=candidate.value("value",std::string());
        value=type=="string"?nlohmann::json(text):nlohmann::json::parse(text,nullptr,false);
        if(value.is_discarded()||(type=="number"&&!value.is_number())||(type=="boolean"&&!value.is_boolean())||(type=="object"&&!value.is_object())||(type=="array"&&!value.is_array())||(type=="null"&&!value.is_null()))return std::string("field_value_type_mismatch");
        return std::string();
    }))return false;
    const auto key=result["key"].get<std::string>();draft[key]=std::move(value);state->draft=std::move(draft);
    auto field=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),state->layout,{key}).front();field.type="existing";state->fields.push_back(std::move(field));
    if(!state->layout.ui.value("unlisted_group",std::string()).empty())state->collapsed[state->layout.ui["unlisted_group"].get<std::string>()]=false;
    BuildFields(owner,state);LayoutFieldDialog(owner,state);return true;
}

// 布局内使用像素：先测量逻辑字体尺寸再 Px 转换；scroll 与 row_top 均为像素，不可混用逻辑坐标。
// 显隐控件会同步触发尺寸通知，用重入标记和有限稳定化处理滚动条导致的客户区变化。
void LayoutFieldDialog(HWND hwnd, FieldDialogState* state,bool measure) {
    if (!state||state->laying_out) return;
    state->laying_out=true;
    RECT rc{};
    theme::ClientRect(hwnd, &rc);
    const int width = std::max(1, static_cast<int>(rc.right));
    const int height = std::max(1, static_cast<int>(rc.bottom));
    const int button_h = theme::Px(48);
    const int button_y = std::max(theme::Px(4), height - button_h - theme::Px(8));
    int description_h=0;
    if(state->step_description&&GetWindowTextLengthW(state->step_description)>0){
        const int measured=theme::MeasureText(state->step_description,std::max(1,theme::Logical(width)-44)).cy;
        description_h=std::clamp(theme::Px(measured+12),theme::Px(40),std::max(theme::Px(40),height/3));
    }
    const int field_top = state->guide ? theme::Px(54)+description_h : theme::Px(state->layout.ui.empty()?10:54);
    state->field_top=field_top;
    const int field_bottom = std::max(field_top + 1, button_y - theme::Px(46));
    const int view_h = field_bottom - field_top;
    auto& header_top=state->header_top;auto& add_top=state->add_top;
    if(measure||state->layout_width!=width||state->layout_height!=height){
    int natural_width=0;
    for(size_t i=0;i<state->labels.size();++i){
        if(state->guide){
            const auto& step=state->guide->steps[state->step];
            const auto& key=state->fields[i].key;
            if(!StepContains(step,key))continue;
        }
        natural_width=std::max(natural_width,static_cast<int>(theme::MeasureText(state->labels[i]).cx));
    }
    const int label_logical=std::max(1,std::min(natural_width,std::max(1,(theme::Logical(width)-40)/2)));
    state->label_width=theme::Px(label_logical);
    state->row_top.assign(state->fields.size(),-1);state->row_height.assign(state->fields.size(),theme::Px(44));
    state->content_h=theme::Px(12);
    header_top.assign(state->groups.size(),0);add_top.assign(state->add_buttons.size(),-1);
    for(size_t g=0;g<state->groups.size();++g){
      const auto& group=state->groups[g];header_top[g]=state->content_h-theme::Px(12);
      if(state->headers[g])state->content_h+=theme::Px(48);
      for(const auto& field:group.fields){const auto i=static_cast<size_t>(std::find_if(state->fields.begin(),state->fields.end(),[&](const auto& f){return f.key==field;})-state->fields.begin());
        state->row_top[i]=state->collapsed[group.id]?-1:state->content_h-theme::Px(12);
        state->row_height[i]=theme::Px(std::max(44,static_cast<int>(theme::MeasureText(state->labels[i],label_logical).cy)+4));
        if(!state->collapsed[group.id])state->content_h+=state->row_height[i]+theme::Px(14);
      }
      if(state->layout.ui.contains("repeatable"))for(size_t r=0;r<state->add_buttons.size();++r)if(state->layout.ui["repeatable"][r]["group"]==group.id&&!state->collapsed[group.id]){add_top[r]=state->content_h-theme::Px(12);state->content_h+=theme::Px(48);}
    }
    state->layout_width=width;state->layout_height=height;
    }
    const int label_w=state->label_width;
    const int max_scroll = std::max(0, state->content_h - view_h);
    if (state->scroll > max_scroll) state->scroll = max_scroll;
    if (state->scroll < 0) state->scroll = 0;
    const int edit_x = label_w + theme::Px(14);
    const int edit_w = std::max(theme::Px(80), width - edit_x - theme::Px(20));
    // 滚动只提交变化的矩形与可见性，避免每一行同步擦除、移动和刷新。
    controls::ChildLayout layout(hwnd);
    if(state->guide){
        layout.Place(state->step_title,theme::Px(14),theme::Px(6),width-theme::Px(28),theme::Px(42),true);
        layout.Place(state->step_description,theme::Px(14),theme::Px(48),width-theme::Px(28),description_h,description_h>0);
        layout.Place(state->back,theme::Px(10),button_y,theme::Px(108),button_h,state->step>0);
    }
    for (size_t i = 0; i < state->edits.size(); ++i) {
        const int y=field_top+state->row_top[i]-state->scroll;
        const bool has_generate =
            state->generate != nullptr &&
            static_cast<int>(i) == state->generate_index;
        std::vector<HWND> actions;for(auto action:{has_generate?state->generate:nullptr,state->paste[i],state->select_buttons[i],state->view_buttons[i],state->copy_buttons[i],state->show_buttons[i],state->remove_buttons[i],state->open_buttons[i]})if(action)actions.push_back(action);
        const int action_w=theme::Px(78),row_edit_w=std::max(theme::Px(40),edit_w-static_cast<int>(actions.size())*(action_w+theme::Px(6)));
        const int visible = state->row_top[i]>=0&&y >= field_top && y + theme::Px(40) <= field_bottom ? SW_SHOW : SW_HIDE;
        const int clip_top=std::max(0,field_top-y),clip_bottom=std::min(state->row_height[i],field_bottom-y);
        const bool label_visible=state->row_top[i]>=0&&clip_bottom>clip_top;
        for(size_t a=0;a<actions.size();++a)layout.Place(actions[a],edit_x+row_edit_w+theme::Px(6)+static_cast<int>(a)*(action_w+theme::Px(6)),y,action_w,theme::Px(40),visible==SW_SHOW);
        layout.Place(state->labels[i],theme::Px(10),y,label_w,state->row_height[i],label_visible);
        // 超长标签可滚动浏览，裁剪到字段视口，避免覆盖底部保存区。
        if(label_visible){
            const auto region=CreateRectRgn(0,clip_top,label_w,std::max(clip_top,clip_bottom)),previous=CreateRectRgn(0,0,0,0);
            if(region){
                if(previous&&GetWindowRgn(state->labels[i],previous)!=ERROR&&EqualRgn(previous,region))DeleteObject(region);
                else{if(!SetWindowRgn(state->labels[i],region,FALSE))DeleteObject(region);InvalidateRect(state->labels[i],nullptr,TRUE);const RECT area{theme::Px(10),y,theme::Px(10)+label_w,y+state->row_height[i]};layout.Damage(area);}
            }
            if(previous)DeleteObject(previous);
        }
        const bool combo=state->fields[i].type=="boolean"||state->fields[i].type=="enum";
        layout.Place(state->edits[i],edit_x,y,row_edit_w,theme::Px(combo?200:40),visible==SW_SHOW);
    }
    for(size_t g=0;g<state->headers.size();++g)if(state->headers[g]){
        const int y=field_top+header_top[g]-state->scroll;layout.Place(state->headers[g],theme::Px(10),y,width-theme::Px(30),theme::Px(36),y>=field_top&&y+theme::Px(36)<=field_bottom);
    }
    for(size_t r=0;r<state->add_buttons.size();++r){const int y=field_top+add_top[r]-state->scroll;layout.Place(state->add_buttons[r],edit_x,y,edit_w,theme::Px(36),add_top[r]>=0&&y>=field_top&&y+theme::Px(36)<=field_bottom);}
    layout.Place(GetDlgItem(hwnd,12004),theme::Px(10),button_y-theme::Px(42),width-theme::Px(20),theme::Px(36),true);
    if(!state->guide&&!state->layout.ui.empty())layout.Place(GetDlgItem(hwnd,12005),theme::Px(10),theme::Px(6),width-theme::Px(state->add_field?200:30),theme::Px(44),true);
    layout.Place(state->add_field,width-theme::Px(180),theme::Px(8),theme::Px(160),theme::Px(36),true);
    const int primary_w=state->guide?std::clamp(theme::Px(static_cast<int>(theme::MeasureText(state->save).cx)+24),theme::Px(108),std::max(theme::Px(108),width-theme::Px(238))):theme::Px(108);
    layout.Place(state->save,std::max(theme::Px(8),width-theme::Px(118)-primary_w),button_y,primary_w,button_h,!state->read_only);
    layout.Place(state->cancel,std::max(theme::Px(8),width-theme::Px(108)),button_y,theme::Px(100),button_h,true);
    layout.Apply();
    SCROLLINFO info{};
    info.cbSize = sizeof(info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMin = 0;
    info.nMax = std::max(0, state->content_h - 1);
    info.nPage = static_cast<UINT>(view_h);
    info.nPos = state->scroll;
    SetScrollInfo(hwnd, SB_VERT, &info, TRUE);
    state->laying_out=false;
    RECT settled{};theme::ClientRect(hwnd,&settled);
    if(!state->settling_scrollbar&&(settled.right!=rc.right||settled.bottom!=rc.bottom)){
        state->settling_scrollbar=true;LayoutFieldDialog(hwnd,state);state->settling_scrollbar=false;
    }
}

void ScrollFieldDialog(HWND hwnd, FieldDialogState* state, int position) {
    if (!state) return;
    SCROLLINFO info{sizeof(info), SIF_PAGE};
    GetScrollInfo(hwnd, SB_VERT, &info);
    const int view_h = std::max(1, static_cast<int>(info.nPage));
    const int max_scroll = std::max(0, state->content_h - view_h);
    const int next=std::min(std::max(0,position),max_scroll);
    if(next==state->scroll)return;
    state->scroll=next;
    // 字段文本、分组和窗口尺寸没有变化时复用测量结果。
    LayoutFieldDialog(hwnd,state,false);
}

LRESULT CALLBACK FieldTabProc(HWND control,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data) {
    cred::ui::theme::DpiScope dpi(control,msg);
    auto* state=reinterpret_cast<FieldDialogState*>(data);
    if(msg==WM_GETDLGCODE && lp && reinterpret_cast<MSG*>(lp)->wParam==VK_TAB)
        return DefSubclassProc(control,msg,wp,lp)|DLGC_WANTTAB;
    if(msg==WM_KEYDOWN&&wp==VK_TAB) {
        std::vector<std::pair<HWND,int>> order;
        const auto add_control=[&](HWND item){if(item&&IsWindowEnabled(item)){RECT rect{};GetWindowRect(item,&rect);MapWindowPoints(HWND_DESKTOP,GetParent(control),reinterpret_cast<POINT*>(&rect),2);order.push_back({item,state->scroll+rect.top-state->field_top});}};
        if(state->step_description&&IsWindowVisible(state->step_description))order.push_back({state->step_description,-1});
        for(size_t g=0;g<state->groups.size();++g){
          add_control(state->headers[g]);
          for(const auto& key:state->groups[g].fields){
            const auto i=static_cast<size_t>(std::find_if(state->fields.begin(),state->fields.end(),[&](const auto& field){return field.key==key;})-state->fields.begin());
            if(state->row_top[i]<0)continue;
            add_control(state->edits[i]);
            if(state->generate&&state->generate_index==static_cast<int>(i))add_control(state->generate);
            for(auto action:{state->paste[i],state->select_buttons[i],state->view_buttons[i],state->copy_buttons[i],state->show_buttons[i],state->remove_buttons[i],state->open_buttons[i]})add_control(action);
          }
          if(!state->collapsed[state->groups[g].id]&&state->layout.ui.contains("repeatable"))for(size_t r=0;r<state->add_buttons.size();++r)
            if(state->layout.ui["repeatable"][r]["group"]==state->groups[g].id)add_control(state->add_buttons[r]);
        }
        if(state->add_field)order.push_back({state->add_field,-1});
        if(state->back&&state->step>0)order.push_back({state->back,-1});
        if(!state->read_only)order.push_back({state->save,-1});
        order.push_back({state->cancel,-1});
        auto found=std::find_if(order.begin(),order.end(),[&](const auto& item){return item.first==control;});
        if(found!=order.end()) {
            const int delta=GetKeyState(VK_SHIFT)<0?-1:1;
            const auto index=(static_cast<int>(found-order.begin())+delta+static_cast<int>(order.size()))%static_cast<int>(order.size());
            const auto target=order[index];
            if(target.second>=0) {
                SCROLLINFO info{sizeof(info),SIF_PAGE};GetScrollInfo(GetParent(control),SB_VERT,&info);
                const int top=target.second;
                if(top<state->scroll||top+theme::Px(44)>state->scroll+static_cast<int>(info.nPage))
                    ScrollFieldDialog(GetParent(control),state,top);
            }
            SetFocus(target.first);
        }return 0;
    }
    if(msg==WM_NCDESTROY)RemoveWindowSubclass(control,FieldTabProc,id);
    return DefSubclassProc(control,msg,wp,lp);
}

// 先复制完整旧草稿，只覆盖成功转换且未跳过的字段，因此未展示的键与未改秘密占位值不会被误删。
bool ReadDraft(HWND hwnd,FieldDialogState* state,nlohmann::json& result,bool feedback){
    result=state->draft;
    for(size_t i=0;i<state->edits.size();++i){
        const auto& field=state->fields[i];
        if(state->guide){
            const auto& step=state->guide->steps[state->step];
            if(!StepContains(step,field.key))continue;
            const auto advanced_group="advanced-"+std::to_string(state->step);
            if(state->collapsed[advanced_group]&&std::find(step.advanced_fields.begin(),step.advanced_fields.end(),field.key)!=step.advanced_fields.end())continue;
            // 未选择留给该步的领域校验显示补资料指引，不把下拉框昵称或第一项当默认值。
            if(field.type=="enum"&&field.access!="read_only"&&SendMessageW(state->edits[i],CB_GETCURSEL,0,0)==CB_ERR){
                cred::erase_folder_field(result,field.key);
                continue;
            }
        }
        auto converted=ReadContractFieldValue(state->edits[i],field,state->draft);
        if(!converted.ok){if(feedback)WorkspaceFeedback(hwnd,12004,W(converted.error));return false;}
        if(!converted.skipped){
            if(!cred::folder_field_value(state->draft,field.key)&&controls::ReadText(state->edits[i]).empty())continue;
            cred::set_folder_field(result,field.key,std::move(converted.value));
        }
    }
    return true;
}

std::wstring StepError(const FieldDialogState& state,size_t index,const nlohmann::json& draft){
    const auto& step=state.guide->steps[index];
    if(step.validate){
        const auto error=step.validate(draft);
        if(!error.empty())return error;
    }
    for(const auto& field:state.fields){
        if(!field.required||!StepContains(step,field.key))continue;
        const auto value=cred::folder_field_value(draft,field.key);
        if(!value||value->is_null()||(value->is_string()&&value->get_ref<const std::string&>().find_first_not_of(" \t\r\n")==std::string::npos))
            return L"请填写或选择 / Required: "+field.label.Text();
    }
    return {};
}

void SetStepDescription(FieldDialogState& state,const nlohmann::json& draft){
    const auto& step=state.guide->steps[state.step];
    controls::SetText(state.step_description,step.description?step.description(draft):L"");
}

void ShowStep(HWND hwnd,FieldDialogState& state,size_t index){
    state.step=index;
    state.scroll=0;
    RefreshGroups(hwnd,&state);
    for(auto header:state.headers)if(header)SetWindowSubclass(header,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(&state));
    const auto& guide=*state.guide;
    controls::SetText(state.step_title,std::to_wstring(index+1)+L" / "+std::to_wstring(guide.steps.size())+L"   "+guide.steps[index].title);
    SetStepDescription(state,state.draft);
    const auto last=index+1==guide.steps.size();
    controls::SetText(state.save,last?(guide.save_label.empty()?locale::Text(L"ui.save"):guide.save_label):locale::Text(L"ui.onboarding_next"));
    WorkspaceFeedback(hwnd,12004,L"");
    LayoutFieldDialog(hwnd,&state);
    for(auto edit:state.edits)if(IsWindowVisible(edit)&&IsWindowEnabled(edit)){SetFocus(edit);return;}
    SetFocus(state.save);
}

bool ValidGuide(const FieldDialogGuide& guide,const std::vector<ContractField>& fields){
    if(guide.steps.empty())return false;
    std::set<std::string> available;
    for(const auto& field:fields)if(!available.insert(field.key).second)return false;
    for(const auto& step:guide.steps){
        std::set<std::string> listed;
        for(const auto* keys:{&step.fields,&step.advanced_fields}){
            for(const auto& key:*keys)if(!available.count(key)||!listed.insert(key).second)return false;
        }
    }
    return true;
}

// 重建前读取草稿由调用者负责；这里销毁旧子控件、重置平行数组并重新挂接键盘子类。
void BuildFields(HWND hwnd,FieldDialogState* state){
    state->building=true;
    for(const auto& controls:{state->labels,state->edits,state->paste,state->headers,state->add_buttons,state->remove_buttons,state->copy_buttons,state->show_buttons,state->view_buttons,state->open_buttons,state->select_buttons})for(auto control:controls)if(control)DestroyWindow(control);
    if(state->generate){DestroyWindow(state->generate);state->generate=nullptr;state->generate_index=-1;}
    state->headers.clear();RefreshGroups(hwnd,state);state->add_buttons.clear();
    const auto count=state->fields.size();state->labels.assign(count,nullptr);state->edits.assign(count,nullptr);state->paste.assign(count,nullptr);state->remove_buttons.assign(count,nullptr);
    state->copy_buttons.assign(count,nullptr);state->show_buttons.assign(count,nullptr);state->view_buttons.assign(count,nullptr);state->open_buttons.assign(count,nullptr);state->select_buttons.assign(count,nullptr);state->shown.assign(count,false);
    for(size_t i=0;i<count;++i){
        const auto& field=state->fields[i];const auto edit_id=state->layout.ui.empty()?kRecordEditBase+static_cast<int>(i):state->next_control++;
        const auto label_id=state->layout.ui.empty()?kRecordLabelBase+static_cast<int>(i):state->next_control++;
        CreateContractField(hwnd,field,{field.key,edit_id,label_id});state->labels[i]=GetDlgItem(hwnd,label_id);state->edits[i]=GetDlgItem(hwnd,edit_id);
        if(field.required)controls::SetText(state->labels[i],controls::ReadText(state->labels[i])+L" *");
        if(field.sensitive&&field.access!="read_only"){
            SendMessageW(state->edits[i],EM_SETLIMITTEXT,1024*512,0);state->paste[i]=controls::Button(hwnd,state->layout.ui.empty()?kRecordPasteBase+static_cast<int>(i):state->next_control++,locale::Text(L"ui.paste"));
        }
        if(state->generate_callback&&!field.generator.empty()&&field.access!="read_only"){
            state->generate_index=static_cast<int>(i);state->generate=controls::Button(hwnd,kRecordGenerate,locale::Text(L"ui.generate"));
        }
        if(Operation(*state,"remove")&&state->layout.ui.contains("repeatable")&&field.access!="read_only"&&!field.required&&!cred::is_required_field(state->layout,field.key))for(const auto& repeat:state->layout.ui["repeatable"]){
            const auto last=repeat["fields"].back().get<std::string>();
            if(cred::field_matches(last+"-*",field.key))state->remove_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.delete"));
        }
        if(!state->remove_buttons[i]&&field.access!="read_only"&&!field.required&&!cred::is_required_field(state->layout,field.key)&&Operation(*state,"remove")&&state->layout.ui.contains("removable_fields"))
            for(const auto& pattern:state->layout.ui["removable_fields"])if(cred::field_matches(pattern.get<std::string>(),field.key))state->remove_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.delete"));
        if(!state->remove_buttons[i]&&field.access!="read_only"&&!field.required&&Operation(*state,"remove")&&cred::folder_field_removable(state->layout,field.key))state->remove_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.delete"));
        if(state->remove_buttons[i]&&!CanRemoveField(*state,field.key)){DestroyWindow(state->remove_buttons[i]);state->remove_buttons[i]=nullptr;}
        if(Operation(*state,"copy"))state->copy_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.copy"));
        if(field.sensitive&&Operation(*state,"reveal"))state->show_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.show"));
        if(cred::folder_field_reference(state->layout,field.key)&&Operation(*state,"view"))state->view_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.view_reference"));
        if(field.access!="read_only"&&!field.sensitive&&cred::folder_field_reference(state->layout,field.key)&&Operation(*state,"view"))state->select_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.select_reference"));
        if(!state->guide&&field.access!="read_only"&&field.type!="boolean"&&state->layout.ui.contains("type_view")&&state->layout.ui["type_view"]["selector"]==field.key&&!state->select_buttons[i])state->select_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.choose_type"));
        if(cred::field_is_web_link(state->layout,field.key)&&Operation(*state,"open"))state->open_buttons[i]=controls::Button(hwnd,state->next_control++,locale::Text(L"ui.open_link"));
        SetContractFieldValue(state->edits[i],field,state->draft);
        if(field.access=="read_only")controls::SetText(state->edits[i],FileFieldValue(state->layout,state->draft,field.key,&state->source));
        if(state->view_buttons[i])EnableWindow(state->view_buttons[i],!FileFieldReferences(state->layout,state->draft,field.key,state->source).empty());
        if(state->open_buttons[i])EnableWindow(state->open_buttons[i],!cred::field_web_url(state->layout,state->draft,field.key).empty());
        for(auto control:{state->edits[i],state->paste[i],state->remove_buttons[i],state->copy_buttons[i],state->show_buttons[i],state->view_buttons[i],state->open_buttons[i],state->select_buttons[i]})if(control)SetWindowSubclass(control,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(state));
    }
    if(!state->guide&&!state->read_only&&state->layout.ui.contains("repeatable"))for(const auto& repeat:state->layout.ui["repeatable"])
        state->add_buttons.push_back(controls::Button(hwnd,state->next_control++,W("+ "+repeat["label"].get<std::string>())));
    for(const auto& controls:{state->headers,state->add_buttons})for(const auto control:controls)if(control)SetWindowSubclass(control,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(state));
    state->building=false;
}

LRESULT CALLBACK FieldProc(HWND hwnd, UINT msg, WPARAM wParam,
                            LPARAM lParam) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<FieldDialogState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case kRefreshTypeView: {
        if(!state||!state->layout.ui.contains("type_view"))return 0;
        nlohmann::json draft;if(!ReadDraft(hwnd,state,draft,false))return 0;
        const auto selector=state->layout.ui["type_view"]["selector"].get<std::string>();
        if(cred::field_raw(draft,selector)==cred::field_raw(state->draft,selector))return 0;
        // 类型仅重排呈现，完整草稿及未激活字段的控件保持不变。
        state->draft=std::move(draft);
        for(const auto& variant:state->layout.ui["type_view"]["variants"].items())for(const auto& group:variant.value()["groups"])state->collapsed.erase(group.get<std::string>());
        RefreshGroups(hwnd,state);
        for(auto header:state->headers)if(header)SetWindowSubclass(header,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(state));
        LayoutFieldDialog(hwnd,state);return 0;
    }
    case WM_CREATE: {
        auto* created = reinterpret_cast<FieldDialogState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        state = created;
        SetWindowLongPtrW(hwnd,GWL_STYLE,GetWindowLongPtrW(hwnd,GWL_STYLE)|WS_CLIPCHILDREN);
        BuildFields(hwnd,state);
        state->save = controls::Button(hwnd,kRecordSave,cred::ui::locale::Get(L"ui.save"),true);
        state->cancel = controls::Button(hwnd,kRecordCancel,cred::ui::locale::Get(L"ui.cancel"));
        std::vector<HWND> tab_controls=state->edits;
        for(auto paste:state->paste)if(paste)tab_controls.push_back(paste);
        if(state->generate)tab_controls.push_back(state->generate);
        tab_controls.push_back(state->save);tab_controls.push_back(state->cancel);
        for(auto control:tab_controls)SetWindowSubclass(control,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(state));
        controls::Label(hwnd,12004);
        if(state->guide){
            state->back=controls::Button(hwnd,12007,locale::Text(L"ui.back"));
            state->step_title=controls::Label(hwnd,12008);
            state->step_description=controls::Create(hwnd,L"EDIT",L"",12009,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_MULTILINE|ES_AUTOVSCROLL|WS_VSCROLL);
            for(auto control:{state->back,state->step_description})SetWindowSubclass(control,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(state));
            ShowStep(hwnd,*state,0);return 0;
        }
        if(!state->layout.ui.empty())controls::Label(hwnd,12005,locale::Text(state->read_only?L"ui.readonly_record_hint":L"ui.edit_draft_hint"));
        if(!state->read_only&&state->layout.ui.value("custom_fields",false)){
            state->add_field=controls::Button(hwnd,12006,locale::Text(L"ui.add_custom_field"));SetWindowSubclass(state->add_field,FieldTabProc,1,reinterpret_cast<DWORD_PTR>(state));
        }
        if(state->read_only){ShowWindow(state->save,SW_HIDE);SetText(state->cancel,locale::Text(L"ui.back"));}
        LayoutFieldDialog(hwnd, state);
        return 0;
    }
    case theme::DpiChanged:
        if(state&&wParam)state->scroll=MulDiv(state->scroll,static_cast<int>(lParam),static_cast<int>(wParam));
        return 0;
    case WM_SIZE:
        if (state) LayoutFieldDialog(hwnd, state);
        return 0;
    case WM_VSCROLL: {
        if (!state) break;
        SCROLLINFO info{};
        info.cbSize = sizeof(info);
        info.fMask = SIF_ALL;
        GetScrollInfo(hwnd, SB_VERT, &info);
        int position = info.nPos;
        const int page = std::max(1, static_cast<int>(info.nPage));
        switch (LOWORD(wParam)) {
        case SB_TOP: position = 0; break;
        case SB_BOTTOM: position = INT_MAX; break;
        case SB_LINEUP: position -= 28; break;
        case SB_LINEDOWN: position += 28; break;
        case SB_PAGEUP: position -= page; break;
        case SB_PAGEDOWN: position += page; break;
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK: position = info.nTrackPos; break;
        default: return 0;
        }
        ScrollFieldDialog(hwnd, state, position);
        return 0;
    }
    case WM_MOUSEWHEEL: {
        if (!state) break;
        const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        ScrollFieldDialog(hwnd, state,
                           state->scroll - (delta / WHEEL_DELTA) * 84);
        return 0;
    }
    case WM_COMMAND:
        if (!state) break;
        if(state->guide&&!state->building){
            if(LOWORD(wParam)==12007&&state->step>0){
                nlohmann::json draft;
                if(ReadDraft(hwnd,state,draft,false))state->draft=std::move(draft);
                ShowStep(hwnd,*state,state->step-1);return 0;
            }
            if((HIWORD(wParam)==EN_CHANGE||HIWORD(wParam)==CBN_SELCHANGE)&&
               std::find(state->edits.begin(),state->edits.end(),reinterpret_cast<HWND>(lParam))!=state->edits.end()){
                state->guide_touched=true;
                nlohmann::json candidate;
                if(ReadDraft(hwnd,state,candidate,false)){
                    SetStepDescription(*state,candidate);
                    LayoutFieldDialog(hwnd,state);
                }
                return 0;
            }
        }
        if(!state->guide&&(HIWORD(wParam)==EN_KILLFOCUS||HIWORD(wParam)==CBN_SELCHANGE)&&!state->building&&state->layout.ui.contains("type_view")){
            const auto selector=state->layout.ui["type_view"]["selector"].get<std::string>();
            for(size_t i=0;i<state->edits.size();++i)if(reinterpret_cast<HWND>(lParam)==state->edits[i]&&state->fields[i].key==selector)PostMessageW(hwnd,kRefreshTypeView,0,0);
        }
        if(state->add_field&&reinterpret_cast<HWND>(lParam)==state->add_field){AddCustomField(hwnd,state);return 0;}
        if(HIWORD(wParam)==EN_CHANGE&&!state->building)for(size_t i=0;i<state->edits.size();++i)if(reinterpret_cast<HWND>(lParam)==state->edits[i]&&state->fields[i].access!="read_only"){
            nlohmann::json draft;if(!ReadDraft(hwnd,state,draft,false))return 0;state->building=true;
            for(size_t r=0;r<state->fields.size();++r){
                if(state->fields[r].access=="read_only")controls::SetText(state->edits[r],FileFieldValue(state->layout,draft,state->fields[r].key,&state->source));
                if(state->view_buttons[r])EnableWindow(state->view_buttons[r],!FileFieldReferences(state->layout,draft,state->fields[r].key,state->source).empty());
                if(state->open_buttons[r])EnableWindow(state->open_buttons[r],!cred::field_web_url(state->layout,draft,state->fields[r].key).empty());
            }state->building=false;return 0;
        }
        for(size_t i=0;i<state->edits.size();++i){
            const auto clicked=reinterpret_cast<HWND>(lParam);const auto& field=state->fields[i];
            if(clicked&&clicked==state->select_buttons[i]){
                if(state->layout.ui.contains("type_view")&&state->layout.ui["type_view"]["selector"]==field.key){
                    const auto menu=CreatePopupMenu();std::vector<std::string> values;
                    for(const auto& variant:state->layout.ui["type_view"]["variants"].items()){
                        values.push_back(variant.key());AppendMenuW(menu,MF_STRING,values.size(),W(variant.value()["label"].get<std::string>()).c_str());
                    }
                    RECT area{};GetWindowRect(clicked,&area);const auto choice=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY,area.left,area.bottom,0,hwnd,nullptr);DestroyMenu(menu);
                    if(choice&&choice<=values.size()){controls::SetText(state->edits[i],W(values[choice-1]));SendMessageW(hwnd,kRefreshTypeView,0,0);}return 0;
                }
                nlohmann::json draft;if(!ReadDraft(hwnd,state,draft))return 0;const auto reference=cred::folder_field_reference(state->layout,field.key);std::vector<FileReferenceTarget> targets;
                if(reference)for(const auto& file:state->source.files)if(file.contract.identity==reference->value("identity",std::string()))for(const auto& row:file.current_rows)if(!row.deleted){
                    auto candidate=draft;cred::set_folder_field(candidate,field.key,cred::field_raw(row.obj,"id"));
                    for(auto target:FileFieldReferences(state->layout,candidate,field.key,state->source))if(std::none_of(targets.begin(),targets.end(),[&](const auto& existing){return existing.file==target.file&&existing.id==target.id;}))targets.push_back(std::move(target));
                }
                FileReferenceTarget selected;if(ChooseFileReference(hwnd,clicked,targets,selected))controls::SetText(state->edits[i],W(selected.id));return 0;
            }
            if(clicked&&clicked==state->open_buttons[i]){nlohmann::json draft;if(ReadDraft(hwnd,state,draft))OpenFileField(hwnd,state->layout,draft,field.key);return 0;}
            if(clicked&&clicked==state->copy_buttons[i]){
                nlohmann::json draft;if(ReadDraft(hwnd,state,draft))CopyFileField(hwnd,draft,field.label.Text(),FileFieldCopyValue(state->layout,draft,field.key,&state->source),field.sensitive);return 0;
            }
            if(clicked&&clicked==state->show_buttons[i]){
                auto value=controls::ReadText(state->edits[i]);if(value==L"••••••")value=W(cred::field_raw(state->draft,field.key));
                state->shown[i]=!state->shown[i];SetText(state->edits[i],value);SendMessageW(state->edits[i],EM_SETPASSWORDCHAR,state->shown[i]?0:0x2022,0);InvalidateRect(state->edits[i],nullptr,FALSE);
                SetText(state->show_buttons[i],locale::Text(state->shown[i]?L"ui.hide":L"ui.show"));if(state->shown[i])AuditFileReveal(state->draft,"gui-show","ok");return 0;
            }
            if(clicked&&clicked==state->view_buttons[i]){
                nlohmann::json draft;if(!ReadDraft(hwnd,state,draft))return 0;FileReferenceTarget selected;
                if(ChooseFileReference(hwnd,clicked,FileFieldReferences(state->layout,draft,field.key,state->source),selected)){
                    const auto file=cred::find_folder_file(state->source,selected.file);const auto row=file?cred::find_current_row(file,selected.id):nullptr;
                    if(row){auto layout=file->contract;layout.read_only_collection=true;
                        if(!layout.ui.contains("operations"))layout.ui["operations"]={"copy","reveal","view"};
                        nlohmann::json ignored;
                        auto fields=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),layout,cred::derive_edit_fields(*file,row));
                        for(auto& value:fields)value.type="existing";
                        ShowFieldDialog(hwnd,locale::Text(L"ui.view_reference")+L" · "+selected.label,std::move(fields),&row->obj,ignored,{}, {},&layout,&state->source);
                    }
                }return 0;
            }
        }
        for(size_t i=0;i<state->paste.size();++i)if(state->paste[i]&&reinterpret_cast<HWND>(lParam)==state->paste[i]){controls::PasteSecretFromClipboard(hwnd,state->edits[i]);return 0;}
        for(size_t g=0;g<state->headers.size();++g)if(state->headers[g]&&reinterpret_cast<HWND>(lParam)==state->headers[g]){
            if(state->guide&&!state->collapsed[state->groups[g].id]){
                nlohmann::json draft;if(!ReadDraft(hwnd,state,draft))return 0;state->draft=std::move(draft);
            }
            const auto& group=state->groups[g];state->collapsed[group.id]=!state->collapsed[group.id];SetText(state->headers[g],W(std::string(state->collapsed[group.id]?"▶ ":"▼ ")+group.label));LayoutFieldDialog(hwnd,state);return 0;
        }
        if(state->layout.ui.contains("repeatable")){
            for(size_t r=0;r<state->add_buttons.size();++r)if(reinterpret_cast<HWND>(lParam)==state->add_buttons[r]){
                nlohmann::json draft;if(!ReadDraft(hwnd,state,draft))return 0;state->draft=std::move(draft);
                const auto& repeat=state->layout.ui["repeatable"][r];int number=1;
                const auto occupied=[&](int n){for(const auto& base:repeat["fields"])for(const auto& field:state->fields)if(field.key==base.get<std::string>()+"-"+std::to_string(n))return true;return false;};
                while(occupied(number))++number;
                for(const auto& base:repeat["fields"]){const auto key=base.get<std::string>()+"-"+std::to_string(number);auto field=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),state->layout,{key}).front();field.type="existing";state->fields.push_back(std::move(field));}
                BuildFields(hwnd,state);LayoutFieldDialog(hwnd,state);return 0;
            }
        }
            for(size_t i=0;i<state->remove_buttons.size();++i)if(state->remove_buttons[i]&&reinterpret_cast<HWND>(lParam)==state->remove_buttons[i]){
                nlohmann::json draft;if(!ReadDraft(hwnd,state,draft))return 0;
                const auto key=state->fields[i].key;
                if(state->layout.ui.contains("repeatable"))for(const auto& repeat:state->layout.ui["repeatable"]){const auto last=repeat["fields"].back().get<std::string>();if(!cred::field_matches(last+"-*",key))continue;
                    const auto suffix=key.substr(last.size());
                    for(const auto& base:repeat["fields"])if(!CanRemoveField(*state,base.get<std::string>()+suffix))return 0;
                    for(const auto& base:repeat["fields"]){const auto remove=base.get<std::string>()+suffix;cred::erase_folder_field(draft,remove);state->fields.erase(std::remove_if(state->fields.begin(),state->fields.end(),[&](const auto& field){return field.key==remove;}),state->fields.end());}break;
                }
                cred::erase_folder_field(draft,key);state->fields.erase(std::remove_if(state->fields.begin(),state->fields.end(),[&](const auto& field){return field.key==key;}),state->fields.end());
                state->draft=std::move(draft);BuildFields(hwnd,state);LayoutFieldDialog(hwnd,state);return 0;
            }
        if (LOWORD(wParam) == IDOK) {
            SendMessageW(hwnd, WM_COMMAND, kRecordSave, 0);
            return 0;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            if(state->confirm_dirty_close)SendMessageW(hwnd,WM_CLOSE,0,0);
            else DestroyWindow(hwnd);
            return 0;
        }
        if (LOWORD(wParam) == kRecordGenerate) {
            if (state->generate_index < 0 ||
                static_cast<size_t>(state->generate_index) >=
                    state->edits.size()) {
                return 0;
            }
            std::string key;
            std::string error;
            if (!state->generate_callback(state->fields[state->generate_index].generator, key, error)) {
                MessageBoxW(hwnd, W(error).c_str(),
                            cred::ui::locale::Get(L"ui.generate_failed"),
                            MB_OK | MB_ICONWARNING);
                return 0;
            }
            SetText(state->edits[state->generate_index], W(key));
            if (!key.empty()) SecureZeroMemory(key.data(), key.size());
            SetFocus(state->edits[state->generate_index]);
            return 0;
        }
        // 保存回调返回空串才视为成功；有错误只更新反馈，不关闭窗口，也不把候选 JSON 当作已落盘。
        if (LOWORD(wParam) == kRecordSave) {
            if(state->read_only){DestroyWindow(hwnd);return 0;}
            nlohmann::json result;if(!ReadDraft(hwnd,state,result))return 0;
            if(state->guide){
                state->draft=result;
                const bool last=state->step+1==state->guide->steps.size();
                for(size_t step=last?0:state->step;step<=state->step;++step){
                    const auto error=StepError(*state,step,result);
                    if(!error.empty()){
                        if(step!=state->step)ShowStep(hwnd,*state,step);
                        WorkspaceFeedback(hwnd,12004,error);return 0;
                    }
                }
                if(!last){ShowStep(hwnd,*state,state->step+1);return 0;}
            }
            std::string error;if(!cred::validate_required_fields(state->layout,result,error)){WorkspaceFeedback(hwnd,12004,W(error));return 0;}
            if(state->save_callback){const auto error=state->save_callback(result);if(!error.empty()){WorkspaceFeedback(hwnd,12004,W(error));return 0;}}
            state->result = std::move(result);
            state->success = true;
            DestroyWindow(hwnd);
            return 0;
        }
        if (LOWORD(wParam) == kRecordCancel) {
            SendMessageW(hwnd,WM_CLOSE,0,0);
            return 0;
        }
        break;
    case WM_CLOSE:
        if(state&&state->confirm_dirty_close){
            nlohmann::json candidate;const bool readable=ReadDraft(hwnd,state,candidate,false);
            if(state->prompt_on_close_even_clean||(readable?candidate!=state->initial:(!state->guide||state->guide_touched))){
                if(state->guide&&state->step+1<state->guide->steps.size()){
                    if(MessageBoxW(hwnd,L"放弃未保存的更改？\r\nDiscard unsaved changes?",L"CredLedger",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES)return 0;
                    DestroyWindow(hwnd);return 0;
                }
                const auto answer=MessageBoxW(hwnd,L"保存更改？\r\nSave changes?\r\n\r\n是 / Yes：保存    否 / No：放弃    取消 / Cancel：继续编辑",
                    L"CredLedger",MB_YESNOCANCEL|MB_ICONQUESTION|MB_DEFBUTTON3);
                if(answer==IDCANCEL)return 0;
                if(answer==IDYES){SendMessageW(hwnd,WM_COMMAND,kRecordSave,0);return 0;}
            }
        }
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (state) SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

}  // namespace

using dialog::W;

// current/layout/source 复制到本地状态；模态消息循环结束后才取结果，回调捕获的调用栈也必须活到此时。
bool ShowFieldDialog(HWND owner,const std::wstring& title,std::vector<ContractField> fields,
    const nlohmann::json* current,nlohmann::json& result,const EditorSave& save,const FieldGenerator& generate,const cred::FileContract* layout,const cred::FolderLoad* source,bool confirm_dirty_close,bool prompt_on_close_even_clean,const FieldDialogGuide* guide){
    if(guide&&(!ValidGuide(*guide,fields)||(layout&&layout->read_only_collection)))return false;
    FieldDialogState state;state.save_callback=save;
    state.guide=guide;
    state.confirm_dirty_close=confirm_dirty_close||guide;
    state.prompt_on_close_even_clean=prompt_on_close_even_clean;
    state.fields=std::move(fields);
    state.generate_callback=generate;
    state.draft=current?*current:nlohmann::json::object();state.initial=state.draft;if(layout)state.layout=*layout;
    if(source)state.source=*source;state.read_only=state.layout.read_only_collection;
    if(state.read_only)for(auto& field:state.fields)field.access="read_only";
    const int count = static_cast<int>(state.fields.size());
    const int width = theme::Px(state.layout.ui.empty()?720:980);
    const int desired = theme::Px(guide?600:110 + count * 58);
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    const int height = std::min(static_cast<int>(work.bottom - work.top), std::min(theme::Px(760), std::max(theme::Px(320), desired)));
    RECT rc{};
    GetWindowRect(owner, &rc);
    const int x = rc.left + (rc.right - rc.left - width) / 2;
    const int y = rc.top + (rc.bottom - rc.top - height) / 2;
    if (!RunModal(owner, kRecordClass, FieldProc, title, &state, cred::ui::ModalOptions{{width, height, x, y}, true, WS_VSCROLL, 0, state.confirm_dirty_close ? ModalDraftOwner::Dialog : ModalDraftOwner::Host, state.confirm_dirty_close ? 0 : 12001, 12002})) {
        return false;
    }
    result = state.result;
    return state.success;
}

}  // namespace cred::ui
