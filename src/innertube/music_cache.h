#pragma once
#include "innertube/youtube.h"
#include <condition_variable>

struct sqlite3;
namespace pm::yt {
struct Counters {
    std::atomic<uint64_t> requests{},bytes{},memoryHits{},diskHits{},coalesced{},retries{};
    std::atomic<uint64_t> transferred{},reused{};
    std::atomic<uint64_t> playerReplies{},adTimelines{},audioFormats{},directFormats{},cipheredFormats{};
    Statistics snapshot()const{
        return {requests.load(),bytes.load(),memoryHits.load(),diskHits.load(),coalesced.load(),retries.load(),
                transferred.load(),reused.load(),playerReplies.load(),adTimelines.load(),audioFormats.load(),
                directFormats.load(),cipheredFormats.load()};
    }
};

// Caches public metadata and encoded thumbnails. Each value has a TTL and a
// byte cost. In-flight requests are shared even when the TTL is zero.
class MetadataCache {
public:
    enum class DiskUse { Normal, OfflineFallback };
    using Bytes=std::shared_ptr<const std::string>;
    using Fetch=std::function<std::string()>;
    explicit MetadataCache(fs::path folder,Counters& metrics);
    ~MetadataCache();
    using Preview=std::function<void(std::string_view)>;
    Bytes obtain(std::string key,int seconds,bool disk,Stop,Fetch,bool refresh=false,DiskUse=DiskUse::Normal,
                 const Preview& preview={});
    void limit(size_t mb);
    void clear();
    void releaseMemory();
private:
    struct Entry { Bytes bytes; int64_t expires; uint64_t last; };
    struct Flight {
        std::condition_variable_any signal;
        bool done{},cancelled{};
        Bytes answer;
        std::exception_ptr error;
    };
    std::unordered_map<std::string,Entry> memory;
    std::unordered_map<std::string,std::shared_ptr<Flight>> pending;
    std::mutex mutex;
    fs::path file;
    sqlite3* db=nullptr;
    bool disabled=false;
    Counters& counters;
    uint64_t tick{},epoch{};
    size_t used{},budget=24*1024*1024;
    void remember(const std::string&,Bytes,int64_t);
    void open();
    void trim();
    Bytes read(const std::string&,int64_t,DiskUse);
    void write(const std::string&,const std::string&,int64_t);
};
class ArtworkCache {
    MetadataCache& cache;
    Counters& counters;
public:
    ArtworkCache(MetadataCache& c,Counters& s):cache(c),counters(s){}
    MetadataCache::Bytes shared(View url,Stop);
    std::string get(View url,Stop stop){auto bytes=shared(url,stop);return bytes?*bytes:std::string{};}
};
}
