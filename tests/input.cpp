// Exercise the same RichEdit HWND and message filtering as the player.
// CTest never injects input. Only --installed --type uses the foreground
// keyboard stream, for Windows text services that ignore posted messages.
#include "ui/native_edit.h"
#include "ui/shortcut_key.h"
#include <msctf.h>
#include <richedit.h>
#include <oleauto.h>
#include <thread>
#include <cstdio>
using namespace pm;
namespace {
struct Host {
    NativeEdit edit;
    unsigned commands{};
    WPARAM last{};
    Str pressed,released;
};
struct LocalKeys {
    BYTE saved[256]{};
    LocalKeys(){GetKeyboardState(saved);set();}
    void set(bool ctrl=false,bool shift=false,bool alt=false){
        BYTE keys[256]{};
        if(ctrl)keys[VK_CONTROL]=0x80;
        if(shift)keys[VK_SHIFT]=0x80;
        if(alt)keys[VK_MENU]=0x80;
        SetKeyboardState(keys);
    }
    ~LocalKeys(){SetKeyboardState(saved);}
};
LRESULT CALLBACK procedure(HWND hwnd,UINT m,WPARAM w,LPARAM l){
    auto host=reinterpret_cast<Host*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(host){
        if(m==NativeEdit::command){++host->commands;host->last=w;return 0;}
        if(!host->edit.bound()){
            if(m==WM_KEYDOWN)host->pressed+=wchar_t(w);
            if(m==WM_KEYUP)host->released+=wchar_t(w);
        }
        if(m==WM_COMMAND && HIWORD(w)==EN_CHANGE){host->edit.update(true);return 0;}
        if(m==WM_NOTIFY){host->edit.update(false);return 0;}
    }
    return DefWindowProcW(hwnd,m,w,l);
}
void require(bool condition,const char* error){
    if(!condition)throw std::runtime_error(error);
}
void pump(NativeEdit& e,unsigned ms=4){
    auto until=GetTickCount64()+ms;
    do{
        MSG msg{};
        while(e.poll(msg)){
            auto used=e.keystroke(msg);
            if(used)continue;
            if(shortcut::translate(msg,GetParent(e.handle()),e.bound(),shortcut::language()))
                TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        MsgWaitForMultipleObjects(0,nullptr,FALSE,2,QS_ALLINPUT);
    }while(GetTickCount64()<until);
}
void key(NativeEdit& e,unsigned vk){
    LPARAM code=(MapVirtualKeyW(vk,MAPVK_VK_TO_VSC)<<16)|1;
    BYTE previous[256]{},current[256]{};GetKeyboardState(previous);
    current[vk]=0x80;SetKeyboardState(current);
    PostMessageW(e.handle(),WM_KEYDOWN,vk,code);pump(e,10);
    SetKeyboardState(previous);PostMessageW(e.handle(),WM_KEYUP,vk,code|0xc0000000);pump(e,10);
}
void typeScanCodes(NativeEdit& edit,View sequence){
    const auto player=GetParent(edit.handle());
    const auto target=edit.bound()?edit.handle():player;
    for(auto ch:sequence){
        INPUT pair[2]{};
        pair[0].type=pair[1].type=INPUT_KEYBOARD;
        pair[0].ki.wScan=pair[1].ki.wScan=WORD(MapVirtualKeyW(ch,MAPVK_VK_TO_VSC));
        pair[0].ki.dwFlags=KEYEVENTF_SCANCODE;
        pair[1].ki.dwFlags=KEYEVENTF_SCANCODE|KEYEVENTF_KEYUP;
        for(int vk:{VK_CONTROL,VK_MENU,VK_SHIFT,VK_LWIN,VK_RWIN})
            require(GetAsyncKeyState(vk)>=0,"Modifier held, cancelling typing test");
        require(player&&GetForegroundWindow()==player&&GetFocus()==target,"Typing test lost focus");
        require(SendInput(2,pair,sizeof(INPUT))==2,"Test input unavailable");
        pump(edit,40);
    }
}
void vietnameseShortcuts(HWND owner,HWND child){
    LocalKeys modifiers;
    constexpr LANGID vi=0x042a,en=0x0409;
    auto verify=[&](unsigned scan,unsigned vk){
        for(auto event:{WM_KEYDOWN,WM_KEYUP,WM_SYSKEYUP}){
            LPARAM flags=1|(scan<<16)|(event==WM_KEYDOWN?0:0xc0000000u);
            for(auto lang:{en,vi}){
                MSG key{owner,UINT(event),VK_PROCESSKEY,flags};
                require(!shortcut::translate(key,owner,false,lang)&&key.wParam==vk,"IME key lost");
                require(key.lParam==flags,"repeat or release flags changed");
                key={child,UINT(event),VK_PROCESSKEY,flags};
                require(shortcut::translate(key,owner,false,lang)&&key.wParam==VK_PROCESSKEY,"editor key stolen");
                key.hwnd=owner;
                require(shortcut::translate(key,owner,true,lang)&&key.wParam==VK_PROCESSKEY,"composition stolen");
            }
            require(shortcut::key(VK_PACKET,flags,vi)==VK_PACKET,"Unicode packet intercepted");
            require(shortcut::key(VK_OEM_8,flags,vi)==vk,"Vietnamese position mismatch");
            require(shortcut::key(VK_OEM_8,flags,en)==VK_OEM_8,"Other layout remapped");
        }
    };
    auto row=[&](unsigned scan,View chars){for(auto ch:chars)verify(scan++,ch);};
    row(2,L"1234567890");row(16,L"QWERTYUIOP");row(30,L"ASDFGHJKL");row(44,L"ZXCVBNM");
    verify(57,VK_SPACE);
    verify(12,VK_OEM_MINUS);verify(13,VK_OEM_PLUS);verify(26,VK_OEM_4);verify(27,VK_OEM_6);
    verify(39,VK_OEM_1);verify(40,VK_OEM_7);verify(41,VK_OEM_3);verify(43,VK_OEM_5);
    verify(51,VK_OEM_COMMA);verify(52,VK_OEM_PERIOD);verify(53,VK_OEM_2);
    require(shortcut::keycap(VK_OEM_4,vi)=='['&&shortcut::keycap(VK_OEM_6,vi)==']'&&
            shortcut::keycap(VK_OEM_MINUS,vi)=='-'&&shortcut::keycap(VK_OEM_PLUS,vi)=='=',"Vietnamese key label");
    require(shortcut::key(VK_DIVIDE,0x1350001,vi)==VK_DIVIDE,"Numpad divide became slash");
    require(shortcut::key('Z',1,vi)=='Z',"Virtual key without a scan code changed");
    require(shortcut::key(VK_PROCESSKEY,0x100001,0x040c)==VK_PROCESSKEY,"French IME forced to QWERTY");
    MSG slash{owner,WM_KEYDOWN,VK_PROCESSKEY,0x350001};
    modifiers.set(false,true);
    auto help=slash;
    require(!shortcut::translate(help,owner,false,vi)&&help.message==WM_CHAR&&help.wParam==L'?',"Help lost");
    modifiers.set(true);
    require(!shortcut::translate(slash,owner,false,vi)&&slash.message==WM_KEYDOWN&&slash.wParam==VK_OEM_2,"DJ keys lost");
    modifiers.set(true,true,true);
    MSG altGr{owner,WM_KEYDOWN,VK_PROCESSKEY,0x350001};
    require(!shortcut::translate(altGr,owner,false,vi)&&altGr.message!=WM_CHAR,"AltGr opened help");
    MSG altF4{owner,WM_SYSKEYDOWN,VK_F4,0x203e0001};
    require(shortcut::translate(altF4,owner,false,vi)&&altF4.wParam==VK_F4,"System command intercepted");
    MSG text{owner,WM_CHAR,L'ệ',1};
    require(shortcut::translate(text,owner,false,vi)&&text.wParam==L'ệ',"Unicode input changed");
    puts("Vietnamese: 48 QWERTY positions, IME down/up, native text and alternate layouts passed");
}
void editorShortcuts(Host& host){
    LocalKeys modifiers;
    auto& e=host.edit;
    for(unsigned vk:{'K','F'}){
        modifiers.set(true);
        MSG key{e.handle(),WM_KEYDOWN,vk,1};
        require(e.keystroke(key),"Search shortcut lost");
        auto count=host.commands;pump(e);
        require(host.commands==count+1&&host.last==vk&&e.contents.empty(),"Wrong search command");
    }
    modifiers.set(true,false,true);
    MSG altGr{e.handle(),WM_KEYDOWN,'F',1};
    e.keystroke(altGr);pump(e);
    require(host.commands==2,"AltGr triggered search");
    host.commands=0;
}
void playerShortcuts(Host& host){
    auto& edit=host.edit;
    HWND player=GetParent(edit.handle());
    edit.release();pump(edit);
    require(GetFocus()==player,"Lost player focus");
    LocalKeys modifiers;
    const auto lang=shortcut::language();
    auto chord=[&](unsigned scan,unsigned vk,bool ctrl=true,bool shift=false){
        modifiers.set(ctrl,shift);
        for(auto event:{WM_KEYDOWN,WM_KEYUP}){
            auto original=MapVirtualKeyW(scan,MAPVK_VSC_TO_VK_EX);
            MSG m{player,UINT(event),original,LPARAM(1|(scan<<16)|(event==WM_KEYUP?0xc0000000u:0))};
            require(!edit.keystroke(m),"Native editor took a player shortcut");
            shortcut::translate(m,player,edit.bound(),lang);
            require(m.wParam==vk&&m.message==UINT(event),"Wrong shortcut with active layout");
            require((GetKeyState(VK_CONTROL)<0)==ctrl&&(GetKeyState(VK_SHIFT)<0)==shift,"Modifiers lost");
        }
    };
    chord(0x13,'R');chord(0x12,'E',false);chord(0x25,'K');chord(0x21,'F');chord(0x24,'J');
    chord(0x14,'T');chord(0x32,'M',true,true);chord(0x35,VK_OEM_2);chord(0x33,VK_OEM_COMMA);
    chord(0x2c,'Z',false);chord(0x2d,'X',false);chord(0x04,'3',true,true);
    printf("Layout %04x: player, search, room, mic, Remix and Pulse shortcut mapping passed\n",lang);
}
int installedInput(Host& host,bool type){
    auto& e=host.edit;
    ComPtr<ITfInputProcessorProfileMgr> mgr;
    check(CoCreateInstance(CLSID_TF_InputProcessorProfiles,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&mgr)));
    ComPtr<ITfInputProcessorProfiles> names;check(mgr.As(&names));
    ComPtr<IEnumTfInputProcessorProfiles> profiles;
    if(FAILED(mgr->EnumProfiles(0x042a,&profiles))||!profiles){puts("No Vietnamese TSF profile available");return 0;}
    TF_INPUTPROCESSORPROFILE p{}; ULONG got=0;int tested=0;
    while(profiles->Next(1,&p,&got)==S_OK&&got){
        if(p.dwProfileType!=TF_PROFILETYPE_INPUTPROCESSOR||p.catid!=GUID_TFCAT_TIP_KEYBOARD)continue;
        BSTR name=nullptr;
        names->GetLanguageProfileDescription(p.clsid,p.langid,p.guidProfile,&name);
        auto label=name?Str(name):L"Vietnamese";SysFreeString(name);
        printf("%s (flags %lu)\n",utf8(label).c_str(),p.dwFlags);
        if(!(p.dwFlags&TF_IPP_FLAG_ENABLED))continue;
        e.release();e.bind(GetParent(e.handle()),1,L"",false);
        auto hr=mgr->ActivateProfile(p.dwProfileType,p.langid,p.clsid,p.guidProfile,nullptr,
            TF_IPPMF_FORPROCESS|TF_IPPMF_DONTCARECURRENTINPUTLANGUAGE);
        if(FAILED(hr)){printf("Profile unavailable in test process: 0x%08lx\n",hr);continue;}
        pump(e,360);
        TF_INPUTPROCESSORPROFILE actual{};
        if(FAILED(mgr->GetActiveProfile(GUID_TFCAT_TIP_KEYBOARD,&actual))||actual.guidProfile!=p.guidProfile){
            puts("Activation deferred by the desktop");continue;
        }
        require(shortcut::vietnamese(shortcut::language()),"Vietnamese input layout unavailable");
        playerShortcuts(host);
        e.bind(GetParent(e.handle()),1,L"",false);pump(e,100);
        ComPtr<ITfThreadMgr> thread;check(CoCreateInstance(CLSID_TF_ThreadMgr,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&thread)));
        ComPtr<ITfDocumentMgr> document;ComPtr<ITfContext> context;
        thread->GetFocus(&document);
        if(document)document->GetTop(&context);
        BOOL isFocused=FALSE;thread->IsThreadFocus(&isFocused);
        ComPtr<ITfKeystrokeMgr> keys;check(thread.As(&keys));
        CLSID active{};auto keyhr=keys->GetForeground(&active);
        printf("Document %d context %d focus %d HWND focus %d, keys 0x%lx %08lx, SES 0x%llx\n",bool(document),bool(context),isFocused,
            GetFocus()==e.handle(),keyhr,active.Data1,SendMessageW(e.handle(),EM_GETEDITSTYLE,0,0));
        ComPtr<ITfCompartmentMgr> cm;
        thread.As(&cm);ComPtr<ITfCompartment> compartment;VARIANT var{};cm->GetCompartment(GUID_COMPARTMENT_KEYBOARD_OPENCLOSE,&compartment);
        auto khr=compartment->GetValue(&var);LANGID lang=0;
        names->GetCurrentLanguage(&lang);
        printf("Layout %p language %x keyboard hr %lx value vt %x %ld, foreground %d\n",GetKeyboardLayout(0),lang,khr,var.vt,var.lVal,GetForegroundWindow()==GetParent(e.handle()));
        VariantClear(&var);
        bool telex=label.contains(L"Telex")||p.guidProfile.Data1==0x5fb02ec5;
        if(document)thread->SetFocus(document.Get());
        e.focus();pump(e,350);
        thread->IsThreadFocus(&isFocused);
        if(!isFocused||GetForegroundWindow()!=GetParent(e.handle())||GetFocus()!=e.handle()){
            puts("TSF foreground focus unavailable, skipping installed typing test");continue;
        }
        auto phrase=telex?View(L"TIEENGS VIEETJ "):View(L"TIE6NG1 VIE6T5 ");
        if(type)typeScanCodes(e,phrase);
        else for(wchar_t ch:phrase)key(e,ch);
        e.update(true);
        if(!type&&e.contents==(telex?L"tieengs vieetj ":L"tie6ng1 vie6t5 ")){
            puts("Input processor ignored posted messages. Use --installed --type on an idle desktop.");
            continue;
        }
        require(e.contents==L"tiếng việt ","Vietnamese keystrokes did not compose");
        printf("Composed: %s\n",utf8(e.contents).c_str());
        // Exercise the transition from native composition back to player commands
        // with the installed Vietnamese input profile still selected.
        playerShortcuts(host);
        if(type){
            host.pressed.clear();host.released.clear();
            constexpr View notes=L"ZXAH17";
            typeScanCodes(e,notes);
            require(host.pressed==notes&&host.released==notes,"Player key lost after composition");
            puts("Live key-down and key-up after composition passed");
        }
        ++tested;
    }
    printf("Installed profiles successfully composed: %d\n",tested);
    return tested;
}
}
int wmain(int argc,wchar_t** argv)try{
    const bool real=argc>1&&View(argv[1])==L"--installed";
    const bool type=real&&argc==3&&View(argv[2])==L"--type";
    LASTINPUTINFO input{sizeof(input)};
    if(real&&(!GetLastInputInfo(&input)||GetTickCount()-input.dwTime<12000)){
        puts("Interactive desktop in use, skipping foreground typing test");return 77;
    }
    check(OleInitialize(nullptr));
    WNDCLASSW wc{};wc.lpfnWndProc=procedure;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"YadaMusic.Test.Text";
    RegisterClassW(&wc);
    HWND window=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"Text services",WS_POPUP,-3800,-3800,600,80,
        nullptr,nullptr,wc.hInstance,nullptr);
    require(window!=nullptr,"Missing host");
    ImmAssociateContext(window,nullptr);
    HWND previous=GetForegroundWindow();
    struct Restore {HWND previous,window;~Restore(){if(GetForegroundWindow()==window&&IsWindow(previous))SetForegroundWindow(previous);}} restore{previous,window};
    ShowWindow(window,real?SW_SHOW:SW_SHOWNOACTIVATE);
    if(real){ShowWindow(window,SW_SHOW);SetForegroundWindow(window);}
    int result=0;
    {
        Host host;SetWindowLongPtrW(window,GWLP_USERDATA,LONG_PTR(&host));
        auto& edit=host.edit;
        auto focus=GetFocus();
        require(!edit.prepare(window),"Preparing must not wait for the library");
        std::thread loader([&]{require(edit.preload(),"RichEdit preload failed");});
        loader.join();
        require(!edit.handle()&&!edit.bound(),"Loader created an owner-thread control");
        auto start=now();
        require(edit.prepare(window),"Editor was not prepared");
        auto prepared=edit.handle();
        auto warmed=now();
        require(prepared&&!edit.bound()&&!IsWindowVisible(prepared)&&GetFocus()==focus,"Idle editor stole focus");
        edit.bind(window,1,L"",false);edit.place({10,12,380,36},1,0);
        auto child=edit.handle();
        require(child==prepared&&edit.prepare(window)&&edit.handle()==child,"Bind replaced the idle editor");
        printf("Native editor prepared in %.3f ms, first bind and placement %.3f ms\n",
            (warmed-start)*1000,(now()-warmed)*1000);
        require(child&&GetFocus()==child,"Text focus lost");
        vietnameseShortcuts(window,child);
        editorShortcuts(host);
        if(shortcut::language()==0x0409||shortcut::vietnamese(shortcut::language())){
            playerShortcuts(host);edit.bind(window,1,L"",false);
        }
        if(real){
            if(!installedInput(host,type))result=77;
            edit.release();edit.bind(window,1,L"",false);
        }
        const View words=L"Tiếng Việt · Đắk Lắk · thư viện";
        for(wchar_t ch:words)SendMessageW(child,WM_CHAR,ch,1);
        require(edit.contents==words,"Unicode input lost");
        edit.select(0,5);require(edit.lo==0&&edit.hi==5,"Selection failed");
        edit.replace(L"Ngày mai");require(edit.contents==L"Ngày mai","Replacement failed");
        SendMessageW(child,WM_UNDO,0,0);require(edit.contents==words,"Undo failed");
        SendMessageW(child,EM_REDO,0,0);require(edit.contents==L"Ngày mai","Redo failed");
        SendMessageW(child,WM_IME_STARTCOMPOSITION,0,0);
        for(int frame=0;frame<52;frame++){
            edit.bind(window,1,L"unchanged",true);
            edit.place({10+frame,12,380+frame,36},1,float(frame));
        }
        require(edit.composing()&&edit.handle()==child&&edit.contents==L"Ngày mai","IME document reset");
        SendMessageW(child,WM_KEYDOWN,VK_RETURN,1);
        SendMessageW(child,WM_IME_ENDCOMPOSITION,0,0);
        SendMessageW(child,WM_KEYDOWN,VK_RETURN,1);
        SendMessageW(child,WM_KEYUP,VK_RETURN,0xc0000001);
        pump(edit);require(host.commands==0,"Composition Enter submitted");
        SendMessageW(child,WM_KEYDOWN,VK_RETURN,1);pump(edit);
        require(host.commands==1,"Search Enter lost");
        puts("Unicode, selection, undo, redo, 52 geometry updates and composition guard passed");
        
        edit.release();SetWindowLongPtrW(window,GWLP_USERDATA,0);
    }
    if(real&&GetForegroundWindow()==window&&IsWindow(previous))SetForegroundWindow(previous);DestroyWindow(window);OleUninitialize();return result;
}catch(const std::exception& e){puts(e.what());return 1;}
