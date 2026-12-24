// Exercise the same RichEdit HWND and message filtering as the player. No system
// input injection, clipboard changes, profile installation or session changes.
#include "ui/native_edit.h"
#include <msctf.h>
#include <richedit.h>
#include <oleauto.h>
#include <cstdio>
using namespace pm;
namespace {
struct Host { NativeEdit edit; unsigned commands{}; };
LRESULT CALLBACK procedure(HWND hwnd,UINT m,WPARAM w,LPARAM l){
    auto host=reinterpret_cast<Host*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(host){
        if(m==NativeEdit::command){++host->commands;return 0;}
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
            if(msg.message==WM_KEYDOWN)printf("%c(%d/%d) ",(char)msg.wParam,used,e.composing());
            if(used)continue;
            TranslateMessage(&msg); DispatchMessageW(&msg);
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
void installedInput(Host& host){
    auto& e=host.edit;
    ComPtr<ITfInputProcessorProfileMgr> mgr;
    check(CoCreateInstance(CLSID_TF_InputProcessorProfiles,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&mgr)));
    ComPtr<ITfInputProcessorProfiles> names;check(mgr.As(&names));
    ComPtr<IEnumTfInputProcessorProfiles> profiles;
    if(FAILED(mgr->EnumProfiles(0x042a,&profiles))||!profiles){puts("No Vietnamese TSF profile available");return;}
    TF_INPUTPROCESSORPROFILE p{}; ULONG got=0;int tested=0;
    while(profiles->Next(1,&p,&got)==S_OK&&got){
        if(p.dwProfileType!=TF_PROFILETYPE_INPUTPROCESSOR||p.catid!=GUID_TFCAT_TIP_KEYBOARD)continue;
        BSTR name=nullptr;
        names->GetLanguageProfileDescription(p.clsid,p.langid,p.guidProfile,&name);
        auto label=name?Str(name):L"Vietnamese";SysFreeString(name);
        printf("%s (flags %lu)\n",utf8(label).c_str(),p.dwFlags);
        if(!(p.dwFlags&TF_IPP_FLAG_ENABLED))continue;
        auto hr=mgr->ActivateProfile(p.dwProfileType,p.langid,p.clsid,p.guidProfile,nullptr,
            TF_IPPMF_FORPROCESS|TF_IPPMF_DONTCARECURRENTINPUTLANGUAGE);
        if(FAILED(hr)){printf("Profile unavailable in test process: 0x%08lx\n",hr);continue;}
        pump(e,360);
        TF_INPUTPROCESSORPROFILE actual{};
        if(FAILED(mgr->GetActiveProfile(GUID_TFCAT_TIP_KEYBOARD,&actual))||actual.guidProfile!=p.guidProfile){
            puts("Activation deferred by the desktop");continue;
        }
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
        for(wchar_t ch:telex?View(L"TIEENGS VIEETJ "):View(L"TIE6NG1 VIE6T5 ")){
            key(e,ch);
        }
        e.update(true);
        printf("Local key processing: %s\n",utf8(e.contents).c_str());
        require(e.contents==L"tiếng việt ","Vietnamese keystrokes did not compose");
        ++tested;
    }
    printf("Installed profiles successfully composed: %d\n",tested);
}
}
int wmain(int argc,wchar_t** argv)try{
    const bool real=argc>1&&View(argv[1])==L"--installed";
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
    HWND previous=GetForegroundWindow();
    struct Restore {HWND previous,window;~Restore(){if(GetForegroundWindow()==window&&IsWindow(previous))SetForegroundWindow(previous);}} restore{previous,window};
    ShowWindow(window,real?SW_SHOW:SW_SHOWNOACTIVATE);if(real)SetForegroundWindow(window);
    {
        Host host;SetWindowLongPtrW(window,GWLP_USERDATA,LONG_PTR(&host));
        auto& edit=host.edit;
        edit.bind(window,1,L"",false);edit.place({10,12,380,36},1,0);
        auto child=edit.handle();
        require(child&&GetFocus()==child,"Text focus lost");
        if(real){installedInput(host);edit.release();edit.bind(window,3,L"",false);}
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
    if(real&&GetForegroundWindow()==window&&IsWindow(previous))SetForegroundWindow(previous);DestroyWindow(window);OleUninitialize();return 0;
}catch(const std::exception& e){puts(e.what());return 1;}
