// P2 事件/异步/窗口层回归：发布通知只合并失效，后台邮箱取消不回传旧数据，换页与撤销保留正确快照。
// promise 明确控制线程交错，临时文件只用虚构副本；Drain 仅用于测试收尾，不说明普通 UI 关页可以阻塞等待。
#include "pipeline/L2-Common/L2_3-UiLayers.h"
#include "pipeline/L2-Common/L2_3-UiReadTask.h"
#include "UiTestWait.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L1-Core/L1-Events.h"
#include <future>
#include <iostream>

namespace {
void Check(bool value,const char* message) {
    if(!value) {std::cerr<<message<<'\n';std::exit(1);}
}
// 后台 Publish 不执行 UI 回调，UI Dispatch 再分派；同时覆盖异常订阅者、退订和自退订，不用 Sleep 猜事件顺序。
void TestChanges() {
    cred::ChangeBus bus;
    int folders=0,audits=0,cancelled=0;
    auto good=bus.Subscribe([&](auto kind){if(kind==cred::ChangeKind::Folder)++folders;else ++audits;});
    auto throwing=bus.Subscribe([](auto){throw 7;});
    auto removed=bus.Subscribe([&](auto){++cancelled;});removed.reset();
    std::thread writer([&]{for(int i=0;i<10000;++i) bus.Publish(cred::ChangeKind::Folder);});writer.join();
    Check(folders==0,"Writer must never run UI subscribers inline");
    bus.Dispatch();Check(folders==1&&cancelled==0,"Burst invalidation must coalesce and unsubscribe must work");
    bus.Publish(cred::ChangeKind::Audit);bus.Dispatch();
    Check(audits==1,"Subscriber exception must not stop other listeners");
    cred::ChangeBus::Subscription self;
    int self_calls=0;
    self=bus.Subscribe([&](auto){++self_calls;self.reset();bus.Publish(cred::ChangeKind::Audit);});
    bus.Publish(cred::ChangeKind::Folder);bus.Dispatch();bus.Dispatch();
    Check(self_calls==1,"A listener may unsubscribe itself during dispatch");
}
// 用 promise 闸门保持 worker 未完成，先验证 Busy/取消/并发上限，再释放闸门；异常原文哨兵不得到达 UI。
void TestReads() {
    cred::ui::ReadTask<int> task;
    std::promise<void> gate;auto ready=gate.get_future().share();
    Check(task.Start([ready]{ready.wait();return cred::Ok(42);}),"Read worker must start");
    Check(!task.Start([]{return cred::Ok(99);}),"Busy slot must reject duplicate workers");
    task.Cancel();
    Check(task.Busy()&&!task.Start([]{return cred::Ok(99);}),"Cancelled running work must still bound worker count");
    gate.set_value();
    WaitUi([&]{Check(!task.Take(),"Cancelled result must never reach the UI");return !task.Busy();},"Cancelled read failed to finish");
    Check(task.Start([]()->cred::Result<int>{throw std::runtime_error("SYNTHETIC-SECRET");}),"Exception read must start");
    std::optional<cred::Result<int>> result;
    WaitUi([&]{result=task.Take();return result.has_value();},"Exception read timed out");
    Check(!*result&&result->error().code=="background_failed"&&result->error().message.find("SECRET")==std::string::npos,
        "Worker exceptions must use a fixed safe error");
    std::promise<void> late;auto late_ready=late.get_future().share();
    {
        cred::ui::ReadTask<int> abandoned;
        Check(abandoned.Start([late_ready]{late_ready.wait();return cred::Ok(1);}),"Abandoned read must start");
    }
    late.set_value();cred::ui::ReadWorkers::Instance().Drain();
    std::promise<void> cap_gate;auto cap_ready=cap_gate.get_future().share();
    std::vector<std::unique_ptr<cred::ui::ReadTask<int>>> slots;
    for(int i=0;i<4;++i) {
        auto slot=std::make_unique<cred::ui::ReadTask<int>>();
        Check(slot->Start([cap_ready]{cap_ready.wait();return cred::Ok(1);}),"Bounded worker should start");
        slots.push_back(std::move(slot));
    }
    cred::ui::ReadTask<int> overflow;
    Check(!overflow.Start([]{return cred::Ok(1);}),"Process-wide read concurrency must remain bounded");
    slots.clear();
    Check(!overflow.Start([]{return cred::Ok(1);}),"Destroying a view must not release the running worker budget early");
    cap_gate.set_value();cred::ui::ReadWorkers::Instance().Drain();
}
int undo_choice=IDCANCEL;
HHOOK undo_hook=nullptr;
LRESULT CALLBACK ConfirmUndo(int code,WPARAM wp,LPARAM lp) {
    if(code==HCBT_ACTIVATE) {
        wchar_t title[128]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,128);
        if(std::wstring(title).find(L"撤销元数据")!=std::wstring::npos)
            PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,undo_choice,0);
    }
    return CallNextHookEx(undo_hook,code,wp,lp);
}
// 仅在当前线程安装 CBT hook 自动回答合成确认框；SendMessage 返回后立刻卸载，避免影响后续窗口。
void UndoUi(HWND view,int choice) {
    undo_choice=choice;undo_hook=SetWindowsHookExW(WH_CBT,ConfirmUndo,nullptr,GetCurrentThreadId());
    Check(undo_hook!=nullptr,"Undo confirmation hook failed");
    SendMessageW(view,WM_COMMAND,cred::ui::kFolderUndo,0);
    UnhookWindowsHookEx(undo_hook);undo_hook=nullptr;
}
}

// 宿主拥有页面 HWND，临时目录复制 fixture 后才写修订；通过 WaitUi 等真实重载，不直接篡改 view 的快照让断言通过。
void TestP2Ui(HWND owner,const cred::FolderLoad& fixture) {
    using namespace cred::ui;
    TestChanges();TestReads();
    HWND host=CreateWindowExW(0,L"STATIC",L"Synthetic layers",WS_OVERLAPPEDWINDOW,
        0,0,1000,800,owner,nullptr,GetModuleHandleW(nullptr),nullptr);
    Check(host!=nullptr,"Layer host missing");
    PageLayer page;
    HWND first=CreateWindowExW(0,L"STATIC",L"first",WS_CHILD,0,0,1,1,host,nullptr,nullptr,nullptr);
    Check(page.Replace(first)&&!page.Replace(nullptr)&&IsWindow(first),"Failed replacement must retain the current page");
    HWND second=CreateWindowExW(0,L"STATIC",L"second",WS_CHILD,0,0,1,1,host,nullptr,nullptr,nullptr);
    Check(page.Replace(second)&&!IsWindow(first)&&page.Window()==second,"Page replacement must release the old child");
    const auto depth=ToolLayer::Depth();
    {
        ToolLayer outer(host);outer.Attach(CreateWindowExW(0,L"STATIC",L"tool",WS_POPUP,0,0,1,1,host,nullptr,nullptr,nullptr));
        Check(!IsWindowEnabled(host)&&ToolLayer::Depth()==depth+1,"Tool must register and disable its owner");
        {ToolLayer nested(host);}
        Check(!IsWindowEnabled(host),"Nested tool must preserve an already disabled owner");
    }
    Check(IsWindowEnabled(host)&&ToolLayer::Depth()==depth,"Tool destruction must restore owner and stack");

    const auto root=std::filesystem::temp_directory_path()/("cred-p2-ui-"+std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(root);
    std::filesystem::copy(fixture.folder,root,std::filesystem::copy_options::recursive|std::filesystem::copy_options::overwrite_existing);
    auto load=cred::CredFolderRepository(root).Load();Check(static_cast<bool>(load),"Synthetic folder failed to load");
    HWND view=CreateFolderView(host,*load);Check(page.Replace(view),"Folder layer failed");page.Layout(host);
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    Check(state!=nullptr,"Folder state missing");
    auto& file=state->load.files.front();Check(!file.current_rows.empty(),"Synthetic row missing");
    const auto current=file.current_rows.front();auto updated=current.obj;updated["p2_note"]="synthetic update";
    std::string error;
    Check(cred::append_update(root,file.contract,current,updated,error),"Synthetic write failed");
    const auto revision=[&]{for(const auto& row:state->load.files.front().current_rows)if(row.key==current.key)return row.rev;return -1;};
    WaitUi([&]{return !state->reload.Busy()&&revision()==current.rev+1;},
        "Writer invalidation must refresh the real folder view");
    auto editable=state->load.files.front();
    auto selected=std::find_if(editable.current_rows.begin(),editable.current_rows.end(),[&](const auto& row){return row.key==current.key;});
    Check(selected!=editable.current_rows.end(),"Undo target missing");
    auto metadata=selected->obj;metadata["note"]="synthetic command note";
    Check(static_cast<bool>(state->commands.Edit(root,editable.contract,*selected,metadata)),"UI undo command setup failed");
    // Cancellation must leave both storage and the command history intact.
    UndoUi(view,IDCANCEL);
    Check(state->commands.Count()==1,"Cancelled undo must retain its command");
    auto disk=cred::CredFolderRepository(root).Load();
    Check(disk&&disk->files.front().all_rows.size()==editable.all_rows.size()+1,"Cancelled undo must not append a row");
    UndoUi(view,IDOK);
    WaitUi([&]{return !state->reload.Busy()&&revision()==current.rev+3;},"Confirmed UI undo did not refresh");
    Check(state->commands.Count()==0,"Confirmed UI undo must pop its command");
    // A failed refresh keeps the old snapshot and does not open a blocking box.
    std::filesystem::rename(root/"folder-contract.jsonl",root/"contract.saved");
    SendMessageW(view,kFolderReloadMessage,0,0);
    WaitUi([&]{return !state->reload.Busy();},"Failed folder read timed out");
    Check(revision()==current.rev+3,"Failed refresh must retain the prior snapshot");
    std::filesystem::rename(root/"contract.saved",root/"folder-contract.jsonl");
    SendMessageW(view,kFolderReloadMessage,0,0);
    // 故意在结果可能仍在途时销毁页面，再 Drain 后删临时树，核对后台不借用 HWND/页面内存。
    DestroyWindow(host); // Release the view while a result may still be in flight.
    cred::Changes().Dispatch();ReadWorkers::Instance().Drain();
    std::filesystem::remove_all(root);
}
