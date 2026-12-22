// SPDX-License-Identifier: GPL-3.0-only
#include "ui/music_site.h"
#include <WebView2.h>
#include <WebView2EnvironmentOptions.h>
#include <wrl/event.h>
#include <wrl/implements.h>
#include <shellapi.h>

namespace pm {
using Microsoft::WRL::Callback;
using Microsoft::WRL::ClassicCom;
using Microsoft::WRL::Make;
using Microsoft::WRL::RuntimeClass;
using Microsoft::WRL::RuntimeClassFlags;
namespace {
constexpr auto cls=L"PixelMusic.YouTubeMusic";
constexpr UINT closeLater=WM_APP+60;
constexpr WORD backId=100,browserId=101,refreshId=102;
constexpr UINT_PTR waitId=1;
constexpr auto loginStartUrl=L"https://accounts.google.com/ServiceLogin?service=youtube&continue=https%3A%2F%2Fmusic.youtube.com%2F";
// Disable DeviceBoundSessions so Google issues portable session cookies instead of
// binding __Secure-1PSIDRTS to the WebView2 profile key (mirrors ytm-rs proxy.rs).
constexpr auto unboundArgs=L"--disable-features=msWebOOUI,msPdfOOUI,msSmartScreenProtection,DeviceBoundSessions,EnableBoundSessionCredentials,DeviceBoundSessionsFederatedRegistration,DeviceBoundSessionsForRestrictedSites,EnableBoundSessionCredentialsContinuity";
Str hostOf(View uri){
    if(!uri.starts_with(L"https://")||uri.find_first_of(L" \t\n\r\\")!=uri.npos||uri.contains(wchar_t(0)))return {};
    auto end=uri.find_first_of(L"/?#",8);
    auto authority=uri.substr(8,end==uri.npos?uri.npos:end-8);
    if(authority.empty()||authority.contains(L'@'))return {};
    if(authority.ends_with(L":443"))authority.remove_suffix(4);
    if(authority.empty()||authority.front()==L'.'||authority.back()==L'.'||authority.contains(L".."))return {};
    Str out;
    out.reserve(authority.size());
    for(wchar_t c:authority){
        if(c>=L'A'&&c<=L'Z')out.push_back(wchar_t(c-L'A'+L'a'));
        else if((c>=L'a'&&c<=L'z')||(c>=L'0'&&c<=L'9')||c==L'.'||c==L'-')out.push_back(c);
        else return {};
    }
    return out;
}
bool isCountryCode(View label){
    return label.size()==2&&label[0]>=L'a'&&label[0]<=L'z'&&label[1]>=L'a'&&label[1]<=L'z';
}
// Matches official Google sign-in domains including regional ccTLDs (e.g.
// accounts.google.com.vn, google.co.jp, google.de), modeled on ytm-rs proxy.rs.
bool isGoogleBase(View domain){
    if(domain==L"google.com")return true;
    if(!domain.starts_with(L"google."))return false;
    auto rest=domain.substr(7);
    if(isCountryCode(rest))return true;
    if(rest.starts_with(L"com.")&&isCountryCode(rest.substr(4)))return true;
    if(rest.starts_with(L"co.")&&isCountryCode(rest.substr(3)))return true;
    return false;
}
bool isGoogleSignInHost(View host){
    if(host==L"families.google.com")return true;
    for(View prefix:{L"accounts.",L"consent.",L"myaccount.",L"gds.",L"www."}){
        if(host.starts_with(prefix)&&isGoogleBase(host.substr(prefix.size())))return true;
    }
    return false;
}
Str safeHostLabel(View uri){
    auto h=hostOf(uri);
    if(!h.empty()){
        if(h.size()>80)h.resize(80);
        return h;
    }
    auto end=uri.find_first_of(L":/?#",0);
    auto scheme=uri.substr(0,end==uri.npos?std::min<size_t>(uri.size(),24):std::min<size_t>(end,24));
    Str out;
    for(wchar_t c:scheme){
        if((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'+'||c==L'.')out.push_back(c);
    }
    return out;
}
}
bool MusicSite::allowed(View url,bool initial){
    auto host=hostOf(url);
    if(host.empty())return false;
    if(host==L"music.youtube.com"||host==L"accounts.google.com")return true;
    if(initial)return false;
    return host==L"www.youtube.com"||host==L"youtube.com"||
           host==L"accounts.youtube.com"||host==L"consent.youtube.com"||
           isGoogleSignInHost(host);
}

struct MusicSite::State:std::enable_shared_from_this<State>{
    HWND owner{},window{},back{},browser{},refresh{};
    fs::path folder;
    Notify notify;
    Str startUrl,problem,hostname,profileName;
    bool clearing{},visible{},signingIn{},signedDone{},dark{},shown{},waiting{};
    UINT64 navigation{};
    unsigned generation{};
    ComPtr<ICoreWebView2Controller> controller;
    ComPtr<ICoreWebView2> web;

    void send(Event event,View text={})noexcept{
        try{if(notify)notify(event,text);}catch(...){}
    }
    int px(int n)const{return MulDiv(n,int(GetDpiForWindow(window)),96);}
    COLORREF background()const{return dark?RGB(26,27,36):RGB(246,246,255);}
    COLORREF textColor()const{return dark?RGB(235,234,249):RGB(29,32,50);}
    COLORREF accent()const{return dark?RGB(183,195,255):RGB(51,72,174);}
    void status(){
        if(!window||clearing)return;
        if(back){
            BOOL can=FALSE;
            if(web)web->get_CanGoBack(&can);
            EnableWindow(back,can&&problem.empty());
        }
        if(refresh)SetWindowTextW(refresh,problem.empty()?L"Reload":L"Try again");
        InvalidateRect(window,nullptr,FALSE);
    }
    void opening(){
        if(clearing)return;
        waiting=true;problem.clear();
        SetTimer(window,waitId,25000,nullptr);status();
        send(Event::Opening);
    }
    void reveal(){
        if(!window||!controller||!problem.empty()||clearing)return;
        waiting=false;KillTimer(window,waitId);
        if(!shown&&visible){
            controller->put_IsVisible(TRUE);
            if(GetForegroundWindow()==window)controller->MoveFocus(COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
        }
        shown=true;status();
    }
    void failure(View detail=L"Couldn’t open YouTube Music. Try again or use your browser."){
        if(window){
            KillTimer(window,waitId);
            waiting=shown=false;problem=detail;
            if(controller)controller->put_IsVisible(FALSE);
            status();
            if(clearing)PostMessageW(window,closeLater,generation,0);
        }
        send(Event::Error,detail);
    }
    void failure(View stage,HRESULT hr){
        View help=hr==HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)?L"Update Microsoft Edge or use your default browser":
            hr==E_ACCESSDENIED?L"Couldn’t access website data":stage;
        failure(std::format(L"{} (0x{:08X})",help,unsigned(hr)));
    }
    void text(HDC dc,View value,RECT r,int height,int weight,COLORREF color,UINT flags){
        auto font=CreateFontW(-px(height),0,0,0,weight,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
        auto old=SelectObject(dc,font);
        SetBkMode(dc,TRANSPARENT);SetTextColor(dc,color);
        DrawTextW(dc,value.data(),int(value.size()),&r,flags|DT_NOPREFIX);
        SelectObject(dc,old);DeleteObject(font);
    }
    void paint(){
        PAINTSTRUCT ps{};
        auto dc=BeginPaint(window,&ps);
        RECT client{};GetClientRect(window,&client);
        auto fill=CreateSolidBrush(background());FillRect(dc,&ps.rcPaint,fill);DeleteObject(fill);
        if(!shown&&!clearing){
            int cx=client.right/2,cy=client.bottom/2;
            auto mark=CreateSolidBrush(accent());
            auto old=SelectObject(dc,mark),pen=SelectObject(dc,GetStockObject(NULL_PEN));
            for(int i=-2;i<=2;++i){
                int x=cx+px(i*12),h=px(i==0?29:std::abs(i)==1?20:10);
                RoundRect(dc,x-px(4),cy-px(65)-h,x+px(4),cy-px(65)+h,px(8),px(8));
            }
            SelectObject(dc,pen);SelectObject(dc,old);DeleteObject(mark);
            View title=!problem.empty()?L"Couldn’t open this page":signingIn?L"Opening sign-in…":L"Opening YouTube Music…";
            text(dc,title,{px(14),cy-px(16),client.right-px(14),cy+px(22)},23,650,textColor(),DT_CENTER|DT_SINGLELINE);
            View note=problem.empty()?L"Connecting to YouTube Music":View(problem);
            text(dc,note,{px(24),cy+px(29),client.right-px(24),cy+px(111)},15,450,textColor(),DT_CENTER|DT_WORDBREAK);
        }
        EndPaint(window,&ps);
    }
    void drawButton(const DRAWITEMSTRUCT& b){
        auto r=b.rcItem;
        auto dc=b.hDC;
        bool emphasis=b.CtlID==browserId;
        COLORREF color=emphasis?accent():dark?RGB(50,54,78):RGB(226,230,255);
        auto paper=CreateSolidBrush(background());FillRect(dc,&r,paper);DeleteObject(paper);
        if(b.itemState&ODS_SELECTED)InflateRect(&r,-px(2),-px(2));
        auto fill=CreateSolidBrush(color);
        auto old=SelectObject(dc,fill),pen=SelectObject(dc,GetStockObject(NULL_PEN));
        RoundRect(dc,r.left,r.top,r.right,r.bottom,px(30),px(30));
        SelectObject(dc,pen);SelectObject(dc,old);DeleteObject(fill);
        wchar_t title[64]{};GetWindowTextW(b.hwndItem,title,64);
        text(dc,title,r,14,600,b.itemState&ODS_DISABLED?RGB(121,125,146):emphasis?background():textColor(),
            DT_CENTER|DT_SINGLELINE|DT_VCENTER);
        if(b.itemState&ODS_FOCUS){InflateRect(&r,-px(6),-px(5));DrawFocusRect(dc,&r);}
    }
    void size(){
        if(!window)return;
        RECT bounds{};GetClientRect(window,&bounds);
        if(!clearing&&back){
            MoveWindow(back,px(12),px(9),px(76),px(35),TRUE);
            MoveWindow(refresh,px(92),px(9),px(95),px(35),TRUE);
            MoveWindow(browser,bounds.right-px(167),px(9),px(155),px(35),TRUE);
            bounds.top=px(53);
        }
        if(controller&&bounds.right>0&&bounds.bottom>bounds.top)controller->put_Bounds(bounds);
        if(!shown)InvalidateRect(window,nullptr,FALSE);
    }
    void discardProfile(){
        if(!web||!profileName.starts_with(L"pm_"))return;
        ComPtr<ICoreWebView2_13> v;
        ComPtr<ICoreWebView2Profile> profile;
        ComPtr<ICoreWebView2Profile8> deletable;
        if(SUCCEEDED(web.As(&v))&&SUCCEEDED(v->get_Profile(&profile))&&SUCCEEDED(profile.As(&deletable))&&
           SUCCEEDED(deletable->Delete()))return;
        ComPtr<ICoreWebView2_2> browser2;
        ComPtr<ICoreWebView2CookieManager> cookies;
        if(SUCCEEDED(web.As(&browser2))&&SUCCEEDED(browser2->get_CookieManager(&cookies)))cookies->DeleteAllCookies();
    }
    void release(){
        ++generation;
        KillTimer(window,waitId);
        if(signingIn&&!signedDone)discardProfile();
        if(controller)controller->Close();
        web.Reset();controller.Reset();
        window=back=browser=refresh=nullptr;
        startUrl.clear();hostname.clear();problem.clear();
        clearing=signingIn=signedDone=visible=shown=waiting=false;
        navigation=0;
        send(Event::Closed);
    }
    static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){
        auto self=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
        if(msg==WM_NCCREATE){
            self=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
            self->window=hwnd;
            SetWindowLongPtrW(hwnd,GWLP_USERDATA,LONG_PTR(self));
        }
        if(!self)return DefWindowProcW(hwnd,msg,w,l);
        switch(msg){
        case WM_PAINT:self->paint();return 0;
        case WM_ERASEBKGND:return 1;
        case WM_DRAWITEM:
            if(w==backId||w==browserId||w==refreshId){
                self->drawButton(*reinterpret_cast<DRAWITEMSTRUCT*>(l));return TRUE;
            }
            break;
        case WM_TIMER:
            if(w==waitId&&self->waiting)self->failure(L"The page took too long to load. Try again or open it in your browser.");
            return 0;
        case WM_SIZE:self->size();return 0;
        case WM_MOVE:if(self->controller)self->controller->NotifyParentWindowPositionChanged();break;
        case WM_GETMINMAXINFO:reinterpret_cast<MINMAXINFO*>(l)->ptMinTrackSize={self->px(408),self->px(389)};return 0;
        case WM_DPICHANGED:{
            auto box=reinterpret_cast<RECT*>(l);
            SetWindowPos(hwnd,nullptr,box->left,box->top,box->right-box->left,box->bottom-box->top,SWP_NOZORDER|SWP_NOACTIVATE);
            self->size();return 0;
        }
        case WM_COMMAND:
            if(LOWORD(w)==backId&&self->web)self->web->GoBack();
            if(LOWORD(w)==refreshId){
                if(self->web&&self->problem.empty()){
                    self->opening();
                    if(FAILED(self->web->Reload()))self->failure(L"Could not reload this page");
                }else if(!self->problem.empty()){
                    auto url=self->startUrl;
                    bool login=self->signingIn,show=self->visible;
                    self->signingIn=false; // Retry in the same profile.
                    DestroyWindow(hwnd);
                    self->begin(std::move(url),false,show,login,self->profileName);
                }
                return 0;
            }
            if(LOWORD(w)==browserId&&MusicSite::allowed(self->startUrl,true)){
                if(INT_PTR(ShellExecuteW(hwnd,L"open",self->startUrl.c_str(),nullptr,nullptr,SW_SHOWNORMAL))>32)
                    PostMessageW(hwnd,closeLater,self->generation,0);
                else self->send(Event::Error,L"Set a default browser to open YouTube Music");
            }
            return 0;
        case WM_SETFOCUS:
            if(self->controller&&self->visible&&self->shown)self->controller->MoveFocus(COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
            break;
        case closeLater:if(w==self->generation)DestroyWindow(hwnd);return 0;
        case WM_CLOSE:DestroyWindow(hwnd);return 0;
        case WM_DESTROY:self->release();return 0;
        case WM_NCDESTROY:SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);break;
        }
        return DefWindowProcW(hwnd,msg,w,l);
    }
    void clearProfile(){
        ComPtr<ICoreWebView2_13> v;
        ComPtr<ICoreWebView2Profile> profile;
        ComPtr<ICoreWebView2Profile2> clearable;
        if(FAILED(web.As(&v))||FAILED(v->get_Profile(&profile))||FAILED(profile.As(&clearable))){
            failure(L"Update the browser component to clear website data");return;
        }
        auto completed=Callback<ICoreWebView2ClearBrowsingDataCompletedHandler>(
            [weak=weak_from_this(),id=generation](HRESULT result)->HRESULT{
                if(auto s=weak.lock();s&&id==s->generation){
                    if(FAILED(result))s->failure(L"clearing website data",result);
                    else{
                        s->discardProfile();
                        s->send(Event::Cleared);
                        if(s->window)PostMessageW(s->window,closeLater,id,0);
                    }
                }
                return S_OK;
            });
        if(auto code=clearable->ClearBrowsingDataAll(completed.Get());FAILED(code))failure(L"clearing website data",code);
    }
    void checkLoginCookies(){
        if(!signingIn||signedDone||!web)return;
        LPWSTR src{};
        bool onMusic=SUCCEEDED(web->get_Source(&src))&&src&&hostOf(src)==L"music.youtube.com";
        CoTaskMemFree(src);
        if(!onMusic)return;
        ComPtr<ICoreWebView2_2> v2;
        ComPtr<ICoreWebView2CookieManager> mgr;
        if(FAILED(web.As(&v2))||FAILED(v2->get_CookieManager(&mgr)))return;
        auto weak=weak_from_this();
        auto id=generation;
        mgr->GetCookies(L"https://music.youtube.com/",Callback<ICoreWebView2GetCookiesCompletedHandler>(
          [weak,id](HRESULT hr,ICoreWebView2CookieList* list)->HRESULT{
            auto s=weak.lock();
            if(!s||id!=s->generation||s->signedDone||FAILED(hr)||!list)return S_OK;
            UINT count=0;
            if(FAILED(list->get_Count(&count)))return S_OK;
            bool hasSapisid=false;
            Str header;
            for(UINT i=0;i<count;++i){
                ComPtr<ICoreWebView2Cookie> c;
                if(FAILED(list->GetValueAtIndex(i,&c))||!c)continue;
                LPWSTR name{},val{};
                if(SUCCEEDED(c->get_Name(&name))&&SUCCEEDED(c->get_Value(&val))&&name&&val){
                    View n(name),v(val);
                    if((n==L"SAPISID"||n==L"__Secure-1PAPISID")&&!v.empty())hasSapisid=true;
                    if(!n.empty()){
                        if(!header.empty())header+=L"; ";
                        header+=n;header+=L'=';header+=v;
                    }
                }
                if(val)SecureZeroMemory(val,wcslen(val)*sizeof(wchar_t));
                CoTaskMemFree(name);CoTaskMemFree(val);
            }
            if(hasSapisid&&!header.empty()){
                s->signedDone=true;
                s->send(Event::SignedIn,header);
                SecureZeroMemory(header.data(),header.size()*sizeof(wchar_t));
                if(s->window)PostMessageW(s->window,closeLater,id,0);
            }else if(!header.empty()){
                SecureZeroMemory(header.data(),header.size()*sizeof(wchar_t));
            }
            return S_OK;
          }).Get());
    }
    void created(ICoreWebView2Controller* view){
        controller=view;
        check(controller->get_CoreWebView2(&web));
        if(clearing){clearProfile();return;}
        ComPtr<ICoreWebView2Settings> settings;
        check(web->get_Settings(&settings));
        check(settings->put_IsWebMessageEnabled(FALSE));
        check(settings->put_AreHostObjectsAllowed(FALSE));
        check(settings->put_AreDevToolsEnabled(FALSE));
        ComPtr<ICoreWebView2Settings4> privacy;
        if(SUCCEEDED(settings.As(&privacy))){
            privacy->put_IsPasswordAutosaveEnabled(FALSE);
            privacy->put_IsGeneralAutofillEnabled(FALSE);
        }
        EventRegistrationToken token{};
        auto weak=weak_from_this();
        auto id=generation;
        check(web->add_NavigationStarting(Callback<ICoreWebView2NavigationStartingEventHandler>(
          [weak,id](ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs* args)->HRESULT{
            auto self=weak.lock();
            LPWSTR uri{};
            HRESULT uriHr=args->get_Uri(&uri);
            if(!self||id!=self->generation||FAILED(uriHr)||!uri||!MusicSite::allowed(uri)){
                args->put_Cancel(TRUE);
                if(self&&id==self->generation){
                    BOOL redirected=FALSE,userInitiated=TRUE;
                    args->get_IsRedirected(&redirected);
                    args->get_IsUserInitiated(&userInitiated);
                    if(!self->shown){
                        self->failure(L"This page must open in your browser.");
                    }else if(self->signingIn&&(redirected||!userInitiated)){
                        auto label=(SUCCEEDED(uriHr)&&uri)?safeHostLabel(uri):Str{};
                        self->failure(label.empty()
                            ?Str(L"Sign-in was redirected to an unsupported page. Try again or use your browser.")
                            :std::format(L"Sign-in was redirected to an unsupported page ({}). Try again or use your browser.",label));
                    }
                }
            }else{
                args->get_NavigationId(&self->navigation);
                auto name=hostOf(uri);
                self->hostname=name;
                if(!self->shown)self->opening();
                auto title=std::format(L"{}  —  YouTube Music  ·  Pixel Music",name);
                SetWindowTextW(self->window,title.c_str());
            }
            CoTaskMemFree(uri);return S_OK;
          }).Get(),&token));
        check(web->add_NewWindowRequested(Callback<ICoreWebView2NewWindowRequestedEventHandler>(
          [weak,id](ICoreWebView2* page,ICoreWebView2NewWindowRequestedEventArgs* args)->HRESULT{
              args->put_Handled(TRUE);
              auto s=weak.lock();BOOL clicked=FALSE;
              if(!s||id!=s->generation||FAILED(args->get_IsUserInitiated(&clicked))||!clicked)return S_OK;
              LPWSTR target{};
              if(SUCCEEDED(args->get_Uri(&target))&&target&&MusicSite::allowed(target))page->Navigate(target);
              CoTaskMemFree(target);return S_OK;
          }).Get(),&token));
        ComPtr<ICoreWebView2_2> document;
        if(SUCCEEDED(web.As(&document))){
            check(document->add_DOMContentLoaded(Callback<ICoreWebView2DOMContentLoadedEventHandler>(
                [weak,id](ICoreWebView2*,ICoreWebView2DOMContentLoadedEventArgs* args)->HRESULT{
                    UINT64 nav{};
                    if(auto s=weak.lock();s&&s->generation==id&&SUCCEEDED(args->get_NavigationId(&nav))&&nav==s->navigation){
                        s->reveal();
                        s->checkLoginCookies();
                    }
                    return S_OK;
                }).Get(),&token));
        }
        check(web->add_SourceChanged(Callback<ICoreWebView2SourceChangedEventHandler>(
          [weak,id](ICoreWebView2*,ICoreWebView2SourceChangedEventArgs*)->HRESULT{
              if(auto s=weak.lock();s&&id==s->generation)s->checkLoginCookies();
              return S_OK;
          }).Get(),&token));
        check(web->add_ProcessFailed(Callback<ICoreWebView2ProcessFailedEventHandler>(
          [weak,id](ICoreWebView2*,ICoreWebView2ProcessFailedEventArgs* args)->HRESULT{
            COREWEBVIEW2_PROCESS_FAILED_KIND kind{};
            if(auto s=weak.lock();s&&id==s->generation&&SUCCEEDED(args->get_ProcessFailedKind(&kind))&&
                (kind==COREWEBVIEW2_PROCESS_FAILED_KIND_BROWSER_PROCESS_EXITED||
                 kind==COREWEBVIEW2_PROCESS_FAILED_KIND_RENDER_PROCESS_EXITED))
                s->failure(L"The page stopped responding. Choose Try again to reopen it.");
            return S_OK;
          }).Get(),&token));
        check(web->add_HistoryChanged(Callback<ICoreWebView2HistoryChangedEventHandler>(
          [weak,id](ICoreWebView2*,IUnknown*)->HRESULT{
              if(auto s=weak.lock();s&&id==s->generation){s->status();s->checkLoginCookies();}
              return S_OK;
          }).Get(),&token));
        check(web->add_NavigationCompleted(Callback<ICoreWebView2NavigationCompletedEventHandler>(
          [weak,id](ICoreWebView2* page,ICoreWebView2NavigationCompletedEventArgs* args)->HRESULT{
            if(auto s=weak.lock();s&&id==s->generation){
                UINT64 nav{};
                if(SUCCEEDED(args->get_NavigationId(&nav))&&nav!=s->navigation)return S_OK;
                BOOL success=FALSE;args->get_IsSuccess(&success);
                COREWEBVIEW2_WEB_ERROR_STATUS error{};args->get_WebErrorStatus(&error);
                ComPtr<ICoreWebView2NavigationCompletedEventArgs2> status;
                int code{};
                if(SUCCEEDED(args->QueryInterface(IID_PPV_ARGS(&status))))status->get_HttpStatusCode(&code);
                if(success&&(!code||(code>=200&&code<400))){
                    s->reveal();
                    LPWSTR current{};
                    if(SUCCEEDED(page->get_Source(&current))&&current){
                        auto host=hostOf(current);
                        if(s->shown&&MusicSite::allowed(current))s->send(Event::Ready,host);
                        if(host==L"music.youtube.com")s->checkLoginCookies();
                    }
                    CoTaskMemFree(current);
                }else if(error!=COREWEBVIEW2_WEB_ERROR_STATUS_OPERATION_CANCELED)
                    s->failure(std::format(L"Couldn’t load YouTube Music (HTTP {}, status {})",code,int(error)));
            }
            return S_OK;
          }).Get(),&token));
        size();
        check(controller->put_IsVisible(FALSE));
        check(web->Navigate(startUrl.c_str()));
    }
    void begin(Str target,bool clear,bool show,bool login,Str selectedProfile){
        if(!clear&&!MusicSite::allowed(target,true)){send(Event::Error,L"Invalid YouTube Music address");return;}
        if(clearing){send(Event::Error,L"Please wait for website data to clear");return;}
        if(window&&(clear||visible!=show||!problem.empty()||selectedProfile!=profileName))DestroyWindow(window);
        profileName=std::move(selectedProfile);
        startUrl=std::move(target);
        signingIn=login;
        signedDone=false;
        if(window){
            opening();
            if(web&&FAILED(web->Navigate(startUrl.c_str())))failure(L"Could not start navigation");
            if(visible){if(IsIconic(window))ShowWindow(window,SW_RESTORE);SetForegroundWindow(window);}
            return;
        }
        auto instance=GetModuleHandleW(nullptr);
        WNDCLASSEXW wc{sizeof(wc)};
        wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=cls;
        wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(1));
        wc.hbrBackground=GetSysColorBrush(COLOR_WINDOW);
        if(!RegisterClassExW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS){failure();return;}
        visible=show&&!clear;clearing=clear;
        RECT area{};GetMonitorInfoForWindow(area);
        int dpi=owner?GetDpiForWindow(owner):GetDpiForSystem();
        int width=std::min<int>(MulDiv(login?572:1160,dpi,96),area.right-area.left-24);
        int height=std::min<int>(MulDiv(login?796:844,dpi,96),area.bottom-area.top-24);
        auto result=CreateWindowExW(0,cls,login?L"Sign in to YouTube Music  ·  Pixel Music":L"YouTube Music  ·  Pixel Music",
            WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
            area.left+(area.right-area.left-width)/2,area.top+(area.bottom-area.top-height)/2,width,height,
            owner,nullptr,instance,this);
        if(!result){clearing=false;signingIn=false;failure();return;}
        if(!clear){
            auto button=[&](WORD command,PCWSTR label){
                auto h=CreateWindowExW(0,L"BUTTON",label,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_OWNERDRAW,
                    0,0,0,0,window,HMENU(INT_PTR(command)),instance,nullptr);
                return h;
            };
            back=button(backId,L"Back");refresh=button(refreshId,L"Reload");
            browser=button(browserId,L"Open in browser");
            size();opening();
            if(visible){ShowWindow(window,SW_SHOWNORMAL);UpdateWindow(window);}
        }
        auto id=++generation;
        auto ready=Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
          [weak=weak_from_this(),id](HRESULT hr,ICoreWebView2Environment* env)->HRESULT{
            auto self=weak.lock();
            if(!self||self->generation!=id)return S_OK;
            if(FAILED(hr)||!env){self->failure(L"Couldn’t start the browser",hr);return S_OK;}
            auto created=Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
              [weak,id](HRESULT hr,ICoreWebView2Controller* controller)->HRESULT{
                auto s=weak.lock();
                if(!s||s->generation!=id){if(controller)controller->Close();return S_OK;}
                if(FAILED(hr)||!controller)s->failure(L"Couldn’t open the browser window",hr);
                else try{s->created(controller);}catch(...){s->failure();}
                return S_OK;
              });
            // Only pre-migration accounts use the original default profile.
            // Never fall back to that profile if creating an isolated one fails.
            HRESULT code{};
            if(self->profileName==L"web_sapisid"){
                code=env->CreateCoreWebView2Controller(self->window,created.Get());
            }else{
                ComPtr<ICoreWebView2Environment10> profiles;
                ComPtr<ICoreWebView2ControllerOptions> options;
                code=env->QueryInterface(IID_PPV_ARGS(&profiles));
                if(SUCCEEDED(code))code=profiles->CreateCoreWebView2ControllerOptions(&options);
                if(SUCCEEDED(code))code=options->put_ProfileName(self->profileName.empty()?L"GuestMusic":self->profileName.c_str());
                if(SUCCEEDED(code)&&self->profileName.empty())code=options->put_IsInPrivateModeEnabled(TRUE);
                if(SUCCEEDED(code))code=profiles->CreateCoreWebView2ControllerWithOptions(self->window,options.Get(),created.Get());
            }
            if(FAILED(code))self->failure(L"Couldn’t open the YouTube Music profile",code);
            return S_OK;
          });
        auto options=Make<CoreWebView2EnvironmentOptions>();
        options->put_AdditionalBrowserArguments(unboundArgs);
        options->put_AllowSingleSignOnUsingOSPrimaryAccount(FALSE);
        auto code=CreateCoreWebView2EnvironmentWithOptions(nullptr,folder.c_str(),options.Get(),ready.Get());
        if(FAILED(code))failure(L"Couldn’t open YouTube Music",code);
    }
    void GetMonitorInfoForWindow(RECT& area){
        MONITORINFO info{sizeof(info)};
        if(GetMonitorInfoW(MonitorFromWindow(owner,MONITOR_DEFAULTTONEAREST),&info))area=info.rcWork;
        else SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
    }
};
MusicSite::MusicSite(HWND owner,fs::path root,Notify notify):state(std::make_shared<State>()){
    state->owner=owner;
    state->folder=std::move(root)/L"YouTubeMusic.WebView2";
    state->notify=std::move(notify);
}
MusicSite::~MusicSite(){state->notify={};close();}
void MusicSite::show(Str url,bool visible,Str profile){state->begin(std::move(url),false,visible,false,std::move(profile));}
void MusicSite::signIn(bool visible){
    if(state->signingIn&&activate())return;
    GUID guid{};
    if(FAILED(CoCreateGuid(&guid))){state->failure(L"Couldn’t create a sign-in profile");return;}
    wchar_t name[40]{};
    StringFromGUID2(guid,name,40);
    state->begin(loginStartUrl,false,visible,true,L"pm_"+Str(name+1,36));
}
const Str& MusicSite::profile()const{return state->profileName;}
bool MusicSite::activate(){
    auto window=state->window;
    if(!window||state->clearing||!state->problem.empty())return false;
    if(state->visible){
        if(IsIconic(window))ShowWindow(window,SW_RESTORE);
        SetForegroundWindow(window);
    }
    return true;
}
void MusicSite::setDark(bool dark){state->dark=dark;}
bool MusicSite::clearing()const{return state->clearing;}
void MusicSite::clear(Str profile){state->begin({},true,false,false,std::move(profile));}
void MusicSite::close(){if(state->window)DestroyWindow(state->window);}
}
