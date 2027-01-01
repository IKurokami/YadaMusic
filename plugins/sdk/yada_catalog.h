// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace yada::spotify {

enum class SpotifyKind {
    Unknown,
    Track,
    Album,
    Artist,
    Playlist,
    Show,
    Episode,
    Category,
    LikedSongs
};

enum class SearchTab {
    All,
    Tracks,
    Albums,
    Artists,
    Playlists
};

enum class TimeRange {
    ShortTerm,  // ~4 weeks
    MediumTerm, // ~6 months
    LongTerm    // all time
};

enum class NewsKind {
    All,
    Music,
    Episodes
};

enum class AccountSetting {
    Explicit,
    Autoplay,
    Activity,
    Audience,
    TopArtists,
    NewPlaylists
};

inline std::string_view timeRangeApi(TimeRange r) noexcept {
    switch (r) {
    case TimeRange::ShortTerm: return "SHORT_TERM";
    case TimeRange::MediumTerm: return "MID_TERM";
    case TimeRange::LongTerm: return "LONG_TERM";
    }
    return "MID_TERM";
}

inline std::string_view timeRangeWebApi(TimeRange r) noexcept {
    switch (r) {
    case TimeRange::ShortTerm: return "short_term";
    case TimeRange::MediumTerm: return "medium_term";
    case TimeRange::LongTerm: return "long_term";
    }
    return "medium_term";
}

inline std::string_view spotifyKindLabel(SpotifyKind k) noexcept {
    switch (k) {
    case SpotifyKind::Track: return "Track";
    case SpotifyKind::Album: return "Album";
    case SpotifyKind::Artist: return "Artist";
    case SpotifyKind::Playlist: return "Playlist";
    case SpotifyKind::Show: return "Show";
    case SpotifyKind::Episode: return "Episode";
    case SpotifyKind::Category: return "Genre";
    case SpotifyKind::LikedSongs: return "Liked Songs";
    case SpotifyKind::Unknown: return "Spotify";
    }
    return "Spotify";
}

inline std::string spotifyIdFromUri(std::string_view uri) {
    if (uri.empty()) return {};
    auto last = uri.rfind(':');
    if (last == std::string_view::npos) return std::string(uri);
    return std::string(uri.substr(last + 1));
}

inline SpotifyKind spotifyKindFromUri(std::string_view uri) noexcept {
    if (uri.starts_with("spotify:track:")) return SpotifyKind::Track;
    if (uri.starts_with("spotify:album:")) return SpotifyKind::Album;
    if (uri.starts_with("spotify:artist:")) return SpotifyKind::Artist;
    if (uri.starts_with("spotify:playlist:")) return SpotifyKind::Playlist;
    if (uri.starts_with("spotify:show:")) return SpotifyKind::Show;
    if (uri.starts_with("spotify:episode:")) return SpotifyKind::Episode;
    if (uri.starts_with("spotify:genre:") || uri.starts_with("spotify:section:")) return SpotifyKind::Category;
    if (uri.starts_with("spotify:collection:")) return SpotifyKind::LikedSongs;
    return SpotifyKind::Unknown;
}

inline std::string canonicalSpotifyPlaylistUri(std::string_view uri) {
    if (uri.starts_with("spotify:playlist:")) return std::string(uri);
    // Convert legacy spotify:user:<user>:playlist:<id> to spotify:playlist:<id>.
    auto pos = uri.rfind(":playlist:");
    if (pos != std::string_view::npos) {
        return "spotify:playlist:" + std::string(uri.substr(pos + 10));
    }
    return std::string(uri);
}

inline std::string spotifyOpenUrl(std::string_view uri) {
    auto kind = spotifyKindFromUri(uri);
    auto id = spotifyIdFromUri(uri);
    if (id.empty()) return {};
    for (unsigned char c : id) {
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) return {};
    }
    switch (kind) {
    case SpotifyKind::Track: return "https://open.spotify.com/track/" + id;
    case SpotifyKind::Album: return "https://open.spotify.com/album/" + id;
    case SpotifyKind::Artist: return "https://open.spotify.com/artist/" + id;
    case SpotifyKind::Playlist: return "https://open.spotify.com/playlist/" + id;
    case SpotifyKind::Show: return "https://open.spotify.com/show/" + id;
    case SpotifyKind::Episode: return "https://open.spotify.com/episode/" + id;
    case SpotifyKind::LikedSongs: return "https://open.spotify.com/collection/tracks";
    default: return {};
    }
}

inline bool isSafeSpotifyArtworkUrl(std::string_view url) noexcept {
    if (!url.starts_with("https://") || url.size() > 2048) return false;
    if (url.find_first_of(" \t\r\n#\\") != std::string_view::npos) return false;
    auto slash = url.find('/', 8);
    auto authority = slash == std::string_view::npos ? url.substr(8) : url.substr(8, slash - 8);
    if (authority.empty() || authority.find_first_of(":@") != std::string_view::npos) return false;
    std::string host;
    host.reserve(authority.size());
    for (unsigned char c : authority) {
        bool valid = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                     (c >= '0' && c <= '9') || c == '.' || c == '-';
        if (!valid) return false;
        host.push_back(static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c));
    }
    if (host == "i.scdn.co" || host == "mosaic.scdn.co" ||
        host == "image-cdn-ak.spotifycdn.com" || host == "image-cdn-fa.spotifycdn.com") {
        return true;
    }
    return host.ends_with(".scdn.co") || host.ends_with(".spotifycdn.com");
}

struct SpotifyItem {
    std::string uri;
    std::string id;
    SpotifyKind kind = SpotifyKind::Unknown;
    std::string title;
    std::string subtitle;
    std::string artists;
    std::string album;
    std::string albumUri;
    std::string imageUrl;
    std::string owner;
    std::string description;
    uint64_t durationMs = 0;
    uint32_t year = 0;
    uint64_t trackCount = 0;
    std::optional<uint32_t> colorRgb;
    bool explicitContent = false;
    bool playable = true;
    bool pinned = false;
    bool saved = false;
};

struct SpotifyChip {
    std::string id;
    std::string label;
};

struct SpotifyShelf {
    std::string uri;
    std::string title;
    std::string subtitle;
    std::vector<SpotifyItem> items;
    bool isShorts = false;
};

struct SpotifyHome {
    std::string greeting;
    std::vector<SpotifyChip> chips;
    std::vector<SpotifyShelf> shelves;
};

struct SpotifySearchResults {
    std::string query;
    SearchTab tab = SearchTab::All;
    std::vector<SpotifyItem> topResults;
    std::vector<SpotifyItem> tracks;
    std::vector<SpotifyItem> albums;
    std::vector<SpotifyItem> artists;
    std::vector<SpotifyItem> playlists;
};

struct SpotifyPlaylist {
    std::string uri;
    std::string name;
    std::string description;
    std::string owner;
    std::string imageUrl;
    std::optional<uint32_t> colorRgb;
    uint64_t totalCount = 0;
    uint64_t followers = 0;
    std::vector<SpotifyItem> items;
};

struct SpotifyAlbum {
    std::string uri;
    std::string name;
    std::string artist;
    std::string artistUri;
    std::string imageUrl;
    std::string releaseKind;
    std::string label;
    uint32_t year = 0;
    uint64_t totalTracks = 0;
    std::optional<uint32_t> colorRgb;
    bool saved = false;
    std::vector<SpotifyItem> tracks;
};

struct SpotifyArtist {
    std::string uri;
    std::string name;
    std::string imageUrl;
    std::string headerUrl;
    std::string bio;
    uint64_t monthlyListeners = 0;
    uint64_t followers = 0;
    bool verified = false;
    bool saved = false;
    std::optional<uint32_t> colorRgb;
    std::vector<SpotifyItem> topTracks;
    std::vector<SpotifyItem> albums;
    std::vector<SpotifyItem> singles;
    std::vector<SpotifyItem> relatedArtists;
};

struct SpotifyLibraryPage {
    std::vector<SpotifyItem> items;
    uint64_t totalCount = 0;
    std::vector<std::string> availableFilters;
};

struct SpotifyTopContent {
    TimeRange range = TimeRange::MediumTerm;
    std::vector<SpotifyItem> artists;
    std::vector<SpotifyItem> tracks;
};

struct SpotifyCategory {
    std::string uri;
    std::string title;
    std::string imageUrl;
    std::optional<uint32_t> colorRgb;
};

struct SpotifyNewsItem {
    std::string id;
    std::string uri;
    std::string title;
    std::string subtitle;
    std::string imageUrl;
    std::string albumType;
    SpotifyKind kind = SpotifyKind::Album;
    uint32_t year = 0;
    bool unseen = false;
};

struct SpotifyLyricLine {
    uint64_t startMs = 0;
    uint64_t endMs = 0;
    std::string words;
};

struct SpotifyLyrics {
    bool synced = false;
    std::string provider;
    std::vector<SpotifyLyricLine> lines;
};

struct AuthSummary {
    bool signedIn = false;
    bool hasProfile = false;
    bool hasProduct = false;
    bool busy = false;
    bool offline = false;
    bool revoked = false;
    std::string displayName;
    std::string username;
    std::string country;
    std::string product;
    std::string avatarUrl;
    uint32_t avatarRgb = 0x1db954u;
    std::string error;
    bool allowExplicit = true;
    bool explicitLocked = false;
    bool autoplay = true;
    bool shareActivity = false;
    std::optional<bool> allFollowers;
    bool topArtistsPublic = false;
    bool newPlaylistsPublic = true;
    std::optional<uint64_t> privateSessionSeconds;
};

} // namespace yada::spotify
