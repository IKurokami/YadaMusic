// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "../../plugins/sdk/yada_catalog.h"
#include <memory>
#include <cstdint>
#include <optional>
#include <stop_token>
#include <string>
#include <unordered_map>
#include <vector>

namespace pm::spotifyui {

using namespace ::yada::spotify;

enum class HubTab : int {
    Account = 0,
    Home = 1,
    TopTracks = 2,
    TopArtists = 3,
    WhatsNew = 4,
    Genres = 5,
    Radio = 6,
    Liked = 7,
    Library = 8,
    Settings = 9,
    Detail = 10
};

enum class DetailKind : int {
    None = 0,
    Playlist = 1,
    Album = 2,
    Artist = 3,
    Browse = 4
};

enum class Op : uint64_t {
    OpenHub = 1,
    SelectTab = 2,
    HomeSource = 3,
    SearchSource = 4,
    LibrarySource = 5,
    LikedSource = 6,
    PlaylistsSource = 7,
    PlayTrack = 8,
    OpenDetail = 9,
    BackDetail = 10,
    RefreshTab = 11,
    SetSearchTab = 12,
    SetTimeRange = 13,
    SetNewsKind = 14,
    SetHomeChip = 15,
    ToggleSetting = 16,
    OpenExternal = 17,
    StartRadio = 18,
    SaveToggle = 19,
    PlayAll = 20,
    AuthAction = 21,
    RadioFromCurrent = 22
};

struct DetailEntry {
    DetailKind kind = DetailKind::None;
    std::string uri;
    std::string title;
    std::string imageUrl;
    SpotifyPlaylist playlist;
    SpotifyAlbum album;
    SpotifyArtist artist;
    std::vector<SpotifyShelf> browseShelves;
    bool loaded = false;
    bool loading = false;
    std::string error;
};

struct Client;
struct HubState {
    std::shared_ptr<Client> client;
    HubTab tab = HubTab::TopTracks;
    HubTab prevTab = HubTab::TopTracks;

    // Core page source toggles
    bool homeMode = false;
    bool searchMode = false;
    bool libraryMode = false;
    bool likedMode = false;
    bool playlistsMode = false;

    // Cached API datasets
    SpotifyHome home;
    std::string homeFacet;
    bool homeLoaded = false, homeBusy = false;
    std::string homeError;

    SpotifySearchResults search;
    SearchTab searchTab = SearchTab::All;
    std::string lastSearchQuery;
    bool searchLoaded = false, searchBusy = false;
    std::string searchError;

    std::vector<SpotifyItem> liked;
    uint64_t likedTotal = 0;
    bool likedLoaded = false, likedBusy = false;
    std::string likedError;

    SpotifyLibraryPage library;
    bool libraryLoaded = false, libraryBusy = false;
    std::string libraryError;

    SpotifyTopContent top;
    TimeRange timeRange = TimeRange::MediumTerm;
    bool topLoaded = false, topBusy = false;
    std::string topError;

    std::vector<SpotifyNewsItem> news;
    NewsKind newsKind = NewsKind::All;
    bool newsLoaded = false, newsBusy = false;
    std::string newsError;

    std::vector<SpotifyCategory> genres;
    bool genresLoaded = false, genresBusy = false;
    std::string genresError;

    SpotifyPlaylist radio;
    std::string radioSeedTitle;
    std::string radioSeedUri;
    bool radioLoaded = false, radioBusy = false;
    std::string radioError;

    bool settingBusy = false;
    std::string settingNote;
    std::string settingError;

    std::vector<DetailEntry> detailStack;

    // Cancellation tokens per domain
    uint64_t homeGen = 0, searchGen = 0, likedGen = 0, libGen = 0;
    uint64_t topGen = 0, newsGen = 0, genreGen = 0, radioGen = 0, detailGen = 0;

    // Stable URI -> slot index cache for UI click actions
    std::vector<SpotifyItem> slots;
    std::unordered_map<std::string, int> slotIndex;

    int remember(const SpotifyItem& item) {
        if (item.uri.empty()) return -1;
        if (auto it = slotIndex.find(item.uri); it != slotIndex.end()) {
            slots[size_t(it->second)] = item;
            return it->second;
        }
        if (slots.size() >= 4096) return -1;
        int idx = int(slots.size());
        slots.push_back(item);
        slotIndex.emplace(item.uri, idx);
        return idx;
    }

    const SpotifyItem* lookup(int slot) const {
        if (slot < 0 || size_t(slot) >= slots.size()) return nullptr;
        return &slots[size_t(slot)];
    }

    void clearData() {
        home = {}; homeLoaded = homeBusy = false; homeError.clear(); homeFacet.clear();
        search = {}; searchLoaded = searchBusy = false; searchError.clear(); lastSearchQuery.clear();
        liked.clear(); likedTotal = 0; likedLoaded = likedBusy = false; likedError.clear();
        library = {}; libraryLoaded = libraryBusy = false; libraryError.clear();
        top = {}; topLoaded = topBusy = false; topError.clear();
        news.clear(); newsLoaded = newsBusy = false; newsError.clear();
        genres.clear(); genresLoaded = genresBusy = false; genresError.clear();
        radio = {}; radioLoaded = radioBusy = false; radioError.clear(); radioSeedTitle.clear(); radioSeedUri.clear();
        detailStack.clear();
        slots.clear(); slotIndex.clear();
    }
};

} // namespace pm::spotifyui
