#include "innertube/music_cache.h"
#include "innertube/curl_transport.h"
#include <winsqlite/winsqlite3.h>
#include <ctime>

namespace pm::yt {
namespace {
constexpr size_t MiB=1024*1024;
struct Statement {
    sqlite3_stmt* s{};
    Statement(sqlite3* db,const char* sql){sqlite3_prepare_v2(db,sql,-1,&s,nullptr);}
    ~Statement(){sqlite3_finalize(s);}
    bool bind(const std::string& key){
        return s&&sqlite3_bind_text(s,1,key.data(),int(key.size()),SQLITE_STATIC)==SQLITE_OK;
    }
};
void execute(sqlite3* db,const char* sql){sqlite3_exec(db,sql,nullptr,nullptr,nullptr);}
}
MetadataCache::MetadataCache(fs::path folder,Counters& metrics)
    :file(std::move(folder)/L"catalog-cache.db"),counters(metrics){}
MetadataCache::~MetadataCache(){if(db)sqlite3_close(db);}
void MetadataCache::open(){
    if(db||disabled||!budget)return;
    std::error_code ec;
    fs::create_directories(file.parent_path(),ec);
    if(ec||sqlite3_open16(file.c_str(),&db)!=SQLITE_OK){
        if(db)sqlite3_close(db);
        db=nullptr;disabled=true;return;
    }
    sqlite3_busy_timeout(db,75);
    execute(db,R"(PRAGMA page_size=4096; PRAGMA auto_vacuum=FULL;
        PRAGMA journal_mode=MEMORY; PRAGMA cache_size=-512; PRAGMA synchronous=NORMAL;
        CREATE TABLE IF NOT EXISTS cache(k TEXT PRIMARY KEY,v BLOB NOT NULL,expiry INTEGER,created INTEGER);
        CREATE INDEX IF NOT EXISTS age ON cache(created);)");
    trim();
}
void MetadataCache::trim(){
    if(!db)return;
    execute(db,"DELETE FROM cache WHERE expiry<=strftime('%s','now') OR expiry>strftime('%s','now')+86400");
    // A hard SQLite page limit also bounds the key and index overhead.
    for(int n=0;n<64;n++){
        Statement size(db,"PRAGMA page_count");
        if(!size.s||sqlite3_step(size.s)!=SQLITE_ROW||sqlite3_column_int64(size.s,0)*4096<=int64_t(budget))break;
        sqlite3_reset(size.s);
        execute(db,"DELETE FROM cache WHERE rowid IN (SELECT rowid FROM cache ORDER BY created LIMIT 16)");
        if(!sqlite3_changes(db))break;
    }
    execute(db,std::format("PRAGMA max_page_count={}",std::max<size_t>(4,budget/4096)).c_str());
}
void MetadataCache::limit(size_t mb){
    std::scoped_lock lock(mutex);
    budget=std::min<size_t>(mb,64)*MiB;
    std::error_code ec;
    if(!db&&fs::exists(file,ec))open();
    if(!budget){
        epoch++;memory.clear();used=0;
        if(db){sqlite3_close(db);db=nullptr;}
        fs::remove(file,ec);
    }else trim();
}
void MetadataCache::clear(){
    std::scoped_lock lock(mutex);
    ++epoch;memory.clear();used=0;
    std::error_code ec;
    if(!db&&fs::exists(file,ec))open();
    if(db)execute(db,"DELETE FROM cache");
}
void MetadataCache::releaseMemory(){
    // Preserve the compressed disk cache, epoch and in-flight requests.
    // Readers already holding an immutable response remain valid.
    std::scoped_lock lock(mutex);
    memory.clear();used=0;
    if(db)sqlite3_exec(db,"PRAGMA shrink_memory",nullptr,nullptr,nullptr);
}
void MetadataCache::remember(const std::string& key,Bytes bytes,int64_t expiry){
    constexpr size_t cap=6*MiB;
    auto amount=bytes->capacity()+key.size();
    if(amount>cap||!budget)return;
    if(auto i=memory.find(key);i!=memory.end()){
        used-=i->second.bytes->capacity()+key.size();memory.erase(i);
    }
    while(!memory.empty()&&(used+amount>cap||memory.size()>=96)){
        auto oldest=std::ranges::min_element(memory,{},[](auto& pair){return pair.second.last;});
        used-=oldest->first.size()+oldest->second.bytes->capacity();memory.erase(oldest);
    }
    memory.emplace(key,Entry{std::move(bytes),expiry,++tick});used+=amount;
}
MetadataCache::Bytes MetadataCache::read(const std::string& key,int64_t time,DiskUse policy){
    open();if(!db)return {};
    Statement q(db,"SELECT v,expiry FROM cache WHERE k=? AND expiry>? AND length(v)<=4194304");
    if(!q.bind(key)||sqlite3_bind_int64(q.s,2,time)!=SQLITE_OK||sqlite3_step(q.s)!=SQLITE_ROW)return {};
    auto expiry=sqlite3_column_int64(q.s,1);
    auto data=static_cast<const char*>(sqlite3_column_blob(q.s,0));int n=sqlite3_column_bytes(q.s,0);
    if(!data||n<1||expiry>time+86400)return {};
    auto bytes=std::make_shared<std::string>(data,n);
    if(policy==DiskUse::Normal)remember(key,bytes,expiry);
    ++counters.diskHits;return bytes;
}
void MetadataCache::write(const std::string& key,const std::string& value,int64_t expiry){
    if(!db||value.size()>std::min<size_t>(4*MiB,budget/2)||key.size()>4096)return;
    auto insert=[&]{
        Statement q(db,"INSERT OR REPLACE INTO cache VALUES(?,?,?,strftime('%s','now'))");
        if(!q.bind(key))return SQLITE_ERROR;
        sqlite3_bind_blob(q.s,2,value.data(),int(value.size()),SQLITE_STATIC);
        sqlite3_bind_int64(q.s,3,expiry);
        return sqlite3_step(q.s);
    };
    if(insert()==SQLITE_FULL){
        execute(db,"DELETE FROM cache WHERE rowid IN (SELECT rowid FROM cache ORDER BY expiry<=strftime('%s','now') DESC,created LIMIT 24)");
        insert();
    }
}
MetadataCache::Bytes MetadataCache::obtain(std::string key,int ttl,bool disk,Stop stop,Fetch fetch,bool refresh,DiskUse policy,
                                           const Preview& preview){
    if(key.size()>32768)throw std::runtime_error("Music request is too large");
    std::unique_lock lock(mutex);
    // Clearing also separates later callers from work already in flight.
    auto stamp=epoch;
    auto flightKey=std::to_string(stamp)+"|"+key;
    Bytes fallback;
    for(;;){
        if(stop.stop_requested())throw std::runtime_error("Request cancelled");
        auto clock=std::time(nullptr);
        if(ttl>0&&!refresh){
            if(auto item=memory.find(key);item!=memory.end()&&item->second.expires>clock){
                ++counters.memoryHits;item->second.last=++tick;return item->second.bytes;
            }
            if(disk&&policy==DiskUse::Normal)if(auto bytes=read(key,clock,policy))return bytes;
        }
        auto existing=pending.find(flightKey);
        if(existing==pending.end()){
            // Only the leader reads the backup. A disk copy is never promoted
            // to a current-session entry, even after a network failure.
            if(ttl>0&&!refresh&&disk&&policy==DiskUse::OfflineFallback)fallback=read(key,clock,policy);
            break;
        }
        auto f=existing->second;++counters.coalesced;
        f->signal.wait(lock,stop,[&]{return f->done;});
        if(stop.stop_requested())throw std::runtime_error("Request cancelled");
        if(f->cancelled)continue; // The first caller left. A waiting caller still wants the result.
        if(f->error)std::rethrow_exception(f->error);
        return f->answer;
    }
    auto f=std::make_shared<Flight>();
    pending.emplace(flightKey,f);lock.unlock();
    try{
        // Only the leader publishes a preview, outside the cache lock. A
        // malformed disk entry must never prevent the live request.
        if(fallback&&preview&&!stop.stop_requested()){
            try{preview(*fallback);}catch(const std::exception&){}
            if(stop.stop_requested())throw std::runtime_error("Request cancelled");
        }
        auto answer=std::make_shared<std::string>(fetch());
        if(stop.stop_requested())throw std::runtime_error("Request cancelled");
        lock.lock();f->answer=answer;
        if(ttl>0&&stamp==epoch&&!answer->empty()){
            auto expiry=std::time(nullptr)+std::min(ttl,86400);
            remember(key,answer,expiry);
            if(disk){open();write(key,*answer,expiry);}
        }
    }catch(const std::runtime_error&){
        if(!lock.owns_lock())lock.lock();
        f->cancelled=stop.stop_requested();
        if(fallback&&!f->answer&&!f->cancelled&&epoch==stamp)f->answer=std::move(fallback);
        else f->error=std::current_exception();
    }catch(...){
        if(!lock.owns_lock())lock.lock();
        f->cancelled=stop.stop_requested();f->error=std::current_exception();
    }
    f->done=true;pending.erase(flightKey);lock.unlock();f->signal.notify_all();
    if(f->error)std::rethrow_exception(f->error);
    return f->answer;
}
MetadataCache::Bytes ArtworkCache::shared(View url,Stop stop){
    if(!artworkUrl(url))return {};
    auto bytes=cache.obtain("cover|"+utf8(url),86400,true,stop,[&]{
        auto reply=sendRequest({url,L"Accept: image/jpeg,image/png,image/webp\r\n",{},3*MiB},counters,stop);
        if(!reply||reply->status!=200||!reply->mime.starts_with(L"image/"))
            throw std::runtime_error("Artwork unavailable");
        return std::move(reply->body);
    });
    return bytes;
}
}
