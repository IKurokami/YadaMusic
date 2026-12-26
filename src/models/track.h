#pragma once
#include "platform.h"
namespace pm {
using Id=uint64_t;
using Ids=std::vector<Id>;
Str lower(View s);
Str searchKey(View text);
Str trim(View s);
Str timeText(double seconds);
struct ArtistCredit {
    Str name,channel;
    bool operator==(const ArtistCredit&)const=default;
};
using ArtistCredits=std::vector<ArtistCredit>;
ArtistCredits artistNames(View text,View firstChannel={},bool legacyMusic=false);
struct Track {
    Id id{};
    Str path,title,artist,album,genre,format;
    double duration{};
    unsigned hz{},bits{};
    int64_t modified{},last{};
    unsigned plays{};
    bool liked=false;
    float gain{};
    int offset=0;
    Str folded,description;
    // Local records have no catalog links. Async snapshots can share the
    // immutable bundle even when a later refresh replaces the UI copy.
    struct Links {
        Str image,artistId,albumId;
        bool operator==(const Links&)const=default;
    };
    std::shared_ptr<const Links> catalogLinks;
    const Links& links()const{
        static const Links empty{};
        return catalogLinks?*catalogLinks:empty;
    }
    void setLinks(Links next){
        if(next.image.empty()&&next.artistId.empty()&&next.albumId.empty())catalogLinks.reset();
        else catalogLinks=std::make_shared<const Links>(std::move(next));
    }
    ArtistCredits credits;
    // Session-local. The store clears its columns in a single transaction,
    // while the UI resets each cached record only on its next access.
    unsigned historyRevision{};
    void syncHistory(unsigned revision){
        if(historyRevision==revision)return;
        plays=0;last=0;historyRevision=revision;
    }
    bool hasArtist(View name)const;
    void prepare(bool describe=true);
    View label();
    bool music()const{return path.starts_with(L"ytm:")&&path.size()==15;}
    bool online()const{return music()||path.starts_with(L"https://");}
};
}
