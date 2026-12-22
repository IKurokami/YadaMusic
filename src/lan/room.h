// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "audio/audio.h"
#include <optional>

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
struct Filter {
    Str label;
    bool selected{};
    bool operator==(const Filter&)const=default;
};
struct Sound {
    Effects fx;
    int preset{};
    RemixParams remix;
    bool enabled{},compare{};
    bool operator==(const Sound&)const=default;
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
    const Song* current()const{return order&&cursor<order->size()?&(*order)[cursor]:nullptr;}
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
struct Member {
    unsigned id{};
    Str name;
    Photo photo;
    unsigned access=defaultAccess,shape{};
    bool operator==(const Member&)const=default;
};
enum class Placement:unsigned { End,Next,Now };
struct Collection {
    std::shared_ptr<const Queue> songs;
    Placement placement{};
    unsigned member{};
};
struct Suggestion {
    unsigned id{},member{};
    Song song;
    Str video;
    bool direct{};
    Placement placement{};
    std::vector<unsigned> votes;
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
struct Status {
    bool host{},live{},waiting{},advertising{},approval{};
    Str error,invite,address,network;
    unsigned me{};
    std::vector<Member> people,knocks;
    Music music;
    double updated{};
    std::vector<Suggestion> requests;
    unsigned receipt{};
    Response response{};
    const Member* member(unsigned id)const;
    bool can(Access permission)const;
};
class Room {
    struct Impl;
    std::unique_ptr<Impl> impl;
    explicit Room(std::unique_ptr<Impl>);
public:
    ~Room();
    // The caller owns the audio pipes and stops the room before releasing them.
    static std::unique_ptr<Room> host(const Network&,Str name,AudioPipe& source,Photo photo={},unsigned shape=0,bool discoverable=false);
    static std::unique_ptr<Room> join(Str invite,Str name,float volume,bool localOnly=false,AudioPipe* output=nullptr,Photo photo={},unsigned shape=0,std::optional<Nearby> nearby={});
    Status status()const;
    void publish(Music);
    bool admit(unsigned id,bool accept);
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
    bool suggest(Song song,Str video,Placement=Placement::End);
    bool enqueue(Queue songs,Placement);
    std::vector<Collection> takeCollections();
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
