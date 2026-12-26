#pragma once
#include "models/track.h"
#include <optional>
namespace pm::yt {
// Keep service IDs and model objects separate from playable audio Sources.
// A result from the catalog can never be mistaken for a direct media URL.
enum class Kind { Video,Playlist,Channel,Import,Song,Album,Category,Radio };
struct Entry {
    Kind kind{};
    Str id,title,artist,image,channel,item;
    int seconds{};
    bool editable{};
    Str album,albumId,params,subtitle;
    ArtistCredits credits;
    bool track()const{return kind==Kind::Song||kind==Kind::Video;}
    bool valid()const;
    bool same(const Entry& b)const{return (kind==b.kind||(track()&&b.track()))&&id==b.id&&params==b.params;}
    Str link(bool radio=false)const;
};
std::optional<Entry> parseLink(View url);
Str searchUrl(View query);
bool artworkUrl(View url);
enum class Page { Discover,Search,Explore,Trending,Moods,Releases,Details,Radio,Related,
    Library,MyPlaylists,Likes,Subscriptions,Albums,History };
enum class Filter { All,Songs,Videos,Albums,Artists,Playlists,Community,Featured };
enum class Quality { Automatic,Economy,High };
// The server chooses both the chips and the command for each station.
struct RadioCommand {
    Str video,playlist,params;
    bool valid()const{
        return (!video.empty()||!playlist.empty())&&params.size()<=4096&&
            (video.empty()||Entry{Kind::Song,video}.valid())&&
            (playlist.empty()||Entry{Kind::Radio,playlist}.valid());
    }
};
struct RadioChip {
    Str label;
    RadioCommand command;
    bool selected{};
};
struct VideoSegment {
    double primaryStart{},counterpartStart{},duration{};
};
struct VideoInfo {
    bool hasVideo{};
    Str videoId;
    std::vector<VideoSegment> segments;
    double mapTime(double audioSeconds,double videoDuration=0)const{
        if(segments.empty())return videoDuration>0?std::clamp(audioSeconds,0.,videoDuration):std::max(0.,audioSeconds);
        double mapped=segments.front().counterpartStart;
        bool matched=false;
        for(const auto& seg:segments){
            if(audioSeconds+0.001>=seg.primaryStart&&audioSeconds<seg.primaryStart+seg.duration){
                mapped=seg.counterpartStart+(audioSeconds-seg.primaryStart);
                matched=true;break;
            }
            if(audioSeconds>=seg.primaryStart+seg.duration)mapped=seg.counterpartStart+seg.duration;
        }
        if(!matched&&audioSeconds<segments.front().primaryStart)mapped=segments.front().counterpartStart;
        return videoDuration>0?std::clamp(mapped,0.,videoDuration):std::max(0.,mapped);
    }
};
struct Query {
    Page page=Page::Discover;
    Str text;
    Entry source;
    Str token;
    Filter filter=Filter::All;
    bool refresh{};
    std::optional<RadioCommand> tuning;
};
struct Shelf {
    Str title;
    size_t first{},count{};
    Entry more;
    bool trackList{};
};
struct Result {
    Str title,subtitle,more;
    std::vector<Entry> rows;
    bool limited{};
    std::vector<Shelf> shelves;
    Str lyricsId,relatedId,image;
    bool editable{};
    std::optional<Filter> appliedFilter;
    Str correctedQuery,notice;
    bool corrected{};
    std::vector<RadioChip> chips;
    // A shelf can outlive its browse endpoint. Keep only its visible
    // entries, never the parent feed's continuation or editing rights.
    Result section(const Shelf& shelf)const{
        Result result;
        result.title=shelf.title;
        if(shelf.first<rows.size()){
            auto begin=rows.begin()+shelf.first;
            result.rows.assign(begin,begin+std::min(shelf.count,rows.size()-shelf.first));
        }
        return result;
    }
};
struct Suggestions {
    std::vector<Str> terms;
    std::vector<Entry> matches;
};
struct Statistics {
    uint64_t requests{},bytes{},memoryHits{},diskHits{},coalesced{},retries{};
    uint64_t transferred{},reused{};
    uint64_t playerReplies{},adTimelines{},audioFormats{},directFormats{},cipheredFormats{};
};
struct Channel { Str id,name; bool edits{},expired{},web{}; Str picture; };
struct Status {
    std::vector<Channel> channels;
    int active=-1;
    bool client{};
    bool webCookie{};
    bool signedIn()const{return active>=0&&size_t(active)<channels.size()&&!channels[active].expired;}
    bool webSignedIn()const{return signedIn()&&channels[active].web;}
    bool canEdit()const{return signedIn()&&(channels[active].edits||channels[active].web);}
};
enum class Action { Restore,SignIn,EnableEdits,WebSignIn,SelectChannel,SignOut,RemoveConfig,UsePublic,
    RateLike,Unrate,CreatePlaylist,AddItem,RemoveItem,RenamePlaylist };
struct Command {
    Action action;
    Entry target;
    Str value;
    Str webProfile;
};
}
