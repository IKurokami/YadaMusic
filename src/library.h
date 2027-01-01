#pragma once
#include "models/track.h"
#include "models/library_order.h"
#include "audio/remix.h"
#include <thread>
#include <objbase.h>
#include <atomic>
#include <map>
#include <deque>
#include <condition_variable>
#include <unordered_set>
#include <unordered_map>

struct sqlite3;
namespace pm {
using Settings=std::map<Str,Str>;
using Lists=std::map<Str,Ids>;
struct MixActivity {int64_t added{};unsigned nights{},priorYear{};};
using MixHistory=std::unordered_map<Id,MixActivity>;
using Paths=std::vector<fs::path>;
using Call=std::function<void()>;
class Worker {
    struct Task {Call work;bool interactive;bool replaceable=false;Str series;};
    DWORD apartment=COINIT_MULTITHREADED;
    std::mutex mutex;
    std::condition_variable cv;
    std::deque<Task> tasks;
    std::thread thread;
    std::atomic<bool> stopped=false;
    void run();
    void push(Task task,bool front);
public:
    Worker()=default;
    explicit Worker(DWORD model):apartment(model){}
    std::function<void(Str)> error;
    bool cancelled()const{return stopped.load();}
    void enqueue(Call work,bool front=false){push({std::move(work),false},front);}
    // Keep FIFO order, e.g. resolving a song must follow account restore.
    void enqueueInteractive(Call work,bool front=false){push({std::move(work),true},front);}
    // Only adjacent snapshots of the same series supersede one another.
    // A regular task always keeps its place, including metadata writes.
    void enqueueLatest(Call work,Str series={},bool interactive=true){
        push({std::move(work),interactive,true,std::move(series)},false);
    }
    void finish(bool discard=false);
    ~Worker(){finish();}
};
Str encodeMix(const RemixParams&);
bool decodeMix(const Str&,RemixParams&);
struct Version {
    Id id{},track{};
    Str name;
    RemixParams params;
    int64_t created{},updated{};
    bool pinned{};
};
enum class VersionOp { Save,Update,Rename,Duplicate,Pin,Delete,Restore };
using Versions=std::vector<Version>;
// Built on the file worker in the same newest-first order as Store::versions.
// Lookups and drawing must stay local to the selected song.
class VersionIndex {
    struct Song {
        Versions rows;
        std::map<Str,Id> names;
        std::map<Str,size_t> nextCopy;
        size_t pinned=SIZE_MAX;
    };
    std::unordered_map<Id,Song> songs;
    std::unordered_map<Id,size_t> slots;
public:
    VersionIndex()=default;
    explicit VersionIndex(Versions);
    const Versions& forSong(Id track)const;
    const Version* find(Id track,Id id)const;
    const Version* pinned(Id track)const;
    Str duplicateName(const Version&)const;
    bool taken(Id track,Id except,const Str& key)const;
};
Str versionError(View name,Id track,Id except,const VersionIndex&);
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
    Ids music;
    LibraryOrder all;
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
    void removeUnusedMusic();
public:
    ~Store();
    void open(const fs::path&,const fs::path& previousLibrary={});
    ResumeState resume(int startTrack=-1,bool includeMixes=true);
    void releaseCache(){if(sql)exec("PRAGMA shrink_memory");}
    Library read(LibraryIndex* index=nullptr,std::stop_token stop={},bool includeMixes=true);
    Versions versions(bool& invalid,Id pinnedFor=0);
    Version change(VersionOp,Version);
    void put(const std::vector<Track>& tracks);
    void remove(Id id);
    void removeLocal(const Ids& ids);
    void clearHistory();
    void recordMix(const Ids&,int year,int64_t added,bool night);
    MixHistory mixHistory(int year);
    void removeMixHistory();
    void beginPluginErase(std::string_view id);
    void finishPluginErase(std::string_view id,bool installed);
    static bool osuPreference(View key);
    void save(const Settings&);
    enum class Cleanup {Immediate,Deferred};
    void playlist(const Str& name,const Ids& ids,bool erase=false,const std::vector<Track>& metadata={},
                  Cleanup cleanup=Cleanup::Immediate);
    void pruneMusic();
    void pruneMusic(const Ids& retired);
    void scan(const Paths&,const std::function<void(Batch)>& send,const std::function<bool()>& cancel);
};
}
