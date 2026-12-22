// SPDX-License-Identifier: GPL-3.0-only
#include "audio/stream.h"
#include <map>

namespace pm {
struct YtmBlocks;
extern "C" {
    YtmBlocks* pm_blocks_new(uint64_t);
    void pm_blocks_drop(YtmBlocks*);
    YtmReader* pm_reader_new(const YtmBlocks*);
    void pm_reader_drop(YtmReader*);
    int pm_reader_claim(YtmReader*,uint64_t*,uint64_t*);
    void pm_reader_release(YtmReader*);
    size_t pm_reader_put(YtmReader*,const char*,size_t);
    ptrdiff_t pm_reader_read(YtmReader*,uint64_t,char*,size_t);

    struct RustBytes { const char* ptr; size_t len; };
    struct RustBridge {
        void* state;
        RustBytes(*exchange)(void*,RustBytes,RustBytes,RustBytes);
        void(*receive)(void*,RustBytes,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,float);
        void(*counters)(void*,uint64_t,uint64_t,uint64_t,uint64_t);
    };
    int pm_ytm_second_host(const RustBridge*,RustBytes);
}
namespace {
constexpr uint64_t maxSourceLength=16ull*1024*1024*1024;
uint64_t decimal(View s){
    if(s.empty()||s.size()>14)return 0;
    uint64_t result=0;
    for(auto ch:s){if(ch<L'0'||ch>L'9')return 0;result=result*10+ch-L'0';}
    return result;
}
Str trySecondHost(View url){
    struct Capture {
        Str next;
        static RustBytes ex(void* s,RustBytes u,RustBytes,RustBytes)noexcept{
            try{static_cast<Capture*>(s)->next=wide(std::string_view(u.ptr,u.len));}catch(...){}
            return {nullptr,0};
        }
        static void recv(void*,RustBytes,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,float)noexcept{}
        static void cnt(void*,uint64_t,uint64_t,uint64_t,uint64_t)noexcept{}
    } cap;
    RustBridge bridge{&cap,&Capture::ex,&Capture::recv,&Capture::cnt};
    auto u=utf8(url);
    if(pm_ytm_second_host(&bridge,{u.data(),u.size()})==1)return std::move(cap.next);
    return {};
}
void stripId3(std::vector<uint8_t>& buf){
    if(buf.size()<10||buf[0]!='I'||buf[1]!='D'||buf[2]!='3')return;
    size_t sz=((size_t(buf[6]&0x7f)<<21)|(size_t(buf[7]&0x7f)<<14)|(size_t(buf[8]&0x7f)<<7)|size_t(buf[9]&0x7f));
    size_t footer=(buf[5]&0x10)?10:0;
    size_t off=std::min(buf.size(),10+sz+footer);
    buf.erase(buf.begin(),buf.begin()+off);
}
}
struct StreamCache {
    std::mutex mutex;
    std::condition_variable cv;
    Str etag;
    uint64_t total{};
    bool opening{},ranges{true};
    YtmBlocks* blocks{};
    std::optional<MediaError> refused;
    double resumeAt{};
    ~StreamCache(){pm_blocks_drop(blocks);}
};
std::shared_ptr<StreamCache> newStreamCache(){return std::make_shared<StreamCache>();}

StreamWindow::StreamWindow(Str link,std::stop_token stop,std::shared_ptr<TransferStats> data)
    :StreamWindow(StreamLease{std::move(link)}, {},stop,std::move(data)){}
StreamWindow::StreamWindow(StreamLease initial,ResolveStream resolver,std::stop_token stop,std::shared_ptr<TransferStats> data)
    :cache(initial.buffer?initial.buffer:newStreamCache()),url(initial.url),lease(std::move(initial)),
     resolve(std::move(resolver)),stats(std::move(data)){
    if(!Http::audioOrigin(url)&&!(resolve&&Http::mediaOrigin(url)))throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
    if(stop.stop_requested())throw MediaError{E_ABORT};
    {
        std::scoped_lock lock(cache->mutex);
        if(cache->refused&&cache->resumeAt&&now()>=cache->resumeAt)cache->refused.reset();
        if(cache->refused)throw *cache->refused;
    }
    stopHook.emplace(stop,[this]{cancel();});
    worker=std::jthread([this]{run();});
}
void StreamWindow::cancel(){
    std::scoped_lock lock(cache->mutex);
    closed=true;active.request_stop();cache->cv.notify_all();
}
StreamWindow::~StreamWindow(){
    stopHook.reset();
    cancel();
    worker.join();
    std::scoped_lock lock(cache->mutex);
    pm_reader_drop(reader);cache->cv.notify_all();
}
bool StreamWindow::claim(){
    if(!cache->blocks){
        if(cache->opening)return false;
        opening=cache->opening=true;
        busy=0;last=65535;
        return true;
    }
    if(!reader){
        reader=pm_reader_new(cache->blocks);
        if(!reader)throw MediaError{E_FAIL};
        cache->cv.notify_all();
    }
    auto result=pm_reader_claim(reader,&busy,&last);
    if(result<0)throw MediaError{E_FAIL};
    return result!=0;
}
void StreamWindow::release(){
    if(opening)cache->opening=opening=false;
    if(reader)pm_reader_release(reader);
    fetching=false;
    cache->cv.notify_all();
}
void StreamWindow::transfer(std::stop_token stop){
    if(resolve&&lease.expires&&now()+5>=lease.expires){
        if(renewals>=2){
            if(lease.onRefused)lease.onRefused();
            throw MediaError{E_ACCESSDENIED,{},bool(lease.onRefused)};
        }
        auto fresh=resolve(stop);
        if(stop.stop_requested())return;
        if(fresh.isHls()||fresh.format!=lease.format||fresh.bytes!=lease.bytes||fresh.expires<=now()+5||
            Http::mediaOrigin(fresh.url)!=Http::mediaOrigin(url)||(!Http::mediaOrigin(fresh.url)&&!Http::audioOrigin(fresh.url))){
            if(lease.onRefused)lease.onRefused();
            throw MediaError{MF_E_INVALID_FILE_FORMAT};
        }
        ++renewals;lease=std::move(fresh);url=lease.url;
    }
    auto from=busy,to=last;
    bool mediaParam=Http::mediaOrigin(url);
    Str requestUrl=mediaParam?url+std::format(L"&range={}-{}",from,to):url;
    Str headers;
    if(mediaParam){
        headers=L"Accept-Encoding: identity\r\n";
    }else{
        headers=std::format(L"Range: bytes={}-{}\r\nAccept-Encoding: identity\r\n",from,to);
        if(!cache->etag.empty())headers+=L"If-Range: "+cache->etag+L"\r\n";
    }
    if(!lease.userAgent.empty())headers+=L"User-Agent: "+lease.userAgent+L"\r\n";
    if(stats)++stats->requests;

    std::unique_ptr<Http> streamPtr;
    try{
        streamPtr=std::make_unique<Http>(requestUrl,L"GET",headers,std::string_view{},stop);
    }catch(...){
        if(mediaParam&&!stop.stop_requested()){
            if(auto alt=trySecondHost(url);!alt.empty()){
                url=std::move(alt);
                requestUrl=url+std::format(L"&range={}-{}",from,to);
                streamPtr=std::make_unique<Http>(requestUrl,L"GET",headers,std::string_view{},stop);
            }else throw;
        }else throw;
    }
    auto& stream=*streamPtr;
    auto& r=stream.reply;
    uint64_t size=0;
    if(r.status==206){
        uint64_t a{},b{};
        if(swscanf_s(r.range.c_str(),L"bytes %llu-%llu/%llu",&a,&b,&size)<3||
           a!=from||b<a||b>=size||b!=std::min(size-1,to))throw MediaError{MF_E_INVALID_FILE_FORMAT};
        to=b;
    }else if(r.status==200){
        if(mediaParam&&lease.bytes){
            size=lease.bytes;
            auto chunkLen=decimal(r.length);
            auto expected=std::min(size-1,to)-from+1;
            if(chunkLen&&chunkLen!=expected)throw MediaError{MF_E_INVALID_FILE_FORMAT};
            to=std::min(size-1,to);
        }else{
            size=decimal(r.length);
            if(cache->total&&cache->ranges)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        }
    }else if(r.status==401||r.status==403){
        if(mediaParam&&resolve&&renewals<2){
            auto fresh=resolve(stop);
            if(stop.stop_requested())return;
            if(!fresh.isHls()&&fresh.format==lease.format&&fresh.bytes==lease.bytes&&fresh.expires>now()+5&&Http::mediaOrigin(fresh.url)){
                ++renewals;lease=std::move(fresh);url=lease.url;
                return;
            }
        }
        if(lease.onRefused)lease.onRefused();
        throw MediaError{E_ACCESSDENIED,L"The media server denied this stream. Open the song in YouTube Music.",bool(lease.onRefused)};
    }else if(r.status==404||r.status==410)throw MediaError{HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)};
    else if(r.status==429||((r.status==503||r.status==408)&&!r.retryAfter.empty())){
        std::scoped_lock lock(cache->mutex);
        auto seconds=decimal(r.retryAfter);
        cache->resumeAt=std::max(cache->resumeAt,now()+double(seconds?seconds:60));
        throw MediaError{HRESULT_FROM_WIN32(ERROR_RETRY),L"The audio server asked to pause. Try again later.",false,cache->resumeAt};
    }else if(r.status>=500||r.status==408)throw std::runtime_error("Temporary server error");
    else throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
    if(!size||size>maxSourceLength||(cache->total&&cache->total!=size)||(lease.bytes&&size!=lease.bytes)||
        (!mediaParam&&!cache->etag.empty()&&!r.etag.empty()&&cache->etag!=r.etag))
        throw MediaError{MF_E_INVALID_FILE_FORMAT};
    auto mime=r.mime.substr(0,r.mime.find(L';'));
    if(mime.starts_with(L"text/")||mime.contains(L"html"))throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
    if(opening){
        std::scoped_lock lock(cache->mutex);
        if(closed||stop.stop_requested())return;
        cache->blocks=pm_blocks_new(size);
        if(!cache->blocks)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        cache->total=size;cache->ranges=(r.status==206||mediaParam);
        if(!mediaParam&&r.etag.starts_with(L"\"")&&r.etag.size()<256)cache->etag=r.etag;
        cache->opening=opening=false;
        if(!claim()||busy!=0||last!=std::min(size-1,to))throw MediaError{MF_E_INVALID_FILE_FORMAT};
        cache->cv.notify_all();
    }
    uint64_t position=(r.status==206||mediaParam)?from:0;
    std::span<const char> part;
    std::vector<char> data;
    while(!stop.stop_requested()){
        if(position>busy)return;
        data.clear();data.reserve(size_t(last-busy+1));
        while(position<=last){
            if(stop.stop_requested())return;
            if(part.empty()){
                part=stream.read();
                if(part.empty())throw std::runtime_error("Short audio response");
                if(stats)stats->bytes+=part.size();
            }
            auto n=std::min<uint64_t>(part.size(),position<busy?busy-position:last-position+1);
            if(position>=busy)data.insert(data.end(),part.begin(),part.begin()+n);
            part=part.subspan(n);position+=n;
        }
        std::unique_lock lock(cache->mutex);
        if(closed||stop.stop_requested())return;
        auto held=pm_reader_put(reader,data.data(),data.size());
        if(!held)throw MediaError{STG_E_READFAULT};
        if(stats)stats->peakBytes.store(std::max<uint64_t>(stats->peakBytes.load(),held));
        cache->cv.notify_all();
        if(cache->ranges||position==size)return;
        cache->cv.wait(lock,[&]{return closed||stop.stop_requested()||cache->refused||claim();});
        if(closed||stop.stop_requested()||cache->refused)return;
    }
}
void StreamWindow::run(){
    unsigned failures=0;
    for(;;){
        std::stop_token stop;
        MediaError permanent{S_OK};
        try{
            std::unique_lock lock(cache->mutex);
            cache->cv.wait(lock,[&]{return closed||cache->refused||claim();});
            if(closed||cache->refused)return;
            fetching=true;
            active=std::stop_source{};stop=active.get_token();
            lock.unlock();
            transfer(stop);
            failures=0;
        }catch(MediaError& err){permanent=std::move(err);}
        catch(...){if(!stop.stop_requested())++failures;}
        std::unique_lock lock(cache->mutex);
        release();
        if(permanent.code==E_ACCESSDENIED||permanent.code==HRESULT_FROM_WIN32(ERROR_RETRY)){
            failed=true;error=permanent;
            cache->refused=permanent;
            if(permanent.code==E_ACCESSDENIED)cache->resumeAt=0;
            cache->cv.notify_all();
            return;
        }
        if(closed)return;
        if(stop.stop_requested()){failures=0;continue;}
        if(FAILED(permanent.code)||failures>=4){
            error=FAILED(permanent.code)?std::move(permanent):MediaError{HRESULT_FROM_WIN32(ERROR_CONNECTION_ABORTED),L"The audio connection was interrupted"};
            failed=true;cache->cv.notify_all();return;
        }
        if(failures){
            if(stats)++stats->retries;
            cache->cv.wait_for(lock,std::chrono::milliseconds(130<<(failures-1)),[&]{return closed||cache->refused||stop.stop_requested();});
        }
    }
}
uint64_t StreamWindow::size(){
    std::unique_lock lock(cache->mutex);
    cache->cv.wait(lock,[&]{return closed||failed||cache->refused||reader;});
    if(closed)throw MediaError{E_ABORT};
    if(cache->refused)throw *cache->refused;
    if(failed)throw error;
    return cache->total;
}
size_t StreamWindow::read(uint64_t pos,std::span<char> dest){
    auto length=size();
    size_t copied=0;
    bool waiting=false;
    std::unique_lock lock(cache->mutex);
    while(copied<dest.size()&&pos<length){
        if(closed)throw MediaError{E_ABORT};
        if(cache->refused)throw *cache->refused;
        auto n=pm_reader_read(reader,pos,dest.data()+copied,dest.size()-copied);
        if(n<0)throw MediaError{STG_E_READFAULT};
        if(n){
            cache->cv.notify_all();
            copied+=n;pos+=n;waiting=false;
            continue;
        }
        if(failed)throw error;
        if(!waiting){
            if(fetching&&(pos<busy||(cache->ranges&&pos>last)))active.request_stop();
            waiting=true;cache->cv.notify_all();
        }
        cache->cv.wait(lock);
    }
    return copied;
}

struct HlsWindow::Impl {
    StreamLease lease;
    ResolveStream resolve;
    std::stop_token parentStop;
    std::stop_source active;
    std::optional<std::stop_callback<std::function<void()>>> stopHook;
    std::mutex mutex;
    std::condition_variable cv;
    std::map<size_t,std::vector<uint8_t>> segments;
    std::optional<size_t> inFlight;
    size_t want=0;
    unsigned renewals=0;
    bool closed=false,failed=false;
    MediaError error{E_FAIL};
    std::jthread worker;

    Impl(StreamLease initial,ResolveStream res,std::stop_token st)
        :lease(std::move(initial)),resolve(std::move(res)),parentStop(st){
        if(lease.segments.empty())throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
        if(parentStop.stop_requested())throw MediaError{E_ABORT};
        stopHook.emplace(parentStop,[this]{cancel();});
    }
    ~Impl(){
        stopHook.reset();
        cancel();
        if(worker.joinable())worker.join();
    }
    void cancel(){
        std::scoped_lock lock(mutex);
        closed=true;active.request_stop();cv.notify_all();
    }
    bool inWindow(size_t idx)const{
        return idx+2>=want&&idx<want+5;
    }
    void evict(){
        for(auto it=segments.begin();it!=segments.end();){
            if(!inWindow(it->first))it=segments.erase(it);
            else ++it;
        }
    }
    std::optional<size_t> nextClaim()const{
        size_t n=lease.segments.size();
        for(size_t i=want;i<std::min(n,want+3);++i){
            if(!segments.contains(i)&&inFlight!=i)return i;
        }
        return std::nullopt;
    }
    std::vector<uint8_t> fetchOne(size_t idx,std::stop_token stop){
        Str target;
        Str ua;
        {
            std::scoped_lock lock(mutex);
            if(idx>=lease.segments.size())throw MediaError{MF_E_INVALID_FILE_FORMAT};
            target=lease.segments[idx].url;
            ua=lease.userAgent;
        }
        if(resolve&&lease.expires&&now()+5>=lease.expires){
            if(renewals>=2)throw MediaError{E_ACCESSDENIED};
            auto fresh=resolve(stop);
            if(stop.stop_requested())return {};
            if(!fresh.isHls()||fresh.segments.size()!=lease.segments.size())throw MediaError{MF_E_INVALID_FILE_FORMAT};
            std::scoped_lock lock(mutex);
            ++renewals;lease=std::move(fresh);
            target=lease.segments[idx].url;
        }
        Str headers=ua.empty()?Str{}:L"User-Agent: "+ua+L"\r\n";
        std::unique_ptr<Http> req;
        try{
            req=std::make_unique<Http>(target,L"GET",headers,std::string_view{},stop);
        }catch(...){
            if(!stop.stop_requested()){
                if(auto alt=trySecondHost(target);!alt.empty()){
                    req=std::make_unique<Http>(alt,L"GET",headers,std::string_view{},stop);
                }else throw;
            }else throw;
        }
        if(req->reply.status==401||req->reply.status==403){
            if(resolve&&renewals<2){
                auto fresh=resolve(stop);
                if(!stop.stop_requested()&&fresh.isHls()&&fresh.segments.size()==lease.segments.size()){
                    std::scoped_lock lock(mutex);
                    ++renewals;lease=std::move(fresh);
                    throw std::runtime_error("Refreshed HLS URLs");
                }
            }
            throw MediaError{E_ACCESSDENIED,L"The media server denied this HLS stream."};
        }
        auto& reply=req->reply;
        if(reply.status==429||((reply.status==503||reply.status==408)&&!reply.retryAfter.empty())){
            auto seconds=decimal(reply.retryAfter);
            throw MediaError{HRESULT_FROM_WIN32(ERROR_RETRY),L"The audio server asked to pause. Try again later.",
                             false,now()+double(seconds?seconds:60)};
        }
        if(reply.status!=200)throw std::runtime_error("HLS segment error");
        std::vector<uint8_t> bytes;
        for(;;){
            auto part=req->read();
            if(part.empty())break;
            if(bytes.size()+part.size()>16*1024*1024)throw MediaError{MF_E_INVALID_FILE_FORMAT};
            bytes.insert(bytes.end(),reinterpret_cast<const uint8_t*>(part.data()),reinterpret_cast<const uint8_t*>(part.data()+part.size()));
        }
        stripId3(bytes);
        if(bytes.empty())throw std::runtime_error("Empty HLS segment");
        return bytes;
    }
    void run(){
        unsigned failures=0;
        for(;;){
            size_t idx=0;
            std::stop_token stop;
            {
                std::unique_lock lock(mutex);
                cv.wait(lock,[&]{return closed||failed||nextClaim().has_value();});
                if(closed||failed)return;
                idx=*nextClaim();
                inFlight=idx;
                active=std::stop_source{};
                stop=active.get_token();
            }
            MediaError permanent{S_OK};
            try{
                auto bytes=fetchOne(idx,stop);
                std::scoped_lock lock(mutex);
                inFlight.reset();
                if(closed||stop.stop_requested()){
                    if(closed)return;
                    failures=0;cv.notify_all();continue;
                }
                if(inWindow(idx))segments.insert_or_assign(idx,std::move(bytes));
                evict();
                failures=0;
                cv.notify_all();
                continue;
            }catch(MediaError& e){permanent=std::move(e);}
            catch(...){if(!stop.stop_requested())++failures;}
            std::unique_lock lock(mutex);
            inFlight.reset();
            if(closed)return;
            if(stop.stop_requested()){failures=0;cv.notify_all();continue;}
            if(FAILED(permanent.code)||failures>=5){
                error=FAILED(permanent.code)?std::move(permanent):MediaError{HRESULT_FROM_WIN32(ERROR_CONNECTION_ABORTED),L"The audio connection was interrupted"};
                failed=true;cv.notify_all();return;
            }
            if(failures){
                cv.wait_for(lock,std::chrono::milliseconds(150<<(failures-1)),[&]{return closed||stop.stop_requested();});
            }
        }
    }
    std::vector<uint8_t> readSegment(size_t idx){
        std::unique_lock lock(mutex);
        if(closed)throw MediaError{E_ABORT};
        if(idx>=lease.segments.size())throw MediaError{MF_E_INVALID_FILE_FORMAT};
        // The decoder knows the saved offset. Do not start at segment zero
        // and race a second request for the actual resume point.
        want=idx;
        if(!worker.joinable())worker=std::jthread([this]{run();});
        if(inFlight&&(*inFlight<idx||*inFlight>=idx+3))active.request_stop();
        cv.notify_all();
        cv.wait(lock,[&]{return closed||failed||segments.contains(idx);});
        if(closed)throw MediaError{E_ABORT};
        if(failed)throw error;
        // A sequential decoder owns the current segment. Transfer its bytes
        // instead of keeping a duplicate behind three prefetched segments.
        auto bytes=std::move(segments.at(idx));
        segments.erase(idx);want=idx+1;
        cv.notify_all();
        return bytes;
    }
};

HlsWindow::HlsWindow(StreamLease initial,ResolveStream resolver,std::stop_token stop)
    :impl(std::make_unique<Impl>(std::move(initial),std::move(resolver),stop)){}
HlsWindow::~HlsWindow()=default;
size_t HlsWindow::segmentCount()const{
    std::scoped_lock lock(impl->mutex);
    return impl->lease.segments.size();
}
double HlsWindow::segmentStart(size_t index)const{
    std::scoped_lock lock(impl->mutex);
    return index<impl->lease.segments.size()?impl->lease.segments[index].start:0.0;
}
double HlsWindow::duration()const{
    std::scoped_lock lock(impl->mutex);
    return impl->lease.seconds;
}
std::vector<uint8_t> HlsWindow::readSegment(size_t index){return impl->readSegment(index);}
}
