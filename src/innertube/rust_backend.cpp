// SPDX-License-Identifier: GPL-3.0-only
#include "innertube/rust_backend.h"
#include "innertube/curl_transport.h"
#include <charconv>
#include <cmath>

namespace pm::yt::rust {
namespace {
struct Bytes {
    const char* ptr;size_t len;
    std::string_view view()const{return {ptr,len};}
};
Bytes bytes(std::string_view v){return {v.data(),v.size()};}
bool allowedHost(View url){
    auto host=Http::host(url);
    return host==L"www.youtube.com"||host==L"music.youtube.com"||
           host==L"manifest.googlevideo.com"||host.ends_with(L".googlevideo.com");
}
struct Context {
    Request prepared;
    InnerTubeClient* api{};
    uint64_t epoch{};
    Counters* stats{};
    Stop stop;
    bool allowGetAndSigned{};
    std::string reply;
    Str result;
    StreamLease lease;
    uint64_t itag{};
    bool hls{};
    std::exception_ptr failure;
};
Bytes exchange(Context* c,Bytes url,Bytes headers,Bytes body)noexcept try{
    if(!c->api){
        if(!c->reply.empty())return bytes(c->reply); // Selector contract tests
        if(url.len==0&&body.len>0){
            c->reply.assign(body.view());
            return bytes(c->reply);
        }
        if(url.len==0&&body.len==0&&headers.len>0){
            c->prepared.headers=wide(headers.view());
            return {"",0};
        }
        if(url.len>0&&headers.len==0&&body.len==0){
            c->prepared.url=wide(url.view());
            return {"",0};
        }
        c->prepared={wide(url.view()),wide(headers.view()),std::string(body.view())};
        return {"",0};
    }
    if(c->api->session.epoch()!=c->epoch)throw MediaError{E_ABORT};
    auto target=wide(url.view());
    if(!c->allowGetAndSigned&&url.view()!="https://www.youtube.com/youtubei/v1/player?prettyPrint=false")
        throw std::runtime_error("Unexpected player endpoint");
    if(!allowedHost(target))
        throw std::runtime_error("Unexpected music endpoint");
    auto header=wide(headers.view());
    Counters fallbackCounts;
    auto& counts=c->stats?*c->stats:fallbackCounts;
    bool isPost=body.len>0;
    auto response=sendRequest({target,header,body.view(),Compatibility::responseLimit,isPost},counts,c->stop);
    if(!response)throw std::runtime_error(message(response.error()));
    if(!response->setCookies.empty())c->api->session.updateWebCookies(response->setCookies,c->epoch);
    if(response->status!=200){
        auto status=response->status;
        auto message=std::format(L"YouTube player returned HTTP {}",status);
        if(status==429||((status==503||status==408)&&response->retrySeconds>0))
            throw MediaError{HRESULT_FROM_WIN32(ERROR_RETRY),message,false,now()+(response->retrySeconds>0?response->retrySeconds:60)};
        if(status>=500||status==408)throw MediaError{HRESULT_FROM_WIN32(ERROR_CONNECTION_ABORTED),message};
        throw MediaError{E_ACCESSDENIED,message};
    }
    c->reply=std::move(response->body);
    return bytes(c->reply);
}catch(...){c->failure=std::current_exception();return {};}

void receive(Context* c,Bytes value,uint64_t size,uint64_t ms,uint64_t ttl,uint64_t rate,uint64_t tag,float db)noexcept try{
    if(!size){c->result=wide(value.view().substr(0,480));return;}
    auto& lease=c->lease;
    auto view=value.view();
    if(c->hls&&tag==234){
        // Format: "<user_agent>\n<start>\t<url>\n..."
        size_t pos=view.find('\n');
        if(pos==std::string_view::npos)return;
        lease.userAgent=wide(view.substr(0,pos));
        view.remove_prefix(pos+1);
        lease.segments.clear();
        while(!view.empty()){
            auto nl=view.find('\n');
            auto line=view.substr(0,nl);
            auto tab=line.find('\t');
            if(tab!=std::string_view::npos){
                double start=0;
                try{start=std::stod(std::string(line.substr(0,tab)));}catch(...){}
                auto segUrl=wide(line.substr(tab+1));
                if(Http::hlsOrigin(segUrl))lease.segments.push_back({start,std::move(segUrl)});
            }
            if(nl==std::string_view::npos)break;
            view.remove_prefix(nl+1);
        }
        if(!lease.segments.empty())lease.url=lease.segments.front().url;
        lease.bytes=0;
    }else{
        auto nl=view.find('\n');
        if(nl!=std::string_view::npos){
            lease.url=wide(view.substr(0,nl));
            auto rest=view.substr(nl+1);
            auto nl2=rest.find('\n');
            if(nl2!=std::string_view::npos){
                lease.userAgent=wide(rest.substr(0,nl2));
                auto dims=rest.substr(nl2+1);
                auto x=dims.find('x');
                if(x!=std::string_view::npos){
                    unsigned w{},h{};
                    std::from_chars(dims.data(),dims.data()+x,w);
                    std::from_chars(dims.data()+x+1,dims.data()+dims.size(),h);
                    lease.width=w;lease.height=h;
                }
            }else{
                lease.userAgent=wide(rest);
            }
        }else{
            lease.url=wide(view);
        }
        lease.bytes=size;
    }
    lease.expires=now()+ttl;
    lease.seconds=ms<=604800000?ms/1000.:0;lease.bitrate=unsigned(rate);
    c->itag=tag;
    if(std::isfinite(db))lease.gainDb=std::clamp(-db,-24.f,12.f);
    // A failed optional request must not mask a subsequent complete stream.
    // The resolver still validates the origin, expiry and format below.
    c->failure={};
}catch(...){c->failure=std::current_exception();}

void measure(Context* c,uint64_t count,uint64_t direct,uint64_t cipher,uint64_t ads)noexcept{
    if(!c->stats)return;
    auto& s=*c->stats;++s.playerReplies;s.audioFormats+=count;s.directFormats+=direct;
    s.cipheredFormats+=cipher;s.adTimelines+=ads;
}
struct Bridge {
    Context* state;
    decltype(&exchange) send=exchange;
    decltype(&receive) result=receive;
    decltype(&measure) counters=measure;
};
extern "C" {
    int pm_ytm_payload(const Bridge*,unsigned,Bytes,Bytes,Bytes);
    int pm_ytm_player(const Bridge*,Bytes,Bytes,unsigned);
    int pm_ytm_resolve(const Bridge*,Bytes,Bytes,Bytes,Bytes,unsigned,Bytes,unsigned,unsigned);
    int pm_ytm_resolve_video(const Bridge*,Bytes,Bytes,Bytes,Bytes,unsigned,Bytes,unsigned,unsigned);
    int pm_ytm_catalog(const Bridge*,Bytes,Bytes,Bytes,Bytes,Bytes,int,Bytes);
    int pm_ytm_catalog_signed(const Bridge*,Bytes,Bytes,Bytes,Bytes,Bytes,int,Bytes,Bytes,unsigned,Bytes,Bytes);
    int pm_ytm_session_from_html(const Bridge*,Bytes,Bytes,Bytes);
    int pm_ytm_check_premium(const Bridge*,Bytes,unsigned,Bytes);
    int pm_ytm_update_cookies(const Bridge*,Bytes,Bytes);
    int pm_ytm_sign_headers(const Bridge*,Bytes,unsigned,Bytes,Bytes);
    int pm_ytm_second_host(const Bridge*,Bytes);
    Bytes pm_ytm_param(unsigned);
}
StreamLease select(Context& c,View id,View visitor,Quality q){
    Bridge bridge{&c};
    int code=pm_ytm_player(&bridge,bytes(utf8(id)),bytes(utf8(visitor)),unsigned(q));
    if(c.stop.stop_requested())throw MediaError{E_ABORT};
    if(c.failure)std::rethrow_exception(c.failure);
    if(code<=0)throw MediaError{code==-2?E_ACCESSDENIED:MF_E_UNSUPPORTED_BYTESTREAM_TYPE,
        c.result.empty()?L"No supported audio stream":L"YouTube Music · "+c.result};
    if(c.lease.expires<now()+10||!Http::mediaOrigin(c.lease.url))throw MediaError{E_ACCESSDENIED};
    c.lease.format=(code==2?L"audio/webm#":L"audio/mp4#")+std::to_wstring(c.itag);
    return std::move(c.lease);
}
}
Str param(unsigned index){return wide(pm_ytm_param(index).view());}
Request prepare(View endpoint,View version,View visitor,View country,std::string_view body,
                std::string_view cookie,unsigned sessionIndex,std::string_view pageId,View language){
    Context c;Bridge bridge{&c};
    std::string zone;int offset=0;
    try{
        auto tz=std::chrono::current_zone();
        zone=tz->name();
        offset=int(std::chrono::duration_cast<std::chrono::minutes>(tz->get_info(std::chrono::system_clock::now()).offset).count());
    }catch(...){}
    int ok=pm_ytm_catalog_signed(&bridge,bytes(utf8(endpoint)),bytes(utf8(version)),bytes(utf8(visitor)),
        bytes(utf8(country)),bytes(zone),offset,bytes(body),bytes(cookie),sessionIndex,bytes(pageId),bytes(utf8(language)));
    if(c.failure)std::rethrow_exception(c.failure);
    if(!ok||!c.prepared.url.starts_with(L"https://music.youtube.com/youtubei/v1/"))
        throw std::runtime_error("Could not prepare YouTube Music request");
    return std::move(c.prepared);
}
StreamLease resolve(InnerTubeClient& api,View id,Quality q,Stop stop,unsigned flags){
    auto epoch=api.session.epoch();
    api.session.clientVersion(stop,api.counters);
    auto web=api.session.webSession();
    auto visitor=web.active()&&!web.visitorData.empty()?web.visitorData:api.session.visitorId();
    if(web.active()&&web.premium)flags|=IsPremium;
    if(api.session.visionosHls())flags|=PreferHls;
    Context c;c.api=&api;c.epoch=epoch;c.stats=&api.counters;c.stop=stop;c.allowGetAndSigned=true;c.hls=true;
    Bridge bridge{&c};
    auto dir=utf8(api.session.profileDir().wstring());
    int code=pm_ytm_resolve(&bridge,bytes(dir),bytes(utf8(id)),bytes(utf8(visitor)),
        bytes(web.cookie),web.sessionIndex,bytes(web.pageId),unsigned(q),flags);
    if(c.stop.stop_requested())throw MediaError{E_ABORT};
    if(c.failure)std::rethrow_exception(c.failure);
    if(code<=0){
        throw MediaError{(code==-2||code==-3)?E_ACCESSDENIED:MF_E_UNSUPPORTED_BYTESTREAM_TYPE,
            c.result.empty()?L"No supported audio stream":L"YouTube Music · "+c.result};
    }
    if(c.lease.expires<now()+10)throw MediaError{E_ACCESSDENIED};
    if(code==3){
        if(c.lease.segments.empty())throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
        c.lease.format=L"audio/aac-hls#234";
    }else{
        if(!Http::mediaOrigin(c.lease.url))throw MediaError{E_ACCESSDENIED};
        bool opus=(code==2||code==5);
        c.lease.format=(opus?L"audio/webm#":L"audio/mp4#")+std::to_wstring(c.itag);
    }
    return std::move(c.lease);
}
StreamLease resolveVideo(InnerTubeClient& api,View id,Quality q,Stop stop,unsigned flags){
    auto epoch=api.session.epoch();
    api.session.clientVersion(stop,api.counters);
    auto web=api.session.webSession();
    auto visitor=web.active()&&!web.visitorData.empty()?web.visitorData:api.session.visitorId();
    if(web.active()&&web.premium)flags|=IsPremium;
    Context c;c.api=&api;c.epoch=epoch;c.stats=&api.counters;c.stop=stop;c.allowGetAndSigned=true;
    Bridge bridge{&c};
    auto dir=utf8(api.session.profileDir().wstring());
    int code=pm_ytm_resolve_video(&bridge,bytes(dir),bytes(utf8(id)),bytes(utf8(visitor)),
        bytes(web.cookie),web.sessionIndex,bytes(web.pageId),unsigned(q),flags);
    if(c.stop.stop_requested())throw MediaError{E_ABORT};
    if(c.failure)std::rethrow_exception(c.failure);
    if(code<=0){
        throw MediaError{(code==-2||code==-3)?E_ACCESSDENIED:MF_E_UNSUPPORTED_BYTESTREAM_TYPE,
            c.result.empty()?L"No supported video stream":L"YouTube Music · "+c.result};
    }
    if(c.lease.expires<now()+10||!Http::mediaOrigin(c.lease.url))throw MediaError{E_ACCESSDENIED};
    c.lease.format=L"video/mp4#"+std::to_wstring(c.itag);
    return std::move(c.lease);
}
std::string sessionFromHtml(std::string_view cookie,std::string_view html,std::string_view setCookies){
    Context c;Bridge bridge{&c};
    int ok=pm_ytm_session_from_html(&bridge,bytes(cookie),bytes(html),bytes(setCookies));
    if(!ok||c.reply.empty())
        throw std::runtime_error(c.result.empty()?"YouTube didn't recognise a signed-in session":utf8(c.result));
    return std::move(c.reply);
}
bool checkPremium(std::string_view cookie,unsigned sessionIndex,std::string_view pageId,Stop stop){
    Context c;InnerTubeClient* none{};
    // Execute live via sendRequest using an InnerTubeClient-less context with allowGetAndSigned?
    // exchange requires c->api != nullptr to hit network; use a local temporary session-less exchange:
    (void)none;
    struct Local {
        static Bytes send(Context* ctx,Bytes url,Bytes headers,Bytes body)noexcept try{
            if(!allowedHost(wide(url.view())))return {};
            Counters cnt;
            auto r=sendRequest({wide(url.view()),wide(headers.view()),body.view(),Compatibility::responseLimit,body.len>0},cnt,ctx->stop);
            if(!r||r->status!=200)return {};
            ctx->reply=std::move(r->body);
            return bytes(ctx->reply);
        }catch(...){return {};}
    };
    c.stop=stop;
    struct LocalBridge{ Context* state; decltype(&Local::send) send; decltype(&receive) result; decltype(&measure) counters; };
    LocalBridge lb{&c,&Local::send,&receive,&measure};
    int r=pm_ytm_check_premium(reinterpret_cast<const Bridge*>(&lb),bytes(cookie),sessionIndex,bytes(pageId));
    return r==1;
}
std::optional<std::string> updateCookies(std::string_view cookie,std::string_view setCookies){
    Context c;Bridge bridge{&c};
    int r=pm_ytm_update_cookies(&bridge,bytes(cookie),bytes(setCookies));
    if(r==1&&!c.reply.empty())return std::move(c.reply);
    return std::nullopt;
}
Str signHeaders(std::string_view cookie,unsigned sessionIndex,std::string_view pageId,View origin){
    Context c;Bridge bridge{&c};
    int ok=pm_ytm_sign_headers(&bridge,bytes(cookie),sessionIndex,bytes(pageId),bytes(utf8(origin)));
    if(!ok)return {};
    return std::move(c.prepared.headers);
}
Str secondHost(View url){
    Context c;Bridge bridge{&c};
    int ok=pm_ytm_second_host(&bridge,bytes(utf8(url)));
    if(!ok)return {};
    return std::move(c.prepared.url);
}
}
namespace pm::yt {
Request::Request(Endpoint op,View key,View params,View token,bool disk,bool update)
    :endpoint(op),publicDisk(disk),refresh(update){
    if(token.size()>16384)throw std::invalid_argument("Invalid continuation");
    rust::Context c;rust::Bridge bridge{&c};
    int ok=rust::pm_ytm_payload(&bridge,unsigned(op),rust::bytes(utf8(key)),rust::bytes(utf8(params)),rust::bytes(utf8(token)));
    if(c.failure)std::rethrow_exception(c.failure);
    // The payload callback supplies just the JSON body, with no URL. The
    // bridge stores such replies separately from fully prepared requests.
    if(!ok||c.reply.empty())throw std::invalid_argument("Invalid music request");
    body=std::move(c.reply);
}
}
namespace pm::yt::detail {
std::expected<StreamLease,MediaError> audioFormat(Node root,View id,Quality quality,Counters* stats){
    if(!root)return std::unexpected(MediaError{E_FAIL});
    rust::Context c;c.stats=stats;c.reply=root->dump();
    try{return rust::select(c,id,L"fixture",quality);}
    catch(const MediaError& error){return std::unexpected(error);}
}
}
