// Drive the shipped UI through the public Windows accessibility surface.
// This test uses its own profile and a muted session.
#include "platform.h"
#include <ole2.h>
#include <uiautomation.h>
#include <iostream>
using namespace pm;
int wmain(int argc,wchar_t** argv)try{
    if(argc<2||argc>3)return 2;
    bool music=argc==3&&View(argv[2])==L"--music";
    bool signIn=argc==3&&View(argv[2])==L"--sign-in-page";
    bool compact=argc==3&&View(argv[2])==L"--compact";
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
    auto profile=exeDir()/std::format(L"interaction-state-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Str command=std::format(L"\"{}\" --mute --test-hidden --seconds 55 --profile \"{}\" --report \"{}\"",
        argv[1],profile.wstring(),(exeDir()/(music?L"catalog-interaction.json":signIn?L"sign-in-interaction.json":L"interaction-metrics.json")).wstring());
    if(music)command+=L" --query \"Sơn Tùng M-TP\"";
    else if(signIn)command+=L" --size 620x565 --dpi 144";
    else command+=L" \""+(exeDir()/L"test-signals").wstring()+L"\"";
    if(compact)command+=L" --size 620x565 --dpi 144 --page eq";
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESHOWWINDOW;si.wShowWindow=SW_SHOWNOACTIVATE;
    PROCESS_INFORMATION pi{};
    if(!CreateProcessW(argv[1],command.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi))return 3;
    Handle process(pi.hProcess),thread(pi.hThread);
    HWND hwnd=nullptr;
    struct Window {DWORD pid;HWND value;};Window info{pi.dwProcessId,{}};
    for(int i=0;i<150&&!hwnd;i++){
        EnumWindows([](HWND h,LPARAM value)->BOOL{
            auto& info=*reinterpret_cast<Window*>(value);
            DWORD pid=0;GetWindowThreadProcessId(h,&pid);
            wchar_t cls[128]{};GetClassNameW(h,cls,128);
            if(pid==info.pid&&!wcscmp(cls,L"PixelMusic.Desktop")){info.value=h;return FALSE;}return TRUE;
        },LPARAM(&info));hwnd=info.value;Sleep(40);
    }
    if(!hwnd)throw std::runtime_error("App window not found");
    struct Close {HWND hwnd;~Close(){if(hwnd)PostMessageW(hwnd,WM_CLOSE,0,0);}}close{hwnd};
    ComPtr<IUIAutomation> uia;check(CoCreateInstance(CLSID_CUIAutomation,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&uia)));
    ComPtr<IUIAutomationElement> root;check(uia->ElementFromHandle(hwnd,&root));
    auto find=[&](const wchar_t* label){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(label);
        ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&cond));VariantClear(&v);
        ComPtr<IUIAutomationElement> elem;
        for(int retry=0;retry<(signIn?385:music?125:40)&&!elem;retry++){
            Sleep(65);check(root->FindFirst(TreeScope_Children,cond.Get(),&elem));
        }
        if(!elem){
            ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
            ComPtr<IUIAutomationElementArray> nodes;check(root->FindAll(TreeScope_Children,any.Get(),&nodes));
            int count{};nodes->get_Length(&count);
            for(int i=0;i<count;++i){
                ComPtr<IUIAutomationElement> item;nodes->GetElement(i,&item);
                BSTR name{};if(SUCCEEDED(item->get_CurrentName(&name))&&name){printf("[%s]",utf8(name).c_str());SysFreeString(name);}
            }
            throw std::runtime_error("Missing control: "+utf8(label));
        }
        return elem;
    };
    auto invoke=[&](const wchar_t* label){
        auto element=find(label);
        ComPtr<IUIAutomationInvokePattern> inv;
        check(element->GetCurrentPatternAs(UIA_InvokePatternId,IID_PPV_ARGS(&inv)));
        if(!inv)throw std::runtime_error("Missing invoke pattern");
        check(inv->Invoke());printf("Invoked %s\n",utf8(label).c_str());Sleep(150);
    };
    auto expectHidden=[&](const wchar_t* label){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(label);
        ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&cond));VariantClear(&v);
        ComPtr<IUIAutomationElement> found;check(root->FindFirst(TreeScope_Children,cond.Get(),&found));
        if(found)throw std::runtime_error("Covered player control still accessible: "+utf8(label));
    };
    auto slider=[&](const wchar_t* label,double value){
        auto element=find(label);ComPtr<IUIAutomationRangeValuePattern> p;
        check(element->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&p)));
        if(!p)throw std::runtime_error("Missing range pattern");
        check(p->SetValue(value));double n=0;
        double tolerance=View(label)==L"Volume"?.005:.6;
        for(int i=0;i<35;++i){
            Sleep(35);check(p->get_CurrentValue(&n));
            if(std::abs(value-n)<=tolerance)break;
            if(i==13&&View(label)==L"Seek")check(p->SetValue(value));
        }
        printf("%s: %.2f\n",utf8(label).c_str(),n);
        if(std::abs(value-n)>tolerance)throw std::runtime_error("Range value mismatch");
    };
    auto drag=[&](const wchar_t* label,int dx,int dy,bool flick=false){
        // Only address the test process. A system cursor or foreground
        // window isn't needed to exercise capture, release and hit testing.
        Sleep(435);
        RECT rect{};
        check(find(label)->get_CurrentBoundingRectangle(&rect));
        POINT start{(rect.left+rect.right)/2,(rect.top+rect.bottom)/2};
        ScreenToClient(hwnd,&start);
        int dpi=compact?144:GetDpiForWindow(hwnd);
        auto move=[&](UINT msg,int step){
            int x=start.x+MulDiv(dx*step,dpi,96*18);
            int y=start.y+MulDiv(dy*step,dpi,96*18);
            if(!PostMessageW(hwnd,msg,msg==WM_LBUTTONUP?0:MK_LBUTTON,MAKELPARAM(x,y)))
                throw std::runtime_error("Could not post test gesture");
        };
        move(WM_LBUTTONDOWN,0);
        for(int i=1;i<=18;i++){Sleep(flick?7:13);move(WM_MOUSEMOVE,i);}
        if(!flick)Sleep(108);
        move(WM_LBUTTONUP,18);
        printf("Dragged %s from (%ld,%ld) by (%d, %d) at %d DPI\n",utf8(label).c_str(),start.x,start.y,dx,dy,dpi);
        Sleep(240);
    };
    if(compact){
        auto fieldWidth=[&](){
            RECT r{};
            check(find(L"Search music")->get_CurrentBoundingRectangle(&r));
            return r.right-r.left;
        };
        auto expectNoGear=[&](){
            VARIANT name{};name.vt=VT_BSTR;name.bstrVal=SysAllocString(L"Settings");
            ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,name,&cond));
            VariantClear(&name);ComPtr<IUIAutomationElement> found;
            check(root->FindFirst(TreeScope_Children,cond.Get(),&found));
            if(found)throw std::runtime_error("The title bar includes Settings");
        };
        invoke(L"Pause");expectNoGear();
        invoke(L"Expand player");Sleep(500);
        drag(L"Expand Up next",0,-235);find(L"Collapse Up next");
        invoke(L"Queue, Sweep · Test");Sleep(500);expectHidden(L"Seek");find(L"Collapse Up next");
        invoke(L"Next song");find(L"Collapse Up next");
        drag(L"Collapse Up next",0,235);find(L"Seek");
        invoke(L"Collapse player");Sleep(450);invoke(L"Pause");
        // Import and playback notices clear independently.
        auto rest=fieldWidth();
        for(int n=0;n<55&&rest>365;++n){Sleep(55);rest=fieldWidth();}
        PostMessageW(hwnd,WM_KEYDOWN,'S',0);
        find(L"Dismiss notification");Sleep(310);
        auto notice=fieldWidth();
        find(L"Control center");find(L"Add music");
        invoke(L"Search music");Sleep(340);
        auto focusWidth=fieldWidth();
        printf("Compact search at 150%%: %ld idle, %ld notice, %ld focused\n",rest,notice,focusWidth);
        if(rest<310||rest>365||notice<rest+50||focusWidth<notice+100)
            throw std::runtime_error("Compact field did not grow around the content");
        invoke(L"Dismiss search");Sleep(490);
        find(L"Control center");invoke(L"Library");find(L"Folders");
        drag(L"Recent pages",0,-265,true);
        find(L"Music accounts and quality");expectNoGear();
        invoke(L"Control center");invoke(L"Settings");find(L"Reduce motion");
    }else if(signIn){
        // Launch the real sign-in button at the smallest supported window
        // size, with a new profile. No user data or manual login is involved.
        invoke(L"Music accounts and quality");
        find(L"Open in browser");
        invoke(L"Sign in to YouTube Music");
        find(L"Show YouTube Music window");
        auto siteWindow=[&]{
            Window target{pi.dwProcessId,{}};
            EnumWindows([](HWND h,LPARAM value)->BOOL{
                auto& target=*reinterpret_cast<Window*>(value);
                DWORD pid{};GetWindowThreadProcessId(h,&pid);
                if(pid!=target.pid)return TRUE;
                wchar_t cls[64]{};
                GetClassNameW(h,cls,64);
                if(View(cls)==L"PixelMusic.YouTubeMusic"){
                    target.value=h;return FALSE;
                }
                return TRUE;
            },LPARAM(&target));
            return target.value;
        };
        HWND view=siteWindow();
        if(!view||IsWindowVisible(view))throw std::runtime_error("Expected one hidden Google sign-in window");
        wchar_t title[128]{};GetWindowTextW(view,title,128);
        if(!View(title).starts_with(L"accounts.google.com ")&&!View(title).starts_with(L"consent.google.com ")&&
           !View(title).starts_with(L"consent.youtube.com "))throw std::runtime_error("Unexpected sign-in destination");
        invoke(L"Show YouTube Music window");
        if(view!=siteWindow())throw std::runtime_error("The second click replaced the account page");
        PostMessageW(view,WM_CLOSE,0,0);
        find(L"Sign in to YouTube Music");
        puts("WebView2 Google sign-in opened from Home. Reopening preserved the window and closing restored the action.");
        for(auto label:{L"Library on YouTube Music",L"Playlists on YouTube Music",L"Albums on YouTube Music",L"History on YouTube Music"}){
            invoke(label);find(L"Show YouTube Music window");
            view=siteWindow();
            if(!view||IsWindowVisible(view))throw std::runtime_error("Missing hidden website window");
            PostMessageW(view,WM_CLOSE,0,0);
            find(L"Sign in to YouTube Music");
        }
        if(fs::exists(profile/L"google.dat"))throw std::runtime_error("Guest flow created a native account");
        puts("All four website shortcuts opened in an isolated guest profile.");
    }else if(music){
        auto row=[&](View suffix,bool click=false){
            ComPtr<IUIAutomationCondition> cond;check(uia->CreateTrueCondition(&cond));
            for(int i=0;i<64;++i){
                Sleep(115);
                ComPtr<IUIAutomationElementArray> all;
                check(root->FindAll(TreeScope_Children,cond.Get(),&all));
                int n=0;check(all->get_Length(&n));
                for(int j=0;j<n;++j){
                    ComPtr<IUIAutomationElement> item;check(all->GetElement(j,&item));
                    BSTR name{};if(FAILED(item->get_CurrentName(&name)))continue;
                    Str title=name?name:L"";SysFreeString(name);
                    if(!title.ends_with(suffix))continue;
                    printf("Live row %s\n",utf8(title).c_str());
                    if(click)invoke(title.c_str());
                    return title;
                }
            }
            throw std::runtime_error("No live row ending in "+utf8(suffix));
        };
        find(L"Refresh music results");
        invoke(L"Search filter, Albums");row(L" · Album",true);find(L"Open in YouTube Music");
        invoke(L"Back");
        invoke(L"Search filter, Artists");row(L" · Artist",true);find(L"Open in YouTube Music");invoke(L"Back");
        invoke(L"Search filter, Playlists");find(L"Search filter, Featured playlists");row(L" · Playlist");
        invoke(L"Search filter, Community playlists");row(L" · Playlist");
        invoke(L"Search filter, Videos");row(L" · Video");
        invoke(L"Search filter, Songs");row(L" · Song",true);find(L"Pause");
        invoke(L"Song options");invoke(L"Song radio");find(L"Song options");find(L"Open in YouTube Music");
        invoke(L"Back");invoke(L"Song options");invoke(L"Related music");find(L"Song options");invoke(L"Back");
        invoke(L"Song options");invoke(L"Play next");
        invoke(L"Play queue");invoke(L"Move down");
        invoke(L"Shuffle");invoke(L"Shuffle");invoke(L"Repeat off");find(L"Repeat all");
        puts("Live catalog UI and queue actions passed. Playback is tested independently.");
    }else{
    invoke(L"Library");invoke(L"Albums");invoke(L"Diagnostics");invoke(L"Play all");
    drag(L"Expand Up next",0,-396);find(L"Collapse Up next");expectHidden(L"Seek");
    invoke(L"Queue, Sweep · Test");Sleep(420);find(L"Collapse Up next");expectHidden(L"Seek");
    invoke(L"Queue, Pulse · Test");Sleep(420);find(L"Collapse Up next");expectHidden(L"Seek");
    drag(L"Collapse Up next",0,422);find(L"Seek");
    find(L"Volume");expectHidden(L"Volume panel");expectHidden(L"Open equalizer");expectHidden(L"Unmute");
    slider(L"Volume",.64);slider(L"Volume",.04);slider(L"Volume",0);
    find(L"Pause");slider(L"Seek",24);invoke(L"Pause");invoke(L"Next song");
    invoke(L"Lyrics");find(L"Add 50 ms");invoke(L"Add 50 ms");invoke(L"Subtract 50 ms");
    invoke(L"Equalizer");invoke(L"Jazz");invoke(L"Show curve");slider(L"1k Hz",-3);
    invoke(L"Show bands");slider(L"Bass boost",4);invoke(L"Disable Bass boost");
    invoke(L"Enable Bass boost");slider(L"Crossfade",5);invoke(L"Reset");
    invoke(L"Play queue");invoke(L"Move down");drag(L"Drag to reorder",0,136);invoke(L"Home");
    drag(L"Control center",0,317);find(L"Close control center");
    invoke(L"Album colours");invoke(L"Album colours");
    invoke(L"Settings");find(L"Reduce motion");
    invoke(L"Back");find(L"Close control center");drag(L"Collapse control center",0,-308);
    drag(L"Open navigation drawer",330,0);find(L"Close drawer");invoke(L"Music tuner");
    invoke(L"Radio artist, Test");invoke(L"Focused");invoke(L"Create radio");find(L"Play all");
    invoke(L"Library");Sleep(360);
    drag(L"Recent pages",0,-289);find(L"Done");
    drag(L"Open Library",490,0);find(L"Close Test radio");
    drag(L"Open Test radio",-490,0);invoke(L"Older page");Sleep(420);
    invoke(L"Open page");Sleep(370);find(L"Play all");
    drag(L"Recent pages",399,0);find(L"Folders");
    drag(L"Recent pages",-399,0);find(L"Play all");invoke(L"Home");
    invoke(L"Open navigation drawer");invoke(L"Settings");invoke(L"Light");invoke(L"Dark");invoke(L"System");invoke(L"Home");
    invoke(L"Search music");
    for(wchar_t ch:View(L"Pulse"))PostMessageW(hwnd,WM_CHAR,ch,0);
    find(L"Pulse");
    auto editor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
    if(!editor)throw std::runtime_error("Native text services missing");
    PostMessageW(editor,WM_KEYDOWN,VK_RETURN,1);
    find(L"Pulse · Test");invoke(L"Clear search");
    invoke(L"Dismiss search");
    invoke(L"Home");invoke(L"Minimize player");Sleep(620);invoke(L"Open player");Sleep(650);
    invoke(L"Expand artwork");Sleep(600);invoke(L"Collapse player");Sleep(600);
    invoke(L"Pause");
    }
    PostMessageW(hwnd,WM_CLOSE,0,0);close.hwnd=nullptr;
    if(WaitForSingleObject(process,6500)!=WAIT_OBJECT_0)throw std::runtime_error("Close timed out");
    DWORD code=1;GetExitCodeProcess(process,&code);
    // WebView2 shuts its separate runtime processes down asynchronously.
    // Retry cleanup of the isolated profile after the host window exits.
    std::error_code error;
    const auto cleanupDeadline=GetTickCount64()+(signIn?15000:5000);
    do{
        fs::remove_all(profile,error);
        if(!error)break;
        Sleep(200);
    }while(GetTickCount64()<cleanupDeadline);
    if(error)throw fs::filesystem_error("Could not release the temporary profile",profile,error);
    printf("App exit %lu\n",code);return int(code);
}catch(const std::exception& e){puts(e.what());return 1;}
