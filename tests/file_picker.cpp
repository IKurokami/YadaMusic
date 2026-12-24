// SPDX-License-Identifier: GPL-3.0-only
// No real dialog or input. Exercise ownership, apartment, modal cancellation
// and synchronous owner messages with a hidden window and controlled tasks.
#include "ui/file_picker.h"
#include <cstdio>
#include <cstdlib>
#include <semaphore>
#include <shlobj.h>

using namespace pm;
using namespace std::chrono_literals;
#define CHECK(...) do{if(!(__VA_ARGS__)){std::fprintf(stderr,"picker:%d: %s\n",__LINE__,#__VA_ARGS__);std::abort();}}while(false)
namespace {
constexpr UINT ping=WM_APP+1;
int pings{};
LRESULT CALLBACK proc(HWND window,UINT m,WPARAM w,LPARAM l){
    if(m==ping){++pings;return 42;}
    return DefWindowProcW(window,m,w,l);
}
void pumpUntil(auto done,HANDLE completion=nullptr){
    auto limit=now()+5.;
    while(!done()){
        CHECK(now()<limit);
        auto ready=MsgWaitForMultipleObjectsEx(completion?1:0,&completion,25,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        CHECK(ready!=WAIT_FAILED);
        MSG msg{};
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE))DispatchMessageW(&msg);
    }
}
bool collect(FilePicker& picker){
    CHECK(picker.active());
    auto handle=picker.completion();
    pumpUntil([&]{return WaitForSingleObject(handle,0)==WAIT_OBJECT_0;},handle);
    auto cancelled=picker.collect();
    CHECK(!picker.active());
    return cancelled;
}
void dropFiles(){
    std::atomic<bool> cancelled{};
    auto drop=[&](const auto& rows,bool wide,bool badOffset=false){
        auto bytes=(rows.size()+1)*sizeof(rows[0]);
        auto block=GlobalAlloc(GHND,sizeof(DROPFILES)+bytes);
        CHECK(block);
        auto header=static_cast<DROPFILES*>(GlobalLock(block));
        CHECK(header);
        header->pFiles=badOffset?MAXDWORD:sizeof(DROPFILES);header->fWide=wide;
        memcpy(header+1,rows.c_str(),bytes);
        GlobalUnlock(block);
        auto result=droppedFiles(reinterpret_cast<HDROP>(block),cancelled);
        CHECK(!GlobalFree(block));
        return result;
    };
    std::string ansi("one.mp3\0two.flac\0",17);
    CHECK(drop(ansi,false)==Paths{L"one.mp3",L"two.flac"});
    Str names;
    Paths expected;
    for(int i=0;i<4000;++i){
        auto path=L"E:\\Library\\Synthetic Folder\\Performance test\\Sample number "+std::to_wstring(i)+L".opus";
        expected.emplace_back(path);names+=path;names+=L'\0';
    }
    double start=now();
    auto actual=drop(names,true);
    auto elapsed=(now()-start)*1000;
    CHECK(actual==expected);
    std::printf("Drop, %zu paths in %.3f ms\n",actual.size(),elapsed);
    names=L"";
    for(auto path:{L"nhạc.flac",L"hai.mp3",L"nhạc.flac"}){names+=path;names+=L'\0';}
    CHECK(drop(names,true)==Paths{L"nhạc.flac",L"hai.mp3",L"nhạc.flac"});
    CHECK(drop(names,true,true).empty());
    cancelled=true;CHECK(drop(names,true).empty());
}
void busy(HWND owner){
    FilePicker picker;
    DWORD ui=GetCurrentThreadId();
    std::binary_semaphore entered(0),resume(0);
    int replies{};
    auto start=now();
    picker.open(owner,[&](HWND h,std::stop_token stop){
        CHECK(h==owner&&GetCurrentThreadId()!=ui&&!stop.stop_requested());
        APTTYPE apt{};APTTYPEQUALIFIER qualifier{};
        CHECK(SUCCEEDED(CoGetApartmentType(&apt,&qualifier))&&(apt==APTTYPE_STA||apt==APTTYPE_MAINSTA));
        entered.release();
        CHECK(resume.try_acquire_for(5s));
        return Paths{L"nhạc.flac",L"hai.mp3",L"nhạc.flac"};
    },[&](std::optional<Paths> paths){
        CHECK(GetCurrentThreadId()==ui&&paths&&*paths==Paths{L"nhạc.flac",L"hai.mp3",L"nhạc.flac"});
        ++replies;
    });
    auto launch=(now()-start)*1000;
    CHECK(entered.try_acquire_for(5s)&&picker.active());
    picker.open(owner,[](HWND,std::stop_token)->Paths{std::abort();},[](auto){std::abort();});
    start=now();
    for(int i=0;i<256;++i)CHECK(PostMessageW(owner,ping,0,0));
    pumpUntil([]{return pings==256;});
    CHECK(!picker.collect()&&!replies&&picker.active());
    std::printf("Blocked shell, open %.3f ms, 256 owner messages %.3f ms\n",launch,(now()-start)*1000);
    resume.release();
    CHECK(!collect(picker)&&replies==1&&!picker.cancel());

    picker.open(owner,[](HWND,std::stop_token)->Paths{throw std::runtime_error("simulated error");},
        [&](auto paths){CHECK(!paths);++replies;});
    CHECK(!collect(picker)&&replies==2);
    picker.open(owner,[](HWND,std::stop_token){return Paths{};},
        [&](auto paths){CHECK(paths&&paths->empty());++replies;});
    CHECK(!collect(picker)&&replies==3);
}
void dismissal(HWND owner){
    FilePicker picker;
    int closes{};
    std::atomic<bool> visible{};
    picker.open(owner,[&](HWND h,std::stop_token stop){
        auto thread=GetCurrentThreadId();
        auto hr=FilePicker::modal(stop,[&]{
            EnableWindow(h,FALSE);
            visible=true;
            // Ignore the first Close just as a dialog still initializing
            // during Show might do. The pending request must be retried.
            pumpUntil([&]{return closes>=2;});
            EnableWindow(h,TRUE);
            return HRESULT_FROM_WIN32(ERROR_CANCELLED);
        },[&]{
            CHECK(GetCurrentThreadId()==thread);
            // A slow Close may pump its own messages. Never invoke it again
            // while the first call is still using the dialog.
            if(++closes==1){
                auto until=now()+.16;
                pumpUntil([&]{return now()>=until;});
                CHECK(closes==1);
            }
        });
        CHECK(hr==HRESULT_FROM_WIN32(ERROR_CANCELLED));
        return Paths{L"stale"};
    },[](auto){std::abort();});
    pumpUntil([&]{return visible.load();});
    CHECK(!IsWindowEnabled(owner));
    auto start=now();
    CHECK(picker.cancel()&&picker.cancel()&&picker.active());
    double cancel=(now()-start)*1000;
    CHECK(collect(picker)&&IsWindowEnabled(owner)&&closes>=2);
    std::printf("Modal cancel %.3f ms, deferred owner close %.1f ms\n",cancel,(now()-start)*1000);
}
void shutdown(HWND owner){
    FilePicker picker;
    std::binary_semaphore entered(0),resume(0);
    picker.open(owner,[&](HWND h,std::stop_token stop){
        std::stop_callback signal(stop,[&]{resume.release();});
        entered.release();
        CHECK(resume.try_acquire_for(5s));
        // A close before Show must not put up a new dialog.
        CHECK(FilePicker::modal(stop,[]()->HRESULT{std::abort();},[]{std::abort();})==HRESULT_FROM_WIN32(ERROR_CANCELLED));
        DWORD_PTR result{};
        CHECK(SendMessageTimeoutW(h,ping,0,0,SMTO_BLOCK,3000,&result)&&result==42);
        return Paths{};
    },[](auto){std::abort();});
    CHECK(entered.try_acquire_for(5s));
    picker.shutdown();
    CHECK(!picker.active()&&pings==257);
    picker.shutdown();
}
}
int main(){
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    WNDCLASSW wc{};
    wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"YadaMusic.Test.Picker";
    CHECK(RegisterClassW(&wc));
    auto owner=CreateWindowExW(0,wc.lpszClassName,L"",WS_POPUP,0,0,10,10,nullptr,nullptr,wc.hInstance,nullptr);
    CHECK(owner);
    dropFiles();
    busy(owner);
    dismissal(owner);
    shutdown(owner);
    DestroyWindow(owner);
    CoUninitialize();
}
