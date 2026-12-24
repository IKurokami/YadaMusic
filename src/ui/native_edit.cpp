#include "ui/native_edit.h"
#include "ui/shortcut_key.h"
#include <commctrl.h>
#include <imm.h>
#include <richedit.h>
#include <msctf.h>
#include <windowsx.h>
namespace pm {
struct NativeEdit::Services {
    ComPtr<ITfThreadMgr> thread;
    ComPtr<ITfKeystrokeMgr> keys;
    ComPtr<ITfMessagePump> pump;
    TfClientId id=TF_CLIENTID_NULL;
    Services(){
        if(SUCCEEDED(CoCreateInstance(CLSID_TF_ThreadMgr,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&thread)))&&
           SUCCEEDED(thread->Activate(&id))){
            thread.As(&keys); thread.As(&pump);
        }
    }
    ~Services(){if(thread&&id!=TF_CLIENTID_NULL)thread->Deactivate();}
    bool composing()const{
        ComPtr<ITfDocumentMgr> doc;ComPtr<ITfContext> ctx;
        ComPtr<ITfContextComposition> comps;ComPtr<IEnumITfCompositionView> entries;
        ComPtr<ITfCompositionView> first;ULONG count=0;
        return thread&&SUCCEEDED(thread->GetFocus(&doc))&&doc&&SUCCEEDED(doc->GetTop(&ctx))&&ctx&&
            SUCCEEDED(ctx.As(&comps))&&SUCCEEDED(comps->EnumCompositions(&entries))&&entries&&
            SUCCEEDED(entries->Next(1,&first,&count))&&count;
    }
};
NativeEdit::NativeEdit()=default;
NativeEdit::~NativeEdit(){
    if(child&&IsWindow(child))DestroyWindow(child);
    services.reset();if(font)DeleteObject(font);
    if(auto loaded=module.load())FreeLibrary(loaded);
}
bool NativeEdit::preload(){
    if(module.load())return true;
    auto loaded=LoadLibraryExW(L"Msftedit.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!loaded)return false;
    // A first keystroke can beat the background loader. Keep exactly
    // one module reference even when both requests reach LoadLibrary.
    HMODULE empty{};
    if(!module.compare_exchange_strong(empty,loaded))FreeLibrary(loaded);
    return true;
}
bool NativeEdit::prepare(HWND h){
    if(child)return true;
    if(!module.load())return false;
    try{create(h);}
    catch(const std::exception&){
        // Speculative preparation must not prevent startup. The next
        // explicit bind still has its normal initialization/error path.
        if(child)DestroyWindow(child);
        child=nullptr;services.reset();
    }
    return true;
}
void NativeEdit::create(HWND h){
    owner=h;
    if(!preload())throw std::runtime_error("Microsoft RichEdit is unavailable");
    services=std::make_unique<Services>();
    child=CreateWindowExW(0,MSFTEDIT_CLASS,L"",WS_CHILD|ES_LEFT|ES_AUTOHSCROLL|ES_NOHIDESEL,
        0,0,260,23,h,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!child)throw std::runtime_error("Unable to initialize text input");
    // Keep a nonzero, screen-positioned, focused native HWND for TSF, IMM and
    // external keyboard programs, while excluding its default GDI pixels.
    HRGN empty=CreateRectRgn(0,0,0,0);
    if(!SetWindowRgn(child,empty,FALSE)){DeleteObject(empty);throw std::runtime_error("Could not configure text input");}
    SendMessageW(child,EM_SETTEXTMODE,TM_PLAINTEXT|TM_MULTILEVELUNDO|TM_MULTICODEPAGE,0);
    SendMessageW(child,EM_EXLIMITTEXT,0,2048);
    SendMessageW(child,EM_SETUNDOLIMIT,100,0);
    SendMessageW(child,EM_SETEDITSTYLE,SES_USECTF,SES_USECTF|SES_NOIME);
    auto opts=SendMessageW(child,EM_GETLANGOPTIONS,0,0);
    SendMessageW(child,EM_SETLANGOPTIONS,0,(opts|IMF_IMEALWAYSSENDNOTIFY|IMF_IMECANCELCOMPLETE)&~IMF_AUTOKEYBOARD);
    SendMessageW(child,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,0);
    SendMessageW(child,EM_SETEVENTMASK,0,ENM_CHANGE|ENM_SELCHANGE);
    check(SetWindowSubclass(child,subclass,1,reinterpret_cast<DWORD_PTR>(this))?S_OK:E_FAIL);
}
void NativeEdit::bind(HWND h,int identity,View text,bool selectAll){
    if(token==identity&&child)return;
    if(!child)create(h);
    if(token)release();
    token=identity;installing=true;contents.assign(text);
    SetWindowTextW(child,contents.c_str());SendMessageW(child,EM_EMPTYUNDOBUFFER,0,0);
    ShowWindow(child,SW_SHOWNOACTIVATE);
    focus();
    select(selectAll?0:text.size(),text.size());
    installing=false;notify(false);
}
void NativeEdit::focus(){if(child&&IsWindowVisible(owner)&&GetFocus()!=child)SetFocus(child);}
void NativeEdit::select(size_t a,size_t b){
    if(!child||!token||composing())return;
    SendMessageW(child,EM_SETSEL,WPARAM(a),LPARAM(b));
    SendMessageW(child,EM_SCROLLCARET,0,0);notify(false);
}
void NativeEdit::replace(View value){
    if(!child||!token||composing())return;
    select(0,contents.size());Str text(value);SendMessageW(child,EM_REPLACESEL,TRUE,LPARAM(text.c_str()));
    notify(true);
}
void NativeEdit::release(){
    if(!token)return;
    if(GetFocus()==child)SetFocus(owner);
    token=0;ime=candidate=false;guardEnter=0;
    ShowWindow(child,SW_HIDE);
}
void NativeEdit::place(RECT r,float scale,float caretX){
    if(!child||!token)return;
    auto px=std::max(1,int(std::lround(15*scale)));
    if(fontSize!=px&&!ime){
        HFONT fresh=CreateFontW(-px,0,0,0,FW_MEDIUM,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH,L"Segoe UI");
        if(fresh){SendMessageW(child,WM_SETFONT,WPARAM(fresh),FALSE);if(font)DeleteObject(font);font=fresh;fontSize=px;}
    }
    bool moved=!EqualRect(&box,&r);
    if(moved){box=r;SetWindowPos(child,nullptr,r.left,r.top,std::max(1L,r.right-r.left),std::max(1L,r.bottom-r.top),SWP_NOZORDER|SWP_NOACTIVATE);}
    POINT caret{LONG(std::lround(caretX*scale)),0};
    if(GetFocus()!=child||(!moved&&lastCaret.x==caret.x&&!ime))return;
    lastCaret=caret;
    if(auto ctx=ImmGetContext(child)){
        COMPOSITIONFORM cf{};cf.dwStyle=CFS_POINT;cf.ptCurrentPos=caret;ImmSetCompositionWindow(ctx,&cf);
        CANDIDATEFORM form{};form.dwStyle=CFS_EXCLUDE;form.ptCurrentPos=caret;
        form.rcArea={caret.x,0,caret.x+2,r.bottom-r.top};ImmSetCandidateWindow(ctx,&form);
        ImmReleaseContext(child,ctx);
    }
}
bool NativeEdit::composing()const{
    if(!child||!token)return false;
    if(ime||candidate)return true;
    if(auto ctx=ImmGetContext(child)){
        bool live=ImmGetCompositionStringW(ctx,GCS_COMPSTR,nullptr,0)>0;
        ImmReleaseContext(child,ctx);if(live)return true;
    }
    return services&&services->composing();
}
void NativeEdit::update(bool text){notify(text);}
void NativeEdit::notify(bool text){
    if(!child||!token||installing)return;
    if(text){
        int n=std::clamp(GetWindowTextLengthW(child),0,2048);
        contents.resize(n+1);
        int count=GetWindowTextW(child,contents.data(),n+1);contents.resize(count);
    }
    CHARRANGE range{};SendMessageW(child,EM_EXGETSEL,0,LPARAM(&range));
    auto oldLo=lo,oldHi=hi;
    lo=std::min(size_t(range.cpMin),contents.size());hi=std::min(size_t(range.cpMax),contents.size());
    if(lo==hi)active=lo;
    else if(oldHi==hi&&lo!=oldLo)active=lo;
    else if(oldHi!=hi||oldLo!=lo)active=hi;
    if(changed&&(text||oldLo!=lo||oldHi!=hi))changed();
}
bool NativeEdit::poll(MSG& msg){
    BOOL received=FALSE;
    if(token&&services&&services->pump&&
        services->pump->PeekMessageW(&msg,nullptr,0,0,PM_REMOVE,&received)==S_OK)
        return received!=0;
    return PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)!=0;
}
bool NativeEdit::keystroke(const MSG& m){
    if(!token||m.hwnd!=child)return false;
    // Route search shortcuts before TSF can consume the key or translate
    // a Vietnamese tone mark. A live composition always gets first refusal.
    if(m.message==WM_KEYDOWN&&GetKeyState(VK_CONTROL)<0&&GetKeyState(VK_MENU)>=0){
        auto vk=shortcut::key(UINT(m.wParam),m.lParam,shortcut::language());
        if((vk=='K'||vk=='F')&&!composing()){
            PostMessageW(owner,command,vk,MAKELPARAM(TRUE,GetKeyState(VK_SHIFT)<0));
            return true;
        }
    }
    if(!services||!services->keys)return false;
    if(m.wParam==VK_RETURN){
        if(m.message==WM_KEYUP)guardEnter=0;
        if(m.message==WM_KEYDOWN&&composing())guardEnter=1;
    }
    BOOL used=FALSE;auto t=services->keys.Get();
    if(m.message==WM_KEYDOWN){
        if(SUCCEEDED(t->TestKeyDown(m.wParam,m.lParam,&used))&&used&&SUCCEEDED(t->KeyDown(m.wParam,m.lParam,&used)))return used;
    }else if(m.message==WM_KEYUP){
        if(SUCCEEDED(t->TestKeyUp(m.wParam,m.lParam,&used))&&used&&SUCCEEDED(t->KeyUp(m.wParam,m.lParam,&used)))return used;
    }
    return false;
}
LRESULT CALLBACK NativeEdit::subclass(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR data){
    auto& e=*reinterpret_cast<NativeEdit*>(data);
    switch(m){
    case WM_IME_STARTCOMPOSITION:e.ime=true;break;
    case WM_IME_ENDCOMPOSITION:e.ime=e.candidate=false;break;
    case WM_IME_NOTIFY:
        if(w==IMN_OPENCANDIDATE)e.candidate=true;
        if(w==IMN_CLOSECANDIDATE)e.candidate=false;
        break;
    case WM_SYSKEYDOWN:
    case WM_KEYDOWN:{
        bool ctrl=GetKeyState(VK_CONTROL)<0&&GetKeyState(VK_MENU)>=0,shift=GetKeyState(VK_SHIFT)<0;
        bool preview=e.token==1&&w==VK_F10&&shift&&!ctrl;
        if(m==WM_SYSKEYDOWN&&!preview)break;
        bool isCommand=preview||w==VK_RETURN||w==VK_ESCAPE||w==VK_TAB||w==VK_F11||
            (e.scrollKeys&&(w==VK_PRIOR||w==VK_NEXT||(e.contents.empty()&&(w==VK_HOME||w==VK_END))))||
            (ctrl&&(w=='K'||w=='F'))||((w==VK_UP||w==VK_DOWN)&&!shift&&!ctrl);
        if(isCommand){
            if(e.composing()){
                if(w==VK_RETURN)e.guardEnter=1;
                break;
            }
            if(w==VK_RETURN&&e.guardEnter)return 0;
            PostMessageW(e.owner,command,w,MAKELPARAM(ctrl,shift));return 0;
        }
        break;
    }
    case WM_KEYUP:if(w==VK_RETURN)e.guardEnter=0;break;
    case WM_CHAR:
        if(w==VK_RETURN||w==VK_TAB||w==VK_ESCAPE||w==11||w==6)return 0;
        break;
    case WM_NCDESTROY:
        RemoveWindowSubclass(h,subclass,id);e.child=nullptr;return DefSubclassProc(h,m,w,l);
    }
    auto value=DefSubclassProc(h,m,w,l);
    if(m==WM_IME_COMPOSITION||m==WM_IME_ENDCOMPOSITION||m==WM_CHAR||m==WM_PASTE||m==WM_CUT||
       m==WM_UNDO||m==EM_REDO||m==WM_KEYUP)e.notify(true);
    return value;
}
}
