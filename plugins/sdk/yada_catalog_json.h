// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "yada_catalog.h"
#include <nlohmann/json.hpp>

// Explicit wire fields. This header contains display data only. Session
// credentials, tokens, HTTP requests and storage belong to the module.
namespace yada::spotify {
// json 3.12 only supplies optional decoding in some configurations. Decode
// nullable fields explicitly without changing implicit conversions globally.
template<class T> inline void readField(const nlohmann::json& j,T& field){j.get_to(field);}
template<class T> inline void readField(const nlohmann::json& j,std::optional<T>& field){
    if(j.is_null())field.reset();else field=j.get<T>();
}
inline void to_json(nlohmann::json& j,const SpotifyItem& value){
    j["uri"]=value.uri;
    j["id"]=value.id;
    j["kind"]=value.kind;
    j["title"]=value.title;
    j["subtitle"]=value.subtitle;
    j["artists"]=value.artists;
    j["album"]=value.album;
    j["albumUri"]=value.albumUri;
    j["imageUrl"]=value.imageUrl;
    j["owner"]=value.owner;
    j["description"]=value.description;
    j["durationMs"]=value.durationMs;
    j["year"]=value.year;
    j["trackCount"]=value.trackCount;
    j["colorRgb"]=value.colorRgb;
    j["explicitContent"]=value.explicitContent;
    j["playable"]=value.playable;
    j["pinned"]=value.pinned;
    j["saved"]=value.saved;
}
inline void from_json(const nlohmann::json& j,SpotifyItem& value){
    readField(j.at("uri"),value.uri);
    readField(j.at("id"),value.id);
    readField(j.at("kind"),value.kind);
    readField(j.at("title"),value.title);
    readField(j.at("subtitle"),value.subtitle);
    readField(j.at("artists"),value.artists);
    readField(j.at("album"),value.album);
    readField(j.at("albumUri"),value.albumUri);
    readField(j.at("imageUrl"),value.imageUrl);
    readField(j.at("owner"),value.owner);
    readField(j.at("description"),value.description);
    readField(j.at("durationMs"),value.durationMs);
    readField(j.at("year"),value.year);
    readField(j.at("trackCount"),value.trackCount);
    readField(j.at("colorRgb"),value.colorRgb);
    readField(j.at("explicitContent"),value.explicitContent);
    readField(j.at("playable"),value.playable);
    readField(j.at("pinned"),value.pinned);
    readField(j.at("saved"),value.saved);
}
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifyChip,
    id, label)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifyShelf,
    uri, title, subtitle, items, isShorts)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifyHome,
    greeting, chips, shelves)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifySearchResults,
    query, tab, topResults, tracks, albums, artists, playlists)
inline void to_json(nlohmann::json& j,const SpotifyPlaylist& value){
    j["uri"]=value.uri;
    j["name"]=value.name;
    j["description"]=value.description;
    j["owner"]=value.owner;
    j["imageUrl"]=value.imageUrl;
    j["colorRgb"]=value.colorRgb;
    j["totalCount"]=value.totalCount;
    j["followers"]=value.followers;
    j["items"]=value.items;
}
inline void from_json(const nlohmann::json& j,SpotifyPlaylist& value){
    readField(j.at("uri"),value.uri);
    readField(j.at("name"),value.name);
    readField(j.at("description"),value.description);
    readField(j.at("owner"),value.owner);
    readField(j.at("imageUrl"),value.imageUrl);
    readField(j.at("colorRgb"),value.colorRgb);
    readField(j.at("totalCount"),value.totalCount);
    readField(j.at("followers"),value.followers);
    readField(j.at("items"),value.items);
}
inline void to_json(nlohmann::json& j,const SpotifyAlbum& value){
    j["uri"]=value.uri;
    j["name"]=value.name;
    j["artist"]=value.artist;
    j["artistUri"]=value.artistUri;
    j["imageUrl"]=value.imageUrl;
    j["releaseKind"]=value.releaseKind;
    j["label"]=value.label;
    j["year"]=value.year;
    j["totalTracks"]=value.totalTracks;
    j["colorRgb"]=value.colorRgb;
    j["saved"]=value.saved;
    j["tracks"]=value.tracks;
}
inline void from_json(const nlohmann::json& j,SpotifyAlbum& value){
    readField(j.at("uri"),value.uri);
    readField(j.at("name"),value.name);
    readField(j.at("artist"),value.artist);
    readField(j.at("artistUri"),value.artistUri);
    readField(j.at("imageUrl"),value.imageUrl);
    readField(j.at("releaseKind"),value.releaseKind);
    readField(j.at("label"),value.label);
    readField(j.at("year"),value.year);
    readField(j.at("totalTracks"),value.totalTracks);
    readField(j.at("colorRgb"),value.colorRgb);
    readField(j.at("saved"),value.saved);
    readField(j.at("tracks"),value.tracks);
}
inline void to_json(nlohmann::json& j,const SpotifyArtist& value){
    j["uri"]=value.uri;
    j["name"]=value.name;
    j["imageUrl"]=value.imageUrl;
    j["headerUrl"]=value.headerUrl;
    j["bio"]=value.bio;
    j["monthlyListeners"]=value.monthlyListeners;
    j["followers"]=value.followers;
    j["verified"]=value.verified;
    j["saved"]=value.saved;
    j["colorRgb"]=value.colorRgb;
    j["topTracks"]=value.topTracks;
    j["albums"]=value.albums;
    j["singles"]=value.singles;
    j["relatedArtists"]=value.relatedArtists;
}
inline void from_json(const nlohmann::json& j,SpotifyArtist& value){
    readField(j.at("uri"),value.uri);
    readField(j.at("name"),value.name);
    readField(j.at("imageUrl"),value.imageUrl);
    readField(j.at("headerUrl"),value.headerUrl);
    readField(j.at("bio"),value.bio);
    readField(j.at("monthlyListeners"),value.monthlyListeners);
    readField(j.at("followers"),value.followers);
    readField(j.at("verified"),value.verified);
    readField(j.at("saved"),value.saved);
    readField(j.at("colorRgb"),value.colorRgb);
    readField(j.at("topTracks"),value.topTracks);
    readField(j.at("albums"),value.albums);
    readField(j.at("singles"),value.singles);
    readField(j.at("relatedArtists"),value.relatedArtists);
}
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifyLibraryPage,
    items, totalCount, availableFilters)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifyTopContent,
    range, artists, tracks)
inline void to_json(nlohmann::json& j,const SpotifyCategory& value){
    j["uri"]=value.uri;
    j["title"]=value.title;
    j["imageUrl"]=value.imageUrl;
    j["colorRgb"]=value.colorRgb;
}
inline void from_json(const nlohmann::json& j,SpotifyCategory& value){
    readField(j.at("uri"),value.uri);
    readField(j.at("title"),value.title);
    readField(j.at("imageUrl"),value.imageUrl);
    readField(j.at("colorRgb"),value.colorRgb);
}
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpotifyNewsItem,
    id, uri, title, subtitle, imageUrl, albumType, kind, year, unseen)
inline void to_json(nlohmann::json& j,const AuthSummary& value){
    j["signedIn"]=value.signedIn;
    j["hasProfile"]=value.hasProfile;
    j["hasProduct"]=value.hasProduct;
    j["busy"]=value.busy;
    j["offline"]=value.offline;
    j["revoked"]=value.revoked;
    j["displayName"]=value.displayName;
    j["username"]=value.username;
    j["country"]=value.country;
    j["product"]=value.product;
    j["avatarUrl"]=value.avatarUrl;
    j["avatarRgb"]=value.avatarRgb;
    j["error"]=value.error;
    j["allowExplicit"]=value.allowExplicit;
    j["explicitLocked"]=value.explicitLocked;
    j["autoplay"]=value.autoplay;
    j["shareActivity"]=value.shareActivity;
    j["allFollowers"]=value.allFollowers;
    j["topArtistsPublic"]=value.topArtistsPublic;
    j["newPlaylistsPublic"]=value.newPlaylistsPublic;
    j["privateSessionSeconds"]=value.privateSessionSeconds;
}
inline void from_json(const nlohmann::json& j,AuthSummary& value){
    readField(j.at("signedIn"),value.signedIn);
    readField(j.at("hasProfile"),value.hasProfile);
    readField(j.at("hasProduct"),value.hasProduct);
    readField(j.at("busy"),value.busy);
    readField(j.at("offline"),value.offline);
    readField(j.at("revoked"),value.revoked);
    readField(j.at("displayName"),value.displayName);
    readField(j.at("username"),value.username);
    readField(j.at("country"),value.country);
    readField(j.at("product"),value.product);
    readField(j.at("avatarUrl"),value.avatarUrl);
    readField(j.at("avatarRgb"),value.avatarRgb);
    readField(j.at("error"),value.error);
    readField(j.at("allowExplicit"),value.allowExplicit);
    readField(j.at("explicitLocked"),value.explicitLocked);
    readField(j.at("autoplay"),value.autoplay);
    readField(j.at("shareActivity"),value.shareActivity);
    readField(j.at("allFollowers"),value.allFollowers);
    readField(j.at("topArtistsPublic"),value.topArtistsPublic);
    readField(j.at("newPlaylistsPublic"),value.newPlaylistsPublic);
    readField(j.at("privateSessionSeconds"),value.privateSessionSeconds);
}
}
