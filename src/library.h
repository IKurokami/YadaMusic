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
    struct Task {Call work;bool interactive;};
    std::mutex mutex;
    std::condition_variable cv;
    std::deque<Task> tasks;
    std::thread thread;
    std::atomic<bool> stopped=false;
    void run();
    void push(Task task,bool front);
public:
    std::function<void(Str)> error;
    bool cancelled()const{return stopped.load();}
    void enqueue(Call work,bool front=false){push({std::move(work),false},front);}
    // Keep FIFO order, e.g. resolving a song must follow account restore.
    void enqueueInteractive(Call work,bool front=false){push({std::move(work),true},front);}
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
// The player only needs this small, indexed slice before its first frame.
// The full library is assembled by the file worker while the player is live.
struct ResumeState {
    Settings settings;
    Track track;
    Versions pinned;
};
struct LibraryIndex {
    std::unordered_map<Id,Track> tracks;
    std::unordered_set<Id> music;
    Ids all;
    // Allocated only for a queue with missing or unsupported entries.
    std::vector<int> queueSlots;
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
    void open(const fs::path&,const fs::path& previousLibrary={});
    ResumeState resume(int startTrack=-1);
    Library read(LibraryIndex* index=nullptr,std::stop_token stop={});
    Versions versions(bool& invalid,Id pinnedFor=0);
    Version change(VersionOp,Version);
    void put(const std::vector<Track>& tracks);
    void remove(Id id);
    void save(const Settings&);
    void playlist(const Str& name,const Ids& ids,bool erase=false,const std::vector<Track>& metadata={});
    void scan(const Paths&,const std::function<void(Batch)>& send,const std::function<bool()>& cancel);
};
}
