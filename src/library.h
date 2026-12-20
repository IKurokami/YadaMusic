#pragma once
#include "models/track.h"
#include "audio/remix.h"
#include <thread>
#include <atomic>
#include <map>
#include <deque>
#include <condition_variable>
#include <unordered_set>

struct sqlite3;
namespace pm {
using Settings=std::map<Str,Str>;
using Lists=std::map<Str,Ids>;
using Paths=std::vector<fs::path>;
using Call=std::function<void()>;
class Worker {
    std::mutex mutex;
    std::condition_variable cv;
    std::deque<Call> tasks;
    std::thread thread;
    std::atomic<bool> stopped=false;
    void run();
public:
    std::function<void(Str)> error;
    bool cancelled()const{return stopped.load();}
    void enqueue(Call work,bool priority=false);
    void finish(bool discard=false);
    ~Worker(){finish();}
};
struct Version {
    Id id{},track{};
    Str name;
    RemixParams params;
    int64_t created{},updated{};
    bool pinned{};
};
enum class VersionOp { Save,Update,Rename,Duplicate,Pin,Delete,Restore };
using Versions=std::vector<Version>;
Str versionError(View name,Id track,Id except,const Versions&);
struct Library {
    Versions versions;
    bool invalidMix{};
    std::vector<Track> tracks;
    Settings settings;
    Lists lists;
    Ids queue;
};
struct Batch {
    std::vector<Track> tracks;
    Ids ids;
    Lists lists;
    unsigned skipped=0;
    bool complete=false;
};
Str readText(const fs::path& path,size_t limit=2*1024*1024);
bool writeText(const fs::path& path,View value);
Id stableId(View canonical);
Str suffix(const fs::path& path);
bool audioPath(const fs::path&);
bool playlistPath(const fs::path&);
Track inspect(const fs::path& file);
class Store {
    sqlite3* sql=nullptr;
    void exec(const char*);
    void writeTracks(const std::vector<Track>& tracks);
public:
    ~Store();
    void open(const fs::path&);
    Library read();
    Versions versions(bool& invalid);
    Version change(VersionOp,Version);
    void put(const std::vector<Track>& tracks);
    void remove(Id id);
    void save(const Settings&);
    void playlist(const Str& name,const Ids& ids,bool erase=false,const std::vector<Track>& metadata={});
    void scan(const Paths&,const std::function<void(Batch)>& send,const std::function<bool()>& cancel);
};
}
