// SPDX-License-Identifier: GPL-3.0-only
#include "innertube/curl_transport.h"
#include <curl/curl.h>

namespace pm::yt {
namespace {
struct Runtime {
    CURLcode result=curl_global_init(CURL_GLOBAL_DEFAULT);
    ~Runtime(){if(result==CURLE_OK)curl_global_cleanup();}
};
using Connections=std::unique_ptr<CURLM,decltype(&curl_multi_cleanup)>;
using Handle=std::unique_ptr<CURL,decltype(&curl_easy_cleanup)>;
// No network cleanup from a thread-local destructor under Windows loader lock.
// Each in-flight operation has exclusive ownership, including cancellation.
struct Pool {
    std::mutex mutex;
    std::vector<Connections> idle;
    Pool(){idle.reserve(8);}
};
struct Checkout {
    Pool& cache;
    Connections handle{nullptr,curl_multi_cleanup};
    explicit Checkout(Pool& pool):cache(pool){
        {
            std::scoped_lock lock(cache.mutex);
            if(!cache.idle.empty()){
                handle=std::move(cache.idle.back());
                cache.idle.pop_back();
            }
        }
        if(!handle){
            handle.reset(curl_multi_init());
            if(handle)curl_multi_setopt(handle.get(),CURLMOPT_MAXCONNECTS,6L);
        }
    }
    ~Checkout(){
        std::scoped_lock lock(cache.mutex);
        if(handle&&cache.idle.size()<8)cache.idle.push_back(std::move(handle));
    }
};
struct Headers {
    curl_slist* list{};
    Headers()=default;
    Headers(const Headers&)=delete;
    ~Headers(){
        for(auto* h=list;h;h=h->next)SecureZeroMemory(h->data,std::strlen(h->data));
        curl_slist_free_all(list);
    }
    bool append(View headers){
        while(!headers.empty()){
            auto pos=headers.find(L"\r\n");
            auto line=headers.substr(0,pos);
            if(line.empty()||line.find_first_of(L"\r\n")!=View::npos||line.contains(wchar_t(0)))return false;
            auto narrow=utf8(line);
            auto extended=curl_slist_append(list,narrow.c_str());
            SecureZeroMemory(narrow.data(),narrow.size());
            if(!extended)return false;
            list=extended;
            if(pos==View::npos)break;
            headers.remove_prefix(pos+2);
        }
        return true;
    }
};
struct Buffer {
    std::string data;
    size_t limit;
    bool overflow{};
    static size_t receive(char* ptr,size_t size,size_t count,void* user)noexcept{
        auto& self=*static_cast<Buffer*>(user);
        if(!size||count>(self.limit-self.data.size())/size){self.overflow=true;return CURL_WRITEFUNC_ERROR;}
        try{self.data.append(ptr,count*size);}
        catch(...){return CURL_WRITEFUNC_ERROR;}
        return count*size;
    }
    static size_t headerReceive(char* ptr,size_t size,size_t count,void* user)noexcept{
        auto total=size*count;
        auto& cookies=*static_cast<std::string*>(user);
        std::string_view line(ptr,total);
        while(!line.empty()&&(line.back()=='\r'||line.back()=='\n'))line.remove_suffix(1);
        if(line.size()>11&&_strnicmp(line.data(),"set-cookie:",11)==0){
            line.remove_prefix(11);
            while(!line.empty()&&(line.front()==' '||line.front()=='\t'))line.remove_prefix(1);
            if(!line.empty()&&cookies.size()+line.size()+1<=65536){
                if(!cookies.empty())cookies.push_back('\n');
                cookies.append(line);
            }
        }
        return total;
    }
};
struct Transfer {
    CURLM* pool;
    CURL* easy;
    ~Transfer(){curl_multi_remove_handle(pool,easy);}
};
NetworkFailure classify(CURLcode status){
    switch(status){
    case CURLE_PEER_FAILED_VERIFICATION:case CURLE_SSL_CONNECT_ERROR:
    case CURLE_SSL_CACERT_BADFILE:case CURLE_SSL_CERTPROBLEM:return NetworkFailure::Tls;
    case CURLE_COULDNT_RESOLVE_HOST:case CURLE_COULDNT_CONNECT:case CURLE_OPERATION_TIMEDOUT:
    case CURLE_PARTIAL_FILE:case CURLE_SEND_ERROR:case CURLE_RECV_ERROR:
    case CURLE_GOT_NOTHING:return NetworkFailure::Transient;
    case CURLE_FILESIZE_EXCEEDED:return NetworkFailure::TooLarge;
    default:return NetworkFailure::Failed;
    }
}
}
const char* message(NetworkFailure failure){
    switch(failure){
    case NetworkFailure::Cancelled:return "Request cancelled";
    case NetworkFailure::TooLarge:return "The response exceeded the size limit";
    case NetworkFailure::Tls:return "Could not verify a secure connection";
    case NetworkFailure::Configuration:return "Invalid music service request";
    case NetworkFailure::Transient:return "Network connection interrupted or timed out";
    default:return "Unable to contact YouTube Music";
    }
}
std::expected<HttpResult,NetworkFailure> sendRequest(const CurlRequest& req,Counters& counts,Stop stop){
    if(stop.stop_requested())return std::unexpected(NetworkFailure::Cancelled);
    if(GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE",nullptr,0))return std::unexpected(NetworkFailure::Failed);
    static Runtime runtime;
    if(runtime.result!=CURLE_OK)return std::unexpected(NetworkFailure::Configuration);
    static Pool shared;
    Checkout checkout(shared);
    auto& pool=checkout.handle;
    Headers headers;
    Buffer response{{},req.limit};
    std::string setCookies;
    Handle handle(curl_easy_init(),curl_easy_cleanup);
    if(!pool||!handle||!req.url.starts_with(L"https://")||req.url.find_first_of(L"\r\n\t ")!=View::npos||
       req.url.contains(wchar_t(0))||!headers.append(req.headers))
        return std::unexpected(NetworkFailure::Configuration);
    auto url=utf8(req.url);
    bool hasUa=false;
    for(auto* h=headers.list;h;h=h->next){
        if(_strnicmp(h->data,"user-agent:",11)==0){hasUa=true;break;}
    }
    auto set=[&](CURLoption option,auto value){return curl_easy_setopt(handle.get(),option,value)==CURLE_OK;};
    if(!set(CURLOPT_URL,url.c_str())||!set(CURLOPT_PROTOCOLS_STR,"https")||
       !set(CURLOPT_DISALLOW_USERNAME_IN_URL,1L)||!set(CURLOPT_FOLLOWLOCATION,0L)||
       !set(CURLOPT_NOSIGNAL,1L)||!set(CURLOPT_NETRC,long(CURL_NETRC_IGNORED))||
       (!hasUa&&!set(CURLOPT_USERAGENT,"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36"))||
       !set(CURLOPT_ACCEPT_ENCODING,"gzip, deflate")||!set(CURLOPT_TIMEOUT_MS,15000L)||
       !set(CURLOPT_CONNECTTIMEOUT_MS,5500L)||!set(CURLOPT_HTTPHEADER,headers.list)||
       !set(CURLOPT_MAXFILESIZE_LARGE,curl_off_t(req.limit))||
       !set(CURLOPT_HEADERFUNCTION,&Buffer::headerReceive)||!set(CURLOPT_HEADERDATA,&setCookies)||
       !set(CURLOPT_WRITEFUNCTION,&Buffer::receive)||!set(CURLOPT_WRITEDATA,&response))
        return std::unexpected(NetworkFailure::Configuration);
    if(req.post&&(!set(CURLOPT_POST,1L)||!set(CURLOPT_POSTFIELDSIZE_LARGE,curl_off_t(req.body.size()))||
                  !set(CURLOPT_POSTFIELDS,req.body.empty()?"":req.body.data())))
        return std::unexpected(NetworkFailure::Configuration);
    if(curl_multi_add_handle(pool.get(),handle.get())!=CURLM_OK)return std::unexpected(NetworkFailure::Failed);
    Transfer transfer{pool.get(),handle.get()};
    std::stop_callback cancel(stop,[multi=pool.get()]{curl_multi_wakeup(multi);});
    ++counts.requests;
    int running{};
    do{
        if(stop.stop_requested())return std::unexpected(NetworkFailure::Cancelled);
        if(curl_multi_perform(pool.get(),&running)!=CURLM_OK)return std::unexpected(NetworkFailure::Failed);
        if(running&&curl_multi_poll(pool.get(),nullptr,0,250,nullptr)!=CURLM_OK)
            return std::unexpected(NetworkFailure::Failed);
    }while(running);
    if(stop.stop_requested())return std::unexpected(NetworkFailure::Cancelled);
    CURLcode status=CURLE_FAILED_INIT;
    int pending{};
    while(auto* msg=curl_multi_info_read(pool.get(),&pending)){
        if(msg->msg==CURLMSG_DONE&&msg->easy_handle==handle.get())status=msg->data.result;
    }
    curl_off_t transferred{},retry{};
    curl_easy_getinfo(handle.get(),CURLINFO_SIZE_DOWNLOAD_T,&transferred);
    counts.transferred+=uint64_t(std::max<curl_off_t>(0,transferred));
    counts.bytes+=response.data.size();
    if(response.overflow)return std::unexpected(NetworkFailure::TooLarge);
    if(status!=CURLE_OK)return std::unexpected(classify(status));
    long code{},created{};
    char* mime{};
    curl_easy_getinfo(handle.get(),CURLINFO_RESPONSE_CODE,&code);
    curl_easy_getinfo(handle.get(),CURLINFO_CONTENT_TYPE,&mime);
    curl_easy_getinfo(handle.get(),CURLINFO_RETRY_AFTER,&retry);
    curl_easy_getinfo(handle.get(),CURLINFO_NUM_CONNECTS,&created);
    if(!created)++counts.reused;
    return HttpResult{unsigned(code),mime?wide(mime):Str{},long(std::clamp<curl_off_t>(retry,0,86400)),std::move(response.data),std::move(setCookies)};
}
}
