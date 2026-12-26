#include "http.h"
#include <winhttp.h>
#include <atomic>
#include <mutex>
namespace pm {
namespace {
struct Internet {
    HINTERNET h{};
    Internet()=default;
    Internet(const Internet&)=delete;
    void set(HINTERNET handle){
        if(!handle)throw std::runtime_error("Could not open connection");
        h=handle;
    }
    ~Internet(){if(h)WinHttpCloseHandle(h);}
    operator HINTERNET()const{return h;}
};
struct Session:Internet {
    // WinHTTP owns the socket pool. Keep a small number of origin handles
    // across the different workers, including short-lived stream workers.
    struct Origin {Str name;INTERNET_PORT port;std::shared_ptr<Internet> handle;};
    std::mutex mutex;
    std::vector<Origin> recent;
    Session(){
        set(WinHttpOpen(L"YadaMusic-Windows/1.1 (native desktop player)",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,nullptr,nullptr,WINHTTP_FLAG_ASYNC));
        WinHttpSetTimeouts(h,3500,5000,7000,10000);
    }
    std::shared_ptr<Internet> connect(const Str& host,INTERNET_PORT port){
        std::scoped_lock guard(mutex);
        for(auto& entry:recent)if(entry.name==host&&entry.port==port)return entry.handle;
        auto connection=std::make_shared<Internet>();
        connection->set(WinHttpConnect(h,host.c_str(),port,0));
        if(recent.size()==12)recent.erase(recent.begin());
        recent.push_back({host,port,connection});return connection;
    }
};
struct Parts {
    Str host,path;
    INTERNET_PORT port{};
    bool secure=true;
    explicit Parts(View url){
        if(url.size()>16384||url.empty()||url.find_first_of(L"\r\n\\")!=View::npos||url.find(wchar_t(0))!=View::npos)
            throw std::runtime_error("Invalid link");
        URL_COMPONENTS spec{};spec.dwStructSize=sizeof(spec);
        spec.dwHostNameLength=spec.dwUrlPathLength=spec.dwExtraInfoLength=spec.dwUserNameLength=spec.dwPasswordLength=DWORD(-1);
        Str full(url);
        if(!WinHttpCrackUrl(full.c_str(),DWORD(full.size()),0,&spec)||!spec.dwHostNameLength||spec.dwUserNameLength||spec.dwPasswordLength)
            throw std::runtime_error("Use an HTTPS link without embedded credentials");
        host.assign(spec.lpszHostName,spec.dwHostNameLength);
        CharLowerBuffW(host.data(),DWORD(host.size()));
        while(!host.empty()&&host.back()==L'.')host.pop_back();
        if(host.empty())throw std::runtime_error("Invalid host");
        port=spec.nPort;secure=spec.nScheme==INTERNET_SCHEME_HTTPS;
        // Explicit loopback is useful for a local music server and transport tests.
        if(!secure&&!(spec.nScheme==INTERNET_SCHEME_HTTP&&host==L"127.0.0.1"))throw std::runtime_error("Use HTTPS for remote connections");
        if(spec.dwUrlPathLength)path.assign(spec.lpszUrlPath,spec.dwUrlPathLength);else path=L"/";
        if(spec.dwExtraInfoLength)path.append(spec.lpszExtraInfo,spec.dwExtraInfoLength);
        if(auto i=path.find(L'#');i!=Str::npos)path.resize(i);
    }
};
struct Callbacks {
    Handle signal{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    std::atomic<DWORD> result{},count{};
    std::string body;
    Str headers;
    std::array<char,65536> buf;
    ~Callbacks(){
        SecureZeroMemory(headers.data(),headers.size()*sizeof(wchar_t));
        SecureZeroMemory(body.data(),body.size());SecureZeroMemory(buf.data(),buf.size());
    }
    static void CALLBACK status(HINTERNET,DWORD_PTR context,DWORD code,void*,DWORD len)noexcept{
        auto c=reinterpret_cast<Callbacks*>(context);
        if(!c)return;
        if(code==WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING){delete c;return;}
        if(code==WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE||code==WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE||
           code==WINHTTP_CALLBACK_STATUS_READ_COMPLETE||code==WINHTTP_CALLBACK_STATUS_REQUEST_ERROR){
            c->count=len;c->result=code;SetEvent(c->signal);
        }
    }
};
Str header(HINTERNET handle,DWORD key){
    DWORD size=0;
    WinHttpQueryHeaders(handle,key,nullptr,nullptr,&size,nullptr);
    if(size<=sizeof(wchar_t)||size>65536)return {};
    Str out(size/sizeof(wchar_t),0);
    if(!WinHttpQueryHeaders(handle,key,nullptr,out.data(),&size,nullptr))return {};
    out.resize(size/sizeof(wchar_t));return out;
}
}
struct Http::Pending {
    std::shared_ptr<Internet> connection;
    Internet handle;
    Callbacks* state{};
    std::stop_token token;
    void wait(BOOL started,DWORD expected){
        if(!started)throw std::runtime_error("Could not start network request");
        std::stop_callback cancel(token,[this]{SetEvent(state->signal);});
        DWORD r=WaitForSingleObject(state->signal,15500);
        if(token.stop_requested())throw std::runtime_error("Request cancelled");
        if(r!=WAIT_OBJECT_0||state->result.exchange(0)!=expected)
            throw std::runtime_error("Connection interrupted or timed out");
    }
};
Str Http::host(View url){try{return Parts(url).host;}catch(...){return {};}}
bool Http::mediaOrigin(View url)try{
    if(!url.starts_with(L"https://")||url.find_first_of(L" \t#")!=View::npos)return false;
    Parts p(url);
    return p.secure&&p.port==443&&p.host.ends_with(L".googlevideo.com")&&
        p.path.starts_with(L"/videoplayback?")&&p.host.size()>View(L".googlevideo.com").size()&&
        p.host.front()!=L'.'&&!p.host.contains(L"..")&&
        std::ranges::all_of(p.host,[](auto c){return (c>=L'a'&&c<=L'z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'.';});
}catch(...){return false;}
bool Http::hlsOrigin(View url)try{
    if(!url.starts_with(L"https://")||url.find_first_of(L" \t#")!=View::npos)return false;
    Parts p(url);
    return p.secure&&p.port==443&&p.host.ends_with(L".googlevideo.com")&&
        (p.path.starts_with(L"/videoplayback/")||p.path.starts_with(L"/api/manifest/"))&&
        p.host.size()>View(L".googlevideo.com").size()&&p.host.front()!=L'.'&&!p.host.contains(L"..")&&
        std::ranges::all_of(p.host,[](auto c){return (c>=L'a'&&c<=L'z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'.';});
}catch(...){return false;}
bool Http::audioOrigin(View url){
    auto name=host(url);if(name.empty())return false;
    for(View suffix:{L"youtube.com",L"youtu.be",L"youtube-nocookie.com",L"googlevideo.com",L"youtube.googleapis.com"})
        if(name==suffix||(name.size()>suffix.size()&&name.ends_with(suffix)&&name[name.size()-suffix.size()-1]==L'.'))return false;
    return true;
}
Http::Http(View url,View method,View headers,std::string_view body,std::stop_token stop):p(std::make_unique<Pending>()){
    if(stop.stop_requested())throw std::runtime_error("Request cancelled");
    if(GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE",nullptr,0))throw std::runtime_error("Offline");
    Parts info(url);
    static Session session;
    p->token=stop;
    p->connection=session.connect(info.host,info.port);
    p->handle.set(WinHttpOpenRequest(*p->connection,Str(method).c_str(),info.path.c_str(),nullptr,nullptr,nullptr,
        info.secure?WINHTTP_FLAG_SECURE:0));
    auto req=p->handle.h;
    DWORD disable=WINHTTP_DISABLE_COOKIES|WINHTTP_DISABLE_REDIRECTS|WINHTTP_DISABLE_AUTHENTICATION;
    if(!WinHttpSetOption(req,WINHTTP_OPTION_DISABLE_FEATURE,&disable,sizeof(disable)))throw std::runtime_error("Unable to configure HTTPS");
    if(!headers.contains(L"Range:")&&!headers.contains(L"Accept-Encoding:")){
        DWORD decompress=WINHTTP_DECOMPRESSION_FLAG_GZIP|WINHTTP_DECOMPRESSION_FLAG_DEFLATE;
        WinHttpSetOption(req,WINHTTP_OPTION_DECOMPRESSION,&decompress,sizeof(decompress));
    }
    auto c=std::make_unique<Callbacks>();
    c->body.assign(body);c->headers.assign(headers);
    DWORD_PTR ctx=reinterpret_cast<DWORD_PTR>(c.get());
    constexpr DWORD notify=WINHTTP_CALLBACK_FLAG_SENDREQUEST_COMPLETE|WINHTTP_CALLBACK_FLAG_HEADERS_AVAILABLE|
        WINHTTP_CALLBACK_FLAG_READ_COMPLETE|WINHTTP_CALLBACK_FLAG_REQUEST_ERROR|WINHTTP_CALLBACK_FLAG_HANDLES;
    if(!WinHttpSetOption(req,WINHTTP_OPTION_CONTEXT_VALUE,&ctx,sizeof(ctx))||
       WinHttpSetStatusCallback(req,Callbacks::status,notify,0)==WINHTTP_INVALID_STATUS_CALLBACK)
        throw std::runtime_error("Unable to configure asynchronous HTTPS");
    // Handle-closing is WinHTTP's final callback, even when an operation is
    // cancelled during a read. Its storage must outlive the request object's scope.
    p->state=c.release();
    auto& data=*p->state;
    p->wait(WinHttpSendRequest(req,data.headers.c_str(),DWORD(headers.size()),data.body.empty()?nullptr:data.body.data(),
        DWORD(body.size()),DWORD(body.size()),ctx),WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE);
    p->wait(WinHttpReceiveResponse(req,nullptr),WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE);
    DWORD count=sizeof(reply.status);
    if(!WinHttpQueryHeaders(req,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&reply.status,&count,nullptr))
        throw std::runtime_error("Missing HTTP status");
    reply.mime=header(req,WINHTTP_QUERY_CONTENT_TYPE);reply.range=header(req,WINHTTP_QUERY_CONTENT_RANGE);
    reply.length=header(req,WINHTTP_QUERY_CONTENT_LENGTH);reply.etag=header(req,WINHTTP_QUERY_ETAG);
    reply.retryAfter=header(req,WINHTTP_QUERY_RETRY_AFTER);
}
Http::~Http()=default;
std::span<const char> Http::read(){
    if(p->token.stop_requested())throw std::runtime_error("Request cancelled");
    auto& data=*p->state;
    p->wait(WinHttpReadData(p->handle,data.buf.data(),DWORD(data.buf.size()),nullptr),WINHTTP_CALLBACK_STATUS_READ_COMPLETE);
    return {data.buf.data(),data.count.load()};
}
Str urlEncode(View value){
    Str out;constexpr wchar_t hex[]=L"0123456789ABCDEF";
    for(unsigned char c:utf8(value)){
        if(isalnum(c)||c=='-'||c=='_'||c=='.'||c=='~')out+=wchar_t(c);
        else{out+=L'%';out+=hex[c>>4];out+=hex[c&15];}
    }
    return out;
}
Response request(View url,View method,View headers,std::string_view body,size_t limit,std::stop_token stop){
    Http r(url,method,headers,body,stop);
    Response out;out.status=r.reply.status;
    for(;;){
        auto part=r.read();if(part.empty())break;
        if(part.size()>limit-out.data.size())throw std::runtime_error("Response exceeded the size limit");
        out.data.append(part.data(),part.size());
    }
    return out;
}
}
