// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "audio/audio.h"
#include "lan/timing.h"
#include <map>
#include <optional>
#include <span>
#include <string>

namespace pm::lan {
enum class Link { Lan, Tailscale, Radmin, Loopback };
struct Network {
    Link link{};
    Str name,address;
    unsigned index{},prefix{};
    bool accepts(View peer)const;
    bool operator==(const Network&)const=default;
};
std::vector<Network> networks(bool localOnly=false);
constexpr unsigned maxPeople=16, maxQueue=10000, maxRequests=12, maxActivity=24, maxCollection=2500;
struct Nearby {
    Str name,address,network;
    unsigned short port{};
    unsigned people{};
    std::array<unsigned char,32> publicKey{};
    bool operator==(const Nearby&)const=default;
};
// Bound to the chosen adapter only. Keep this alive while the join UI is open.
class Discovery {
    struct Impl;
    std::unique_ptr<Impl> impl;
public:
    explicit Discovery(const Network&);
    ~Discovery();
    bool available()const;
    std::vector<Nearby> poll();
};

struct Song {
    Str title,artist;
    double duration{};
    // Opaque per-occurrence ID, independent of file paths and track IDs.
    unsigned key{};
    Str video,addedBy,editedBy;
    bool operator==(const Song&)const=default;
};
using Queue=std::vector<Song>;
// Metadata is bounded by the wire limit. Only compact occurrence keys
// are retained for host-only operations outside the current window.
using QueueKeys=std::vector<unsigned>;
struct QueueWindow {
    std::shared_ptr<const QueueKeys> keys;
    size_t first{};
    static size_t start(size_t count,size_t cursor);
    bool matches(const Queue&,size_t cursor)const;
};
struct Filter {
    Str label;
    bool selected{};
    bool operator==(const Filter&)const=default;
};
struct Sound {
    Effects fx;
    RemixParams remix;
    bool enabled{},compare{},global{};
    bool operator==(const Sound&)const=default;
};
enum class RoomMode { Listen,Karaoke };
enum class Singing:unsigned { None,Solo,Duet };
enum class Turn:unsigned { Register,Open,Join,Solo,Leave,Clear,Assign,Pair };
struct Singers {
    unsigned lead{},partner{};
    bool open{};
    bool includes(unsigned member)const{return member&&(member==lead||member==partner);}
    bool operator==(const Singers&)const=default;
};
struct Registration {
    unsigned key{},member{};
    Singing singing{};
};
// Only outstanding turns travel with the live room state, independently
// of the potentially much larger, immutable music queue.
constexpr size_t maxTurns=128;
struct Karaoke {
    unsigned singer{}; // Zero for a regular listening room, otherwise an admitted member ID.
    bool reduceVocals{};
    bool interactive{}; // Registration and two-way voice supported by the host.
    bool voiceChat{}; // Low-latency open group voice chat inside karaoke.
    std::map<unsigned,Singers> turns;
    bool leadOnly{};
    bool operator==(const Karaoke&)const=default;
};
struct Music {
    std::shared_ptr<const Queue> order;
    unsigned cursor{};
    bool playing{},shared{},shuffled{};
    int repeat{};
    double position{},rate{1},duration{};
    Sound sound;
    std::vector<Str> activity;
    // Only labels are shared. Station parameters and continuations stay
    // on the host that received them from the service.
    std::vector<Filter> filters;
    Karaoke karaoke;
    // Manual picks following the cursor, relative to any shared queue window.
    // Older hosts omit the field and retain a single undivided list.
    std::optional<unsigned> queued;
    const Song* current()const{return order&&cursor<order->size()?&(*order)[cursor]:nullptr;}
    Singers singers(unsigned key)const{
        auto it=karaoke.turns.find(key);
        if(it!=karaoke.turns.end())return it->second;
        return {current()&&current()->key==key?karaoke.singer:0};
    }
    Singers onStage()const{return current()?singers(current()->key):Singers{karaoke.singer};}
    size_t remaining()const{
        if(!current())return 0;
        return repeat==2?1:repeat==1?order->size():order->size()-cursor-1;
    }
    size_t next(size_t offset)const{
        return repeat==2?cursor:(cursor+1+offset)%order->size();
    }
    bool operator==(const Music&)const=default;
};
// A fixed, cropped BGRA portrait needs neither a path nor a network image decoder.
constexpr unsigned photoEdge=96, shapeCount=7;
using Portrait=std::array<uint32_t,photoEdge*photoEdge>;
using Photo=std::shared_ptr<const Portrait>;
// Metadata-free, size-limited JPEG. Artwork is transferred on demand in
// separate chunks, behind the clock, playback controls and Opus audio.
constexpr unsigned fullArt=0x80000000u;
constexpr size_t maxCoverBytes=2*1024*1024,maxThumbBytes=96*1024;
using Picture=std::shared_ptr<const std::string>;
enum Access:unsigned { RequestSongs=1,PlayPause=2,SkipSongs=4,AddSongs=8,EditQueue=16,EditSound=32 };
constexpr unsigned playbackAccess=PlayPause|SkipSongs;
constexpr unsigned defaultAccess=RequestSongs|AddSongs|EditQueue|EditSound;
constexpr unsigned allAccess=defaultAccess|playbackAccess;
enum class VoiceMix { Room, Local };
struct Member {
    unsigned id{};
    Str name;
    Photo photo;
    unsigned access=defaultAccess,shape{};
    bool mic{};
    static constexpr int maxVoiceDb=18,maxVoicePercent=500;
    static constexpr float maxVoiceGain=5.f;
    int voiceDb{},localDb{}; // Only the host's voiceDb is sent in the roster.
    int voicePercent=-1,localPercent=-1; // -1 derives from dB; 0..500 sets linear gain (0=mute, 500=5x).
    int effectiveVoicePercent(VoiceMix mix)const{
        int pct=mix==VoiceMix::Room?voicePercent:localPercent;
        if(pct>=0)return std::clamp(pct,0,maxVoicePercent);
        int db=mix==VoiceMix::Room?voiceDb:localDb;
        return std::clamp(int(std::lround(std::pow(10.f,db/20.f)*100.f)),0,maxVoicePercent);
    }
    float effectiveVoiceGain(VoiceMix mix)const{
        int pct=mix==VoiceMix::Room?voicePercent:localPercent;
        if(pct>=0)return std::clamp(pct,0,maxVoicePercent)*.01f;
        int db=mix==VoiceMix::Room?voiceDb:localDb;
        return db?std::pow(10.f,db/20.f):1.f;
    }
    bool operator==(const Member&)const=default;
};
enum class Placement:unsigned { End,Next,Now };
struct Collection {
    std::shared_ptr<const Queue> songs;
    Placement placement{};
    unsigned member{};
    bool allowed(const Member* p)const{
        return p&&(p->access&AddSongs)&&(p->access&EditQueue)&&
               (placement!=Placement::Now||(p->access&SkipSongs));
    }
};
// Labels and occurrence keys can be prepared a few songs at a time.
// Only this builder can hand an already validated order to the uploader.
class CollectionBuilder {
    friend class Room;
    Queue songs;
    bool valid=true;
public:
    void reserve(size_t count){songs.reserve(std::min(count,size_t(maxCollection)));}
    bool append(View title,View artist,double duration,View video);
    size_t size()const{return songs.size();}
    bool empty()const{return songs.empty();}
};
struct Suggestion {
    unsigned id{},member{};
    Song song;
    Str video;
    bool direct{};
    Placement placement{};
    std::vector<unsigned> votes;
    Singing singing{};
    bool operator==(const Suggestion&)const=default;
};
enum class Response:unsigned char { Pending,Added,Declined,Duplicate,Busy,Denied,Stale };
enum class Command { Play, Pause, Previous, Next };
enum class Change:unsigned { Move,Remove,Jump,Clear,Shuffle,Repeat,Seek,Equalizer,Remix,Radio };
struct Edit {
    Change kind{};
    unsigned key{},target{};
    double position{};
    Sound sound;
    unsigned member{};
};
Access required(Change);
// Follow the backing samples through a pause or a change in room delay.
// Both coordinates are seconds, in media time and local device time.
struct KaraokeTimeline {
    unsigned key{};
    Audio::Presentation previous{},beforeGap{};
    double position(unsigned song,Audio::Presentation sample,double time,double rate,bool extrapolate);
};
struct Status {
    bool host{},live{},waiting{},advertising{},approval{};
    Str error,invite,address,network;
    unsigned me{};
    Latency latency;
    std::vector<Member> people,knocks;
    Music music;
    double updated{};
    Audio::Presentation presentation;
    std::vector<Suggestion> requests;
    unsigned receipt{};
    Response response{};
    const Member* member(unsigned id)const;
    bool can(Access permission)const;
    // Host-only slots between accepting an addition and publishing its queue key.
    size_t stagedTurns{};
    bool turnAvailable()const;
    Response changeTurn(unsigned actor,unsigned key,Turn action,unsigned selected=0,std::span<const unsigned> keys={});
    void removeSinger(unsigned member);
    void updateTurns(Music&,std::span<const Registration>,std::span<const unsigned> keys={})const;
};
// Optional stereo PCM endpoints for a headless participant. As with the
// music pipes, their owner keeps them alive until the room closes.
struct VoiceIO {
    AudioPipe* input{};
    AudioPipe* output{};
    // Local WASAPI endpoint IDs. Pipes take precedence over device IDs.
    std::wstring musicId{},voiceId{},micId{};
};
// Local to this participant. The mic boost precedes both Opus and the
// self-monitor. The other singers' boost never reaches the relay.
struct VoiceBoost {
    static constexpr int maxMicDb=24,maxOthersDb=18,maxOthersPercent=500;
    int micDb{},othersDb{},othersPercent=-1; // -1 derives from othersDb; 0..500 sets linear gain.
    int effectiveOthersPercent()const{
        if(othersPercent>=0)return std::clamp(othersPercent,0,maxOthersPercent);
        return std::clamp(int(std::lround(std::pow(10.f,std::clamp(othersDb,0,maxOthersDb)/20.f)*100.f)),0,maxOthersPercent);
    }
    float effectiveOthersGain()const{
        if(othersPercent>=0)return std::clamp(othersPercent,0,maxOthersPercent)*.01f;
        return std::pow(10.f,std::clamp(othersDb,0,maxOthersDb)/20.f);
    }
};
class Room {
    struct Impl;
    std::unique_ptr<Impl> impl;
    explicit Room(std::unique_ptr<Impl>);
public:
    ~Room();
    // Silence immediately and signal cancellation. Destruction joins the
    // worker and must complete before releasing the caller's audio pipes.
    void requestStop();
    // The caller owns the audio pipes and stops the room before releasing them.
    static std::unique_ptr<Room> host(const Network&,Str name,AudioPipe& source,Photo photo={},unsigned shape=0,
                                      bool discoverable=false,RoomMode mode=RoomMode::Listen,VoiceIO voice={});
    static std::unique_ptr<Room> join(Str invite,Str name,float volume,bool localOnly=false,AudioPipe* output=nullptr,Photo photo={},unsigned shape=0,std::optional<Nearby> nearby={},VoiceIO voice={});
    Status status()const;
    // Playback updates cannot grant a turn or change the room's vocal setting.
    bool publish(Music,std::span<const Registration> added={},Audio::Presentation presentation={},
                 QueueWindow window={});
    // Keep controls live on the last committed order while a replacement
    // is assembling. A new occurrence must wait for its own metadata.
    void refreshPlayback(Music,Audio::Presentation={});
    // Hold a slot for a host picker addition until the next publish.
    bool reserveTurn();
    bool sing(unsigned key,Turn action,unsigned selected=0);
    bool nextSinger();
    bool setVocalReduction(bool,bool leadOnly=false);
    bool setVoiceChat(bool);
    // Empty IDs follow Windows. Switching inputs preserves mute.
    void setDevices(std::wstring musicId,std::wstring voiceId,std::wstring micId);
    bool setMicrophone(bool);
    Microphone::State microphoneState()const;
    bool microphone()const;
    bool setMonitor(bool,float gain=1.f);
    bool monitoring()const;
    void setVoiceBoost(VoiceBoost);
    bool setSingerLevel(unsigned member,VoiceMix,int db);
    bool setSingerPercent(unsigned member,VoiceMix,int percent);
    float micPeak()const;
    // A guest may fine-tune music and lyrics relative to the host for this
    // connection only. A positive value delays them on the local device.
    int musicOffset()const;
    bool setMusicOffset(int ms);
    bool admit(unsigned id,bool accept,std::optional<unsigned> access={});
    void profile(Photo,unsigned shape);
    void volume(float);
    void send(Command);
    AudioScope& visualizer()noexcept;
    std::vector<Command> takeCommands();
    bool edit(Edit);
    std::vector<Edit> takeEdits();
    bool setAccess(unsigned member,unsigned access);
    // Apply a new room-wide default to current and future listeners.
    // The host can then grant exceptions using individual permissions.
    bool requireApproval(bool);
    bool suggest(Song song,Str video,Placement=Placement::End,Singing=Singing::None);
    bool enqueue(Queue songs,Placement);
    bool enqueuePrepared(CollectionBuilder&&,Placement);
    // Keep the front batch in the bounded inbox until the host is ready.
    // Permissions can change or a guest can leave between these calls.
    Collection pendingCollection()const;
    std::optional<Str> finishCollection(const Collection&,bool accept);
    bool decide(unsigned request,bool accepted,bool requireDirect=false);
    bool withdraw(unsigned request);
    bool vote(unsigned request);
    // The high bit of a picture ID selects Now playing resolution.
    void want(unsigned id);
    std::vector<unsigned> takeWanted();
    void supply(unsigned id,Picture picture);
    Picture picture(unsigned id)const;
};
}
