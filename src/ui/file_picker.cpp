// SPDX-License-Identifier: GPL-3.0-only
#include "ui/file_picker.h"
#include <commctrl.h>
#include <shlobj.h>
#include <shobjidl.h>

namespace pm {
namespace {
constexpr UINT dismiss=WM_APP+1;
LRESULT CALLBACK pickerProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR data){
    if(m==dismiss||(m==WM_TIMER&&w==1)){
        // A shell extension may pump messages while Show is still setting
        // up. Keep trying on this STA until the modal loop unwinds.
        // Close may itself pump messages. Arm a retry only once it has
        // returned, so a slow extension cannot recursively reenter Close.
        KillTimer(h,1);
        (*reinterpret_cast<const Call*>(data))();
        SetTimer(h,1,100,nullptr);
        return 0;
    }
    return DefSubclassProc(h,m,w,l);
}
void appendPath(Paths& paths,IShellItem* item){
    PWSTR path{};
    if(FAILED(item->GetDisplayName(SIGDN_FILESYSPATH,&path)))return;
    std::unique_ptr<wchar_t,decltype(&CoTaskMemFree)> release(path,&CoTaskMemFree);
    paths.emplace_back(path);
}
}
Paths droppedFiles(HDROP drop,const std::atomic<bool>& cancelled){
    // DragQueryFileW starts at the beginning for each index. Walk the
    // double-nul-terminated DROPFILES payload once, within its allocation.
    auto memory=reinterpret_cast<HGLOBAL>(drop);
    auto bytes=GlobalSize(memory);
    if(cancelled||bytes<sizeof(DROPFILES))return {};
    auto data=static_cast<const DROPFILES*>(GlobalLock(memory));
    if(!data)return {};
    struct Unlock {HGLOBAL block;~Unlock(){GlobalUnlock(block);}} unlock{memory};
    if(data->pFiles<sizeof(DROPFILES)||data->pFiles>=bytes)return {};
    auto start=reinterpret_cast<const char*>(data)+data->pFiles;
    auto length=bytes-data->pFiles;
    Paths paths;
    auto read=[&](auto names){
        while(!names.empty()&&!cancelled){
            auto count=names.find(typename decltype(names)::value_type{});
            if(!count)return true;
            if(count==names.npos||count>INT_MAX)return false;
            if constexpr(std::is_same_v<decltype(names),View>){
                paths.emplace_back(names.substr(0,count));
            }else{
                auto size=MultiByteToWideChar(CP_ACP,0,names.data(),int(count),nullptr,0);
                if(!size)return false;
                Str path(size,0);
                if(!MultiByteToWideChar(CP_ACP,0,names.data(),int(count),path.data(),size))return false;
                paths.emplace_back(std::move(path));
            }
            names.remove_prefix(count+1);
        }
        return false;
    };
    if(data->fWide){
        if(data->pFiles%alignof(wchar_t)||!read(View(reinterpret_cast<const wchar_t*>(start),length/sizeof(wchar_t))))return {};
    }else if(!read(std::string_view(start,length)))return {};
    return paths;
}

HRESULT FilePicker::modal(std::stop_token stop,const std::function<HRESULT()>& show,const Call& cancel){
    // Requesting stop must neither call a shell extension on the owner
    // thread nor marshal a COM pointer across apartments.
    struct Target {
        HWND h=CreateWindowExW(0,L"STATIC",L"",0,0,0,0,0,HWND_MESSAGE,nullptr,GetModuleHandleW(nullptr),nullptr);
        ~Target(){if(h)DestroyWindow(h);}
    } target;
    if(!target.h||!SetWindowSubclass(target.h,pickerProc,1,reinterpret_cast<DWORD_PTR>(&cancel)))return E_FAIL;
    std::stop_callback signal(stop,[h=target.h]{
        if(!PostMessageW(h,dismiss,0,0))SendNotifyMessageW(h,dismiss,0,0);
    });
    return stop.stop_requested()?HRESULT_FROM_WIN32(ERROR_CANCELLED):show();
}

FilePicker::Task FilePicker::choose(Kind kind,Str name){
    return [kind,name=std::move(name)](HWND owner,std::stop_token stop){
        Paths paths;
        ComPtr<IFileDialog> dialog;
        const bool save=kind==Kind::Playlist;
        check(CoCreateInstance(save?CLSID_FileSaveDialog:CLSID_FileOpenDialog,nullptr,
            CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&dialog)));
        DWORD options{};check(dialog->GetOptions(&options));
        options|=FOS_FORCEFILESYSTEM|FOS_NOCHANGEDIR;
        if(!save)options|=FOS_FILEMUSTEXIST;
        if(kind==Kind::Folders||kind==Kind::Songs)options|=FOS_ALLOWMULTISELECT;
        if(kind==Kind::Folders)options|=FOS_PICKFOLDERS;
        if(kind==Kind::Photo)options|=FOS_DONTADDTORECENT;
        check(dialog->SetOptions(options));
        const COMDLG_FILTERSPEC music[]={{L"Audio and playlists",L"*.mp3;*.wav;*.flac;*.m4a;*.aac;*.ogg;*.opus;*.wma;*.mp4;*.aif;*.aiff;*.ape;*.alac;*.m4b;*.m3u;*.m3u8;*.pls;*.oga;*.webm"},{L"All files",L"*.*"}};
        const COMDLG_FILTERSPEC lyrics{L"Lyrics",L"*.lrc;*.ttml;*.txt;*.srt;*.vtt;*.qrc"};
        const COMDLG_FILTERSPEC playlist{L"UTF-8 playlist",L"*.m3u8"};
        const COMDLG_FILTERSPEC photo{L"Photos",L"*.jpg;*.jpeg;*.png;*.webp;*.bmp"};
        switch(kind){
        case Kind::Songs:check(dialog->SetFileTypes(2,music));dialog->SetTitle(L"Add music or playlists");break;
        case Kind::Folders:dialog->SetTitle(L"Add music folders");break;
        case Kind::Lyrics:check(dialog->SetFileTypes(1,&lyrics));dialog->SetTitle(L"Import lyrics");break;
        case Kind::Photo:check(dialog->SetFileTypes(1,&photo));dialog->SetTitle(L"Choose a photo to share with the room");break;
        case Kind::Playlist:
            check(dialog->SetFileTypes(1,&playlist));
            dialog->SetDefaultExtension(L"m3u8");dialog->SetFileName(name.c_str());break;
        }
        auto hr=modal(stop,[&]{return dialog->Show(owner);},[&]{dialog->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));});
        if(stop.stop_requested()||hr==HRESULT_FROM_WIN32(ERROR_CANCELLED))return paths;
        check(hr);
        if(save||kind==Kind::Photo||kind==Kind::Lyrics){
            ComPtr<IShellItem> item;check(dialog->GetResult(&item));
            appendPath(paths,item.Get());
        }else{
            ComPtr<IFileOpenDialog> open;check(dialog.As(&open));
            ComPtr<IShellItemArray> items;check(open->GetResults(&items));
            DWORD count{};check(items->GetCount(&count));paths.reserve(count);
            for(DWORD i=0;i<count&&!stop.stop_requested();++i){
                ComPtr<IShellItem> item;
                if(SUCCEEDED(items->GetItemAt(i,&item)))appendPath(paths,item.Get());
            }
        }
        return paths;
    };
}

void FilePicker::open(HWND owner,Task task,Reply receive){
    if(active())return;
    result.reset();reply=std::move(receive);
    try{
        worker=std::jthread([this,owner,task=std::move(task)](std::stop_token stop){
            auto hr=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
            if(FAILED(hr))return;
            try{if(!stop.stop_requested())result=task(owner,stop);}
            catch(...){result.reset();}
            CoUninitialize();
            if(stop.stop_requested())result.reset();
        });
    }catch(const std::system_error&){
        auto callback=std::move(reply);
        callback(std::nullopt);
    }
}
bool FilePicker::cancel(){
    if(!active())return false;
    worker.request_stop();
    return true;
}
bool FilePicker::collect(){
    if(!active()||WaitForSingleObject(completion(),0)!=WAIT_OBJECT_0)return false;
    bool closed=worker.get_stop_token().stop_requested();
    worker.join();
    auto callback=std::move(reply);
    if(!closed)callback(std::exchange(result,std::nullopt));
    return closed;
}
void FilePicker::shutdown(){
    if(!cancel())return;
    // Normal WM_CLOSE is deferred until completion. End-session and exceptional
    // exits still have to service synchronous owner messages from Show().
    HANDLE thread=worker.native_handle();
    while(MsgWaitForMultipleObjectsEx(1,&thread,INFINITE,QS_SENDMESSAGE,MWMO_INPUTAVAILABLE)==WAIT_OBJECT_0+1){
        MSG msg{};PeekMessageW(&msg,nullptr,0,0,PM_NOREMOVE|PM_QS_SENDMESSAGE);
    }
    worker.join();
    reply={};
}
}
