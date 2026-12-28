// SPDX-License-Identifier: GPL-3.0-only
#include "ui/portato.h"
#include <WebView2.h>
#include <wrl/event.h>

namespace pm {
namespace {
using Microsoft::WRL::Callback;
constexpr auto page=L"https://lyrics.api.dacubeking.com/challenge";
constexpr auto title=L"YadaMusic.Portato";
constexpr UINT complete=WM_APP+1,interaction=WM_APP+2;
struct DialogState:std::enable_shared_from_this<DialogState>{
    HWND window{};
    ComPtr<ICoreWebView2Controller> controller;
    std::function<void(Str)> done;
    Str proof;
    void finish(){if(window)PostMessageW(window,complete,0,0);}
    static LRESULT CALLBACK dispatch(HWND h,UINT msg,WPARAM w,LPARAM l){
        using Hold=std::shared_ptr<DialogState>;
        auto hold=reinterpret_cast<Hold*>(GetWindowLongPtrW(h,GWLP_USERDATA));
        if(msg==WM_NCCREATE){
            auto init=static_cast<CREATESTRUCTW*>(reinterpret_cast<void*>(l));
            hold=new(std::nothrow) Hold(*static_cast<Hold*>(init->lpCreateParams));
            if(!hold)return FALSE;
            SetWindowLongPtrW(h,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(hold));
            (*hold)->window=h;
        }
        if(hold){
            auto self=*hold;
            if(msg==WM_SIZE&&self->controller){
                RECT rc{};GetClientRect(h,&rc);self->controller->put_Bounds(rc);
            }
            if(msg==interaction||(msg==WM_TIMER&&w==2)){
                KillTimer(h,2);
                HWND owner=GetWindow(h,GW_OWNER);
                if(IsWindowVisible(owner)&&!IsIconic(owner))ShowWindow(h,SW_SHOWNOACTIVATE);
                return 0;
            }
            if(msg==WM_CLOSE||msg==WM_TIMER||msg==complete){
                auto done=std::move(self->done);
                DestroyWindow(h);
                if(done)try{done(std::move(self->proof));}catch(...){}
                return 0;
            }
            if(msg==WM_NCDESTROY){
                self->window=nullptr;
                SetWindowLongPtrW(h,GWLP_USERDATA,0);
                if(self->controller)self->controller->Close();
                delete hold;
            }
        }
        return DefWindowProcW(h,msg,w,l);
    }
    void attach(ICoreWebView2Controller* ctl){
        controller=ctl;
        RECT rc{};GetClientRect(window,&rc);
        check(controller->put_Bounds(rc));
        ComPtr<ICoreWebView2> web;
        check(controller->get_CoreWebView2(&web));
        EventRegistrationToken registration{};
        check(web->add_NavigationStarting(Callback<ICoreWebView2NavigationStartingEventHandler>(
            [](ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs* args)->HRESULT{
                LPWSTR url{};args->get_Uri(&url);
                if(!url||View(url)!=page)args->put_Cancel(TRUE);
                CoTaskMemFree(url);return S_OK;
            }).Get(),&registration));
        check(web->add_NewWindowRequested(Callback<ICoreWebView2NewWindowRequestedEventHandler>(
            [](ICoreWebView2*,ICoreWebView2NewWindowRequestedEventArgs* args)->HRESULT{
                return args->put_Handled(TRUE);
            }).Get(),&registration));
        check(web->add_WebMessageReceived(Callback<ICoreWebView2WebMessageReceivedEventHandler>(
            [weak=weak_from_this()](ICoreWebView2*,ICoreWebView2WebMessageReceivedEventArgs* args)->HRESULT{
                auto self=weak.lock();
                if(!self||!self->window)return S_OK;
                LPWSTR url{},text{};
                args->get_Source(&url);
                if(url&&View(url)==page&&SUCCEEDED(args->TryGetWebMessageAsString(&text))&&text){
                    try{
                        if(View(text)==L"interaction")PostMessageW(self->window,interaction,0,0);
                        else{
                            if(View(text).size()<=4096)self->proof=text;
                            self->finish();
                        }
                    }catch(...){}
                }
                CoTaskMemFree(url);CoTaskMemFree(text);return S_OK;
            }).Get(),&registration));
        // Aeri's before-interactive notification (turnstile.rs, 8050c35d).
        // Receive only the official page's own completion message. All
        // verification, including any required clicks, stays in its widget.
        constexpr auto listen=LR"JS(
            if (window === window.top && location.href === "https://lyrics.api.dacubeking.com/challenge") {
                window.yadaShowVerification = () => window.chrome.webview.postMessage("interaction");
                document.addEventListener("DOMContentLoaded", () => {
                    const widget = document.querySelector(".cf-turnstile");
                    if (widget && !widget.hasAttribute("data-before-interactive-callback"))
                        widget.setAttribute("data-before-interactive-callback", "yadaShowVerification");
                });
                window.addEventListener("message", e => {
                    if (e.source !== window || e.origin !== location.origin) return;
                    if (e.data?.type === "turnstile-timeout" || e.data?.type === "turnstile-expired")
                        window.chrome.webview.postMessage("");
                    if (e.data?.type === "turnstile-token" && typeof e.data.token === "string")
                        window.chrome.webview.postMessage(e.data.token);
                });
            }
        )JS";
        check(web->AddScriptToExecuteOnDocumentCreated(listen,
            Callback<ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler>(
                [weak=weak_from_this()](HRESULT status,LPCWSTR)->HRESULT{
                    auto self=weak.lock();
                    if(!self||!self->window)return S_OK;
                    ComPtr<ICoreWebView2> view;
                    if(FAILED(status)||FAILED(self->controller->get_CoreWebView2(&view))||
                       FAILED(view->Navigate(page)))self->finish();
                    return S_OK;
                }).Get()));
        check(controller->put_IsVisible(TRUE));
        // The official challenge uses appearance=interaction-only. Give it
        // time to complete, then expose its UI if it still needs the listener.
        SetTimer(window,2,15000,nullptr);
    }
};
}
bool openPortato(HWND owner,const fs::path& profile,std::function<void(Str)> done){
    if(GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE",nullptr,0))return false;
    if(auto open=FindWindowW(title,nullptr);open&&GetWindow(open,GW_OWNER)==owner){
        return false;
    }
    WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);
    wc.lpfnWndProc=DialogState::dispatch;wc.lpszClassName=title;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return false;
    auto state=std::make_shared<DialogState>();state->done=std::move(done);
    int dpi=GetDpiForWindow(owner);
    int width=MulDiv(400,dpi,96),height=MulDiv(195,dpi,96);
    RECT r{};GetWindowRect(owner,&r);
    auto window=CreateWindowExW(WS_EX_DLGMODALFRAME,title,L"YadaMusic · Verify lyrics · Better Lyrics",
        WS_CAPTION|WS_SYSMENU|WS_POPUP,(r.left+r.right-width)/2,(r.top+r.bottom-height)/2,
        width,height,owner,nullptr,wc.hInstance,&state);
    if(!window)return false;
    SetTimer(window,1,120000,nullptr);
    auto result=CreateCoreWebView2EnvironmentWithOptions(nullptr,(profile/L"Portato.WebView2").c_str(),nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [state](HRESULT hr,ICoreWebView2Environment* env)->HRESULT{
                if(!state->window)return S_OK;
                if(FAILED(hr)||!env||FAILED(env->CreateCoreWebView2Controller(state->window,
                    Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                        [state](HRESULT code,ICoreWebView2Controller* ctl)->HRESULT{
                            if(!state->window)return S_OK;
                            if(FAILED(code)||!ctl)state->finish();
                            else try{state->attach(ctl);}catch(...){state->finish();}
                            return S_OK;
                        }).Get())))state->finish();
                return S_OK;
            }).Get());
    if(FAILED(result)){DestroyWindow(window);return false;}
    return true;
}
}
