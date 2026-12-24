// Drive the shipped UI through the public Windows accessibility surface.
// This test uses its own profile and a muted session.
#include "stream_origin.h"
#include "lyric_source.h"
#include "vault.h"
#include "innertube/youtube.h"
#include "lan/room.h"
#include <ole2.h>
#include <uiautomation.h>
#include <nlohmann/json.hpp>
#include <psapi.h>
#include <bit>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <unordered_set>
using namespace pm;
int wmain(int argc,wchar_t** argv)try{
    constexpr auto toolsLabel=YADA_LYRIC_EFFECTS?L"Lyric effects and sync":L"Lyric sync and captions";
    if(argc<2||argc>3)return 2;
    setvbuf(stdout,nullptr,_IONBF,0);
    bool remix=argc==3&&View(argv[2])==L"--remix";
    bool compactRemix=argc==3&&View(argv[2])==L"--remix-compact";
    bool shortcuts=argc==3&&View(argv[2])==L"--shortcuts";
    bool narrowListening=argc==3&&View(argv[2])==L"--listening-compact";
    bool liveListening=argc==3&&View(argv[2])==L"--listening-online";
    bool listening=narrowListening||liveListening||(argc==3&&View(argv[2])==L"--listening");
    bool faders=argc==3&&View(argv[2])==L"--faders";
    bool startup=argc==3&&View(argv[2])==L"--startup";
    bool music=argc==3&&View(argv[2])==L"--music";
    bool duet=argc==3&&View(argv[2])==L"--duet";
    bool signIn=argc==3&&View(argv[2])==L"--sign-in-page";
    bool accounts=argc==3&&View(argv[2])==L"--accounts";
    bool compact=argc==3&&View(argv[2])==L"--compact";
    bool stage=argc==3&&View(argv[2])==L"--stage";
    bool pulse=argc==3&&View(argv[2])==L"--pulse";
    bool compactGestures=argc==3&&View(argv[2])==L"--gestures-compact";
    bool gestures=compactGestures||(argc==3&&View(argv[2])==L"--gestures");
    bool recording=argc==3&&View(argv[2])==L"--recording";
    bool recovery=argc==3&&View(argv[2])==L"--recovery";
    bool likedRadio=argc==3&&View(argv[2])==L"--liked-radio";
    std::unique_ptr<StreamOrigin> origin;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
    auto profile=exeDir()/std::format(L"interaction-state-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Str command=std::format(L"\"{}\" --mute --test-hidden --seconds 55 --profile \"{}\" --report \"{}\"",
        argv[1],profile.wstring(),(exeDir()/(startup?L"startup-metrics.json":music?L"catalog-interaction.json":signIn?L"sign-in-interaction.json":L"interaction-metrics.json")).wstring());
    if(startup){
        Store db;db.open(profile);
        // A duplicate tests the saved occurrence, not only the song ID.
        auto file=(exeDir()/L"test-signals"/L"Sweep.m4a").wstring();
        std::vector<Track> rows(30000);
        for(size_t i=0;i<rows.size();++i){
            auto& t=rows[i];t.id=i+10;t.path=file;t.artist=L"Test";t.duration=83;
            t.title=std::format(L"Bài hát {:05}",rows.size()-i);
        }
        rows[1].plays=1;
        db.playlist(L"",{11,14,12,11,13},false,rows);
        db.remove(14); // A hole before the second occurrence must not change the live song.
        db.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"cursor",L"3"},{L"position",L"42300"},
                 {L"shuffle",L"1"},{L"originalOrder",L"11 11 12 13 "},{L"marks11",L"17.5 "}});
        command+=L" --page settings --size 1248x760 --dpi 96";
    }else if(pulse){
        Store store;store.open(profile);
        Track t;
        t.title=L"Rhythm";t.artist=L"Test";t.duration=6;
        t.path=(exeDir()/L"test-signals-rhythm.wav").wstring();t.id=stableId(t.path);
        store.playlist(L"",{t.id},false,{t});
        store.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"},{L"repeat",L"2"}});
        command+=L" --page library --size 1248x784 --dpi 96 --at 1.5 --seconds 85";
    }else if(recovery||likedRadio){
        Store store;store.open(profile);
        std::vector<Track> rows;
        Ids order;
        auto add=[&](Str name,Str path,Str artist=L"Test"){
            Track t;
            t.title=std::move(name);t.path=std::move(path);t.artist=std::move(artist);
            t.id=stableId(t.music()?t.path:t.title);t.liked=likedRadio;t.duration=83;
            order.push_back(t.id);rows.push_back(std::move(t));
        };
        auto file=(exeDir()/L"test-signals"/L"Pulse.m4a").wstring();
        if(recovery){
            origin=std::make_unique<StreamOrigin>();
            add(L"Recover",origin->base+L"/drop.m4a");
            add(L"Missing",(profile/L"absent.m4a").wstring());
            add(L"Healthy",file);
            add(L"Cooldown",origin->base+L"/cooldown.m4a");
            add(L"Manual",file);
            command+=L" --page queue --at 12.25";
        }else{
            add(L"A local song",file);
            add(L"Blinding Lights",L"ytm:J7p4bzqLvCw",L"The Weeknd");
            // More than the radio prefetch threshold. The original bug
            // queued these unrelated local favourites after the seed.
            for(int i=1;i<=12;++i)add(std::format(L"Nhạc cục bộ {:02}",i),file);
            command+=L" --page liked";
        }
        store.playlist(L"",order,false,rows);
        store.save({{L"autoplayRadio",likedRadio?L"1":L"0"},{L"syncSources",L"0"}});
        command+=L" --size 1248x784 --dpi 96 --seconds 60";
    }
    else if(music)command+=L" --query \"Sơn Tùng M-TP\"";
    else if(duet)command+=L" --size 1280x800 --dpi 96 --query \""+test::lyricRecording().title+L"\" --seconds 90";
    else if(gestures||remix||compactRemix||shortcuts||listening||faders){
        Store store;store.open(profile);
        std::vector<Track> library;
        Ids order;
        for(int i=1;i<=36;++i){
            Track t;
            t.title=std::format(L"Song {:02}",i);t.id=stableId(t.title);
            t.path=(exeDir()/L"test-signals"/L"Pulse.m4a").wstring();
            t.artist=i==1?L"An; Bình":i==2?L"Bình":L"Test";
            t.album=L"Diagnostics";t.duration=83;t.plays=1;t.last=i;t.liked=true;
            order.push_back(t.id);library.push_back(std::move(t));
        }
        store.playlist(L"",order,false,library);
        for(int i=1;i<=12;++i)store.playlist(std::format(L"List {:02}",i),order);
        store.save({{L"autoplayRadio",L"0"},{L"syncSources",L"0"}});
        if(narrowListening){
            auto key=L"room."+std::to_wstring(stableId(L"profile:"))+L".";
            lan::Portrait portrait{};
            portrait.fill(0xff183d9b);
            std::ofstream out(profile/(key+L"bgra"),std::ios::binary);
            out.write(reinterpret_cast<const char*>(portrait.data()),sizeof(portrait));
            store.save({{key+L"photo",L"1"}});
        }
        command+=(compactGestures||compactRemix||narrowListening)?L" --page library --size 620x565 --dpi 144 --track 1 --seconds 115":
            L" --page library --size 1248x760 --dpi 96 --track 1 --seconds 115";
    }
    else if(accounts){
        // Both profiles are synthetic. Check the same local identity in
        // Settings, Accounts and a loopback-only listening room.
        vault::save(profile/L"ytm-session.dat",R"({"active":"ym_a","accounts":[
            {"profile":"ym_a","name":"First profile","cookie":"SAPISID=fixture-a"},
            {"profile":"ym_b","name":"Second profile","cookie":"SAPISID=fixture-b"}
        ]})",L"YadaMusic WebView2 session v1");
        command+=L" --page settings --size 740x680 --dpi 96";
    }
    else if(signIn)command+=L" --size 620x565 --dpi 144 --seconds 110";
    else if(recording){
        // Simulate upgrading a profile with an old line-only LRCLIB entry.
        auto t=test::lyricRecording();
        Store store;
        store.open(profile);
        store.playlist(L"",{t.id},false,{t});
        store.save({{L"autoplayRadio",L"0"}});
        fs::create_directories(profile/L"cache");
        if(!writeText(lyricPath(profile,t.id),L"[00:01]Old timing\n[00:59]Cached"))
            throw std::runtime_error("Could not seed the lyric cache");
        command+=L" --page library --size 1248x760 --dpi 96 --at 13 --seconds 85";
    }
    else command+=L" \""+(exeDir()/L"test-signals").wstring()+L"\"";
    if(remix)command+=L" --size 1250x900";
    if(shortcuts)command+=L" --page remix --size 1920x1080 --track 1 --dpi 96";
    if(compact)command+=L" --size 620x565 --dpi 144 --page eq";
    STARTUPINFOW si{};si.cb=sizeof(si);si.dwFlags=STARTF_USESHOWWINDOW;si.wShowWindow=SW_SHOWNOACTIVATE;
    PROCESS_INFORMATION pi{};
    auto started=now();
    if(!CreateProcessW(argv[1],command.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi))return 3;
    Handle process(pi.hProcess),thread(pi.hThread);
    HWND hwnd=nullptr;
    struct Window {DWORD pid;HWND value;};Window info{pi.dwProcessId,{}};
    for(int i=0;i<150&&!hwnd;i++){
        EnumWindows([](HWND h,LPARAM value)->BOOL{
            auto& info=*reinterpret_cast<Window*>(value);
            DWORD pid=0;GetWindowThreadProcessId(h,&pid);
            wchar_t cls[128]{};GetClassNameW(h,cls,128);
            if(pid==info.pid&&!wcscmp(cls,L"YadaMusic.Desktop")){info.value=h;return FALSE;}return TRUE;
        },LPARAM(&info));hwnd=info.value;if(!startup||!hwnd)Sleep(startup?10:40);
    }
    if(!hwnd)throw std::runtime_error("App window not found");
    struct Close {HWND hwnd;~Close(){if(hwnd)PostMessageW(hwnd,WM_CLOSE,0,0);}}close{hwnd};
    ComPtr<IUIAutomation> uia;check(CoCreateInstance(CLSID_CUIAutomation,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&uia)));
    ComPtr<IUIAutomationElement> root;check(uia->ElementFromHandle(hwnd,&root));
    if(!root)throw std::runtime_error("No UI Automation root for the app window");
    // The hidden window is created before the first frame and before the
    // initial music folder has finished importing on a cold start.
    bool firstControl=true;
    auto find=[&](const wchar_t* label){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(label);
        ComPtr<IUIAutomationCondition> cond;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&cond));VariantClear(&v);
        ComPtr<IUIAutomationElement> elem;
        auto deadline=GetTickCount64()+(pulse?45000:signIn?28000:firstControl?20000:music||duet||liveListening?14000:5000);
        firstControl=false;
        while(!elem&&GetTickCount64()<deadline){
            if(WaitForSingleObject(process,startup?5:65)!=WAIT_TIMEOUT)
                throw std::runtime_error("App exited while waiting for "+utf8(label));
            check(root->FindFirst(TreeScope_Children,cond.Get(),&elem));
        }
        if(!elem){
            ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
            ComPtr<IUIAutomationElementArray> nodes;check(root->FindAll(TreeScope_Children,any.Get(),&nodes));
            int count{};if(nodes)check(nodes->get_Length(&count));
            for(int i=0;i<count;++i){
                ComPtr<IUIAutomationElement> item;
                if(FAILED(nodes->GetElement(i,&item))||!item)continue;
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
    auto drag=[&](const wchar_t* label,int dx,int dy,bool flick=false,int reverseY=0){
        // Only address the test process. A system cursor or foreground
        // window isn't needed to exercise capture, release and hit testing.
        Sleep(435);
        RECT rect{};
        check(find(label)->get_CurrentBoundingRectangle(&rect));
        POINT start{(rect.left+rect.right)/2,(rect.top+rect.bottom)/2};
        ScreenToClient(hwnd,&start);
        int dpi=compact||compactGestures?144:gestures||duet?96:GetDpiForWindow(hwnd);
        auto move=[&](UINT msg,int step){
            int x=start.x+MulDiv(dx*step,dpi,96*18);
            int y=start.y+MulDiv(dy*step,dpi,96*18);
            if(!PostMessageW(hwnd,msg,msg==WM_LBUTTONUP?0:MK_LBUTTON,MAKELPARAM(x,y)))
                throw std::runtime_error("Could not post test gesture");
        };
        move(WM_LBUTTONDOWN,0);
        for(int i=1;i<=18;i++){Sleep(flick?7:13);move(WM_MOUSEMOVE,i);}
        if(reverseY){
            start.x+=MulDiv(dx,dpi,96);start.y+=MulDiv(dy,dpi,96);
            dx=0;dy=reverseY;
            for(int i=1;i<=18;i++){Sleep(13);move(WM_MOUSEMOVE,i);}
        }
        if(!flick)Sleep(108);
        move(WM_LBUTTONUP,18);
        printf("Dragged %s from (%ld,%ld) by (%d, %d) at %d DPI\n",utf8(label).c_str(),start.x,start.y,dx,dy,dpi);
        Sleep(240);
    };
    if(startup){
        auto button=find(L"Play");
        auto ready=(now()-started)*1000;
        ComPtr<IUIAutomationInvokePattern> press;
        check(button->GetCurrentPatternAs(UIA_InvokePatternId,IID_PPV_ARGS(&press)));
        if(!press)throw std::runtime_error("Play is not actionable");
        check(press->Invoke());
        find(L"Pause");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(find(L"Seek")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        if(!timeline)throw std::runtime_error("No playback position");
        double seconds{};
        for(auto until=now()+10;now()<until;Sleep(20)){
            check(timeline->get_CurrentValue(&seconds));
            if(seconds>42.5)break;
        }
        if(seconds<=42.5||seconds>55)throw std::runtime_error("Saved audio position did not advance");
        find(L"Reduce motion"); // Available only after the rest of the library is ready.
        invoke(L"Pause");find(L"Play");
        invoke(L"Play");find(L"Pause");
        invoke(L"Pause");find(L"Play");
        PROCESS_MEMORY_COUNTERS_EX memory{sizeof(memory)};
        FILETIME created{},exited{},kernel{},user{};
        if(!GetProcessTimes(process,&created,&exited,&kernel,&user)||
           !GetProcessMemoryInfo(process,reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory),sizeof(memory)))
            throw std::runtime_error("Could not inspect the test player");
        printf("Play available %.1f ms, CPU %.1f ms over %.1f ms, private %.1f MiB, peak working set %.1f MiB\n",
            ready,(std::bit_cast<uint64_t>(kernel)+std::bit_cast<uint64_t>(user))/10000.,(now()-started)*1000,
            memory.PrivateUsage/1048576.,memory.PeakWorkingSetSize/1048576.);
    }else if(faders){
        auto checkFader=[&](bool horizontal=false){
            find(L"Volume");Sleep(790);
            auto elem=find(L"Volume");
            ComPtr<IUIAutomationRangeValuePattern> range;
            check(elem->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
            if(!range)throw std::runtime_error("Missing volume range");
            RECT r{};check(elem->get_CurrentBoundingRectangle(&r));
            MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&r),2);
            bool vertical=r.bottom-r.top>r.right-r.left;
            if(vertical==horizontal)throw std::runtime_error("Unexpected volume orientation");
            auto at=[&](double v,int off=0){
                int x=(r.left+r.right)/2,y=(r.top+r.bottom)/2;
                if(vertical){y=r.bottom-5-int(v*(r.bottom-r.top-10));x+=off;}
                else{x=r.left+4+int(v*(r.right-r.left-8));y+=off;}
                return MAKELPARAM(x,y);
            };
            auto verify=[&](double target){
                double level=0;
                for(int n=0;n<80;++n){
                    Sleep(16);check(range->get_CurrentValue(&level));
                    if(std::abs(level-target)<.021)return;
                }
                printf("Target %.2f, actual %.3f\n",target,level);
                throw std::runtime_error("Fader lost pointer capture or used stale geometry");
            };
            PostMessageW(hwnd,WM_MOUSEMOVE,0,at(.5));Sleep(350);
            RECT hovered{};check(elem->get_CurrentBoundingRectangle(&hovered));
            MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&hovered),2);
            if(!EqualRect(&hovered,&r))throw std::runtime_error("Volume hover shifted the pointer target");
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,at(.1));
            verify(.1);
            for(int i=1;i<=72;++i){
                // Cross the neighbouring controls while holding the same
                // thumb. The active axis should still map to the full range.
                PostMessageW(hwnd,WM_MOUSEMOVE,MK_LBUTTON,at(.1+i/90.,i%2?0:-70));
                if(i%18==0)verify(.1+i/90.);
                Sleep(5);
            }
            PostMessageW(hwnd,WM_LBUTTONUP,0,at(.65));
            verify(.65);
            PostMessageW(hwnd,WM_MOUSEMOVE,0,at(.2));Sleep(280);verify(.65);
        };
        checkFader();
        invoke(L"Control center");checkFader(true);
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(600);
        invoke(L"Listen together");checkFader(true);
        expectHidden(L"Mute");expectHidden(L"Unmute");
        invoke(L"Back to player");find(L"Library");
        puts("Player, Control center and listening room faders followed the captured pointer.");
    }else if(listening){
        auto type=[&](const wchar_t* field,View content){
            RECT r{};check(find(field)->get_CurrentBoundingRectangle(&r));
            POINT pt{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&pt);
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
            PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pt.x,pt.y));
            Sleep(165);
            for(auto ch:content)PostMessageW(hwnd,WM_CHAR,ch,0);
            Sleep(150);
        };
        auto awaitRoom=[](auto test,const char* problem){
            for(int i=0;i<300;++i){if(test())return;Sleep(20);}
            throw std::runtime_error(problem);
        };
        auto network=lan::networks(true).front();
        // The title bar travels as a single set of native hit targets.
        auto captions=[&]{
            std::array<RECT,3> boxes{};
            int index=0;
            for(auto name:{L"Minimize",L"Maximize",L"Close"}){
                VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(name);
                ComPtr<IUIAutomationCondition> match;check(uia->CreatePropertyCondition(UIA_NamePropertyId,v,&match));VariantClear(&v);
                ComPtr<IUIAutomationElementArray> matches;check(root->FindAll(TreeScope_Children,match.Get(),&matches));
                int count{};if(matches)check(matches->get_Length(&count));
                if(count!=1)throw std::runtime_error("Missing or duplicate title bar button: "+utf8(name));
                ComPtr<IUIAutomationElement> button;check(matches->GetElement(0,&button));
                check(button->get_CurrentBoundingRectangle(&boxes[index++]));
            }
            return boxes;
        };
        find(L"Listen together");
        auto playerCaption=captions();
        invoke(L"Listen together");captions();find(L"This device");Sleep(490);
        auto roomCaption=captions();
        for(size_t i=0;i<roomCaption.size();++i){
            if(EqualRect(&roomCaption[i],&playerCaption[i])||(i&&roomCaption[i-1].right>roomCaption[i].left))
                throw std::runtime_error("Caption controls did not move into the room group");
        }
        expectHidden(L"Listen together");
        RECT original{};GetWindowRect(hwnd,&original);
        auto originalStyle=GetWindowLongPtrW(hwnd,GWL_STYLE);
        auto roomWindow=[&](bool full){
            find(full?L"Exit full screen":L"Full screen");
            RECT actual{};GetWindowRect(hwnd,&actual);
            if(!full){
                if(!EqualRect(&actual,&original)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                    throw std::runtime_error("Room did not restore placement and window style");
                find(L"Minimize");return;
            }
            MONITORINFO info{sizeof(info)};
            GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&info);
            RECT client{};GetClientRect(hwnd,&client);
            MapWindowPoints(hwnd,nullptr,reinterpret_cast<POINT*>(&client),2);
            if(!EqualRect(&actual,&info.rcMonitor)||!EqualRect(&client,&actual)||
               (GetWindowLongPtrW(hwnd,GWL_STYLE)&(WS_CAPTION|WS_THICKFRAME)))
                throw std::runtime_error("Room did not occupy the monitor");
            for(auto name:{L"Minimize",L"Maximize",L"Close",L"Mute",L"Unmute"})expectHidden(name);
        };
        invoke(L"Full screen");roomWindow(true);find(L"Create room");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);roomWindow(false);find(L"This device");
        expectHidden(L"Mute");expectHidden(L"Unmute");
        invoke(L"Change avatar and shape");find(L"Choose photo");invoke(L"Clover");invoke(L"Done");Sleep(360);
        type(L"Display name",L"Minh");
        lan::Discovery scan(network);
        invoke(L"Create room");find(L"Minh (you)");find(L"Copy invite");
        lan::Nearby nearRoom;
        awaitRoom([&]{
            for(auto& r:scan.poll())if(r.name==L"Minh"){nearRoom=r;return true;}
            return false;
        },"The desktop host did not advertise itself");
        {
            lan::AudioPipe sink;
            auto listener=lan::Room::join({},L"An",0,true,&sink,{},0,nearRoom);
            invoke(L"Allow listener");find(L"An");
            awaitRoom([&]{auto s=listener->status();return s.live&&s.music.order&&s.music.order->size()==36&&
                s.people.front().shape==3&&(!narrowListening||(s.people.front().photo&&
                    s.people.front().photo->front()==0xff183d9b));},"Public admission, queue or avatar did not sync");
            if(!listener->suggest({L"Shared song",L"Test",135},L"abc012345_9",lan::Placement::Next))
                throw std::runtime_error("Cannot add a recording");
            awaitRoom([&]{auto list=listener->status().music.order;return list&&list->size()==37&&
                list->at(1).addedBy==L"An"&&list->at(1).video==L"abc012345_9";},"Host did not credit direct addition");
            auto list=listener->status().music.order;
            listener->edit({lan::Change::Move,list->at(1).key,list->at(2).key});
            awaitRoom([&]{auto q=listener->status().music.order;return q&&q->size()==37&&
                q->at(2).editedBy==L"An";},"Host did not credit a queue move");
            listener->edit({lan::Change::Remove,list->at(1).key});
            awaitRoom([&]{auto s=listener->status();return s.music.order&&s.music.order->size()==36&&
                s.music.activity.size()>=3;},"Host did not apply remote removal");
            invoke(narrowListening?L"Requests":L"Requests  0");invoke(L"Review songs");
            awaitRoom([&]{return !listener->status().can(lan::AddSongs);},"Room moderation did not turn on");
            if(!listener->suggest({L"Another request",L"Test",120},L"abc012345_8",lan::Placement::End))
                throw std::runtime_error("Moderated selection failed");
            find(L"Another request");invoke(L"Top votes");invoke(L"Another request");
            find(L"Play now");find(L"Add to end");invoke(L"Back to requests");invoke(L"Accept and play next");
            awaitRoom([&]{auto q=listener->status().music.order;return q&&q->size()==37&&
                q->at(1).video==L"abc012345_8"&&q->at(1).addedBy==L"An";},"Approval lost the queue position or credit");
            listener->edit({lan::Change::Remove,listener->status().music.order->at(1).key});
            awaitRoom([&]{return listener->status().music.order->size()==36;},"Removal after approval failed");
            invoke(L"Review songs");
            awaitRoom([&]{return listener->status().can(lan::AddSongs);},"Moderation did not release direct adds");
            if(!listener->enqueue({{L"Music A",L"T",135,0,L"abc012345_7"},{L"Music B",L"T",99,0,L"abc012345_6"}},
                                  lan::Placement::End))throw std::runtime_error("Cannot add an album");
            awaitRoom([&]{auto q=listener->status().music.order;return q->size()==38&&
                q->at(36).addedBy==L"An"&&q->back().video==L"abc012345_6";},"Album order or attribution incorrect");
            auto album=listener->status().music.order;
            listener->edit({lan::Change::Remove,album->at(36).key});
            listener->edit({lan::Change::Remove,album->at(37).key});
            awaitRoom([&]{return listener->status().music.order->size()==36;},"Album removal failed");
        }
        invoke(narrowListening?L"Up next":L"Up next  35");
        invoke(L"Song 02");find(L"Pause");
        slider(L"Volume",.2);invoke(L"Pause");
        if(narrowListening)invoke(L"Lobby");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F11,1);roomWindow(true);find(L"Minh (you)");
        slider(L"Volume",.73);invoke(L"Exit full screen");roomWindow(false);
        RECT railEntry{},playerEntry{};
        for(int i=0;i<3;++i){
            if(i==2){invoke(L"Full screen");roomWindow(true);}
            invoke(L"Back to player");captions();find(L"Library");expectHidden(L"Back to player");
            auto returned=captions();
            for(size_t j=0;j<returned.size();++j)if(!EqualRect(&returned[j],&playerCaption[j]))
                throw std::runtime_error("Caption did not return to its original bounds");
            RECT actual{};GetWindowRect(hwnd,&actual);
            if(!EqualRect(&actual,&original)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                throw std::runtime_error("Back from full screen room did not restore the player");
            auto entryBounds=[&](const wchar_t* name,RECT& initial){
                RECT b{};check(find(name)->get_CurrentBoundingRectangle(&b));
                if(!i)initial=b;
                if(IsRectEmpty(&b)||!EqualRect(&initial,&b))
                    throw std::runtime_error("Listening room shortcut changed bounds after returning");
                POINT center{(b.left+b.right)/2,(b.top+b.bottom)/2};
                ScreenToClient(hwnd,&center);return center;
            };
            auto launch=entryBounds(L"Listen together",railEntry);
            if(!narrowListening){
                auto badge=entryBounds(L"Return to listening room",playerEntry);
                if(playerEntry.left<=railEntry.right||playerEntry.bottom>=railEntry.top)
                    throw std::runtime_error("The two room shortcuts are not in their own positions");
                if(i==1)launch=badge;
            }
            if(i==2)invoke(L"Listen together");
            else{
                auto point=MAKELPARAM(launch.x,launch.y);
                PostMessageW(hwnd,WM_MOUSEMOVE,0,point);
                PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,point);
                PostMessageW(hwnd,WM_LBUTTONUP,0,point);
            }
            find(L"Minh (you)");expectHidden(L"Listen together");expectHidden(L"Return to listening room");
        }
        invoke(L"End room");find(L"Create room");
        lan::AudioPipe source;
        auto host=lan::Room::host(network,L"Mai",source,{},0,true);
        lan::Music nowPlaying;
        nowPlaying.order=std::make_shared<lan::Queue>(lan::Queue{
            {L"Room track",L"Test",95,1,{},L"Mai"},{L"Another song",L"Test",70,2,{},L"An"},
            {L"Second track",L"Test",70,3,{},L"Mai"}});
        nowPlaying.playing=true;nowPlaying.shared=true;host->publish(nowPlaying);
        invoke(L"Join Mai");
        awaitRoom([&]{return !host->status().knocks.empty();},"Guest did not knock");
        host->admit(host->status().knocks.front().id,true);
        find(L"Mai");find(L"Minh (you)");find(L"Room track");expectHidden(L"Guest playback");
        auto guestId=host->status().people.back().id;
        if(narrowListening)invoke(L"Up next");
        find(L"Another song");
        std::unordered_set<unsigned> art;
        awaitRoom([&]{
            for(auto id:host->takeWanted()){art.insert(id);host->supply(id,{});}
            return art.contains(1|lan::fullArt)&&art.contains(2)&&art.contains(3);
        },"The guest did not request the full cover and visible queue thumbnails");
        if(liveListening){
            // Anonymous public search, with a local-only host. Select a
            // result by artist so this check tolerates changes in ranking.
            invoke(L"Add a song");find(L"Browse music");Sleep(250);
            type(L"Song or link",L"Tycho A Walk");invoke(L"Search");
            invoke(L"Play next");
            ComPtr<IUIAutomationCondition> any;check(uia->CreateTrueCondition(&any));
            Str publicTitle;
            for(int i=0;i<140&&publicTitle.empty();i++){
                ComPtr<IUIAutomationElementArray> all;check(root->FindAll(TreeScope_Children,any.Get(),&all));
                int count=0;check(all->get_Length(&count));
                for(int j=0;j<count&&publicTitle.empty();++j){
                    ComPtr<IUIAutomationElement> item;
                    if(FAILED(all->GetElement(j,&item))||!item)continue;
                    BSTR by=nullptr;
                    bool tycho=SUCCEEDED(item->get_CurrentItemStatus(&by))&&by&&View(by).contains(L"Tycho");
                    SysFreeString(by);
                    if(!tycho)continue;
                    BSTR name=nullptr;
                    if(SUCCEEDED(item->get_CurrentName(&name))&&name)publicTitle=name;
                    SysFreeString(name);
                }
                if(publicTitle.empty())Sleep(100);
            }
            if(publicTitle.empty())throw std::runtime_error("Public song picker returned no Tycho recordings");
            invoke(publicTitle.c_str());
            awaitRoom([&]{return !host->status().requests.empty();},"Public song selection was not delivered");
            auto received=host->status().requests.front();
            if(!received.direct||received.member!=guestId||received.video.size()!=11||
               received.song.title!=publicTitle||!received.song.artist.contains(L"Tycho")||
               received.placement!=lan::Placement::Next)throw std::runtime_error("Public selection changed in transit");
            printf("Selected %s by %s from the live song picker.\n",utf8(publicTitle).c_str(),utf8(received.song.artist).c_str());
            host->decide(received.id,true);
            awaitRoom([&]{return host->status().requests.empty();},"Public selection was not acknowledged");
        }
        auto pickTrack=[&](const wchar_t* button){
            invoke(button);find(L"Browse music");Sleep(250);
            type(L"Song or link",L"https://music.youtube.com/watch?v=abc012345_9");
            invoke(L"Search");invoke(L"Video · abc012345_9");
            awaitRoom([&]{return !host->status().requests.empty();},"No song selected");
        };
        pickTrack(L"Add a song");
        auto pending=host->status().requests.front();
        if(!pending.direct||pending.video!=L"abc012345_9"||pending.member!=guestId)
            throw std::runtime_error("Incorrect recording or credit");
        host->decide(pending.id,true);host->setAccess(guestId,lan::allAccess&~lan::AddSongs);
        pickTrack(L"Request song");find(L"Withdraw request");
        if(host->status().requests.front().direct)throw std::runtime_error("Moderation failed");
        invoke(L"Withdraw request");
        awaitRoom([&]{return host->status().requests.empty();},"Withdrawal not delivered");
        invoke(narrowListening?L"Up next":L"Up next  2");find(L"Another song");
        auto edit=[&](lan::Change kind){
            lan::Edit result;
            awaitRoom([&]{
                for(auto& e:host->takeEdits())if(e.kind==kind){result=e;return true;}
                return false;
            },"Missing edit from desktop");
            return result;
        };
        invoke(L"Play next");auto move=edit(lan::Change::Move);
        if(move.key!=3||move.target!=2)throw std::runtime_error("Moved wrong occurrence");
        invoke(L"Open queue");find(L"Another song · Test");invoke(L"Move down");edit(lan::Change::Move);
        invoke(L"Return to listening room");find(L"Mai");
        invoke(L"Remix");invoke(L"Nightcore");
        if(edit(lan::Change::Remix).sound.remix.speed!=125)throw std::runtime_error("Missing room remix");
        invoke(L"Equalizer");invoke(L"Rock");
        if(edit(lan::Change::Equalizer).sound.preset!=1)throw std::runtime_error("Missing room EQ");
        invoke(L"Listen together");find(L"Mai");invoke(L"Back to player");Sleep(590);invoke(L"Pause");
        awaitRoom([&]{
            for(auto c:host->takeCommands())if(c==lan::Command::Pause)return true;
            return false;
        },"Back to player discarded the room session");
        if(!narrowListening){
            // A local copy can be analysed without pausing anyone else.
            auto order=std::make_shared<lan::Queue>(*nowPlaying.order);
            order->front()={L"Song 03",L"Test",83,4,{},L"Mai"};
            nowPlaying.order=order;host->publish(nowPlaying);find(L"Song 03");
            invoke(L"Pulse · Play with Z / X  (Ctrl + G)");find(L"Hit sounds");invoke(L"Return to player");
            find(L"Pause");
            if(!host->takeCommands().empty())throw std::runtime_error("Local Pulse interrupted shared playback");
        }
        nowPlaying.playing=false;nowPlaying.cursor=2;host->publish(nowPlaying);
        find(L"Play");
        nowPlaying.position=33.5;host->publish(nowPlaying);
        awaitRoom([&]{
            ComPtr<IUIAutomationRangeValuePattern> range;
            check(find(L"Seek")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&range)));
            double v=0;
            return range&&SUCCEEDED(range->get_CurrentValue(&v))&&std::abs(v-33.5)<.1;
        },"The paused player ignored a remote seek");
        invoke(L"Listen together");find(L"Second track");find(L"Play");
        invoke(L"Full screen");roomWindow(true);
        host->publish({});find(L"Waiting for music");roomWindow(true);
        host->publish(nowPlaying);find(L"Second track");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F11,1);roomWindow(false);
        invoke(L"Leave room");find(L"Create room");find(L"Song 02");Sleep(390);
        invoke(L"Use an invite");type(L"Paste invite",host->status().invite);invoke(L"Join room");
        find(L"Mai");find(L"Second track");invoke(L"Leave room");find(L"Song 02");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);find(L"Library");
        puts("Discovery, admission, attribution, direct adds, moderation, shared player, sound and restoration passed.");
    }else if(shortcuts){
        auto bounds=[&](const wchar_t* name){
            RECT r{};check(find(name)->get_CurrentBoundingRectangle(&r));return r;
        };
        auto click=[&](const wchar_t* name){
            auto r=bounds(name);
            POINT pt{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&pt);
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
            PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pt.x,pt.y));
        };
        auto type=[&](View input){
            for(wchar_t ch:input)PostMessageW(hwnd,WM_CHAR,ch,0);
        };
        find(L"Speed");Sleep(520);
        auto speed=bounds(L"Speed");
        // UI Automation rounds each rectangle's fractional origin and width separately.
        auto aligned=[&](const wchar_t* first,const wchar_t* last){
            return std::abs(speed.left-bounds(first).left)<=1&&std::abs(speed.right-bounds(last).right)<=1;
        };
        if(!aligned(L"Compare",L"Save as")||!aligned(L"Slowed + Reverb",L"Bass Boost"))
            throw std::runtime_error("Remix controls have different margins");
        expectHidden(L"Next presets");
        invoke(L"Equalizer");find(L"Turn equalizer on");Sleep(600);
        if(!aligned(L"Back",L"Turn equalizer on"))
            throw std::runtime_error("Remix and Equalizer have different widths");
        auto help=bounds(L"Keyboard shortcuts");
        if(help.left<bounds(L"Expand Up next").right)throw std::runtime_error("Help overlaps Up next");
        expectHidden(L"Dark theme");expectHidden(L"Light theme");
        click(L"Keyboard shortcuts");
        find(L"Search shortcuts");find(L"Open Pulse");expectHidden(L"Turn equalizer on");
        type(L"Ctrl+Shift+O");
        find(L"Clear shortcut search");Sleep(140);
        auto result=find(L"Add a folder");
        CONTROLTYPEID role{};check(result->get_CurrentControlType(&role));
        if(role!=UIA_TextControlTypeId)throw std::runtime_error("Shortcut exposed as an action");
        expectHidden(L"Open Pulse");expectHidden(L"Open music files");
        type(L"???");find(L"No shortcuts found");
        invoke(L"Clear shortcut search");find(L"Volume up 5%");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);
        find(L"Turn equalizer on");expectHidden(L"Search shortcuts");
        type(L"?");find(L"Search shortcuts");
        type(L"remix");find(L"Open Remix");find(L"Cancel cover drag");expectHidden(L"Open Pulse");
        invoke(L"Close shortcuts");find(L"Turn equalizer on");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F1,1);
        find(L"Open Pulse");expectHidden(L"Clear shortcut search");
        PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(20,100));
        PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(20,100));
        find(L"Turn equalizer on");
        invoke(L"Open navigation drawer");invoke(L"Shortcuts");find(L"Search shortcuts");
        puts("Remix margins, shortcut search, modal input and dismissal passed.");
    }else if(compactRemix){
        find(L"Expand player");Sleep(500);
        RECT next{},button{},lyrics{};
        check(find(L"Next song")->get_CurrentBoundingRectangle(&next));
        check(find(L"Remix")->get_CurrentBoundingRectangle(&button));
        check(find(L"Lyrics")->get_CurrentBoundingRectangle(&lyrics));
        if(button.left<next.right||button.right>lyrics.left||button.right-button.left<54)
            throw std::runtime_error("Compact Remix button is too small or overlaps playback");
        POINT pt{(button.left+button.right)/2,(button.top+button.bottom)/2};
        ScreenToClient(hwnd,&pt);
        PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
        PostMessageW(hwnd,WM_LBUTTONUP,0,MAKELPARAM(pt.x,pt.y));
        find(L"Compare");find(L"Save as");find(L"Drag horizontally for speed, vertically for reverb");
        puts("Remix opened from the compact player at 150%.");
    }else if(remix){
        find(L"Minimize player");Sleep(450);invoke(L"Remix");
        invoke(L"Slowed + Reverb");find(L"Play");
        auto read=[&](const wchar_t* label){
            ComPtr<IUIAutomationRangeValuePattern> p;
            check(find(label)->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&p)));
            double result=0;check(p->get_CurrentValue(&result));return result;
        };
        if(read(L"Speed")!=85||read(L"Reverb")!=25)throw std::runtime_error("Preset missing");
        drag(L"Drag horizontally for speed, vertically for reverb",-36,-30);
        if(read(L"Speed")>=85||read(L"Reverb")<=25)throw std::runtime_error("Diagonal drag failed");
        slider(L"Speed",82);slider(L"Reverb",32);
        RECT cover{};check(find(L"Drag horizontally for speed, vertically for reverb")->get_CurrentBoundingRectangle(&cover));
        POINT pt{(cover.left+cover.right)/2,(cover.top+cover.bottom)/2};ScreenToClient(hwnd,&pt);
        for(bool escape:{true,false}){
            PostMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(pt.x,pt.y));
            PostMessageW(hwnd,WM_MOUSEMOVE,MK_LBUTTON,MAKELPARAM(pt.x+50,pt.y+20));Sleep(160);
            if(read(L"Speed")<=82)throw std::runtime_error("Drag did not start");
            PostMessageW(hwnd,escape?WM_KEYDOWN:WM_CAPTURECHANGED,escape?VK_ESCAPE:0,0);Sleep(200);
            if(read(L"Speed")!=82||read(L"Reverb")!=32)throw std::runtime_error("Drag cancellation lost draft");
        }
        // Focus is posted to the UI thread. Wait for its acknowledgement
        // and for the next presented state instead of guessing a frame time.
        auto waitFor=[](auto ready,const char* message){
            auto limit=GetTickCount64()+2500;
            while(!ready()){
                if(GetTickCount64()>=limit)throw std::runtime_error(message);
                Sleep(20);
            }
        };
        auto compare=find(L"Compare");check(compare->SetFocus());
        waitFor([&]{
            BOOL focused{};check(compare->get_CurrentHasKeyboardFocus(&focused));return focused;
        },"Compare did not receive focus");
        auto comparing=[&]{
            BSTR status{};check(compare->get_CurrentItemStatus(&status));
            bool on=status&&View(status)==L"Selected";SysFreeString(status);return on;
        };
        PostMessageW(hwnd,WM_KEYDOWN,VK_SPACE,1);
        waitFor(comparing,"Compare did not start");
        PostMessageW(hwnd,WM_KILLFOCUS,0,0);
        waitFor([&]{return !comparing();},"Compare did not stop on focus loss");
        if(read(L"Speed")!=82)throw std::runtime_error("Compare did not restore draft");
        invoke(L"Save as");find(L"Version name");
        for(auto ch:View(L"Sau nửa đêm"))PostMessageW(hwnd,WM_CHAR,ch,0);
        Sleep(240);invoke(L"Use by default for this song");invoke(L"Save");Sleep(380);
        invoke(L"Reset");find(L"Play");
        if(read(L"Speed")!=100||read(L"Reverb")!=0)throw std::runtime_error("Reset failed");
    }else if(pulse){
        invoke(L"Pulse · Play with Z / X  (Ctrl + G)");
        expectHidden(L"Seek");
        invoke(L"Hit sounds");
        slider(L"Difficulty",55);
        slider(L"Singles",70);slider(L"Doubles",18);slider(L"Holds",30);
        slider(L"Timing offset",12);
        invoke(L"Skills");slider(L"Jumps",32);slider(L"Flow aim",75);
        slider(L"Bursts",46);slider(L"Stamina",62);
        slider(L"Finger control",24);slider(L"Slider tech",70);
        invoke(L"Display");expectHidden(L"Choose image");expectHidden(L"Twilight");
        invoke(L"Dark");
        ComPtr<IUIAutomationRangeValuePattern> dim;
        check(find(L"Background dim")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&dim)));
        double level=0;
        for(int i=0;i<35&&level!=92;++i){Sleep(35);check(dim->get_CurrentValue(&level));}
        if(level!=92)throw std::runtime_error("Dark preset did not update the background slider");
        slider(L"Background dim",83);
        invoke(L"Patterns");
        invoke(L"Start round");find(L"Pause");
        PostMessageW(hwnd,WM_KEYDOWN,VK_SPACE,0);
        find(L"Resume");slider(L"Background dim",62);invoke(L"Resume");
        auto pause=find(L"Pause");
        auto status=[&]{
            BSTR value{};
            check(pause->get_CurrentItemStatus(&value));
            Str text=value?value:L"";SysFreeString(value);
            return text;
        };
        auto limit=GetTickCount64()+25000;
        while(!status().starts_with(L"Playing")){
            if(GetTickCount64()>limit)throw std::runtime_error("Pulse did not start the output clock");
            Sleep(10);
        }
        // The first attack in the fixture is at 0.5 s. Hit it twice.
        // Keyboard repeat and a redundant second key must not add combo.
        Sleep(500);
        for(int vk:{'Z','X'}){
            PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(543,404));
            PostMessageW(hwnd,WM_KEYDOWN,vk,0);
            PostMessageW(hwnd,WM_KEYDOWN,vk,1u<<30);
            PostMessageW(hwnd,WM_KEYUP,vk,0);
        }
        Sleep(110);
        if(status()!=L"Playing · 1 combo")throw std::runtime_error("Z/X did not score exactly one target");
        find(L"Hit sounds");
        find(L"Play again");invoke(L"Play again");find(L"Pause");
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,0);
        invoke(L"Exit");find(L"Play");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(find(L"Seek")->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        double at=0;check(timeline->get_CurrentValue(&at));
        if(std::abs(at-1.5)>.05)throw std::runtime_error("Pulse changed the saved timeline");
        puts("Pulse finished despite repeat-one, replayed and returned to the original position");
    }else if(recovery){
        auto until=[&](auto test,const char* error,int timeout=6000){
            auto limit=GetTickCount64()+timeout;
            while(!test()){
                if(GetTickCount64()>limit)throw std::runtime_error(error);
                Sleep(30);
            }
        };
        invoke(L"Play");
        until([&]{return origin->dropRequests>=5;},"Player never reopened the interrupted stream");
        auto seek=find(L"Seek");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(seek->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        double at=0;
        until([&]{check(timeline->get_CurrentValue(&at));return at>12.52;},"Retry lost the playback position",3500);
        printf("Recovered after four 503 responses at %.2f seconds\n",at);
        origin->interruptMid=true;
        double high=at;
        until([&]{
            check(timeline->get_CurrentValue(&at));
            if(at+1.<high)throw std::runtime_error("Decoder restarted the song after an interrupted range");
            high=std::max(at,high);
            return origin->midRequests>=5;
        },"Player never recovered after a mid-song failure",18000);
        auto resumed=at;
        until([&]{check(timeline->get_CurrentValue(&at));return at>=resumed+.45;},
              "Playback clock stuck after reconnect",3500);
        printf("Mid-song interruption recovered at %.2f seconds and continued to %.2f seconds\n",resumed,at);
        invoke(L"Next song");find(L"Healthy");find(L"Pause");
        invoke(L"Next song");
        until([&]{return origin->cooldownRequests==1;},"Missing first rate limit");
        invoke(L"Pause");Sleep(1250);find(L"Play");
        if(origin->cooldownRequests!=1)throw std::runtime_error("Retry overrode Pause");
        invoke(L"Play");
        until([&]{return origin->cooldownRequests==2;},"Missing second rate limit");
        invoke(L"Next song");Sleep(1250);find(L"Manual");find(L"Pause");
        if(origin->cooldownRequests!=2)throw std::runtime_error("Stale retry overrode Next");
        invoke(L"Cooldown · Test");
        until([&]{return origin->cooldownRequests==3;},"Missing final rate limit");
        auto limited=GetTickCount64();
        // Run the retry with the rendering path suspended.
        SendMessageW(hwnd,WM_SYSCOMMAND,SC_MINIMIZE,0);
        if(!IsIconic(hwnd))throw std::runtime_error("Could not minimize test window");
        until([&]{return origin->cooldownRequests>=4;},"Retry did not run while minimized");
        if(GetTickCount64()-limited<650)throw std::runtime_error("Did not respect Retry-After");
        Sleep(850);
        puts("Skipped a missing track, honored Pause and Next, and resumed while minimized");
    }else if(likedRadio){
        find(L"Blinding Lights · The Weeknd");invoke(L"Play all");
        invoke(L"Expand Up next");find(L"Queue, Blinding Lights · The Weeknd");
        find(L"Queue, Nhạc cục bộ 01 · Test");
        invoke(L"Blinding Lights · The Weeknd");
        auto id=stableId(L"ytm:J7p4bzqLvCw");
        Store reader;reader.open(profile);
        Library state;
        auto limit=GetTickCount64()+20000;
        do{
            Sleep(125);state=reader.read();
            if(state.queue.size()>5&&state.queue.front()==id)break;
        }while(GetTickCount64()<limit);
        if(state.queue.size()<=5||state.queue.front()!=id||
           std::unordered_set<Id>(state.queue.begin(),state.queue.end()).size()!=state.queue.size())
            throw std::runtime_error("Liked did not start a fresh song radio");
        Str first;
        for(auto key:state.queue){
            auto t=std::ranges::find(state.tracks,key,&Track::id);
            if(t==state.tracks.end()||!t->music())throw std::runtime_error("Local favourites leaked into song radio");
            if(key==state.queue[1])first=L"Queue, "+t->title+L" · "+t->artist;
        }
        find(L"Collapse Up next");expectHidden(L"Seek");
        expectHidden(L"Queue, Nhạc cục bộ 01 · Test");
        invoke(first.c_str());find(L"Collapse Up next");expectHidden(L"Seek");
        printf("Liked single pick received %zu distinct station entries instead of local list order\n",state.queue.size()-1);
    }else if(duet){
        auto song=test::lyricRecording().title+L" · Song";
        auto status=[&](const wchar_t* label,View wanted){
            auto el=find(label);
            BSTR value{};check(el->get_CurrentItemStatus(&value));
            Str actual=value?value:L"";SysFreeString(value);
            if(actual!=wanted)throw std::runtime_error("Wrong selection, expected "+utf8(wanted)+", got "+utf8(actual));
        };
        for(auto artist:{L"Changg",L"marzuz"}){
            find(song.c_str());Sleep(650);
            RECT r{};check(find(song.c_str())->get_CurrentBoundingRectangle(&r));
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            PostMessageW(hwnd,WM_RBUTTONUP,0,MAKELPARAM(p.x,p.y));
            invoke(L"View artist");find(L"marzuz");find(L"Changg");invoke(artist);
            find(L"Shuffle");status(L"Open in YouTube Music",artist);
            printf("Selected the artist page for %s through the duet picker.\n",utf8(artist).c_str());
            invoke(L"Back");
        }
        find(song.c_str());
        drag(song.c_str(),-184,2);status(L"Search filter, Songs",L"Selected");
        drag(L"Search filter, Songs",190,2);status(L"Search filter, All",L"Selected");
        drag(L"Search in YouTube Music",-190,2);status(L"Search in Library",L"Selected");
        drag(L"Search in Library",190,2);status(L"Search in YouTube Music",L"Selected");
        find(song.c_str());
        puts("Search filter and source swipe passed without starting playback.");
    }else if(gestures){
        auto bounds=[&](const wchar_t* label){
            RECT r{};check(find(label)->get_CurrentBoundingRectangle(&r));
            return r;
        };
        auto point=[&](const wchar_t* label){
            auto r=bounds(label);
            POINT p{(r.left+r.right)/2,(r.top+r.bottom)/2};ScreenToClient(hwnd,&p);
            return p;
        };
        auto mouse=[&](UINT msg,POINT p){
            if(!PostMessageW(hwnd,msg,msg==WM_LBUTTONDOWN?MK_LBUTTON:0,MAKELPARAM(p.x,p.y)))
                throw std::runtime_error("Could not post pointer event");
        };
        auto click=[&](const wchar_t* label){
            auto p=point(label);mouse(WM_MOUSEMOVE,p);
            mouse(WM_LBUTTONDOWN,p);mouse(WM_LBUTTONUP,p);Sleep(430);
        };
        auto position=[&]{
            auto element=find(L"Scroll");ComPtr<IUIAutomationRangeValuePattern> slider;
            check(element->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&slider)));
            double y=-1;check(slider->get_CurrentValue(&y));return y;
        };
        auto escape=[&]{PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(510);};
        auto tabTo=[&](const wchar_t* label){
            PostMessageW(hwnd,WM_KEYDOWN,VK_TAB,1);
            auto element=find(label);
            for(int i=0;i<20;++i){
                BOOL focused=FALSE;
                check(element->get_CurrentHasKeyboardFocus(&focused));
                if(focused)return;
                Sleep(25);
            }
            throw std::runtime_error("Keyboard focus escaped the lifted preview");
        };
        find(L"Song 02 · Bình");Sleep(650);
        {
            auto trigger=bounds(L"Control center");
            auto anchor=point(L"Control center");
            auto pull=[&](POINT p,int distance){
                p.y+=MulDiv(distance,compactGestures?144:96,96);
                mouse(WM_MOUSEMOVE,p);Sleep(120);
                return p;
            };
            // Cancel a nearly complete pull. Restore the starting state,
            // even when the pointer has crossed the release threshold.
            mouse(WM_LBUTTONDOWN,anchor);
            auto end=pull(anchor,385);
            expectHidden(L"Library");
            escape();mouse(WM_LBUTTONUP,end);
            find(L"Library");expectHidden(L"Close control center");
            click(L"Control center");find(L"Collapse control center");
            auto live=bounds(L"Control center");
            if(!EqualRect(&trigger,&live))throw std::runtime_error("Control center lost its toolbar anchor");
            auto grip=point(L"Collapse control center");
            mouse(WM_LBUTTONDOWN,grip);
            end=pull(grip,-365);
            PostMessageW(hwnd,WM_CANCELMODE,0,0);Sleep(450);mouse(WM_LBUTTONUP,end);
            find(L"Close control center");expectHidden(L"Library");
            // Reverse the closing spring from the same button.
            mouse(WM_LBUTTONDOWN,anchor);mouse(WM_LBUTTONUP,anchor);Sleep(70);
            click(L"Control center");find(L"Close control center");
            drag(L"Collapse control center",0,-340,false,290);
            find(L"Close control center");
            click(L"Control center");find(L"Library");expectHidden(L"Close control center");
            puts("Control center anchor, pull cancellation, retarget and reverse drag passed.");
        }
        auto selectedRail=[&](const wchar_t* label){
            auto el=find(label);
            for(int i=0;i<20;i++){
                BSTR value{};check(el->get_CurrentItemStatus(&value));
                bool on=value&&View(value)==L"Selected";SysFreeString(value);
                if(on)return;
                Sleep(35);
            }
            throw std::runtime_error("Rail did not follow pointer to "+utf8(label));
        };
        const auto library=point(L"Library"),liked=point(L"Liked"),history=point(L"History");
        const auto equalizer=point(L"Equalizer"),playlists=point(L"Playlists");
        const auto explore=point(L"Explore"),home=point(L"Home");
        slider(L"Scroll",246);
        auto checkRailRestored=[&]{
            selectedRail(L"Library");find(L"Songs");
            if(std::abs(position()-246)>1)throw std::runtime_error("Rail lost the live scroll position");
            find(L"Play");
        };
        auto scrub=[&](POINT p,const wchar_t* name){
            mouse(WM_MOUSEMOVE,p);selectedRail(name);
            expectHidden(L"Show curve");expectHidden(L"Song 02 · Bình");
        };
        mouse(WM_LBUTTONDOWN,library);
        scrub(liked,L"Liked");scrub(playlists,L"Playlists");scrub(history,L"History");
        scrub(explore,L"Explore");scrub(home,L"Home");scrub(library,L"Library");
        mouse(WM_LBUTTONUP,library);Sleep(510);checkRailRestored();
        mouse(WM_LBUTTONDOWN,library);scrub(history,L"History");
        mouse(WM_LBUTTONUP,{history.x+266,history.y});Sleep(520);checkRailRestored();
        mouse(WM_LBUTTONDOWN,library);scrub(playlists,L"Playlists");
        PostMessageW(hwnd,WM_CANCELMODE,0,0);Sleep(520);checkRailRestored();
        mouse(WM_LBUTTONDOWN,library);scrub(explore,L"Explore");escape();checkRailRestored();
        mouse(WM_LBUTTONDOWN,liked);scrub(equalizer,L"Equalizer");
        scrub(history,L"History");scrub(equalizer,L"Equalizer");
        mouse(WM_LBUTTONUP,equalizer);find(L"Show curve");Sleep(450);
        invoke(L"Back");Sleep(470);checkRailRestored();
        click(L"Library");Sleep(500);
        if(position()>.6)throw std::runtime_error("Tap on the current rail icon failed to return to top");
        puts("Rail follows, reverses, cancels and restores scroll with a single Back entry.");
        auto sideways=[&](const wchar_t* label,int delta,int events){
            auto p=point(label);ClientToScreen(hwnd,&p);
            for(int i=0;i<events;i++){
                PostMessageW(hwnd,WM_MOUSEHWHEEL,MAKEWPARAM(0,delta),MAKELPARAM(p.x,p.y));
                Sleep(27);
            }
            Sleep(510);
        };
        sideways(L"Song 02 · Bình",35,13);find(L"Diagnostics");expectHidden(L"An");
        sideways(L"Diagnostics",-120,1);find(L"Song 02 · Bình");
        // Include two history entries for the same card. Dismiss both
        // visible neighbours and leave before either animation can settle.
        invoke(L"History");invoke(L"Equalizer");invoke(L"History");invoke(L"Library");Sleep(490);
        invoke(L"Recent pages");invoke(L"Older page");Sleep(495);
        auto recent=point(L"Open History"),older=point(L"Open Equalizer");
        mouse(WM_LBUTTONDOWN,recent);mouse(WM_MOUSEMOVE,{recent.x,recent.y-110});
        PostMessageW(hwnd,WM_CANCELMODE,0,0);Sleep(490);
        find(L"Open History");
        mouse(WM_LBUTTONDOWN,recent);
        mouse(WM_LBUTTONUP,{recent.x,recent.y-72});
        mouse(WM_LBUTTONDOWN,older);
        mouse(WM_LBUTTONUP,{older.x,older.y-248});
        escape();
        invoke(L"Recent pages");Sleep(485);
        find(L"Open Library");expectHidden(L"Older page");
        expectHidden(L"Open History");expectHidden(L"Open Equalizer");
        escape();find(L"Song 02 · Bình");
        puts("Rapid dismissals survived immediate exit and reopening, including duplicate pages.");
        auto source=bounds(L"Song 02 · Bình");
        auto hold=point(L"Song 02 · Bình");
        mouse(WM_LBUTTONDOWN,hold);Sleep(275);expectHidden(L"Preview, Song 02");
        find(L"Preview, Song 02");Sleep(495);
        auto expanded=bounds(L"Preview, Song 02");
        expectHidden(L"Song 02 · Bình");
        if((expanded.bottom-expanded.top)<2*(source.bottom-source.top)||
           std::abs(expanded.top-source.top)+std::abs(expanded.left-source.left)<30||
           (expanded.right-expanded.left)<=(source.right-source.left))
            throw std::runtime_error("Long press did not enlarge and move the original item");
        auto actions=bounds(L"Add to playlist");
        if(actions.top<=expanded.bottom)throw std::runtime_error("Lifted controls covered the preview");
        mouse(WM_LBUTTONUP,hold);Sleep(780);
        auto restored=bounds(L"Song 02 · Bình");
        if(!EqualRect(&source,&restored))throw std::runtime_error("Long press did not restore original slot");
        expectHidden(L"Preview, Song 02");find(L"Play");
        mouse(WM_LBUTTONDOWN,hold);find(L"Preview, Song 02");
        mouse(WM_LBUTTONUP,hold);Sleep(680);
        restored=bounds(L"Song 02 · Bình");
        if(!EqualRect(&source,&restored))throw std::runtime_error("Interrupted preview moved the source row");
        expectHidden(L"Preview, Song 02");find(L"Play");
        auto coverName=compactGestures?L"Open player":L"Expand artwork";
        auto coverBounds=bounds(coverName),volumeBounds=bounds(L"Volume");
        auto coverPoint=point(coverName);
        mouse(WM_LBUTTONDOWN,coverPoint);find(L"Preview, Song 01");Sleep(680);
        auto largeArt=bounds(L"Preview, Song 01");
        RECT client{};GetClientRect(hwnd,&client);
        if(largeArt.bottom-largeArt.top<client.bottom*.94||
           std::abs((largeArt.right-largeArt.left)-(largeArt.bottom-largeArt.top))>3)
            throw std::runtime_error("Held cover did not fill the window at its own aspect ratio");
        find(L"Close preview");find(L"Lyrics");expectHidden(L"Play next");expectHidden(L"Library");
        expectHidden(L"Volume");
        mouse(WM_LBUTTONUP,coverPoint);Sleep(540);
        auto coverHome=bounds(coverName),volumeHome=bounds(L"Volume");
        if(!EqualRect(&coverBounds,&coverHome)||!EqualRect(&volumeBounds,&volumeHome))
            throw std::runtime_error("Cover preview did not restore the original artwork and fader");
        expectHidden(L"Preview, Song 01");find(L"Play");
        // Open a child by sliding from the expanded artwork. Back out
        // through two more menus without landing or starting playback.
        invoke(coverName);Sleep(480);
        mouse(WM_LBUTTONDOWN,point(L"Exit full player"));find(L"Preview, Song 01");Sleep(710);
        auto fullArt=bounds(L"Preview, Song 01");
        auto options=point(L"More options");
        mouse(WM_MOUSEMOVE,options);Sleep(110);mouse(WM_LBUTTONUP,options);
        find(L"Track details");expectHidden(L"Close preview");Sleep(390);
        find(L"Sleep timer");find(L"Unlike");expectHidden(L"Play next");
        click(L"Sleep timer");find(L"10 minutes");escape();find(L"Track details");
        click(L"Add to playlist");find(L"New playlist");expectHidden(L"Track details");
        click(L"New playlist");find(L"Create");expectHidden(L"List 02");
        escape();find(L"List 02");click(L"Dismiss");find(L"Track details");
        escape();find(L"Close preview");find(L"Play");
        auto returnedArt=bounds(L"Preview, Song 01");
        if(!EqualRect(&fullArt,&returnedArt)||!EqualRect(&largeArt,&fullArt))
            throw std::runtime_error("Cover preview changed size across player modes or nested menus");
        click(L"Close preview");find(L"Exit full player");invoke(L"Collapse player");Sleep(520);
        find(coverName);find(L"Play");
        puts("Window-sized cover and layered More, Add to playlist and New playlist passed.");
        mouse(WM_LBUTTONDOWN,hold);find(L"Preview, Song 02");Sleep(475);
        auto more=point(L"More options");mouse(WM_MOUSEMOVE,more);Sleep(110);mouse(WM_LBUTTONUP,more);
        find(L"Track details");escape();find(L"Preview, Song 02");escape();find(L"Play");
        if(compactGestures){
            click(L"Add music");find(L"Choose songs or a playlist");find(L"Open a YouTube Music link");escape();
            drag(L"Song 02 · Bình",-180,4);find(L"Diagnostics");Sleep(435);
            auto before=bounds(L"Diagnostics");
            mouse(WM_MOUSEMOVE,point(L"Diagnostics"));find(L"Preview, Diagnostics");Sleep(510);
            auto after=bounds(L"Preview, Diagnostics");auto below=bounds(L"Shuffle");
            find(L"Open album");find(L"Play all");expectHidden(L"Play next");
            if(after.right-after.left<=before.right-before.left||after.bottom>=below.top)
                throw std::runtime_error("The album did not expand above its menu at 150% scaling");
            escape();find(L"Diagnostics");
            restored=bounds(L"Diagnostics");
            if(!EqualRect(&before,&restored))
                throw std::runtime_error("Album did not return to the same position");
            click(L"Artists");Sleep(300);
            mouse(WM_MOUSEMOVE,point(L"Bình"));find(L"Preview, Bình");Sleep(410);
            find(L"View artist");find(L"Play all");escape();
            click(L"Playlists");Sleep(420);
            mouse(WM_MOUSEMOVE,point(L"List 01"));find(L"Preview, List 01");Sleep(420);
            click(L"Open playlist");find(L"Add songs");Sleep(370);
            mouse(WM_MOUSEMOVE,point(L"Song 02 · Bình"));find(L"Preview, Song 02");Sleep(420);
            find(L"Add to queue");expectHidden(L"Add to playlist");escape();
            click(L"Liked");Sleep(420);
            mouse(WM_MOUSEMOVE,point(L"Song 02 · Bình"));find(L"Preview, Song 02");Sleep(420);
            find(L"Unlike");find(L"Play next");expectHidden(L"Add to playlist");escape();
            find(L"Play");
            puts("Compact at 150%: tab gestures, native long press, song and album reflow, original slot and actions passed.");
        }else{
        drag(L"Song 03 · Test",5,-162);auto distance=position();
        if(distance<145||distance>190)throw std::runtime_error("Direct page drag was ignored or coasted after hold");
        find(L"Play");find(L"An; Bình");
        invoke(L"Library");Sleep(490);
        drag(L"Song 02 · Bình",-224,11);find(L"Diagnostics");find(L"Play");
        drag(L"Diagnostics",-208,2);find(L"Bình");find(L"An");
        invoke(L"Songs");Sleep(540);
        auto p=point(L"Song 02 · Bình");
        mouse(WM_MOUSEMOVE,p);Sleep(290);expectHidden(L"Preview, Song 02");
        auto photo=point(L"Preview, Song 02");
        auto choice=point(L"Add to playlist");
        if(photo.y>=choice.y)throw std::runtime_error("Preview options were not placed below the content");
        mouse(WM_MOUSEMOVE,choice);Sleep(350);click(L"Add to playlist");
        find(L"New playlist");find(L"List 02");
        drag(L"List 02",0,-153);find(L"List 09");escape();find(L"Preview, Song 02");escape();
        auto adjacent=point(L"Song 05 · Test");
        adjacent.x=132;
        mouse(WM_MOUSEMOVE,point(L"Song 03 · Test"));find(L"Preview, Song 03");Sleep(390);
        mouse(WM_MOUSEMOVE,adjacent);find(L"Preview, Song 05");
        expectHidden(L"Preview, Song 03");
        mouse(WM_MOUSEMOVE,{20,25});Sleep(805);expectHidden(L"Preview, Song 05");
        find(L"Play");find(L"An; Bình");
        mouse(WM_MOUSEMOVE,point(L"Song 02 · Bình"));find(L"Preview, Song 02");Sleep(490);
        tabTo(L"Preview, Song 02");tabTo(L"Play next");tabTo(L"Add to playlist");
        tabTo(L"More options");
        PostMessageW(hwnd,WM_KEYDOWN,VK_RETURN,1);find(L"Track details");escape();
        find(L"Preview, Song 02");tabTo(L"Preview, Song 02");
        escape();find(L"Song 02 · Bình");
        mouse(WM_MOUSEMOVE,point(L"Song 03 · Test"));find(L"Preview, Song 03");Sleep(490);
        auto wheelPoint=point(L"Preview, Song 03");ClientToScreen(hwnd,&wheelPoint);
        PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,-WHEEL_DELTA),MAKELPARAM(wheelPoint.x,wheelPoint.y));
        Sleep(570);expectHidden(L"Preview, Song 03");
        if(position()<20)throw std::runtime_error("The hover preview swallowed the first wheel stroke");
        // Exercise the Alt release command without changing global keyboard state.
        PostMessageW(hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,-WHEEL_DELTA),MAKELPARAM(wheelPoint.x,wheelPoint.y));
        PostMessageW(hwnd,WM_SYSCOMMAND,SC_KEYMENU,0);
        PostMessageW(hwnd,WM_KEYDOWN,VK_HOME,1);Sleep(555);
        if(position()>1)throw std::runtime_error("Alt after wheel blocked navigation until a click");
        mouse(WM_LBUTTONDOWN,hold);find(L"Preview, Song 02");Sleep(390);
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);Sleep(100);
        mouse(WM_LBUTTONUP,hold);Sleep(470);find(L"Song 02 · Bình");find(L"Play");
        expectHidden(L"Preview, Song 02");
        puts("Preview focus cycle, Escape during hold and first wheel stroke passed.");
        auto sort=point(L"Sort");click(L"Sort");auto dismiss=point(L"Dismiss");
        if(std::abs(sort.x-dismiss.x)>220||std::abs(sort.y-dismiss.y)>132)
            throw std::runtime_error("Sort menu no longer attached to its trigger");
        escape();
        click(L"An; Bình");find(L"An");click(L"Bình");find(L"Back");
        find(L"Song 01 · An; Bình");find(L"Song 02 · Bình");expectHidden(L"Song 03 · Test");
        drag(L"Back",229,2);find(L"Folders");
        invoke(L"Control center");invoke(L"Settings");find(L"Reduce motion");
        drag(L"Back",217,1);find(L"Close control center");
        invoke(L"Settings");invoke(L"Reduce motion");
        drag(L"Back",213,0);find(L"Close control center");invoke(L"Settings");invoke(L"Reduce motion");
        invoke(L"Back");invoke(L"Close control center");Sleep(495);
        drag(L"Expand artwork",1,-287);find(L"Collapse Up next");expectHidden(L"Seek");
        auto firstY=point(L"Queue, Song 05 · Test").y;
        drag(L"Queue, Song 04 · Test",1,74,false,-199);find(L"Queue, Song 05 · Test");
        if(firstY-point(L"Queue, Song 05 · Test").y<110)throw std::runtime_error("Reversed swipe did not return to the queue");
        drag(L"Queue, Song 05 · Test",0,390);find(L"Expand Up next");find(L"Seek");
        drag(L"Expand artwork",-207,7);find(L"Bình");find(L"Play");
        drag(L"Expand artwork",210,0);find(L"An; Bình");
        drag(L"Expand artwork",2,194);find(L"Open player");
        drag(L"Open player",0,-161);find(L"Expand artwork");
        invoke(L"Lyrics");find(L"Play on cover");
        drag(L"Play on cover",1,-319);find(L"Collapse Up next");expectHidden(L"Seek");
        drag(L"Collapse Up next",1,321);find(L"Hide cover lyrics");
        drag(L"Play on cover",1,188);find(L"Expand artwork");find(L"Play");
        // A hold can transfer directly to the identically sized lyric stage.
        mouse(WM_LBUTTONDOWN,point(L"Expand artwork"));find(L"Close preview");Sleep(450);
        auto lyricButton=point(L"Lyrics");
        mouse(WM_MOUSEMOVE,lyricButton);mouse(WM_LBUTTONUP,lyricButton);
        find(L"Play on cover");expectHidden(L"Close preview");escape();find(L"Expand artwork");
        click(L"Expand Up next");find(L"Queue, Song 05 · Test");
        auto firstSlot=point(L"Queue, Song 02 · Bình");
        mouse(WM_MOUSEMOVE,point(L"Queue, Song 05 · Test"));find(L"Preview, Song 05");Sleep(440);
        find(L"Remove from queue");click(L"Play next");
        if(std::abs(point(L"Queue, Song 05 · Test").y-firstSlot.y)>4||
           point(L"Queue, Song 02 · Bình").y<firstSlot.y+45)
            throw std::runtime_error("Up next did not move the chosen occurrence and its neighbors");
        mouse(WM_MOUSEMOVE,point(L"Queue, Song 05 · Test"));find(L"Preview, Song 05");Sleep(420);
        find(L"Move to end");expectHidden(L"Play next");escape();
        click(L"Collapse Up next");click(L"Play queue");find(L"Save as playlist");Sleep(350);
        auto oldSlot=point(L"Song 05 · Test");
        mouse(WM_MOUSEMOVE,point(L"Song 04 · Test"));find(L"Preview, Song 04");Sleep(440);
        click(L"More options");find(L"Remove from queue");click(L"Play next");Sleep(320);
        if(std::abs(point(L"Song 04 · Test").y-oldSlot.y)>4||
           point(L"Song 05 · Test").y<oldSlot.y+50||
           point(L"Song 06 · Test").y>oldSlot.y+4*68+4)
            throw std::runtime_error("Queue submenu did not move the chosen song in place");
        find(L"Play");
        puts("Contextual actions, cover to lyrics, Up next and Queue menus passed.");
        puts("Page drag, tab swipes, artist selection, preview, menus, Settings Back, queue handoff and cover swipes passed.");
        }
    }else if(recording){
        invoke(L"Lyrics");
        auto cover=find(L"Play on cover");
        auto fixture=test::lyricRecording();
        auto path=profile/L"cache"/L"vocal-SDNEti5YyJU.sse";
        Lyrics lyrics;
        for(int i=0;i<350&&lyrics.lines.empty();++i){
            if(fs::is_regular_file(path))lyrics=parseLyricStream(utf8(readText(path,4*1024*1024)),fixture);
            Sleep(60);
        }
        if(lyrics.lines.size()!=33||!lyrics.wordTimed()||lyrics.source!=L"Better Lyrics")
            throw std::runtime_error("The shipped player did not upgrade the old lyric cache");
        auto verify=[&](int line){
            for(int i=0;i<80;++i){
                BSTR text{};
                check(cover->get_CurrentItemStatus(&text));
                Str actual=text?text:L"";SysFreeString(text);
                if(line<0?actual.empty():actual.substr(0,actual.find(L'\n'))==lyrics.lines[line].text)return;
                Sleep(20);
            }
            throw std::runtime_error("The visible line did not match the ytm-rs recording at the seek target");
        };
        verify(0);
        find(L"Volume");invoke(toolsLabel);
        slider(L"Seek",12.81);verify(-1);invoke(L"Add 50 ms");verify(0);
        invoke(L"Reset lyric sync");verify(-1);
        slider(L"Seek",14.72);verify(0);
        slider(L"Seek",14.79);verify(1);
        slider(L"Seek",159.2);verify(28);
        slider(L"Seek",168.72);verify(29);
        slider(L"Seek",168.78);verify(30);
        slider(L"Seek",190.50);verify(32);
        slider(L"Seek",192.45);verify(-1);
        slider(L"Seek",13.0);verify(0);
        invoke(L"Close lyric tools");invoke(L"Hide cover lyrics");
        find(L"Lyrics");
        puts("SDNEti5YyJU in the app: cached line-only upgrade, lead, held line, duet, overlap, outro and backward seek passed.");
    }else if(stage){
        invoke(L"Library");invoke(L"Albums");invoke(L"Diagnostics");invoke(L"Play all");
        invoke(L"Pause");Sleep(480);
        RECT initial{};GetWindowRect(hwnd,&initial);
        auto originalStyle=GetWindowLongPtrW(hwnd,GWL_STYLE);
        MONITORINFO monitor{sizeof(monitor)};
        GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&monitor);
        auto fullscreen=[&]{
            RECT actual{},client{};
            GetWindowRect(hwnd,&actual);
            GetClientRect(hwnd,&client);
            MapWindowPoints(hwnd,nullptr,reinterpret_cast<POINT*>(&client),2);
            if(!EqualRect(&actual,&monitor.rcMonitor)||!EqualRect(&client,&actual)||
               (GetWindowLongPtrW(hwnd,GWL_STYLE)&(WS_CAPTION|WS_THICKFRAME)))
                throw std::runtime_error("Title bar, frame or work-area insets in full screen");
            for(auto name:{L"Search music",L"Add music",L"Open navigation drawer",L"Minimize",L"Maximize",L"Close"})
                expectHidden(name);
            auto top=MAKELPARAM(actual.left+75,actual.top+8);
            if(SendMessageW(hwnd,WM_NCHITTEST,0,top)!=HTCLIENT)
                throw std::runtime_error("Top of the lyric surface still behaves as a title bar");
        };
        auto restored=[&]{
            find(L"Search music");
            RECT actual{};GetWindowRect(hwnd,&actual);
            if(!EqualRect(&actual,&initial)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                throw std::runtime_error("Player did not restore placement and style");
        };
        auto fullWindow=[&]{
            RECT actual{},client{};GetWindowRect(hwnd,&actual);GetClientRect(hwnd,&client);
            MapWindowPoints(hwnd,nullptr,reinterpret_cast<POINT*>(&client),2);
            if(!EqualRect(&actual,&initial)||!EqualRect(&client,&actual)||GetWindowLongPtrW(hwnd,GWL_STYLE)!=originalStyle)
                throw std::runtime_error("Lyrics changed the window bounds, frame or placement");
            for(auto name:{L"Search music",L"Add music",L"Open navigation drawer",L"Minimize",L"Maximize",L"Close"})
                expectHidden(name);
            auto top=MAKELPARAM(actual.left+75,actual.top+int(GetDpiForWindow(hwnd)*.18));
            auto edge=MAKELPARAM(actual.right-2,actual.top+120);
            if(SendMessageW(hwnd,WM_NCHITTEST,0,top)!=HTCAPTION||SendMessageW(hwnd,WM_NCHITTEST,0,edge)!=HTRIGHT)
                throw std::runtime_error("Window cannot be dragged or resized in lyrics");
        };
        // Open directly from the side player, without expanding or F11.
        invoke(L"Lyrics");find(L"Hide cover lyrics");Sleep(620);fullWindow();
        // The owner can still resize a lyrics window. Closing the overlay
        // must keep that new placement, including when the layout flips.
        auto saved=initial;
        auto resize=[&](int width,int height){
            if(!SetWindowPos(hwnd,nullptr,0,0,width,height,SWP_NOMOVE|SWP_NOACTIVATE|SWP_NOZORDER))
                throw std::runtime_error("Could not resize lyrics window");
            Sleep(415);GetWindowRect(hwnd,&initial);
        };
        auto dpi=GetDpiForWindow(hwnd);
        resize(MulDiv(650,dpi,96),MulDiv(884,dpi,96));
        if(initial.right-initial.left>=initial.bottom-initial.top)
            throw std::runtime_error("Lyrics did not adopt the portrait shape");
        fullWindow();find(L"Volume");find(L"Hide cover lyrics");
        invoke(L"Hide cover lyrics");Sleep(620);restored();
        resize(saved.right-saved.left,saved.bottom-saved.top);
        invoke(L"Lyrics");find(L"Hide cover lyrics");Sleep(620);fullWindow();
        invoke(L"Hide cover lyrics");Sleep(620);restored();find(L"Expand artwork");
        PostMessageW(hwnd,WM_KEYDOWN,'L',1);
        find(L"Hide cover lyrics");Sleep(640);fullWindow();
        PostMessageW(hwnd,WM_KEYDOWN,VK_ESCAPE,1);
        Sleep(580);restored();find(L"Expand artwork");
        invoke(L"Expand artwork");Sleep(600);
        invoke(L"Lyrics");find(L"Hide cover lyrics");fullWindow();
        invoke(L"Hide cover lyrics");Sleep(580);restored();find(L"Collapse player");
        invoke(L"Full screen");find(L"Exit full screen");fullscreen();
        invoke(L"Lyrics");find(L"Hide cover lyrics");find(toolsLabel);fullscreen();
        invoke(L"Hide cover lyrics");Sleep(630);find(L"Lyrics");fullscreen();
        invoke(L"Lyrics");find(L"Hide cover lyrics");
        PostMessageW(hwnd,WM_KEYDOWN,VK_F11,1);Sleep(570);
        find(L"Hide cover lyrics");fullWindow();
        invoke(toolsLabel);find(L"Close lyric tools");Sleep(400);
#if YADA_LYRIC_EFFECTS
        invoke(L"Next lyric font");invoke(L"Previous lyric font");
        invoke(L"Center");invoke(L"Previous effect group");find(L"None");
        invoke(L"Next effect group");find(L"Center");invoke(L"Reset effects");
#else
        expectHidden(L"Next lyric font");expectHidden(L"Reset effects");find(L"Lyrics list");
#endif
        // Cross the vocal cue by changing only the offset while paused,
        // then let the real muted WASAPI clock carry it into a long rest.
        auto cover=find(L"Play on cover");
        auto status=[&]{
            BSTR text{};check(cover->get_CurrentItemStatus(&text));
            Str value=text?text:L"";SysFreeString(text);return value;
        };
        auto caption=[&](View wanted){
            for(int i=0;i<110;++i){
                if(status()==wanted)return;
                Sleep(20);
            }
            throw std::runtime_error("Cover line did not follow the playback clock");
        };
        constexpr View marker=L"Second marker\nMốc thứ hai";
        slider(L"Seek",21.825);caption(L"");
        invoke(L"Add 50 ms");caption(marker);
        invoke(L"Subtract 50 ms");caption(L"");
        invoke(L"Add 50 ms");caption(marker);
        invoke(L"Reset lyric sync");caption(L"");invoke(L"Close lyric tools");
        slider(L"Seek",21.45);
        auto seek=find(L"Seek");
        ComPtr<IUIAutomationRangeValuePattern> timeline;
        check(seek->GetCurrentPatternAs(UIA_RangeValuePatternId,IID_PPV_ARGS(&timeline)));
        if(!timeline)throw std::runtime_error("Missing playback clock");
        invoke(L"Play");
        auto idle=GetTickCount64()+3800;
        caption(marker);double start{},end{};check(timeline->get_CurrentValue(&start));
        caption(L"");check(timeline->get_CurrentValue(&end));
        printf("Live lyric cue %.3f s, cleared at %.3f s, expected 21.850 and 23.250 s with 150 ms lead and 50 ms exit\n",start,end);
        if(start<21.835||start>22.00||end<23.235||end>23.4)
            throw std::runtime_error("Cover line and audio time disagree");
        auto elapsed=GetTickCount64();
        if(idle>elapsed)Sleep(DWORD(idle-elapsed));
        caption(L"");
        expectHidden(L"Seek");expectHidden(L"Volume");expectHidden(toolsLabel);
        PostMessageW(hwnd,WM_MOUSEMOVE,0,MAKELPARAM(381,205));
        find(L"Seek");find(L"Volume");invoke(L"Pause");
        invoke(L"Expand Up next");Sleep(590);expectHidden(L"Seek");
        invoke(L"Queue, Sweep · Test");Sleep(400);find(L"Collapse Up next");expectHidden(L"Seek");
        // Closing a tray that was open past the idle timeout should still
        // reveal the transport for the selected track.
        Sleep(3100);expectHidden(L"Seek");find(L"Collapse Up next");
        invoke(L"Collapse Up next");Sleep(610);find(L"Seek");find(L"Hide cover lyrics");
        fullWindow();PostMessageW(hwnd,WM_KEYDOWN,'L',1);Sleep(560);
        find(L"Full screen");restored();expectHidden(L"Hide cover lyrics");
        find(L"Lyrics");invoke(L"Collapse player");
        puts("Full window, frame unchanged, F11 independent, idle fade, live lyric timing and queue passed.");
    }else if(compact){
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
        invoke(L"Keyboard shortcuts");
        find(L"Search shortcuts");find(L"Back 5 seconds");
        PostMessageW(hwnd,WM_KEYDOWN,VK_END,1);Sleep(650);
        expectHidden(L"Back 5 seconds");
        PostMessageW(hwnd,WM_KEYDOWN,VK_HOME,1);
        find(L"Back 5 seconds");invoke(L"Close shortcuts");find(L"Expand player");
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
        find(L"Music accounts and quality");find(L"Sign in");expectNoGear();
        invoke(L"Control center");invoke(L"Settings");find(L"Reduce motion");
        find(L"Sign in to YouTube Music");find(L"Manage accounts");
    }else if(accounts){
        find(L"Add account");find(L"Sign out");
        invoke(L"Listen together");invoke(L"Create room");find(L"First profile (you)");
        invoke(L"End room");invoke(L"Back to player");invoke(L"Switch account");
        find(L"Add YouTube Music account");find(L"First profile");invoke(L"Second profile");
        auto saved=[&]{
            auto service=yt::connect(profile);
            service->apply({yt::Action::Restore},{});
            return service->status();
        };
        auto selected=saved();
        if(selected.active!=1)throw std::runtime_error("Account selection was not persisted");
        invoke(L"Back");invoke(L"Sign out");invoke(L"Cancel");
        if(saved().active!=1)throw std::runtime_error("Cancel removed account");
        invoke(L"Sign out");find(L"Cancel");invoke(L"Sign out");
        find(L"Sign in to YouTube Music");invoke(L"Switch account");
        find(L"First profile");expectHidden(L"Second profile");
        invoke(L"First profile");find(L"Add YouTube Music account");
        selected=saved();
        if(!selected.webSignedIn()||selected.channels.size()!=1||selected.channels[0].id!=L"ym_a")
            throw std::runtime_error("Sign out affected the wrong profile");
        puts("Settings and Accounts switch profiles, cancel and confirm sign out.");
    }else if(signIn){
        // Launch the real sign-in button at the smallest supported window
        // size, with a new profile. No user data or manual login is involved.
        find(L"Sign in");invoke(L"Music accounts and quality");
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
                if(View(cls)==L"YadaMusic.YouTubeMusic"){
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
    invoke(L"Library");invoke(L"Albums");invoke(L"Diagnostics");
    // The album may already be open when the next scan batch arrives.
    // Check the collection itself as well as the queue built from it.
    find(L"Pulse · Test");find(L"Sweep · Test");invoke(L"Play all");
    drag(L"Expand Up next",0,-396);find(L"Collapse Up next");expectHidden(L"Seek");
    invoke(L"Queue, Sweep · Test");Sleep(420);find(L"Collapse Up next");expectHidden(L"Seek");
    invoke(L"Queue, Pulse · Test");Sleep(420);find(L"Collapse Up next");expectHidden(L"Seek");
    drag(L"Collapse Up next",0,422);find(L"Seek");
    find(L"Volume");expectHidden(L"Volume panel");expectHidden(L"Open equalizer");expectHidden(L"Unmute");
    slider(L"Volume",.64);slider(L"Volume",.04);slider(L"Volume",0);
    find(L"Pause");slider(L"Seek",24);invoke(L"Pause");invoke(L"Next song");
    invoke(L"Lyrics");invoke(toolsLabel);invoke(L"Lyrics list");
    find(L"Add 50 ms");invoke(L"Add 50 ms");invoke(L"Subtract 50 ms");
    invoke(L"Equalizer");invoke(L"Jazz");invoke(L"Show curve");slider(L"1k Hz",-3);
    auto expectSpeed=[&](View speed){
        auto button=find(L"Increase speed");
        BSTR value{};check(button->get_CurrentItemStatus(&value));
        Str status=value?value:L"";SysFreeString(value);
        if(status!=speed)throw std::runtime_error("Unexpected playback speed "+utf8(status));
    };
    invoke(L"Nightcore");expectSpeed(L"1.25×");
    invoke(L"Increase speed");invoke(L"Speed Up");expectSpeed(L"1.30×");
    invoke(L"Turn equalizer off");expectSpeed(L"1.30×");
    invoke(L"Decrease speed");expectSpeed(L"1.25×");
    invoke(L"Normal");expectSpeed(L"1.00×");
    invoke(L"Show bands");slider(L"Bass boost",4);invoke(L"Disable Bass boost");
    invoke(L"Enable Bass boost");slider(L"Crossfade",5);invoke(L"Reset");
    invoke(L"Play queue");invoke(L"Move down");drag(L"Drag to reorder",0,136);invoke(L"Home");
    drag(L"Control center",0,317);find(L"Close control center");
    invoke(L"Album colours");invoke(L"Album colours");
    invoke(L"Settings");find(L"Reduce motion");
    find(L"Sign in to YouTube Music");find(L"Manage accounts");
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
    find(L"Pulse · Test");
    invoke(L"Search in Library");find(L"Sort");find(L"Pulse · Test");find(L"Song options");
    invoke(L"Clear search");
    for(wchar_t ch:View(L"Sweep"))PostMessageW(hwnd,WM_CHAR,ch,0);
    find(L"Sweep");
    editor=FindWindowExW(hwnd,nullptr,L"RICHEDIT50W",nullptr);
    if(!editor)throw std::runtime_error("Library search text service missing");
    PostMessageW(editor,WM_KEYDOWN,VK_RETURN,1);
    find(L"Sweep · Test");find(L"Sort");
    invoke(L"Search in YouTube Music");find(L"Search filter, All");find(L"Sweep · Test");
    invoke(L"Clear search");
    invoke(L"Dismiss search");
    invoke(L"Home");invoke(L"Minimize player");Sleep(620);invoke(L"Open player");Sleep(650);
    invoke(L"Expand artwork");Sleep(600);invoke(L"Collapse player");Sleep(600);
    invoke(L"Pause");
    }
    PostMessageW(hwnd,WM_CLOSE,0,0);close.hwnd=nullptr;
    // Pulse exits immediately after restarting. The media reader may still
    // be opening the new stream when shutdown joins the decoder.
    if(WaitForSingleObject(process,pulse?28000:6500)!=WAIT_OBJECT_0)throw std::runtime_error("Close timed out");
    if(listening){
        Store reader;reader.open(profile);
        auto data=reader.read();
        bool shape=false,name=false;
        for(auto& [k,v]:data.settings)if(k.starts_with(L"room.")){
            shape|=k.ends_with(L".shape")&&v==L"3";
            name|=k.ends_with(L".name")&&v==L"Minh";
        }
        if(!shape||!name||data.queue.size()!=36||data.settings.at(L"cursor")!=L"1")
            throw std::runtime_error("The local queue or room profile did not survive");
    }
    DWORD code=1;GetExitCodeProcess(process,&code);
    if(startup){
        Store reader;reader.open(profile);
        auto state=reader.resume();
        if(state.track.id!=11||state.track.plays!=2||state.settings.at(L"cursor")!=L"3"||
           state.settings.at(L"shuffle")!=L"1"||_wtoi(state.settings.at(L"position").c_str())<42500)
            throw std::runtime_error("Resume lost the queue position or counted a speculative play");
        auto data=reader.read();
        if(data.queue!=Ids{11,12,11,13}||data.settings.at(L"originalOrder")!=L"11 11 12 13 "||
           std::stod(data.settings.at(L"marks11"))!=17.5)throw std::runtime_error("Incomplete queue or bookmarks");
        auto metrics=nlohmann::json::parse(utf8(readText(exeDir()/L"startup-metrics.json")));
        auto ms=[&](const char* key){return metrics.at(key).get<double>();};
        printf("First frame %.1f ms, index %.1f ms, Play to signal %.1f ms, estimated output %.1f ms\n",
            ms("firstPresentMs"),ms("indexReadyMs"),ms("playToAudioMs"),ms("estimatedPlayToOutputMs"));
        if(ms("playButtonMs")<=0||ms("launchToAudioMs")<=ms("playRequestMs")||ms("playToAudioMs")<=0||
           ms("estimatedPlayToOutputMs")<ms("playToAudioMs")||ms("audioFrames")<=0)
            throw std::runtime_error("Missing onset signal from the output callback");
    }
    if(remix){
        Store reader;reader.open(profile);
        auto state=reader.read();
        if(state.versions.size()!=1||!state.versions.front().pinned||state.versions.front().name!=L"Sau nửa đêm"||
           state.versions.front().params.speed!=82||state.versions.front().params.wet!=32)
            throw std::runtime_error("Version did not survive restart");
    }
    if(pulse){
        Store reader;reader.open(profile);
        auto state=reader.read();
        if(state.settings.at(L"pulseDim")!=L"62"||state.settings.at(L"pulseDifficulty")!=L"55"||
           state.settings.at(L"pulseOffset")!=L"12"||state.settings.at(L"pulseSounds")!=L"0"||
           state.settings.at(L"pulseWeight0")!=L"32"||state.settings.at(L"pulseWeight5")!=L"70")
            throw std::runtime_error("Pulse preferences were not saved");
    }
    if(recovery){
        Store reader;reader.open(profile);
        auto state=reader.read();
        if(state.settings.at(L"cursor")!=L"3"||_wtoi(state.settings.at(L"position").c_str())<200)
            throw std::runtime_error("Minimized playback failed to advance the audio clock");
        for(auto& track:state.tracks){
            unsigned want=track.title==L"Missing"?0:1;
            if(track.plays!=want)throw std::runtime_error("Unexpected play count for "+utf8(track.title));
        }
    }
    // Both sign-in and sign-out launch WebView2. Its separate processes
    // can keep the isolated profile open after the player has exited.
    std::error_code error;
    const auto cleanupDeadline=GetTickCount64()+((signIn||accounts)?15000:5000);
    do{
        fs::remove_all(profile,error);
        if(!error)break;
        Sleep(200);
    }while(GetTickCount64()<cleanupDeadline);
    if(error)throw fs::filesystem_error("Could not release the temporary profile",profile,error);
    printf("App exit %lu\n",code);return int(code);
}catch(const std::exception& e){puts(e.what());return 1;}
