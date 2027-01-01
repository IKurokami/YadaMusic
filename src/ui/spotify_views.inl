// SPDX-License-Identifier: GPL-3.0-only
// Native C++ Direct2D Spotify views & async bridge matching both Material 3 Expressive and Apple Music.
#include "ui/catalog_client.h"

namespace pm::spotifyui {
namespace {
constexpr uint64_t kArtMask = 0x6000000000000000ull;
inline Id coverId(View url) {
    return (std::hash<View>{}(url) & 0x1fffffffffffffffull) | kArtMask;
}
inline std::string localTimeZone() {
    TIME_ZONE_INFORMATION tzi{};
    GetTimeZoneInformation(&tzi);
    return "UTC";
}
inline Str fmtMs(uint64_t ms) {
    uint64_t secs = ms / 1000ull;
    return std::format(L"{}:{:02}", secs / 60, secs % 60);
}
inline Str fmtCount(uint64_t n) {
    if (n >= 1000000ull) return std::format(L"{:.1f}M", double(n) / 1000000.0);
    if (n >= 1000ull) return std::format(L"{:.1f}K", double(n) / 1000.0);
    return std::to_wstring(n);
}
inline bool wordsOverlap(const Str& a, const Str& b) {
    auto fa = searchKey(a), fb = searchKey(b);
    if (fa.empty() || fb.empty()) return false;
    if (fa.contains(fb) || fb.contains(fa)) return true;
    size_t i = 0;
    while (i < fb.size()) {
        while (i < fb.size() && fb[i] == L' ') ++i;
        size_t j = fb.find(L' ', i);
        auto tok = fb.substr(i, j == Str::npos ? fb.size() - i : j - i);
        if (tok.size() >= 3 && fa.contains(tok)) return true;
        if (j == Str::npos) break;
        i = j + 1;
    }
    return false;
}
inline void drawMiniSpotifyBadge(Canvas& canvas, Rect r, Color bg, Color fg) {
    const float cx = r.cx(), cy = r.cy(), s = std::min(r.w, r.h) / 20.f;
    canvas.circle(cx, cy, std::min(r.w, r.h) * .5f, bg);
    canvas.quadratic({cx - 4.8f * s, cy - 2.4f * s}, {cx + .2f * s, cy - 4.6f * s}, {cx + 5.0f * s, cy - 1.6f * s}, 1.65f * s, fg);
    canvas.quadratic({cx - 4.0f * s, cy + .7f * s}, {cx + .1f * s, cy - 1.2f * s}, {cx + 4.0f * s, cy + 1.4f * s}, 1.45f * s, fg);
    canvas.quadratic({cx - 3.1f * s, cy + 3.5f * s}, {cx, cy + 2.1f * s}, {cx + 3.1f * s, cy + 4.0f * s}, 1.25f * s, fg);
}
inline yt::Entry toYtEntry(const ::yada::spotify::SpotifyItem& item) {
    yt::Entry e;
    switch (item.kind) {
    case ::yada::spotify::SpotifyKind::Track: e.kind = yt::Kind::Song; break;
    case ::yada::spotify::SpotifyKind::Album: e.kind = yt::Kind::Album; break;
    case ::yada::spotify::SpotifyKind::Artist: e.kind = yt::Kind::Channel; break;
    case ::yada::spotify::SpotifyKind::Playlist:
    case ::yada::spotify::SpotifyKind::LikedSongs: e.kind = yt::Kind::Playlist; break;
    case ::yada::spotify::SpotifyKind::Category: e.kind = yt::Kind::Category; break;
    default: e.kind = yt::Kind::Playlist; break;
    }
    e.id = L"sp:" + wide(item.uri);
    e.title = wide(item.title);
    e.artist = wide(item.artists.empty() ? item.subtitle : item.artists);
    e.subtitle = wide(item.subtitle);
    e.album = wide(item.album);
    e.image = wide(item.imageUrl);
    e.seconds = int(item.durationMs / 1000ull);
    return e;
}
inline std::string normKey(std::string_view s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if (c >= 'A' && c <= 'Z') out.push_back(char(c - 'A' + 'a'));
        else if (c > ' ') out.push_back(char(c));
    }
    return out;
}
inline std::string normKeyW(View s) {
    return normKey(utf8(s));
}
inline std::string dedupKey(const yt::Entry& e) {
    return normKeyW(e.title) + "|" + normKeyW(e.artist.substr(0, e.artist.find(L',')));
}
static std::shared_ptr<yt::Result> gLastMergedHome;
static std::shared_ptr<yt::Result> gActiveSpotifyResult;
static std::vector<uint8_t> gSearchBadges; // 0=none, 1=YTM, 2=Spotify, 3=Both
static std::vector<uint8_t> gHomeShelfSources; // 1=YTM, 2=Spotify, 3=Mixed
static int gSearchSource = 0; // 0=All (Combined), 1=YouTube Music, 2=Spotify, 3=Library
static int gLibraryFilter = 0; // 0=All, 1=Playlists, 2=Albums, 3=Artists
static bool gHistorySpotify = false;
static bool gStatsSpotify = false;
static int gInlineDispatch = 0; // 0=Library, 1=History, 2=Stats
// Native page source toggles: 0=Charts, 1=Releases, 2=Moods, 3=Tuner/Radio, 4=Charts Top Artists.
static std::array<bool, 5> gSourceFlags{};

struct HistoryState {
    bool loaded = false, busy = false;
    std::string error;
    uint64_t gen = 0;
    std::vector<::yada::spotify::SpotifyItem> items;
};
static HistoryState gSpHistory;

void ensureHistorySpotify(std::shared_ptr<Client> cli,
                          std::function<void(std::function<void()>)> spawnWorker,
                          std::function<void(std::function<void()>)> postUi,
                          std::stop_token token,
                          bool force) {
    if (gSpHistory.busy || (!force && gSpHistory.loaded)) return;
    if (!cli) return;
    token = cli->token();
    gSpHistory.busy = true;
    gSpHistory.error.clear();
    uint64_t gen = ++gSpHistory.gen;
    spawnWorker([cli, gen, postUi = std::move(postUi), token] {
        std::vector<::yada::spotify::SpotifyItem> items;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchRecentlyPlayed(40, token, items, err);
        if (token.stop_requested()) return;
        postUi([token, gen, ok, items = std::move(items), errMsg = err.message]() mutable {
            if (token.stop_requested() || gSpHistory.gen != gen) return;
            gSpHistory.busy = false;
            if (ok) {
                gSpHistory.items = std::move(items);
                gSpHistory.loaded = true;
                gSpHistory.error.clear();
            } else {
                gSpHistory.error = errMsg;
            }
        });
    });
}

// Parallel arrival race state: domain 0 = Home, domain 1 = Search.
// Source IDs: 0 = none, 1 = YouTube Music, 2 = Spotify.
struct FeedArrival {
    bool ytmReady = false;
    bool spReady = false;
    bool ytmFailed = false;
    bool spFailed = false;
    int first = 0;
    int inserting = 0;
    Spring progress{1.0};
    double bannerAt = -10.0;
};
static std::array<FeedArrival, 2> gFeedRace{};
} // namespace

void setInlineDispatch(int mode) { gInlineDispatch = mode; }
bool historySpotify() { return gHistorySpotify; }
bool statsSpotify() { return gStatsSpotify; }

void beginFeedRace(int domain, bool keepCachedYtm, bool keepCachedSp) {
    if (domain < 0 || domain >= int(gFeedRace.size())) return;
    auto& r = gFeedRace[size_t(domain)];
    r = {};
    r.ytmReady = keepCachedYtm;
    r.spReady = keepCachedSp;
    if (keepCachedYtm && !keepCachedSp) r.first = 1;
    else if (keepCachedSp && !keepCachedYtm) r.first = 2;
    else if (keepCachedYtm && keepCachedSp) r.first = 1;
}

void markFeedArrived(int domain, int source, bool ok) {
    if (domain < 0 || domain >= int(gFeedRace.size()) || (source != 1 && source != 2)) return;
    auto& r = gFeedRace[size_t(domain)];
    if (!ok) {
        if (source == 1) r.ytmFailed = true;
        else r.spFailed = true;
        return;
    }
    if (source == 1) { r.ytmReady = true; r.ytmFailed = false; }
    else { r.spReady = true; r.spFailed = false; }
    if (r.first == 0) {
        r.first = source;
        r.inserting = 0;
        r.progress.jump(1.0);
    } else if (r.first != source && r.inserting == 0) {
        r.inserting = source;
        r.progress.jump(0.0);
        r.progress.to(1.0);
        r.bannerAt = now();
    }
}

int feedFirst(int domain) {
    return (domain >= 0 && domain < int(gFeedRace.size())) ? gFeedRace[size_t(domain)].first : 0;
}

int feedInserting(int domain) {
    return (domain >= 0 && domain < int(gFeedRace.size())) ? gFeedRace[size_t(domain)].inserting : 0;
}

float feedInsertProgress(int domain, double dt, bool reduce, bool& outAnimating) {
    outAnimating = false;
    if (domain < 0 || domain >= int(gFeedRace.size())) return 1.f;
    auto& r = gFeedRace[size_t(domain)];
    if (r.inserting == 0) return 1.f;
    if (reduce) {
        r.progress.jump(1.0);
        return 1.f;
    }
    // Overdamped velvet settle (bounce = -0.15 -> damping = 1.15) matching scroll physics.
    constexpr Token kInsertToken{280.0, 1.15};
    bool alive = r.progress.step(dt, kInsertToken, false, 0.001);
    outAnimating |= alive;
    return r.progress.unit();
}

bool feedBannerVisible(int domain, double timeNow, float& outAlpha) {
    outAlpha = 0.f;
    if (domain < 0 || domain >= int(gFeedRace.size())) return false;
    const auto& r = gFeedRace[size_t(domain)];
    if (r.inserting == 0) return false;
    const double age = timeNow - r.bannerAt;
    if (age < 0.0 || age >= 2.8) return false;
    if (age < 0.18) outAlpha = float(age / 0.18);
    else if (age > 2.2) outAlpha = float((2.8 - age) / 0.6);
    else outAlpha = 1.f;
    outAlpha = std::clamp(outAlpha, 0.f, 1.f);
    return outAlpha > 0.001f;
}

int homeShelfSource(size_t index) {
    return index < gHomeShelfSources.size() ? int(gHomeShelfSources[index]) : 1;
}

// Blended Artist page cache: resolves matching Spotify artist discography for any
// YouTube Music artist page (including artists clicked from playing Spotify tracks).
struct ArtistBlendState {
    std::string activeKey;
    std::string error;
    bool busy = false;
    bool loaded = false;
    uint64_t gen = 0;
    double arrivedAt = -10.0;
    Spring progress{1.0};
    ::yada::spotify::SpotifyArtist data;
    std::unordered_map<std::string, ::yada::spotify::SpotifyArtist> cache;
};
static ArtistBlendState gArtistBlend;

void ensureArtistBlend(std::shared_ptr<Client> cli, const std::string& key,
                       const std::string& artistName,
                       std::function<void(std::function<void()>)> spawnWorker,
                       std::function<void(std::function<void()>)> postUi,
                       std::stop_token token,
                       bool force) {
    if (key.empty() || artistName.empty()) return;
    if (!force && gArtistBlend.activeKey == key && (gArtistBlend.busy || gArtistBlend.loaded || !gArtistBlend.error.empty()))
        return;
    if (!force) {
        if (auto it = gArtistBlend.cache.find(key); it != gArtistBlend.cache.end()) {
            gArtistBlend.activeKey = key;
            gArtistBlend.data = it->second;
            gArtistBlend.loaded = true;
            gArtistBlend.busy = false;
            gArtistBlend.error.clear();
            gArtistBlend.progress.jump(1.0);
            return;
        }
    }
    if (!cli) return;
    token = cli->token();
    gArtistBlend.activeKey = key;
    gArtistBlend.busy = true;
    gArtistBlend.loaded = false;
    gArtistBlend.error.clear();
    gArtistBlend.data = {};
    uint64_t gen = ++gArtistBlend.gen;
    spawnWorker([cli, key, artistName, gen, postUi = std::move(postUi), token] {
        ::yada::spotify::SpotifyArtist ar;
        ::pm::spotifyui::ResultError err;
        bool ok = false;
        std::string targetUri;
        if (key.starts_with("spotify:artist:")) {
            targetUri = key;
        } else {
            ::yada::spotify::SpotifySearchResults sr;
            if (cli->search(artistName, ::yada::spotify::SearchTab::Artists, 0, 6, token, sr, err)) {
                auto want = normKey(artistName);
                for (const auto& cand : sr.artists) {
                    if (cand.uri.starts_with("spotify:artist:") && normKey(cand.title) == want) {
                        targetUri = cand.uri;
                        break;
                    }
                }
                if (targetUri.empty()) {
                    for (const auto& cand : sr.topResults) {
                        if (cand.kind == ::yada::spotify::SpotifyKind::Artist && normKey(cand.title) == want) {
                            targetUri = cand.uri;
                            break;
                        }
                    }
                }
                if (targetUri.empty() && !sr.artists.empty())
                    targetUri = sr.artists.front().uri;
            }
        }
        if (!token.stop_requested() && !targetUri.empty()) {
            ok = cli->fetchArtist(targetUri, token, ar, err);
        }
        if (token.stop_requested()) return;
        postUi([token, key, gen, ok, ar = std::move(ar), errMsg = err.message]() mutable {
            if (token.stop_requested() || gArtistBlend.gen != gen || gArtistBlend.activeKey != key) return;
            gArtistBlend.busy = false;
            if (ok) {
                gArtistBlend.data = ar;
                gArtistBlend.loaded = true;
                gArtistBlend.error.clear();
                gArtistBlend.progress.jump(0.0);
                gArtistBlend.progress.to(1.0);
                gArtistBlend.arrivedAt = now();
                if (gArtistBlend.cache.size() >= 16) gArtistBlend.cache.clear();
                gArtistBlend.cache[key] = std::move(ar);
            } else {
                gArtistBlend.error = errMsg;
            }
        });
    });
}

void artistBlendStatus(const std::string& key, double dt, bool reduce, bool& outBusy, bool& outLoaded,
                       float& outInsertT, float& outBannerAlpha, bool& outAnim, std::string& outError) {
    outBusy = outLoaded = outAnim = false;
    outInsertT = 1.f;
    outBannerAlpha = 0.f;
    outError.clear();
    if (gArtistBlend.activeKey != key) return;
    outBusy = gArtistBlend.busy;
    outLoaded = gArtistBlend.loaded;
    outError = gArtistBlend.error;
    if (outLoaded) {
        if (reduce) {
            gArtistBlend.progress.jump(1.0);
            outInsertT = 1.f;
        } else {
            outAnim = gArtistBlend.progress.step(dt, {280.0, 1.15}, false, 0.001);
            outInsertT = gArtistBlend.progress.unit();
        }
        const double age = now() - gArtistBlend.arrivedAt;
        if (!reduce && age >= 0.0 && age < 2.6) {
            if (age < 0.18) outBannerAlpha = float(age / 0.18);
            else if (age > 2.0) outBannerAlpha = float((2.6 - age) / 0.6);
            else outBannerAlpha = 1.f;
            outAnim = true;
        }
    }
}

std::shared_ptr<yt::Result> mergeArtistResult(const std::shared_ptr<yt::Result>& ytmBase,
                                              const std::string& key,
                                              size_t& outFirstSpShelf,
                                              Str& outSpotifyMeta) {
    outFirstSpShelf = ytmBase ? ytmBase->shelves.size() : 0;
    outSpotifyMeta.clear();
    if (!ytmBase || gArtistBlend.activeKey != key || !gArtistBlend.loaded) return nullptr;
    const auto& ar = gArtistBlend.data;
    if (ar.monthlyListeners) outSpotifyMeta = fmtCount(ar.monthlyListeners) + L" monthly listeners on Spotify";
    else if (ar.followers) outSpotifyMeta = fmtCount(ar.followers) + L" followers on Spotify";

    auto merged = std::make_shared<yt::Result>(*ytmBase);
    std::unordered_set<std::string> seenTracks, seenReleases, seenArtists;
    for (const auto& r : merged->rows) {
        std::string k = normKeyW(r.title);
        if (k.empty()) continue;
        if (r.track()) seenTracks.insert(k);
        else if (r.kind == yt::Kind::Channel) seenArtists.insert(k);
        else seenReleases.insert(k);
    }

    auto appendShelf = [&](View title, const std::vector<::yada::spotify::SpotifyItem>& list,
                           std::unordered_set<std::string>& seen, bool trackList) {
        std::vector<yt::Entry> exclusives;
        for (const auto& it : list) {
            auto e = toYtEntry(it);
            std::string k = normKeyW(e.title);
            if (k.empty() || !seen.insert(k).second) continue;
            exclusives.push_back(std::move(e));
        }
        if (exclusives.empty()) return;
        size_t first = merged->rows.size();
        for (auto& e : exclusives) merged->rows.push_back(std::move(e));
        merged->shelves.push_back({Str(title), first, exclusives.size(), {}, trackList});
    };

    appendShelf(L"On Spotify · Exclusive & top", ar.topTracks, seenTracks, true);
    appendShelf(L"On Spotify · Albums", ar.albums, seenReleases, false);
    appendShelf(L"On Spotify · Singles & EPs", ar.singles, seenReleases, false);
    appendShelf(L"On Spotify · Fans also like", ar.relatedArtists, seenArtists, false);

    if (merged->shelves.size() == outFirstSpShelf) return nullptr;
    gActiveSpotifyResult = merged;
    return merged;
}

float searchInsertFactor(int slot, int inserting, float baseT) {
    if (inserting == 0 || baseT >= 0.999f) return 1.f;
    if (slot < 0 || size_t(slot) >= gSearchBadges.size()) return 1.f;
    const uint8_t badge = gSearchBadges[size_t(slot)];
    if (int(badge) != inserting) return 1.f;
    const float stagger = std::clamp(float(slot % 8) * 0.055f, 0.f, 0.36f);
    const float u = std::clamp((baseT - stagger) / std::max(0.1f, 1.f - stagger), 0.f, 1.f);
    return u * u * (3.f - 2.f * u);
}

int searchSource() {
    return gSearchSource;
}

void setSearchSource(int mode) {
    gSearchSource = std::clamp(mode, 0, 3);
}

uint8_t sourceBadgeForSlot(int slot) {
    if (slot < 0 || size_t(slot) >= gSearchBadges.size()) return 0;
    return gSearchBadges[size_t(slot)];
}

void clearMergedSearch() {
    gSearchBadges.clear();
}

bool sourceFlag(int idx) {
    return idx >= 0 && idx < int(gSourceFlags.size()) ? gSourceFlags[size_t(idx)] : false;
}

void setSourceFlag(int idx, bool on) {
    if (idx >= 0 && idx < int(gSourceFlags.size())) gSourceFlags[size_t(idx)] = on;
}

bool activeForCatalogPage(int ytPage) {
    switch (yt::Page(ytPage)) {
    case yt::Page::Trending: return gSourceFlags[0];
    case yt::Page::Releases: return gSourceFlags[1];
    case yt::Page::Moods: return gSourceFlags[2];
    default: return false;
    }
}

void setActiveSpotifyResult(const std::shared_ptr<yt::Result>& res) {
    gActiveSpotifyResult = res;
}

std::shared_ptr<yt::Result> makeChartsResult(const ::yada::spotify::SpotifyTopContent& top, bool artists) {
    auto res = std::make_shared<yt::Result>();
    res->title = artists ? L"Top Artists" : L"Top Tracks";
    const auto& src = artists ? top.artists : top.tracks;
    res->rows.reserve(src.size());
    for (const auto& it : src) res->rows.push_back(toYtEntry(it));
    return res;
}

std::shared_ptr<yt::Result> makeReleasesResult(const std::vector<::yada::spotify::SpotifyNewsItem>& news) {
    auto res = std::make_shared<yt::Result>();
    res->title = L"What's New";
    res->rows.reserve(news.size());
    for (const auto& n : news) {
        ::yada::spotify::SpotifyItem it;
        it.uri = n.uri;
        it.kind = n.kind;
        it.title = n.title;
        it.subtitle = (n.unseen ? "NEW · " : "") + n.subtitle;
        it.imageUrl = n.imageUrl;
        it.year = n.year;
        res->rows.push_back(toYtEntry(it));
    }
    return res;
}

std::shared_ptr<yt::Result> makeGenresResult(const std::vector<::yada::spotify::SpotifyCategory>& genres) {
    auto res = std::make_shared<yt::Result>();
    res->title = L"Genres";
    res->rows.reserve(genres.size());
    for (const auto& cat : genres) {
        ::yada::spotify::SpotifyItem it;
        it.uri = cat.uri;
        it.kind = ::yada::spotify::SpotifyKind::Category;
        it.title = cat.title;
        it.imageUrl = cat.imageUrl;
        res->rows.push_back(toYtEntry(it));
    }
    return res;
}

yt::Entry activeSpotifyRow(int slot) {
    if (!gActiveSpotifyResult || slot < 0 || size_t(slot) >= gActiveSpotifyResult->rows.size()) return {};
    return gActiveSpotifyResult->rows[size_t(slot)];
}

namespace {
struct NativeCatalogScope {
    std::shared_ptr<CatalogPage>& slot;
    std::shared_ptr<CatalogPage> prev;
    NativeCatalogScope(std::shared_ptr<CatalogPage>& target, std::shared_ptr<CatalogPage> next)
        : slot(target), prev(std::move(target)) {
        if (prev && next && next->query.page == yt::Page::Search)
            next->disclosures = prev->disclosures;
        slot = std::move(next);
        gActiveSpotifyResult = slot ? slot->result : nullptr;
    }
    ~NativeCatalogScope() {
        if (prev && slot && slot->query.page == yt::Page::Search)
            prev->disclosures = slot->disclosures;
        slot = std::move(prev);
    }
};
inline std::shared_ptr<CatalogPage> makeSpotifyPage(yt::Page kind, std::shared_ptr<yt::Result> res, yt::Filter filter = yt::Filter::All, yt::Entry src = {}) {
    auto page = std::make_shared<CatalogPage>();
    page->query.page = kind;
    page->query.filter = filter;
    page->query.source = std::move(src);
    page->result = std::move(res);
    page->received = true;
    page->index();
    return page;
}
inline std::shared_ptr<yt::Result> itemsToResult(const std::vector<::yada::spotify::SpotifyItem>& list, View title = {}) {
    auto res = std::make_shared<yt::Result>();
    res->title = Str(title);
    res->rows.reserve(list.size());
    for (const auto& it : list) res->rows.push_back(toYtEntry(it));
    return res;
}
} // namespace

// Shared native bridge helpers (declared in music_views.cpp & music_actions.cpp so app.h stays untouched).
std::shared_ptr<yt::Result> mergeHomeResult(const std::shared_ptr<yt::Result>& base,
                                            const ::yada::spotify::SpotifyHome& spHome,
                                            std::vector<size_t>& outOrder) {
    auto merged = std::make_shared<yt::Result>();
    if (base) *merged = *base;
    const size_t ytmShelfCount = merged->shelves.size();
    std::unordered_set<std::string> seenTitles;
    for (const auto& s : merged->shelves) seenTitles.insert(normKeyW(s.title));

    gHomeShelfSources.assign(merged->shelves.size(), 1);
    std::vector<size_t> spShelfIndices;
    std::vector<yt::Entry> sparseMusic, sparseOther;
    std::unordered_set<std::string> seenSparse;
    Str onlySparseTitle;
    size_t sparseShelfCount = 0;
    uint8_t sparseSourceMask = 0;
    auto pushSparse = [&](yt::Entry entry, uint8_t src) {
        std::string key = !entry.id.empty()
            ? utf8(entry.id)
            : (std::to_string(int(entry.kind)) + "|" + dedupKey(entry));
        if (!entry.title.empty() && !seenSparse.insert(key).second) return;
        sparseSourceMask |= src;
        const bool isOther = (entry.subtitle == L"Episode" || entry.subtitle == L"Show" ||
                              entry.id.starts_with(L"sp:spotify:episode:") || entry.id.starts_with(L"sp:spotify:show:"));
        if (isOther) sparseOther.push_back(std::move(entry));
        else sparseMusic.push_back(std::move(entry));
    };

    // Fold 1-2 item orphan YTM shelves only when there are multiple sparse shelves overall.
    std::vector<size_t> ytmFullIndices, ytmSparseIndices;
    for (size_t yi = 0; yi < ytmShelfCount; ++yi) {
        const auto& ys = merged->shelves[yi];
        if (ys.first >= merged->rows.size() || !ys.count) continue;
        const size_t avail = std::min(ys.count, merged->rows.size() - ys.first);
        if (avail <= 2) ytmSparseIndices.push_back(yi);
        else ytmFullIndices.push_back(yi);
    }

    for (const auto& s : spHome.shelves) {
        if (s.items.empty()) continue;
        // Drop shelves whose normalized title already exists in YouTube Music Home to avoid duplicate sections.
        std::string titleKey = normKey(s.title);
        if (!titleKey.empty() && seenTitles.contains(titleKey)) continue;
        std::vector<yt::Entry> deduped;
        deduped.reserve(s.items.size());
        // Deduplicate per shelf by URI (falling back to kind+title+artist) so items shared across
        // Spotify shelves or with YouTube Music never strip later sections down to a few items.
        std::unordered_set<std::string> seenInShelf;
        for (const auto& it : s.items) {
            auto entry = toYtEntry(it);
            std::string key = !entry.id.empty()
                ? utf8(entry.id)
                : (std::to_string(int(entry.kind)) + "|" + dedupKey(entry));
            if (!entry.title.empty() && !seenInShelf.insert(key).second) continue;
            deduped.push_back(std::move(entry));
        }
        if (deduped.empty()) continue;
        if (!titleKey.empty()) seenTitles.insert(titleKey);
        const Str shelfTitle = wide(s.title.empty() ? "Made for you" : s.title);
        if (deduped.size() <= 2) {
            ++sparseShelfCount;
            onlySparseTitle = shelfTitle;
            for (auto& e : deduped) pushSparse(std::move(e), 2);
            continue;
        }
        size_t first = merged->rows.size();
        size_t count = deduped.size();
        for (auto& e : deduped) merged->rows.push_back(std::move(e));
        yt::Shelf shelf;
        shelf.title = shelfTitle;
        shelf.first = first;
        shelf.count = count;
        shelf.trackList = std::ranges::all_of(
            std::span{merged->rows}.subspan(first, count),
            [](const yt::Entry& e) { return e.track(); });
        spShelfIndices.push_back(merged->shelves.size());
        merged->shelves.push_back(std::move(shelf));
        gHomeShelfSources.push_back(2);
    }

    const size_t totalSparseShelves = sparseShelfCount + ytmSparseIndices.size();
    if (totalSparseShelves >= 2) {
        // Merge all 1-2 item shelves from both sources into one dense "More picks" carousel (music first).
        for (size_t yi : ytmSparseIndices) {
            const auto& ys = merged->shelves[yi];
            const size_t avail = std::min(ys.count, merged->rows.size() - ys.first);
            for (size_t k = 0; k < avail; ++k) pushSparse(merged->rows[ys.first + k], 1);
        }
        if (!sparseMusic.empty() || !sparseOther.empty()) {
            size_t first = merged->rows.size();
            for (auto& e : sparseMusic) merged->rows.push_back(std::move(e));
            for (auto& e : sparseOther) merged->rows.push_back(std::move(e));
            yt::Shelf shelf;
            shelf.title = L"More picks";
            shelf.first = first;
            shelf.count = merged->rows.size() - first;
            shelf.trackList = false;
            spShelfIndices.push_back(merged->shelves.size());
            merged->shelves.push_back(std::move(shelf));
            gHomeShelfSources.push_back(sparseSourceMask ? sparseSourceMask : 2);
        }
    } else {
        // Only one sparse shelf exists overall: preserve its original title instead of renaming it.
        for (size_t yi : ytmSparseIndices) ytmFullIndices.push_back(yi);
        if (!sparseMusic.empty() || !sparseOther.empty()) {
            size_t first = merged->rows.size();
            for (auto& e : sparseMusic) merged->rows.push_back(std::move(e));
            for (auto& e : sparseOther) merged->rows.push_back(std::move(e));
            yt::Shelf shelf;
            shelf.title = onlySparseTitle.empty() ? Str(L"More picks") : onlySparseTitle;
            shelf.first = first;
            shelf.count = merged->rows.size() - first;
            shelf.trackList = false;
            spShelfIndices.push_back(merged->shelves.size());
            merged->shelves.push_back(std::move(shelf));
            gHomeShelfSources.push_back(sparseSourceMask ? sparseSourceMask : 2);
        }
    }

    // Anchor whichever provider arrived first at index 0 so the visible top shelf stays grounded
    // when the second provider inserts smoothly underneath/between!
    outOrder.clear();
    size_t yi = 0, si = 0;
    if (feedFirst(0) == 2 && si < spShelfIndices.size()) {
        outOrder.push_back(spShelfIndices[si++]);
        while (yi < ytmFullIndices.size() || si < spShelfIndices.size()) {
            if (yi < ytmFullIndices.size()) outOrder.push_back(ytmFullIndices[yi++]);
            if (si < spShelfIndices.size()) outOrder.push_back(spShelfIndices[si++]);
        }
    } else {
        if (yi < ytmFullIndices.size()) outOrder.push_back(ytmFullIndices[yi++]);
        while (yi < ytmFullIndices.size() || si < spShelfIndices.size()) {
            if (si < spShelfIndices.size()) outOrder.push_back(spShelfIndices[si++]);
            if (yi < ytmFullIndices.size()) outOrder.push_back(ytmFullIndices[yi++]);
        }
    }
    gLastMergedHome = merged;
    return merged;
}

yt::Entry mergedRow(int slot) {
    if (!gLastMergedHome || slot < 0 || size_t(slot) >= gLastMergedHome->rows.size()) return {};
    return gLastMergedHome->rows[size_t(slot)];
}

yt::Shelf mergedShelf(size_t index, std::shared_ptr<yt::Result>& outResult) {
    if (!gLastMergedHome || index >= gLastMergedHome->shelves.size()) return {};
    outResult = gLastMergedHome;
    return gLastMergedHome->shelves[index];
}

void clearMergedHome() {
    gLastMergedHome.reset();
    gHomeShelfSources.clear();
}

namespace {
int kindBucket(yt::Kind k) {
    switch (k) {
    case yt::Kind::Song: return 0;
    case yt::Kind::Video: return 1;
    case yt::Kind::Album: return 2;
    case yt::Kind::Channel: return 3;
    case yt::Kind::Playlist:
    case yt::Kind::Radio: return 4;
    default: return 5;
    }
}
int relevanceScore(const yt::Entry& e, const Str& qFold, bool dual) {
    int score = dual ? 28 : 0;
    Str titleF = searchKey(e.title);
    Str artistF = searchKey(e.artist);
    if (!qFold.empty()) {
        if (titleF == qFold) score += 120;
        else if (titleF.starts_with(qFold)) score += 75;
        else if (titleF.contains(qFold)) score += 42;
        if (artistF == qFold) score += 55;
        else if (artistF.contains(qFold)) score += 26;
    }
    if (!e.image.empty()) score += 6;
    if (e.seconds > 0) score += 3;
    return score;
}
} // namespace

// Smartly combines YouTube Music and Spotify search results into one deduplicated,
// relevance-ranked pool with subtle per-slot source badges (1=YTM, 2=Spotify, 3=Both).
std::shared_ptr<yt::Result> mergeSearchResults(const std::shared_ptr<yt::Result>& ytmBase,
                                               const ::yada::spotify::SpotifySearchResults& sp,
                                               yt::Filter filter,
                                               View queryText) {
    struct Candidate {
        yt::Entry entry;
        uint8_t badge = 1; // 1=YTM, 2=Spotify, 3=Both
        size_t rank = 0;
    };
    const Str qFold = searchKey(queryText);
    auto makeKey = [](const yt::Entry& e) -> std::string {
        return std::to_string(kindBucket(e.kind)) + "|" + dedupKey(e);
    };
    auto filterAllows = [&](yt::Kind k) {
        switch (filter) {
        case yt::Filter::All: return true;
        case yt::Filter::Songs: return k == yt::Kind::Song;
        case yt::Filter::Videos: return k == yt::Kind::Video;
        case yt::Filter::Albums: return k == yt::Kind::Album;
        case yt::Filter::Artists: return k == yt::Kind::Channel;
        case yt::Filter::Playlists:
        case yt::Filter::Featured:
        case yt::Filter::Community: return k == yt::Kind::Playlist || k == yt::Kind::Radio;
        }
        return true;
    };

    std::vector<Candidate> pool;
    std::unordered_map<std::string, size_t> indexByKey;
    std::unordered_set<std::string> seenSpUri;
    auto pushYtm = [&](const yt::Entry& e, size_t rank) {
        if (e.title.empty() || !filterAllows(e.kind)) return;
        std::string key = makeKey(e);
        if (indexByKey.contains(key)) return;
        indexByKey.emplace(std::move(key), pool.size());
        pool.push_back({e, 1, rank});
    };
    auto pushSp = [&](const ::yada::spotify::SpotifyItem& it, size_t rank) {
        if (it.title.empty()) return;
        if (!it.uri.empty() && !seenSpUri.insert(it.uri).second) return;
        yt::Entry e = toYtEntry(it);
        if (!filterAllows(e.kind)) return;
        std::string key = makeKey(e);
        if (auto found = indexByKey.find(key); found != indexByKey.end()) {
            auto& cur = pool[found->second];
            if (cur.badge == 1) {
                cur.badge = 3; // Verified on both YouTube Music & Spotify!
                // Keep YTM's instant-play track entry, filling any missing metadata from Spotify.
                if (cur.entry.image.empty() && !e.image.empty()) cur.entry.image = e.image;
                if (cur.entry.album.empty() && !e.album.empty()) cur.entry.album = e.album;
                if (!cur.entry.seconds && e.seconds > 0) cur.entry.seconds = e.seconds;
                if (cur.entry.artist.empty() && !e.artist.empty()) cur.entry.artist = e.artist;
            }
            return;
        }
        indexByKey.emplace(std::move(key), pool.size());
        pool.push_back({std::move(e), 2, rank});
    };

    // Ingest YTM rows in order.
    if (ytmBase) {
        for (size_t i = 0; i < ytmBase->rows.size(); ++i) pushYtm(ytmBase->rows[i], i);
    }
    // Ingest Spotify results (topResults first so best matches rank highest, then typed arrays).
    size_t spRank = 0;
    for (const auto& it : sp.topResults) pushSp(it, spRank++);
    for (const auto& it : sp.tracks) pushSp(it, spRank++);
    for (const auto& it : sp.albums) pushSp(it, spRank++);
    for (const auto& it : sp.artists) pushSp(it, spRank++);
    for (const auto& it : sp.playlists) pushSp(it, spRank++);

    // Rank within each bucket: dual-verified + relevance first, then interleaved YTM/Spotify.
    std::array<std::vector<Candidate>, 6> buckets;
    for (auto& c : pool) buckets[size_t(kindBucket(c.entry.kind))].push_back(std::move(c));
    for (auto& b : buckets) {
        std::vector<Candidate> duals, ytmOnly, spOnly;
        for (auto& c : b) {
            if (c.badge == 3) duals.push_back(std::move(c));
            else if (c.badge == 1) ytmOnly.push_back(std::move(c));
            else spOnly.push_back(std::move(c));
        }
        auto byScore = [&](const Candidate& a, const Candidate& d) {
            int sa = relevanceScore(a.entry, qFold, a.badge == 3);
            int sd = relevanceScore(d.entry, qFold, d.badge == 3);
            if (sa != sd) return sa > sd;
            return a.rank < d.rank;
        };
        std::stable_sort(duals.begin(), duals.end(), byScore);
        std::stable_sort(ytmOnly.begin(), ytmOnly.end(), byScore);
        std::stable_sort(spOnly.begin(), spOnly.end(), byScore);
        b.clear();
        for (auto& c : duals) b.push_back(std::move(c));
        size_t yi = 0, si = 0;
        while (yi < ytmOnly.size() || si < spOnly.size()) {
            if (yi < ytmOnly.size()) b.push_back(std::move(ytmOnly[yi++]));
            if (si < spOnly.size()) b.push_back(std::move(spOnly[si++]));
        }
    }

    auto merged = std::make_shared<yt::Result>();
    if (ytmBase) {
        merged->title = ytmBase->title;
        merged->correctedQuery = ytmBase->correctedQuery;
        merged->corrected = ytmBase->corrected;
        merged->appliedFilter = ytmBase->appliedFilter;
    }
    gSearchBadges.clear();
    // Emit top scored candidates first so SearchIndex::featured picks a true best hero & matches!
    for (int bk : {0, 2, 3, 4, 1, 5}) {
        for (auto& c : buckets[size_t(bk)]) {
            merged->rows.push_back(std::move(c.entry));
            gSearchBadges.push_back(c.badge);
        }
    }
    // Re-bubble the single highest-relevance item to index 0 so the Top Result hero is optimal.
    if (filter == yt::Filter::All && merged->rows.size() > 1) {
        size_t bestIdx = 0;
        int bestScore = -1;
        for (size_t i = 0; i < std::min<size_t>(merged->rows.size(), 16); ++i) {
            if (merged->rows[i].kind == yt::Kind::Video) continue;
            int sc = relevanceScore(merged->rows[i], qFold, gSearchBadges[i] == 3);
            if (sc > bestScore) { bestScore = sc; bestIdx = i; }
        }
        if (bestIdx > 0) {
            std::swap(merged->rows[0], merged->rows[bestIdx]);
            std::swap(gSearchBadges[0], gSearchBadges[bestIdx]);
        }
    }
    gActiveSpotifyResult = merged;
    return merged;
}

bool fetchCatalog(std::shared_ptr<Client> cli, const yt::Query& q, std::stop_token token, yt::Result& out, Str& failure) {
    if (!q.source.id.starts_with(L"sp:")) {
        failure = L"Invalid Spotify item.";
        return false;
    }
    if (!cli) {
        failure = L"Spotify backend is not ready.";
        return false;
    }
    std::string uri = utf8(q.source.id.substr(3));
    ::pm::spotifyui::ResultError err;
    out = {};
    out.title = q.source.title;
    out.image = q.source.image;

    if (uri.starts_with("spotify:playlist:") || uri.find(":playlist:") != std::string::npos) {
        ::yada::spotify::SpotifyPlaylist pl;
        if (!cli->fetchPlaylist(uri, 0, 100, token, pl, err)) {
            failure = wide(err.message);
            return false;
        }
        if (!pl.name.empty()) out.title = wide(pl.name);
        if (!pl.imageUrl.empty()) out.image = wide(pl.imageUrl);
        Str sub = wide(pl.owner);
        if (pl.totalCount) sub += (sub.empty() ? L"" : L"  ·  ") + std::format(L"{} songs", pl.totalCount);
        out.subtitle = std::move(sub);
        out.rows.reserve(pl.items.size());
        for (const auto& it : pl.items) out.rows.push_back(toYtEntry(it));
        return true;
    }
    if (uri.starts_with("spotify:album:")) {
        ::yada::spotify::SpotifyAlbum al;
        if (!cli->fetchAlbum(uri, 0, 100, token, al, err)) {
            failure = wide(err.message);
            return false;
        }
        if (!al.name.empty()) out.title = wide(al.name);
        if (!al.imageUrl.empty()) out.image = wide(al.imageUrl);
        Str sub = wide(al.artist);
        if (al.year) sub += (sub.empty() ? L"" : L"  ·  ") + std::to_wstring(al.year);
        if (al.totalTracks) sub += std::format(L"  ·  {} songs", al.totalTracks);
        out.subtitle = std::move(sub);
        out.rows.reserve(al.tracks.size());
        for (const auto& it : al.tracks) out.rows.push_back(toYtEntry(it));
        return true;
    }
    if (uri.starts_with("spotify:artist:")) {
        ::yada::spotify::SpotifyArtist ar;
        if (!cli->fetchArtist(uri, token, ar, err)) {
            failure = wide(err.message);
            return false;
        }
        if (!ar.name.empty()) out.title = wide(ar.name);
        if (!ar.imageUrl.empty()) out.image = wide(ar.imageUrl);
        if (ar.monthlyListeners) out.subtitle = fmtCount(ar.monthlyListeners) + L" monthly listeners";
        else if (ar.followers) out.subtitle = fmtCount(ar.followers) + L" followers";
        if (!ar.topTracks.empty()) {
            size_t first = out.rows.size();
            for (const auto& it : ar.topTracks) out.rows.push_back(toYtEntry(it));
            out.shelves.push_back({L"Popular", first, out.rows.size() - first, {}, true});
        }
        if (!ar.albums.empty()) {
            size_t first = out.rows.size();
            for (const auto& it : ar.albums) out.rows.push_back(toYtEntry(it));
            out.shelves.push_back({L"Albums", first, out.rows.size() - first});
        }
        if (!ar.singles.empty()) {
            size_t first = out.rows.size();
            for (const auto& it : ar.singles) out.rows.push_back(toYtEntry(it));
            out.shelves.push_back({L"Singles & EPs", first, out.rows.size() - first});
        }
        if (!ar.relatedArtists.empty()) {
            size_t first = out.rows.size();
            for (const auto& it : ar.relatedArtists) out.rows.push_back(toYtEntry(it));
            out.shelves.push_back({L"Fans also like", first, out.rows.size() - first});
        }
        return true;
    }
    if (uri.starts_with("spotify:genre:") || uri.starts_with("spotify:section:")) {
        std::vector<::yada::spotify::SpotifyShelf> shelves;
        std::string pageTitle;
        if (!cli->fetchBrowsePage(uri, token, shelves, pageTitle, err)) {
            failure = wide(err.message);
            return false;
        }
        if (!pageTitle.empty()) out.title = wide(pageTitle);
        for (const auto& s : shelves) {
            if (s.items.empty()) continue;
            size_t first = out.rows.size();
            for (const auto& it : s.items) out.rows.push_back(toYtEntry(it));
            out.shelves.push_back({wide(s.title), first, out.rows.size() - first});
        }
        return true;
    }
    failure = L"Unsupported Spotify item.";
    return false;
}

AuthSummary queryAuth(const std::shared_ptr<Client>& client) {
    return client ? client->auth() : AuthSummary{};
}

void resetViews() {
    gLastMergedHome.reset();
    gActiveSpotifyResult.reset();
    gSearchBadges.clear();
    gHomeShelfSources.clear();
    gSearchSource = gLibraryFilter = gInlineDispatch = 0;
    gHistorySpotify = gStatsSpotify = false;
    gSourceFlags = {};
    gFeedRace = {};
    gSpHistory = {};
    gArtistBlend = {};
}

} // namespace pm::spotifyui

namespace pm {

bool App::spotifyActive() const {
    if (extensions.safe || !spotify.client || spotify.client->token().stop_requested()) return false;
    for (const auto& e : extensions.entries)
        if (e.installed.id == "native-spotify") return e.active() && e.module == spotify.client->module;
    return false;
}

bool App::spotifyRailOpen() const {
    // Spotify lives natively inside Home, Explore, Radio, Library, Liked, Playlists, Search,
    // Accounts and Settings — never hijacking the primary navigation rail.
    return false;
}

bool App::spotifySignedIn() const {
    return spotifyActive() && spotifyui::queryAuth(spotify.client).signedIn;
}

void App::openSpotifyHub(spotifyui::HubTab tab) {
    if (!spotifyActive()) {
        action({A::Nav, Id(Page::Plugins)});
        return;
    }
    if (dest.page != Page::Plugins) action({A::Nav, Id(Page::Plugins)});
    extensions.selected = "native-spotify";
    extensions.section = plugins::Panel;
    extensions.confirm = plugins::Cancel;
    const auto safeTab = (tab == spotifyui::HubTab::Account) ? spotifyui::HubTab::Account : spotifyui::HubTab::Settings;
    spotify.prevTab = safeTab;
    spotify.tab = safeTab;
    scroll.jump(0);
    request();
}

void App::spotifyCover(View url, Rect r, float radius, bool round) {
    const float rad = round ? std::min(r.w, r.h) * .5f : radius;
    if (!spotifyActive() || url.empty() || !::yada::spotify::isSafeSpotifyArtworkUrl(utf8(url)) ||
        GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE", nullptr, 0)) {
        canvas.box(r, rad, theme.high);
        spotifyui::drawMiniSpotifyBadge(canvas, r.center(std::min(r.w, r.h) * .52f, std::min(r.w, r.h) * .52f), theme.tint, theme.onTint);
        return;
    }
    const auto id = spotifyui::coverId(url);
    const int res = artworkSize(std::max(r.w, r.h) * scale, false);
    if (canvas.imageSize(id) >= res && drawArt(id, r, rad)) return;
    if (!previewScope && !pending.contains(id) && !noArt.contains(id) && pending.size() < 32) {
        pending.insert(id);
        auto lane = size_t(std::ranges::min_element(artworkLoads) - artworkLoads.begin());
        ++artworkLoads[lane];
        auto token = spotify.client->token();
        artworkWorkers[lane].enqueue([this, cli = spotify.client, id, urlStr = utf8(url), token, res, lane] {
            Pixels pix;
            try {
                auto bytes = cli->artwork(urlStr, token);
                if (!bytes.empty() && !token.stop_requested()) pix = decodeArtwork(bytes, res);
            } catch (...) {}
            post([this, id, token, res, lane, pix = std::move(pix)]() mutable {
                --artworkLoads[lane];
                pending.erase(id);
                if (token.stop_requested()) return;
                if (pix.width) uploadArt(id, pix, res);
                else noArt.insert(id);
            });
        }, false);
    }
    if (!drawArt(id, r, rad)) {
        canvas.box(r, rad, theme.high);
        spotifyui::drawMiniSpotifyBadge(canvas, r.center(std::min(r.w, r.h) * .50f, std::min(r.w, r.h) * .50f), theme.tint, theme.onTint);
    }
}

void App::spotifyOpenExternal(const std::string& uri) {
    if (!spotifyActive()) return;
    auto url = ::yada::spotify::spotifyOpenUrl(uri);
    if (url.empty()) {
        showToast(L"Invalid Spotify link");
        return;
    }
    openExternal(wide(url), L"Could not open Spotify link");
}

void App::spotifyPlayItem(const ::yada::spotify::SpotifyItem& item) {
    if (!spotifyActive() || item.title.empty()) return;
    Str titleW = wide(item.title);
    Str artistW = wide(item.artists);
    Str primaryArtist = artistW.substr(0, artistW.find(L','));
    // 1) Try local library match first for instant lossless playback.
    Str normTitle = searchKey(titleW);
    for (Id id : all) {
        auto t = song(id);
        if (!t || t->online()) continue;
        if (searchKey(t->title) == normTitle && (primaryArtist.empty() || spotifyui::wordsOverlap(t->artist, primaryArtist))) {
            showToast(L"Playing local copy · " + t->title);
            start({id}, 0, false, {}, trackRevision);
            return;
        }
    }
    // 2) Fallback: resolve via YouTube Music search cleanly inside YadaMusic (no DRM bypass).
    if (!provider || GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE", nullptr, 0)) {
        showToast(L"Offline — open track in Spotify");
        return;
    }
    Str queryText = trim(titleW + (primaryArtist.empty() ? Str{} : L" " + primaryArtist));
    showToast(L"Finding on YouTube Music · " + titleW);
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, token, queryText, item, normTitle, primaryArtist] {
        if (token.stop_requested()) return;
        yt::Query q{yt::Page::Search, queryText};
        q.filter = yt::Filter::Songs;
        yt::Result res;
        try { res = provider->get(q, token); } catch (...) {}
        if (token.stop_requested()) return;
        post([this, token, res = std::move(res), item, normTitle, primaryArtist]() mutable {
            if (token.stop_requested()) return;
            const yt::Entry* best = nullptr;
            for (const auto& row : res.rows) {
                if (!row.track() || !row.valid()) continue;
                if (!best) best = &row;
                if (searchKey(row.title) == normTitle &&
                    (primaryArtist.empty() || spotifyui::wordsOverlap(row.artist, primaryArtist))) {
                    best = &row;
                    break;
                }
            }
            if (!best) {
                showToast(L"No playable match found · Try Open in Spotify");
                return;
            }
            Id id = rememberMusic(*best);
            if (!id) return;
            showToast(L"Playing via YouTube Music · " + wide(item.title));
            start({id}, 0, false, {}, trackRevision);
        });
    }, true);
}

void App::spotifyFetchHome(bool force) {
    if (spotify.homeBusy || (!force && spotify.homeLoaded)) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.homeBusy = true; spotify.homeError.clear();
    uint64_t gen = ++spotify.homeGen;
    auto facet = spotify.homeFacet;
    auto tz = spotifyui::localTimeZone();
    auto token = spotify.client->token();
    // Run on radioWorker so Spotify fetches truly in parallel with YouTube Music on catalogWorker!
    radioWorker.enqueueInteractive([this, cli, gen, facet, tz, token] {
        ::yada::spotify::SpotifyHome data;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchHome(facet, tz, token, data, err);
        if (token.stop_requested() || closing) return;
        post([this, token, gen, ok, data = std::move(data), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (closing || spotify.homeGen != gen) return;
            spotify.homeBusy = false;
            if (ok) { spotify.home = std::move(data); spotify.homeLoaded = true; spotify.homeError.clear(); }
            else spotify.homeError = err.message;
            spotifyui::markFeedArrived(0, 2, ok && !spotify.home.shelves.empty());
            request();
        });
    }, true);
}

void App::spotifyFetchSearch(const std::string& term, bool force) {
    if (term.empty()) return;
    const auto tab = spotify.searchMode ? spotify.searchTab : ::yada::spotify::SearchTab::All;
    if (!force && spotify.searchLoaded && spotify.lastSearchQuery == term && spotify.search.tab == tab) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.searchBusy = true; spotify.searchError.clear(); spotify.lastSearchQuery = term;
    uint64_t gen = ++spotify.searchGen;
    auto token = spotify.client->token();
    // Run on radioWorker so Spotify Search runs simultaneously with YouTube Music on catalogWorker!
    radioWorker.enqueueInteractive([this, cli, gen, term, tab, token] {
        ::yada::spotify::SpotifySearchResults data;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->search(term, tab, 0, 24, token, data, err);
        if (token.stop_requested() || closing) return;
        post([this, token, gen, ok, data = std::move(data), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (closing || spotify.searchGen != gen) return;
            spotify.searchBusy = false;
            if (ok) { spotify.search = std::move(data); spotify.searchLoaded = true; spotify.searchError.clear(); }
            else spotify.searchError = err.message;
            const bool hasAny = ok && (!spotify.search.topResults.empty() || !spotify.search.tracks.empty() ||
                                       !spotify.search.albums.empty() || !spotify.search.artists.empty() ||
                                       !spotify.search.playlists.empty());
            spotifyui::markFeedArrived(1, 2, hasAny);
            request();
        });
    }, true);
}

void App::spotifyFetchLiked(bool force) {
    if (spotify.likedBusy || (!force && spotify.likedLoaded)) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.likedBusy = true; spotify.likedError.clear();
    uint64_t gen = ++spotify.likedGen;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, gen, token] {
        std::vector<::yada::spotify::SpotifyItem> items;
        uint64_t total = 0;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchLikedSongs(0, 50, token, items, total, err);
        post([this, token, gen, ok, items = std::move(items), total, err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (spotify.likedGen != gen) return;
            spotify.likedBusy = false;
            if (ok) { spotify.liked = std::move(items); spotify.likedTotal = total; spotify.likedLoaded = true; spotify.likedError.clear(); }
            else spotify.likedError = err.message;
            request();
        });
    }, true);
}

void App::spotifyFetchLibrary(bool force) {
    if (spotify.libraryBusy || (!force && spotify.libraryLoaded)) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.libraryBusy = true; spotify.libraryError.clear();
    uint64_t gen = ++spotify.libGen;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, gen, token] {
        ::yada::spotify::SpotifyLibraryPage data;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchLibrary(0, 50, token, data, err);
        post([this, token, gen, ok, data = std::move(data), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (spotify.libGen != gen) return;
            spotify.libraryBusy = false;
            if (ok) { spotify.library = std::move(data); spotify.libraryLoaded = true; spotify.libraryError.clear(); }
            else spotify.libraryError = err.message;
            request();
        });
    }, true);
}

void App::spotifyFetchTop(bool force) {
    if (spotify.topBusy || (!force && spotify.topLoaded)) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.topBusy = true; spotify.topError.clear();
    uint64_t gen = ++spotify.topGen;
    auto range = spotify.timeRange;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, gen, range, token] {
        ::yada::spotify::SpotifyTopContent data;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchTopContent(range, 25, token, data, err);
        post([this, token, gen, ok, data = std::move(data), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (spotify.topGen != gen) return;
            spotify.topBusy = false;
            if (ok) { spotify.top = std::move(data); spotify.topLoaded = true; spotify.topError.clear(); }
            else spotify.topError = err.message;
            request();
        });
    }, true);
}

void App::spotifyFetchNews(bool force) {
    if (spotify.newsBusy || (!force && spotify.newsLoaded)) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.newsBusy = true; spotify.newsError.clear();
    uint64_t gen = ++spotify.newsGen;
    auto kind = spotify.newsKind;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, gen, kind, token] {
        std::vector<::yada::spotify::SpotifyNewsItem> items;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchWhatsNew(kind, token, items, err);
        post([this, token, gen, ok, items = std::move(items), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (spotify.newsGen != gen) return;
            spotify.newsBusy = false;
            if (ok) { spotify.news = std::move(items); spotify.newsLoaded = true; spotify.newsError.clear(); }
            else spotify.newsError = err.message;
            request();
        });
    }, true);
}

void App::spotifyFetchGenres(bool force) {
    if (spotify.genresBusy || (!force && spotify.genresLoaded)) return;
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn()) return;
    spotify.genresBusy = true; spotify.genresError.clear();
    uint64_t gen = ++spotify.genreGen;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, gen, token] {
        std::vector<::yada::spotify::SpotifyCategory> cats;
        ::pm::spotifyui::ResultError err;
        bool ok = cli->fetchBrowseCategories(token, cats, err);
        post([this, token, gen, ok, cats = std::move(cats), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (spotify.genreGen != gen) return;
            spotify.genresBusy = false;
            if (ok) { spotify.genres = std::move(cats); spotify.genresLoaded = true; spotify.genresError.clear(); }
            else spotify.genresError = err.message;
            request();
        });
    }, true);
}

void App::spotifyFetchRadio(const std::string& seedUri, const std::string& seedTitle) {
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn() || seedUri.empty()) return;
    spotify.radioBusy = true; spotify.radioError.clear();
    spotify.radioSeedUri = seedUri; spotify.radioSeedTitle = seedTitle;
    uint64_t gen = ++spotify.radioGen;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, gen, seedUri, token] {
        std::string plUri;
        ::pm::spotifyui::ResultError err;
        ::yada::spotify::SpotifyPlaylist pl;
        bool ok = cli->fetchRadio(seedUri, token, plUri, err);
        if (ok) ok = cli->fetchPlaylist(plUri, 0, 50, token, pl, err);
        post([this, token, gen, ok, pl = std::move(pl), err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (spotify.radioGen != gen) return;
            spotify.radioBusy = false;
            if (ok) { spotify.radio = std::move(pl); spotify.radioLoaded = true; spotify.radioError.clear(); }
            else spotify.radioError = err.message;
            request();
        });
    }, true);
}

void App::spotifyFetchDetail(spotifyui::DetailKind kind, const std::string& uri, const std::string& heading, const std::string& imageUrl, bool) {
    if (uri.empty()) return;
    if (!spotifySignedIn()) {
        openSpotifyHub(spotifyui::HubTab::Account);
        return;
    }
    // Open Spotify playlists, albums, artists and browse hubs natively inside Page::Music
    // instead of jumping into Page::Plugins!
    auto page = std::make_shared<CatalogPage>();
    page->query.page = yt::Page::Details;
    page->query.source.id = L"sp:" + wide(uri);
    page->query.source.title = wide(heading);
    page->query.source.image = wide(imageUrl);
    page->query.source.kind = kind == spotifyui::DetailKind::Playlist ? yt::Kind::Playlist :
                              kind == spotifyui::DetailKind::Album ? yt::Kind::Album :
                              kind == spotifyui::DetailKind::Artist ? yt::Kind::Channel : yt::Kind::Category;
    hide();
    open({Page::Music, Tab::Songs, page->query.source.title, {}, false, std::move(page)});
}

void App::spotifyToggleSetting(::yada::spotify::AccountSetting setting, bool value) {
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn() || spotify.settingBusy) return;
    spotify.settingBusy = true; spotify.settingError.clear(); spotify.settingNote = "Saving to Spotify…";
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, setting, value, token] {
        ::pm::spotifyui::ResultError err;
        bool gotPs = false;
        bool ok = cli->setProductSetting(setting, value, token, gotPs, err);
        post([this, token, ok, gotPs, err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            spotify.settingBusy = false;
            if (ok) { spotify.settingNote = gotPs ? "Saved & synced" : "Saved to Spotify"; spotify.settingError.clear(); }
            else { spotify.settingNote.clear(); spotify.settingError = err.message; }
            request();
        });
    }, true);
}

void App::spotifyToggleSaved(const std::string& uri, bool save) {
    auto cli = spotify.client;
    if (!cli || !spotifySignedIn() || uri.empty()) return;
    auto token = spotify.client->token();
    catalogWorker.enqueueInteractive([this, cli, uri, save, token] {
        ::pm::spotifyui::ResultError err;
        bool ok = cli->setLibrarySaved({uri}, save, token, err);
        post([this, token, ok, save, err = std::move(err)]() mutable {
            if (token.stop_requested()) return;
            if (ok) {
                showToast(save ? L"Saved to Spotify library" : L"Removed from Spotify library");
                spotify.likedLoaded = false; spotify.libraryLoaded = false;
            } else showToast(wide(err.message));
            request();
        });
    }, true);
}

void App::spotifyAction(Action a) {
    using Op = spotifyui::Op;
    using T = spotifyui::HubTab;
    // Inline native page source toggles (100=Charts, 101=Releases, 102=Moods, 103=Tuner/Radio, 104=ChartsArtists, 105=SearchSource).
    if (a.arg == 106) {
        spotifyui::gLibraryFilter = std::clamp(a.slot, 0, 3);
        scroll.reset(); request(); return;
    }
    if (a.arg == 107) {
        spotifyui::gHistorySpotify = (a.slot != 0);
        scroll.reset(); request(); return;
    }
    if (a.arg == 108) {
        spotifyui::gStatsSpotify = (a.slot != 0);
        if (spotifyui::gStatsSpotify && spotifySignedIn()) {
            if (!spotify.topLoaded && !spotify.topBusy) spotifyFetchTop();
            if (!spotify.likedLoaded && !spotify.likedBusy) spotifyFetchLiked();
        }
        scroll.reset(); request(); return;
    }
    if (a.arg == 109) {
        spotifyui::gSpHistory.loaded = false;
        spotifyui::gSpHistory.error.clear();
        request(); return;
    }
    if (a.arg == 110 && dest.music && dest.music->query.source.id.starts_with(L"sp:")) {
        spotifyToggleSaved(utf8(dest.music->query.source.id.substr(3)), a.slot != 0);
        return;
    }
    if (a.arg == 111 && dest.music && dest.music->query.source.id.starts_with(L"sp:")) {
        std::string uri = utf8(dest.music->query.source.id.substr(3));
        std::string headingText = utf8(dest.music->result->title.empty() ? dest.music->query.source.title : dest.music->result->title);
        if (uri.starts_with("spotify:track:")) {
            spotifyui::setSourceFlag(3, true);
            action({A::Nav, Id(Page::Tuner)});
            spotifyFetchRadio(uri, headingText);
        } else {
            for (const auto& r : dest.music->result->rows) {
                if (r.track() && r.id.starts_with(L"sp:spotify:track:")) {
                    spotifyui::setSourceFlag(3, true);
                    action({A::Nav, Id(Page::Tuner)});
                    spotifyFetchRadio(utf8(r.id.substr(3)), utf8(r.title));
                    break;
                }
            }
        }
        return;
    }
    if (a.arg == 105) {
        const int mode = std::clamp(a.slot, 0, 3);
        spotifyui::setSearchSource(mode);
        spotify.searchMode = (mode == 2);
        if (dest.music) {
            dest.music->local = (mode == 3);
            if (mode == 3) {
                pageRequest.request_stop();
                dest.music->busy = false;
                loading = {};
            } else if (mode == 2) {
                if (spotifySignedIn() && !dest.music->query.text.empty())
                    spotifyFetchSearch(utf8(dest.music->query.text));
            } else {
                if (!dest.music->received && !dest.music->busy) loadMusic();
                if (mode == 0 && spotifySignedIn() && !dest.music->query.text.empty())
                    spotifyFetchSearch(utf8(dest.music->query.text));
            }
        }
        if (mode != 0) spotifyui::clearMergedSearch();
        scroll.reset();
        revealSearch();
        request();
        return;
    }
    if (a.arg >= 100 && a.arg <= 104) {
        const int idx = int(a.arg - 100);
        const bool on = (a.slot != 0);
        spotifyui::setSourceFlag(idx, on);
        if (on && spotifySignedIn()) {
            if ((idx == 0 || idx == 4) && !spotify.topLoaded && !spotify.topBusy) spotifyFetchTop();
            else if (idx == 1 && !spotify.newsLoaded && !spotify.newsBusy) spotifyFetchNews();
            else if (idx == 2 && !spotify.genresLoaded && !spotify.genresBusy) spotifyFetchGenres();
        }
        scroll.reset();
        request();
        return;
    }
    const auto op = Op(a.arg);
    switch (op) {
    case Op::OpenHub:
        spotify.homeMode = spotify.searchMode = spotify.libraryMode = spotify.likedMode = spotify.playlistsMode = false;
        openSpotifyHub(a.slot == int(T::Account) ? T::Account : T::Settings);
        return;
    case Op::SelectTab: {
        auto target = (a.slot == int(T::Account)) ? T::Account : T::Settings;
        spotify.tab = target;
        spotify.prevTab = target;
        scroll.jump(0);
        request();
        return;
    }
    case Op::HomeSource:
        spotify.homeMode = (a.slot != 0);
        if (spotify.homeMode && dest.music) dest.music->local = false;
        if (spotify.homeMode && spotifySignedIn()) spotifyFetchHome();
        scroll.reset(); request(); return;
    case Op::SearchSource:
        spotify.searchMode = (a.slot != 0);
        spotifyui::setSearchSource(spotify.searchMode ? 2 : 1);
        if (spotify.searchMode && dest.music) {
            dest.music->local = false;
            if (spotifySignedIn() && !dest.music->query.text.empty())
                spotifyFetchSearch(utf8(dest.music->query.text));
        }
        scroll.reset(); request(); return;
    case Op::LibrarySource:
        spotify.libraryMode = (a.slot != 0);
        if (spotify.libraryMode && spotifySignedIn()) spotifyFetchLibrary();
        scroll.reset(); request(); return;
    case Op::LikedSource:
        spotify.likedMode = (a.slot != 0);
        if (spotify.likedMode && dest.music) dest.music->local = false;
        if (spotify.likedMode && spotifySignedIn()) spotifyFetchLiked();
        scroll.reset(); request(); return;
    case Op::PlaylistsSource:
        spotify.playlistsMode = (a.slot != 0);
        if (spotify.playlistsMode && dest.music) dest.music->local = false;
        if (spotify.playlistsMode && spotifySignedIn()) spotifyFetchLibrary();
        scroll.reset(); request(); return;
    case Op::PlayTrack:
        if (auto it = spotify.lookup(a.slot)) spotifyPlayItem(*it);
        return;
    case Op::OpenDetail:
        if (auto it = spotify.lookup(a.slot)) {
            if (it->kind == ::yada::spotify::SpotifyKind::LikedSongs) {
                action({A::Nav, Id(Page::Liked)});
                spotify.likedMode = true;
                if (spotifySignedIn()) spotifyFetchLiked();
            } else if (it->kind == ::yada::spotify::SpotifyKind::Playlist) {
                spotifyFetchDetail(spotifyui::DetailKind::Playlist, it->uri, it->title, it->imageUrl);
            } else if (it->kind == ::yada::spotify::SpotifyKind::Album) {
                spotifyFetchDetail(spotifyui::DetailKind::Album, it->uri, it->title, it->imageUrl);
            } else if (it->kind == ::yada::spotify::SpotifyKind::Artist) {
                spotifyFetchDetail(spotifyui::DetailKind::Artist, it->uri, it->title, it->imageUrl);
            } else if (it->kind == ::yada::spotify::SpotifyKind::Category) {
                spotifyFetchDetail(spotifyui::DetailKind::Browse, it->uri, it->title, it->imageUrl);
            } else if (it->kind == ::yada::spotify::SpotifyKind::Track) {
                spotifyPlayItem(*it);
            }
        }
        return;
    case Op::BackDetail:
        if (!spotify.detailStack.empty()) spotify.detailStack.pop_back();
        if (spotify.detailStack.empty()) spotify.tab = spotify.prevTab;
        scroll.jump(0); request(); return;
    case Op::RefreshTab:
        if (spotify.homeMode) spotifyFetchHome(true);
        if (spotifyui::sourceFlag(0)) spotifyFetchTop(true);
        if (spotifyui::sourceFlag(1)) spotifyFetchNews(true);
        if (spotifyui::sourceFlag(2)) spotifyFetchGenres(true);
        if (spotify.likedMode) spotifyFetchLiked(true);
        if (spotify.libraryMode || spotify.playlistsMode) spotifyFetchLibrary(true);
        if ((spotify.searchMode || (dest.page == Page::Search && spotifyui::searchSource() == 0)) &&
            dest.music && !dest.music->query.text.empty())
            spotifyFetchSearch(utf8(dest.music->query.text), true);
        request(); return;
    case Op::SetSearchTab:
        spotify.searchTab = ::yada::spotify::SearchTab(std::clamp(a.slot, 0, 4));
        if (dest.music && !dest.music->query.text.empty())
            spotifyFetchSearch(utf8(dest.music->query.text), true);
        request(); return;
    case Op::SetTimeRange:
        spotify.timeRange = ::yada::spotify::TimeRange(std::clamp(a.slot, 0, 2));
        spotifyFetchTop(true);
        request(); return;
    case Op::SetNewsKind:
        spotify.newsKind = ::yada::spotify::NewsKind(std::clamp(a.slot, 0, 2));
        spotifyFetchNews(true);
        request(); return;
    case Op::SetHomeChip:
        if (a.slot < 0) spotify.homeFacet.clear();
        else if (size_t(a.slot) < spotify.home.chips.size()) {
            const auto& id = spotify.home.chips[size_t(a.slot)].id;
            spotify.homeFacet = (spotify.homeFacet == id) ? std::string{} : id;
        }
        spotifyFetchHome(true);
        request(); return;
    case Op::ToggleSetting: {
        auto auth = spotifyui::queryAuth(spotify.client);
        auto setting = ::yada::spotify::AccountSetting(std::clamp(a.slot, 0, 5));
        bool next = false;
        switch (setting) {
        case ::yada::spotify::AccountSetting::Autoplay: next = !auth.autoplay; break;
        case ::yada::spotify::AccountSetting::Explicit: next = !auth.allowExplicit; break;
        case ::yada::spotify::AccountSetting::Activity: next = !auth.shareActivity; break;
        case ::yada::spotify::AccountSetting::Audience: next = !auth.allFollowers.value_or(true); break;
        case ::yada::spotify::AccountSetting::TopArtists: next = !auth.topArtistsPublic; break;
        case ::yada::spotify::AccountSetting::NewPlaylists: next = !auth.newPlaylistsPublic; break;
        }
        spotifyToggleSetting(setting, next);
        return;
    }
    case Op::OpenExternal:
        if (a.slot == -10) { openExternal(L"https://www.spotify.com/account/apps/", L"Could not open Spotify Connected Apps"); return; }
        if (a.slot == -11) { openExternal(L"https://www.spotify.com/account/privacy/", L"Could not open Spotify Privacy Settings"); return; }
        if (a.slot == -12) { openExternal(L"https://open.spotify.com/collection/tracks", L"Could not open Spotify Liked Songs"); return; }
        if (a.slot == -13 && !spotify.radio.uri.empty()) { spotifyOpenExternal(spotify.radio.uri); return; }
        if (auto it = spotify.lookup(a.slot)) spotifyOpenExternal(it->uri);
        else if (spotify.tab == T::Detail && !spotify.detailStack.empty())
            spotifyOpenExternal(spotify.detailStack.back().uri);
        return;
    case Op::StartRadio:
        if (auto it = spotify.lookup(a.slot)) spotifyFetchRadio(it->uri, it->title);
        return;
    case Op::RadioFromCurrent:
        if (auto t = active()) {
            auto cli = spotify.client;
            if (!cli || !spotifySignedIn()) { openSpotifyHub(T::Account); return; }
            spotifyui::setSourceFlag(3, true);
            if (dest.page != Page::Tuner) action({A::Nav, Id(Page::Tuner)});
            std::string q = utf8(t->title + (t->artist.empty() ? Str{} : L" " + t->artist));
            spotify.radioBusy = true; spotify.radioError.clear(); spotify.radioSeedTitle = utf8(t->title);
            auto token = spotify.client->token();
            catalogWorker.enqueueInteractive([this, cli, q, title = utf8(t->title), token] {
                ::yada::spotify::SpotifySearchResults sr;
                ::pm::spotifyui::ResultError err;
                bool ok = cli->search(q, ::yada::spotify::SearchTab::Tracks, 0, 1, token, sr, err);
                std::string seed = (ok && !sr.tracks.empty()) ? sr.tracks.front().uri : std::string{};
                post([this, token, seed, title, ok, err = std::move(err)]() mutable {
                    if (token.stop_requested()) return;
                    if (!seed.empty()) spotifyFetchRadio(seed, title);
                    else { spotify.radioBusy = false; spotify.radioError = ok ? "Could not find this track on Spotify." : err.message; request(); }
                });
            }, true);
        }
        return;
    case Op::SaveToggle:
        if (auto it = spotify.lookup(a.slot)) spotifyToggleSaved(it->uri, !it->saved);
        return;
    case Op::PlayAll: {
        const std::vector<::yada::spotify::SpotifyItem>* list = nullptr;
        if (spotify.likedMode) list = &spotify.liked;
        else if (dest.page == Page::Tuner && spotifyui::sourceFlag(3)) list = &spotify.radio.items;
        else if (dest.page == Page::Music && spotifyui::sourceFlag(0)) list = &spotify.top.tracks;
        if (list && !list->empty()) spotifyPlayItem(list->front());
        return;
    }
    case Op::AuthAction:
        nativePanel("native-spotify", a.slot);
        openSpotifyHub(T::Account);
        return;
    }
}

void App::spotifyRail(float w) {
    #include "spotify_sidebar.inl"
}

// ---------------------------------------------------------------------------
// Reusable Material 3 Expressive + Apple Music Direct2D Spotify widgets

void App::spotifyRenderAuthPrompt(float x, float& y, float w, View reason, bool material, Color brand, Color onBrand) {
    Rect card{x, y, w, material ? 168.f : 134.f};
    if (material) {
        canvas.gradient(card, 28.f, theme.tint, mix(theme.tint, theme.alt, .50f));
        canvas.mask(card, 28.f);
        const float d = 64.f;
        Rect badge{card.x + 24, card.cy() - d * .5f, d, d};
        canvas.form(badge.inset(-14), theme.alt.alpha(.42f), shape::Form::Clover, 1.f, -18.f);
        canvas.form(badge, brand, shape::Form::Cookie, 1.f, 8.f);
        canvas.icon(ic::login, badge, 28, onBrand, true);
        float tx = badge.r() + 24, tw = std::max(100.f, card.r() - tx - 24);
        canvas.text(L"Connect Spotify", {tx, card.y + 24.f, tw, 30}, 22.f, theme.onTint, 740);
        canvas.text(reason, {tx, card.y + 58.f, tw, 38}, 13.5f, theme.onTint.alpha(.84f), 500, Left, 0, true);
        pill({A::Spotify, Id(spotifyui::Op::OpenHub), int(spotifyui::HubTab::Account)},
             {tx, card.b() - 56.f, std::min(tw, 206.f), 40.f}, ic::login,
             L"Sign in to Spotify", brand, onBrand, true, 14.f);
        canvas.unmask();
    } else {
        canvas.box(card, sur::tileRadius(card), theme.low);
        const float d = 52.f;
        Rect badge{card.x + 18, card.cy() - d * .5f, d, d};
        spotifyui::drawMiniSpotifyBadge(canvas, badge, brand, onBrand);
        float tx = badge.r() + 16, tw = std::max(100.f, card.r() - tx - 18);
        canvas.text(L"Connect Spotify", {tx, card.y + 18.f, tw, 26}, 19.f, theme.ink, 710);
        canvas.text(reason, {tx, card.y + 46.f, tw, 34}, 13.f, theme.sub, 490, Left, 0, true);
        pill({A::Spotify, Id(spotifyui::Op::OpenHub), int(spotifyui::HubTab::Account)},
             {tx, card.b() - 44.f, std::min(tw, 188.f), 32.f}, ic::login,
             L"Sign in to Spotify", brand, onBrand, true, 13.f);
    }
    y = card.b() + 16;
}

void App::spotifyRenderItemRow(float x, float& y, float w, const ::yada::spotify::SpotifyItem& item,
                               int idx, int total, bool material, Color brand, int rank) {
    Rect box{x, y, w, material ? 64.f : 58.f};
    if (screen(box).b() < scroller.y || screen(box).y > scroller.b()) { y += box.h + (material ? 3.f : 1.f); return; }
    int slot = previewScope ? -1 : spotify.remember(item);
    bool isTrack = (item.kind == ::yada::spotify::SpotifyKind::Track);
    Action cmd = isTrack
        ? Action{A::Spotify, Id(spotifyui::Op::PlayTrack), slot}
        : Action{A::Spotify, Id(spotifyui::Op::OpenDetail), slot};
    auto& n = node(cmd, box, wide(item.title));
    if (material) {
        auto sb = screen(box);
        auto outline = groups::clipEnds(groups::ends(idx, std::max(1, total), 20.f, 5.f), sb.y, sb.b(), scroller.y, scroller.b(), 20.f);
        groupCell(box, outline, mix(theme.low.alpha(.72f), theme.tint, n.color.unit()), &n, theme.ink);
    } else {
        canvas.box(box, 8.f, idx % 2 ? theme.low.alpha(.50f) : Color{});
        state(n, box, 8.f, theme.ink);
    }
    float lx = box.x + 10;
    if (rank > 0) {
        canvas.text(std::to_wstring(rank), {lx, box.y, 26, box.h}, 13, rank <= 3 ? brand : theme.sub, 680, Mid);
        lx += 30;
    }
    float artSz = material ? 44.f : 42.f;
    Rect thumb{lx, box.cy() - artSz * .5f, artSz, artSz};
    spotifyCover(wide(item.imageUrl), thumb, material ? 10.f : 6.f, item.kind == ::yada::spotify::SpotifyKind::Artist);
    if (isTrack && n.hover.unit() > .05f) {
        canvas.box(thumb, material ? 10.f : 6.f, Color::rgb(0).alpha(.46f * n.hover.unit()));
        canvas.icon(ic::play_arrow, thumb, 20, Color::rgb(0xffffff).alpha(n.hover.unit()), true);
    }
    float right = box.r() - 10;
    if (isTrack) {
        right -= 36;
        button({A::Spotify, Id(spotifyui::Op::OpenExternal), slot}, {right, box.cy() - 16, 32, 32},
               ic::open_in_new, L"Open in Spotify", {}, theme.sub, 16.5f);
        right -= 36;
        button({A::Spotify, Id(spotifyui::Op::StartRadio), slot}, {right, box.cy() - 16, 32, 32},
               ic::radio, L"Spotify Radio", {}, theme.sub, 16.5f);
        if (item.durationMs > 0 && w > 420) {
            right -= 54;
            canvas.text(spotifyui::fmtMs(item.durationMs), {right, box.y, 48, box.h}, 12.5f, theme.sub, 540, Right);
        }
    } else {
        right -= 34;
        animatedIcon(n, ic::chevron_right, {right, box.y, 28, box.h}, 20, theme.sub);
    }
    float tx = thumb.r() + 12, tw = std::max(40.f, right - tx - 8);
    titleLine(n, wide(item.title), {tx, box.cy() - 20, tw, 22}, 14.5f, theme.ink, 650, canvas.typography.song);
    Str sub = wide(!item.subtitle.empty() ? item.subtitle : std::string(::yada::spotify::spotifyKindLabel(item.kind)));
    if (isTrack && !item.album.empty() && w > 640) sub += L"  ·  " + wide(item.album);
    canvas.text(sub, {tx, box.cy() + 1, tw, 19}, 12.5f, theme.sub, 500);
    y = box.b() + (material ? 3.f : 1.f);
}

void App::spotifyRenderItemGrid(float x, float& y, float w, const std::vector<::yada::spotify::SpotifyItem>& list,
                                bool material, Color brand, bool compact) {
    if (list.empty()) return;
    const int cols = std::clamp(int(w / (compact ? 156.f : 178.f)), 2, 6);
    const float gap = material ? 3.f : 16.f;
    const float pad = material ? 8.f : 0.f;
    const float cardW = (w - float(cols - 1) * gap) / float(cols);
    const float artSz = std::max(48.f, cardW - 2.f * pad);
    const float cardH = artSz + 50.f + 2.f * pad;
    const int count = int(list.size());
    for (int i = 0; i < count; ++i) {
        const int rIdx = i / cols, cIdx = i % cols;
        Rect card{x + float(cIdx) * (cardW + gap), y + float(rIdx) * (cardH + gap), cardW, cardH};
        if (screen(card).b() < scroller.y || screen(card).y > scroller.b()) continue;
        const auto& item = list[size_t(i)];
        int slot = previewScope ? -1 : spotify.remember(item);
        bool isTrack = (item.kind == ::yada::spotify::SpotifyKind::Track);
        Action cmd = isTrack
            ? Action{A::Spotify, Id(spotifyui::Op::PlayTrack), slot}
            : Action{A::Spotify, Id(spotifyui::Op::OpenDetail), slot};
        auto& n = node(cmd, card, wide(item.title));
        float h = n.hover.unit(), p = n.press.unit();
        if (material) {
            auto corners = groups::gridCell(rIdx, cIdx, count, cols, 24.f, 7.f + 2 * h - 2 * p);
            groupTile(card, corners, mix(theme.low.alpha(.64f), theme.tint, n.color.unit()), n, theme.ink);
        } else {
            state(n, card, 10.f, theme.ink, false);
        }
        Rect art{card.x + pad, card.y + pad, artSz, artSz};
        art = art.inset(2.f * p);
        bool isArtist = (item.kind == ::yada::spotify::SpotifyKind::Artist);
        float rad = isArtist ? artSz * .5f : (material ? 16.f + 6.f * h : 8.f);
        if (item.kind == ::yada::spotify::SpotifyKind::LikedSongs) {
            canvas.gradient(art, rad, theme.accent, theme.alt, true);
            canvas.icon(ic::favorite, art, artSz * .44f, theme.onAccent, true);
        } else {
            spotifyCover(wide(item.imageUrl), art, rad, isArtist);
        }
        if (h > .02f && isTrack) {
            Rect play{art.r() - 40, art.b() - 40, 34, 34};
            if (material) canvas.form(play, brand.alpha(h), shape::Form::Cookie, h, -14 + 30 * h);
            else canvas.circle(play.cx(), play.cy(), 17, brand.alpha(h));
            canvas.icon(ic::play_arrow, play, 19, theme.onAccent.alpha(h), true);
        }
        titleLine(n, wide(item.title), {card.x + pad + 1, art.b() + 6, artSz - 2, 21}, material ? 14.5f : 14.f, theme.ink, material ? 670 : 570, canvas.typography.song);
        View subText = wide(!item.subtitle.empty() ? item.subtitle : std::string(::yada::spotify::spotifyKindLabel(item.kind)));
        canvas.text(subText, {card.x + pad + 1, art.b() + 26, artSz - 2, 18}, 12.5f, theme.sub, 480);
    }
    const int rows = (count + cols - 1) / cols;
    y += float(rows) * (cardH + gap) + 12.f;
}

void App::spotifyRenderShelf(float x, float& y, float w, const ::yada::spotify::SpotifyShelf& shelf, bool material, Color brand) {
    if (shelf.items.empty()) return;
    const float headH = material ? 36.f : 32.f;
    const float titleSize = material ? (w < 570 ? 19.f : 21.f) : 19.f;
    Rect badge{x, y + (headH - 18.f) * .5f, 18.f, 18.f};
    spotifyui::drawMiniSpotifyBadge(canvas, badge, theme.accent.alpha(dark ? .22f : .14f), theme.accent);
    canvas.text(wide(shelf.title), {x + 25.f, y, std::max(80.f, w - 32.f), headH}, titleSize, theme.ink, material ? 730 : 710, Left, 0, false, material ? -.38f : 0.f);
    y += headH + (material ? 6.f : 5.f);
    if (shelf.isShorts) {
        const int cols = w < 560 ? 2 : 3;
        const float gap = material ? 3.f : 10.f;
        const float tw = (w - float(cols - 1) * gap) / float(cols);
        const float tileH = material ? 56.f : 54.f;
        const int limit = std::min<int>(int(shelf.items.size()), 6);
        for (int i = 0; i < limit; ++i) {
            const int r = i / cols, c = i % cols;
            Rect tile{x + float(c) * (tw + gap), y + float(r) * (tileH + gap), tw, tileH};
            if (screen(tile).b() < scroller.y || screen(tile).y > scroller.b()) continue;
            const auto& item = shelf.items[size_t(i)];
            int slot = previewScope ? -1 : spotify.remember(item);
            Action cmd = item.kind == ::yada::spotify::SpotifyKind::Track
                ? Action{A::Spotify, Id(spotifyui::Op::PlayTrack), slot}
                : Action{A::Spotify, Id(spotifyui::Op::OpenDetail), slot};
            auto& n = node(cmd, tile, wide(item.title));
            if (material) {
                auto corners = groups::gridCell(r, c, limit, cols, 18.f, 6.f + 2 * n.hover.unit() - n.press.unit());
                groupTile(tile, corners, mix(theme.low.alpha(.80f), theme.tint, n.color.unit()), n, theme.ink);
            } else {
                canvas.box(tile, 8.f, mix(theme.low, theme.tint, n.color.unit()));
                state(n, tile, 8.f, theme.ink);
            }
            spotifyCover(wide(item.imageUrl), {tile.x, tile.y, tileH, tileH}, material ? 12.f : 8.f, item.kind == ::yada::spotify::SpotifyKind::Artist);
            titleLine(n, wide(item.title), {tile.x + tileH + 10.f, tile.y + 8, tile.w - tileH - 18.f, tileH - 16.f}, 13.5f, theme.ink, material ? 660 : 580);
        }
        y += float((limit + cols - 1) / cols) * (tileH + gap) + 14.f;
        return;
    }
    const int maxItems = w >= 860 ? 6 : (w >= 640 ? 5 : 4);
    std::vector<::yada::spotify::SpotifyItem> rowItems = shelf.items;
    if (int(rowItems.size()) > maxItems) rowItems.resize(size_t(maxItems));
    spotifyRenderItemGrid(x, y, w, rowItems, material, brand, true);
}

void App::spotifyRenderDetail(float x, float& y, float w, bool material, Color brand, Color onBrand) {
    if (spotify.detailStack.empty()) {
        spotify.tab = spotify.prevTab;
        return;
    }
    auto& d = spotify.detailStack.back();
    button({A::Spotify, Id(spotifyui::Op::BackDetail)}, {x, y, 36, 36}, ic::arrow_back, L"Back", theme.high, theme.ink, 19);
    button({A::Spotify, Id(spotifyui::Op::RefreshTab)}, {x + w - 76, y, 34, 34}, ic::refresh, L"Refresh", theme.low, theme.ink, 18);
    button({A::Spotify, Id(spotifyui::Op::OpenExternal), -1}, {x + w - 36, y, 34, 34}, ic::open_in_new, L"Open in Spotify", theme.low, theme.ink, 17);
    y += 46;

    yt::Entry src;
    src.id = L"sp:" + wide(d.uri);
    src.title = wide(d.title.empty() ? "Spotify" : d.title);
    src.image = wide(d.imageUrl);
    src.kind = d.kind == spotifyui::DetailKind::Playlist ? yt::Kind::Playlist :
               d.kind == spotifyui::DetailKind::Album ? yt::Kind::Album :
               d.kind == spotifyui::DetailKind::Artist ? yt::Kind::Channel : yt::Kind::Category;
    Str subtitle;
    if (d.kind == spotifyui::DetailKind::Playlist) {
        subtitle = wide(d.playlist.owner);
        if (d.playlist.totalCount) subtitle += (subtitle.empty() ? L"" : L"  ·  ") + std::format(L"{} songs", d.playlist.totalCount);
    } else if (d.kind == spotifyui::DetailKind::Album) {
        subtitle = wide(d.album.artist);
        if (d.album.year) subtitle += (subtitle.empty() ? L"" : L"  ·  ") + std::to_wstring(d.album.year);
        if (d.album.totalTracks) subtitle += std::format(L"  ·  {} songs", d.album.totalTracks);
    } else if (d.kind == spotifyui::DetailKind::Artist) {
        if (d.artist.monthlyListeners) subtitle = spotifyui::fmtCount(d.artist.monthlyListeners) + L" monthly listeners";
        else if (d.artist.followers) subtitle = spotifyui::fmtCount(d.artist.followers) + L" followers";
    }
    auto res = std::make_shared<yt::Result>();
    res->title = src.title;
    res->subtitle = subtitle;
    res->image = src.image;
    if (d.kind == spotifyui::DetailKind::Playlist) {
        for (const auto& it : d.playlist.items) res->rows.push_back(spotifyui::toYtEntry(it));
    } else if (d.kind == spotifyui::DetailKind::Album) {
        for (const auto& it : d.album.tracks) res->rows.push_back(spotifyui::toYtEntry(it));
    } else if (d.kind == spotifyui::DetailKind::Artist) {
        if (!d.artist.topTracks.empty()) {
            size_t first = res->rows.size();
            for (const auto& it : d.artist.topTracks) res->rows.push_back(spotifyui::toYtEntry(it));
            res->shelves.push_back({L"Popular", first, res->rows.size() - first, {}, true});
        }
        if (!d.artist.albums.empty()) {
            size_t first = res->rows.size();
            for (const auto& it : d.artist.albums) res->rows.push_back(spotifyui::toYtEntry(it));
            res->shelves.push_back({L"Albums", first, res->rows.size() - first});
        }
        if (!d.artist.singles.empty()) {
            size_t first = res->rows.size();
            for (const auto& it : d.artist.singles) res->rows.push_back(spotifyui::toYtEntry(it));
            res->shelves.push_back({L"Singles & EPs", first, res->rows.size() - first});
        }
        if (!d.artist.relatedArtists.empty()) {
            size_t first = res->rows.size();
            for (const auto& it : d.artist.relatedArtists) res->rows.push_back(spotifyui::toYtEntry(it));
            res->shelves.push_back({L"Fans also like", first, res->rows.size() - first});
        }
    } else if (d.kind == spotifyui::DetailKind::Browse) {
        for (const auto& s : d.browseShelves) {
            if (s.items.empty()) continue;
            size_t first = res->rows.size();
            for (const auto& it : s.items) res->rows.push_back(spotifyui::toYtEntry(it));
            res->shelves.push_back({wide(s.title), first, res->rows.size() - first});
        }
    }
    spotifyui::NativeCatalogScope guard(dest.music, spotifyui::makeSpotifyPage(yt::Page::Details, res, yt::Filter::All, src));
    if (d.kind != spotifyui::DetailKind::Browse) {
        y = detailHero(x, y, w, src.title, subtitle, src.image);
        if (!d.loading && d.error.empty()) {
            connected({x, y, 224, 41}, {
                {{A::Spotify, Id(spotifyui::Op::PlayAll), 0}, ic::play_arrow, L"Play", false, Tone::Filled, true},
                {{A::Spotify, Id(spotifyui::Op::OpenExternal), -1}, ic::open_in_new, L"Open", false, Tone::Accent, true}
            });
            y += 52;
        }
    }
    if (d.loading) { providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify…"); return; }
    if (!d.error.empty()) { canvas.text(wide(d.error), {x, y, w, 44}, 13.5f, theme.red, 560, Left, 0, true); y += 52; return; }
    if (d.kind == spotifyui::DetailKind::Playlist || d.kind == spotifyui::DetailKind::Album) {
        const auto& srcList = d.kind == spotifyui::DetailKind::Playlist ? d.playlist.items : d.album.tracks;
        for (size_t i = 0; i < srcList.size(); ++i)
            spotifyRenderItemRow(x, y, w, srcList[i], int(i), int(srcList.size()), material, brand, int(i) + 1);
    } else if (d.kind == spotifyui::DetailKind::Artist || d.kind == spotifyui::DetailKind::Browse) {
        for (size_t si = 0; si < res->shelves.size(); ++si) {
            y = material ? homeSection(x, y, w, si) : shelf(x, y, w, res->shelves[si].title, int(si));
        }
    }
    (void)onBrand;
}

void App::spotifyAccountCard(float x, float& y, float w) {
    if (!spotifyActive()) return;
    auto auth = spotifyui::queryAuth(spotify.client);
    const bool material = !canvas.bigSur;
    const float h = material ? 124.f : 112.f;
    Rect card{x, y + 6, w, h};
    if (material) {
        canvas.gradient(card, 28.f, theme.tint, mix(theme.tint, theme.alt, .50f));
        canvas.mask(card, 28.f);
        const float d = 60.f;
        Rect av{card.x + 18, card.cy() - d * .5f, d, d};
        canvas.form(av.inset(-10), theme.alt.alpha(.38f), shape::Form::Clover, 1.f, -15.f);
        if (auth.signedIn && !auth.avatarUrl.empty()) spotifyCover(wide(auth.avatarUrl), av, d * .5f, true);
        else {
            canvas.form(av, theme.accent, shape::Form::Cookie, 1.f, 10.f);
            canvas.icon(plugins::views::spotifySymbol, av, d * .58f, theme.onAccent, true);
        }
        float tx = av.r() + 18, tw = std::max(100.f, card.r() - tx - 18);
        canvas.text(L"Spotify", {tx, card.y + 18.f, tw - 116, 28}, 22.f, theme.onTint, 740);
        View badge = auth.signedIn ? (auth.hasProfile ? L"Connected" : L"Signed in") : L"Not connected";
        float bw = canvas.text(badge, {0, 0, 200, 20}, 11.5f, {}, 650) + 18;
        Rect pillRect{card.r() - bw - 18, card.y + 21.f, bw, 22};
        canvas.box(pillRect, 11, theme.surface.alpha(.75f));
        canvas.text(badge, pillRect, 11.5f, auth.signedIn ? theme.accent : theme.sub, 660, Mid);
        View sub = auth.signedIn
            ? wide(auth.displayName + (!auth.product.empty() ? "  ·  " + auth.product : ""))
            : L"Device Flow login · DPAPI encrypted";
        canvas.text(sub, {tx, card.y + 47.f, tw, 20}, 13.5f, theme.onTint.alpha(.84f), 510);
        Rect btn{tx, card.b() - 48.f, std::min(tw, 174.f), 36.f};
        pill({A::Spotify, Id(spotifyui::Op::OpenHub), int(auth.signedIn ? spotifyui::HubTab::Settings : spotifyui::HubTab::Account)},
             btn, auth.signedIn ? ic::settings : ic::login,
             auth.signedIn ? L"Spotify settings" : L"Sign in", theme.accent, theme.onAccent, true, 13.5f);
        if (auth.signedIn && tw > btn.w + 130) {
            pill({A::Spotify, Id(spotifyui::Op::OpenHub), int(spotifyui::HubTab::Account)},
                 {btn.r() + 8, btn.y, 120, btn.h}, ic::person, L"Account", theme.surface.alpha(.85f), theme.onTint, false, 13.f);
        }
        canvas.unmask();
    } else {
        canvas.box(card, sur::tileRadius(card), theme.low);
        const float d = 56.f;
        Rect av{card.x + 16, card.cy() - d * .5f, d, d};
        if (auth.signedIn && !auth.avatarUrl.empty()) spotifyCover(wide(auth.avatarUrl), av, d * .5f, true);
        else spotifyui::drawMiniSpotifyBadge(canvas, av, theme.accent, theme.onAccent);
        float tx = av.r() + 16, tw = std::max(100.f, card.r() - tx - 16);
        canvas.text(L"Spotify", {tx, card.y + 12.f, tw - 110, 26}, 20.f, theme.ink, 700);
        View badge = auth.signedIn ? (auth.hasProfile ? L"Connected" : L"Signed in") : L"Not connected";
        float bw = canvas.text(badge, {0, 0, 200, 20}, 11.5f, {}, 640) + 18;
        Rect pillRect{card.r() - bw - 16, card.y + 15.f, bw, 22};
        canvas.box(pillRect, 11, (auth.signedIn ? theme.accent : theme.sub).alpha(dark ? .18f : .12f));
        canvas.text(badge, pillRect, 11.5f, auth.signedIn ? theme.accent : theme.sub, 640, Mid);
        View sub = auth.signedIn
            ? wide(auth.displayName + (!auth.product.empty() ? "  ·  " + auth.product : ""))
            : L"Device Flow login · DPAPI encrypted";
        canvas.text(sub, {tx, card.y + 39.f, tw, 20}, 13.f, theme.sub, 500);
        Rect btn{tx, card.b() - 44.f, std::min(tw, 166.f), 32.f};
        auto& primary = node({A::Spotify, Id(spotifyui::Op::OpenHub), int(auth.signedIn ? spotifyui::HubTab::Settings : spotifyui::HubTab::Account)},
                             btn, auth.signedIn ? L"Spotify settings" : L"Sign in to Spotify");
        sur::button(canvas, btn, theme.accent, theme.onAccent, primary.press.unit(), primary.hover.unit(), true);
        state(primary, btn, sur::controlRadius(btn), theme.onAccent, false);
        canvas.text(auth.signedIn ? L"Spotify settings" : L"Sign in", btn, 13.5f, theme.onAccent, 590, Mid);
        if (auth.signedIn && tw > btn.w + 114) {
            pill({A::Spotify, Id(spotifyui::Op::OpenHub), int(spotifyui::HubTab::Account)},
                 {btn.r() + 8, btn.y, 102, 32}, 0, L"Account", theme.high, theme.ink, false, 13.5f);
        }
    }
    y = card.b() + 12;
}

void App::spotifyInlineHome(float x, float& y, float w) {
    const bool material = !canvas.bigSur;
    if (!spotifySignedIn()) {
        spotifyRenderAuthPrompt(x, y, w, L"Sign in to load Spotify recommendations.", material, theme.accent, theme.onAccent);
        return;
    }
    if (!spotify.homeLoaded && !spotify.homeBusy) spotifyFetchHome();
    if (spotify.homeBusy) {
        providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify picks…");
        if (spotify.home.shelves.empty()) return;
    }
    if (!spotify.homeError.empty() && spotify.home.shelves.empty()) {
        canvas.text(wide(spotify.homeError), {x, y, w, 44}, 13.5f, theme.red, 560, Left, 0, true); y += 50;
        pill({A::Spotify, Id(spotifyui::Op::RefreshTab)}, {x, y, 126, 36}, ic::refresh, L"Try again", theme.tint, theme.onTint, false, 13);
        y += 48; return;
    }
    std::vector<size_t> order;
    auto res = spotifyui::mergeHomeResult(nullptr, spotify.home, order);
    spotifyui::NativeCatalogScope guard(dest.music, spotifyui::makeSpotifyPage(yt::Page::Discover, res));
    for (size_t si : order) {
        if (si >= res->shelves.size()) continue;
        y = material ? homeSection(x, y, w, si) : shelf(x, y, w, res->shelves[si].title, int(si));
    }
}

void App::spotifyInlineSearch(float x, float& y, float w) {
    const bool material = !canvas.bigSur;
    if (!spotifySignedIn()) {
        spotifyRenderAuthPrompt(x, y, w, L"Sign in to search Spotify tracks, albums, artists, and playlists.", material, theme.accent, theme.onAccent);
        return;
    }
    constexpr View labels[] = {L"All", L"Tracks", L"Albums", L"Artists", L"Playlists"};
    std::array<Part, 5> parts{};
    for (int i = 0; i < 5; ++i)
        parts[size_t(i)] = {{A::Spotify, Id(spotifyui::Op::SetSearchTab), i}, 0, labels[i], int(spotify.searchTab) == i, Tone::Surface, true};
    connected({x, y, std::min(w, 480.f), 36}, parts, false, w < 440 ? 12.f : 13.f);
    y += 46;
    if (dest.music && !dest.music->query.text.empty()) {
        auto qUtf = utf8(dest.music->query.text);
        if (!spotify.searchBusy && (!spotify.searchLoaded || spotify.lastSearchQuery != qUtf || spotify.search.tab != spotify.searchTab))
            spotifyFetchSearch(qUtf);
    } else {
        canvas.text(L"Type a query above to search Spotify.", {x, y, w, 36}, 14, theme.sub, 520);
        y += 42; return;
    }
    if (spotify.searchBusy) {
        providerNotice.wait(catalog::Source::Spotify,L"Searching Spotify…");
        if (spotify.search.topResults.empty() && spotify.search.tracks.empty() && spotify.search.albums.empty() &&
            spotify.search.artists.empty() && spotify.search.playlists.empty()) return;
    }
    if (!spotify.searchError.empty()) {
        canvas.text(wide(spotify.searchError), {x, y, w - 110, 44}, 13.5f, theme.red, 560, Left, 0, true);
        pill({A::Spotify, Id(spotifyui::Op::RefreshTab)}, {x + w - 98, y + 4, 98, 34}, ic::refresh, L"Retry", theme.tint, theme.onTint, false, 13);
        y += 52; return;
    }
    const auto& sr = spotify.search;
    auto res = std::make_shared<yt::Result>();
    yt::Filter f = yt::Filter::All;
    std::unordered_set<std::string> seenUri;
    auto addSp = [&](const ::yada::spotify::SpotifyItem& it) {
        if (it.title.empty()) return;
        if (!it.uri.empty() && !seenUri.insert(it.uri).second) return;
        res->rows.push_back(spotifyui::toYtEntry(it));
    };
    if (spotify.searchTab == ::yada::spotify::SearchTab::Tracks) f = yt::Filter::Songs;
    else if (spotify.searchTab == ::yada::spotify::SearchTab::Albums) f = yt::Filter::Albums;
    else if (spotify.searchTab == ::yada::spotify::SearchTab::Artists) f = yt::Filter::Artists;
    else if (spotify.searchTab == ::yada::spotify::SearchTab::Playlists) f = yt::Filter::Playlists;
    if (f == yt::Filter::All) {
        for (const auto& it : sr.topResults) addSp(it);
        for (const auto& it : sr.tracks) addSp(it);
        for (const auto& it : sr.albums) addSp(it);
        for (const auto& it : sr.artists) addSp(it);
        for (const auto& it : sr.playlists) addSp(it);
    } else if (f == yt::Filter::Songs) {
        for (const auto& it : sr.tracks) addSp(it);
        for (const auto& it : sr.topResults) if (it.kind == ::yada::spotify::SpotifyKind::Track) addSp(it);
    } else if (f == yt::Filter::Albums) {
        for (const auto& it : sr.albums) addSp(it);
        for (const auto& it : sr.topResults) if (it.kind == ::yada::spotify::SpotifyKind::Album) addSp(it);
    } else if (f == yt::Filter::Artists) {
        for (const auto& it : sr.artists) addSp(it);
        for (const auto& it : sr.topResults) if (it.kind == ::yada::spotify::SpotifyKind::Artist) addSp(it);
    } else {
        for (const auto& it : sr.playlists) addSp(it);
        for (const auto& it : sr.topResults) if (it.kind == ::yada::spotify::SpotifyKind::Playlist) addSp(it);
    }
    if (res->rows.empty()) {
        canvas.text(L"No music matches on Spotify. Try another search.", {x + 2, y, w, 48}, 15, theme.sub, 530, Left, 0, true);
        y += 54; return;
    }
    spotifyui::clearMergedSearch();
    spotifyui::NativeCatalogScope guard(dest.music, spotifyui::makeSpotifyPage(yt::Page::Search, res, f));
    y = searchResults(x, y, w);
}

void App::spotifyInlineLibrary(float x, float& y, float w) {
    const bool material = !canvas.bigSur;
    const int mode = std::exchange(spotifyui::gInlineDispatch, 0);
    if (mode == 1) {
        if (!spotifySignedIn()) {
            spotifyRenderAuthPrompt(x, y, w, L"Sign in to view your recently played Spotify tracks.", material, theme.accent, theme.onAccent);
            return;
        }
        spotifyui::ensureHistorySpotify(spotify.client,
            [this](std::function<void()> fn) { radioWorker.enqueueInteractive(std::move(fn), true); },
            [this](std::function<void()> fn) { post([this, fn = std::move(fn)]() mutable { if (!closing) { fn(); request(); } }); },
            operations.get_token(),
            false);
        pill({A::Spotify, Id(109)}, {x, y, 118, 34}, ic::refresh, L"Refresh", theme.low, theme.ink, false, 13);
        if (!spotifyui::gSpHistory.items.empty() && w > 280)
            canvas.text(std::format(L"{} tracks", spotifyui::gSpHistory.items.size()), {x + 128, y, w - 130, 34}, 13.f, theme.sub, 530, Right);
        y += 46;
        if (spotifyui::gSpHistory.busy) {
            providerNotice.wait(catalog::Source::Spotify,L"Loading recently played…");
            if (spotifyui::gSpHistory.items.empty()) return;
        }
        if (!spotifyui::gSpHistory.error.empty() && spotifyui::gSpHistory.items.empty()) {
            canvas.text(wide(spotifyui::gSpHistory.error), {x, y, w, 46}, 13.5f, theme.red, 560, Left, 0, true); y += 54; return;
        }
        if (spotifyui::gSpHistory.items.empty()) {
            canvas.text(L"No recently played tracks on Spotify yet.", {x, y, w, 40}, 14, theme.sub, 520); y += 44; return;
        }
        for (size_t i = 0; i < spotifyui::gSpHistory.items.size(); ++i)
            spotifyRenderItemRow(x, y, w, spotifyui::gSpHistory.items[i], int(i), int(spotifyui::gSpHistory.items.size()), material, theme.accent);
        return;
    }
    if (mode == 2) {
        if (!spotifySignedIn()) {
            spotifyRenderAuthPrompt(x, y, w, L"Sign in to inspect your Spotify listening stats and top content.", material, theme.accent, theme.onAccent);
            return;
        }
        if (!spotify.topLoaded && !spotify.topBusy) spotifyFetchTop();
        if (!spotify.likedLoaded && !spotify.likedBusy) spotifyFetchLiked();
        connected({x, y, std::min(w, 336.f), 36}, {
            {{A::Spotify, Id(spotifyui::Op::SetTimeRange), 0}, 0, L"4 weeks", spotify.timeRange == ::yada::spotify::TimeRange::ShortTerm, Tone::Surface, true},
            {{A::Spotify, Id(spotifyui::Op::SetTimeRange), 1}, 0, L"6 months", spotify.timeRange == ::yada::spotify::TimeRange::MediumTerm, Tone::Surface, true},
            {{A::Spotify, Id(spotifyui::Op::SetTimeRange), 2}, 0, L"All time", spotify.timeRange == ::yada::spotify::TimeRange::LongTerm, Tone::Surface, true}
        }, false, 13);
        y += 48;
        constexpr View names[] = {L"Top tracks", L"Top artists", L"Liked"};
        constexpr wchar_t icons[] = {ic::music_note, ic::artist, ic::favorite};
        unsigned long long vals[] = {spotify.top.tracks.size(), spotify.top.artists.size(), spotify.likedTotal};
        float gap = canvas.bigSur ? 10.f : 3.f;
        for (int i = 0; i < 3; ++i) {
            Rect r{x + (w + gap) * i / 3.f, y, (w - 2.f * gap) / 3.f, 98};
            auto ink = canvas.bigSur ? theme.ink : i == 0 ? theme.onTint : i == 1 ? theme.onAlt : theme.onAccent;
            auto fill = canvas.bigSur ? theme.low : i == 0 ? theme.tint : i == 1 ? theme.alt : theme.accent;
            groupCell(r, groups::ends(i, 3, 27, 7), fill, nullptr, ink, false);
            canvas.mask(r, canvas.bigSur ? sur::controlRadius(r) : 27.f);
            auto stamp = r.center(86, 86).move(r.w * .41f, 4);
            if (canvas.bigSur) {
                if (r.w > 132) canvas.icon(icons[i], {r.r() - 47, r.y + 9, 38, 38}, 21, theme.accent, true);
            } else {
                canvas.form(stamp, ink.alpha(.13f), i == 0 ? shape::Form::Cookie : i == 1 ? shape::Form::SoftSquare : shape::Form::Sunny, .9f, -12.f);
                canvas.icon(icons[i], stamp.move(-13, 0), 27, ink.alpha(.64f), true);
            }
            float left = r.x + std::min(22.f, r.w * .09f);
            canvas.text(std::to_wstring(vals[i]), {left, r.y + 12, r.w - 26, 44}, 31, ink, 740);
            canvas.text(names[i], {left, r.y + 55, r.w - 28, 27}, 15, ink, 610);
            canvas.unmask();
        }
        y += 115;
        canvas.text(L"Most played on Spotify", {x, y, w, 34}, 21, theme.ink, 710);
        y += 42;
        if (spotify.topBusy) {
            providerNotice.wait(catalog::Source::Spotify,L"Loading top tracks…");
            if (spotify.top.tracks.empty()) return;
        }
        if (!spotify.topError.empty() && spotify.top.tracks.empty()) {
            canvas.text(wide(spotify.topError), {x, y, w, 46}, 13.5f, theme.red, 560, Left, 0, true); y += 54; return;
        }
        for (size_t i = 0; i < spotify.top.tracks.size(); ++i)
            spotifyRenderItemRow(x, y, w, spotify.top.tracks[i], int(i), int(spotify.top.tracks.size()), material, theme.accent, int(i) + 1);
        return;
    }
    if (!spotifySignedIn()) {
        spotifyRenderAuthPrompt(x, y, w, L"Sign in to browse your saved Spotify playlists, albums, and followed artists.", material, theme.accent, theme.onAccent);
        return;
    }
    if (!spotify.libraryLoaded && !spotify.libraryBusy) spotifyFetchLibrary();
    connected({x, y, std::min(w, 360.f), 36}, {
        {{A::Spotify, Id(106), 0}, 0, L"All", spotifyui::gLibraryFilter == 0, Tone::Surface, true},
        {{A::Spotify, Id(106), 1}, 0, L"Playlists", spotifyui::gLibraryFilter == 1, Tone::Surface, true},
        {{A::Spotify, Id(106), 2}, 0, L"Albums", spotifyui::gLibraryFilter == 2, Tone::Surface, true},
        {{A::Spotify, Id(106), 3}, 0, L"Artists", spotifyui::gLibraryFilter == 3, Tone::Surface, true}
    }, false, w < 420 ? 12.f : 13.f);
    button({A::Spotify, Id(spotifyui::Op::RefreshTab)}, {x + w - 36, y, 36, 36}, ic::refresh, L"Refresh", theme.low, theme.ink, 18);
    y += 48;
    if (spotify.libraryBusy) {
        providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify library…");
        if (spotify.library.items.empty()) return;
    }
    if (!spotify.libraryError.empty() && spotify.library.items.empty()) { canvas.text(wide(spotify.libraryError), {x, y, w, 46}, 13.5f, theme.red, 560, Left, 0, true); y += 54; return; }
    std::vector<::yada::spotify::SpotifyItem> filtered;
    filtered.reserve(spotify.library.items.size());
    for (const auto& it : spotify.library.items) {
        if (spotifyui::gLibraryFilter == 1 && it.kind != ::yada::spotify::SpotifyKind::Playlist && it.kind != ::yada::spotify::SpotifyKind::LikedSongs) continue;
        if (spotifyui::gLibraryFilter == 2 && it.kind != ::yada::spotify::SpotifyKind::Album) continue;
        if (spotifyui::gLibraryFilter == 3 && it.kind != ::yada::spotify::SpotifyKind::Artist) continue;
        filtered.push_back(it);
    }
    auto res = spotifyui::itemsToResult(filtered, L"Library");
    if (res->rows.empty()) { canvas.text(L"No matching items in your Spotify library.", {x, y, w, 40}, 14, theme.sub, 520); y += 44; return; }
    if (w > 460) {
        canvas.text(std::format(L"{} items", filtered.size()), {x + 2, y - 4, w - 4, 22}, 12.5f, theme.sub, 520);
        y += 24;
    }
    spotifyui::NativeCatalogScope guard(dest.music, spotifyui::makeSpotifyPage(yt::Page::MyPlaylists, res));
    y = releaseGrid(x, y, w, 0, res->rows.size());
}

void App::spotifyInlineLiked(float x, float& y, float w) {
    const bool material = !canvas.bigSur;
    if (!spotifySignedIn()) {
        spotifyRenderAuthPrompt(x, y, w, L"Sign in to access your Spotify Liked Songs.", material, theme.accent, theme.onAccent);
        return;
    }
    if (!spotify.likedLoaded && !spotify.likedBusy) spotifyFetchLiked();
    connected({x, y, std::min(w, 304.f), 41}, {
        {{A::Spotify, Id(spotifyui::Op::PlayAll), 0}, ic::play_arrow, L"Play all", false, Tone::Filled, true},
        {{A::Spotify, Id(spotifyui::Op::OpenExternal), -12}, ic::open_in_new, L"Spotify", false, Tone::Surface, true},
        {{A::Spotify, Id(spotifyui::Op::RefreshTab)}, ic::refresh, L"Refresh", false, Tone::Accent, true}
    }, false, 13.f);
    if (spotify.likedTotal > 0 && w > 400)
        canvas.text(std::format(L"{} songs", spotify.likedTotal), {x + 314, y, w - 316, 41}, 13.5f, theme.sub, 550, Right);
    y += 54;
    if (spotify.likedBusy) {
        providerNotice.wait(catalog::Source::Spotify,L"Loading liked songs…");
        if (spotify.liked.empty()) return;
    }
    if (!spotify.likedError.empty() && spotify.liked.empty()) { canvas.text(wide(spotify.likedError), {x, y, w, 46}, 13.5f, theme.red, 560, Left, 0, true); y += 54; return; }
    auto res = spotifyui::itemsToResult(spotify.liked, L"Liked songs");
    spotifyui::NativeCatalogScope guard(dest.music, spotifyui::makeSpotifyPage(yt::Page::Likes, res));
    for (size_t i = 0; i < spotify.liked.size(); ++i)
        spotifyRenderItemRow(x, y, w, spotify.liked[i], int(i), int(spotify.liked.size()), material, theme.accent);
}

void App::spotifyInlinePlaylists(float x, float& y, float w) {
    const bool material = !canvas.bigSur;
    if (!spotifySignedIn()) {
        spotifyRenderAuthPrompt(x, y, w, L"Sign in to browse your Spotify playlists.", material, theme.accent, theme.onAccent);
        return;
    }
    if (!spotify.libraryLoaded && !spotify.libraryBusy) spotifyFetchLibrary();
    pill({A::Spotify, Id(spotifyui::Op::RefreshTab)}, {x, y, 118, 34}, ic::refresh, L"Refresh", theme.low, theme.ink, false, 13);
    std::vector<::yada::spotify::SpotifyItem> playlists;
    for (const auto& it : spotify.library.items)
        if (it.kind == ::yada::spotify::SpotifyKind::Playlist || it.kind == ::yada::spotify::SpotifyKind::LikedSongs)
            playlists.push_back(it);
    if (!playlists.empty() && w > 280)
        canvas.text(std::format(L"{} playlists", playlists.size()), {x + 128, y, w - 130, 34}, 13.f, theme.sub, 530, Right);
    y += 46;
    if (spotify.libraryBusy) {
        providerNotice.wait(catalog::Source::Spotify,L"Loading Spotify playlists…");
        if (playlists.empty()) return;
    }
    if (!spotify.libraryError.empty() && playlists.empty()) { canvas.text(wide(spotify.libraryError), {x, y, w, 46}, 13.5f, theme.red, 560, Left, 0, true); y += 54; return; }
    auto res = spotifyui::itemsToResult(playlists, L"Playlists");
    if (res->rows.empty()) { canvas.text(L"No playlists on Spotify yet.", {x, y, w, 40}, 14, theme.sub, 520); y += 44; return; }
    spotifyui::NativeCatalogScope guard(dest.music, spotifyui::makeSpotifyPage(yt::Page::MyPlaylists, res));
    y = releaseGrid(x, y, w, 0, res->rows.size());
}

void App::spotifyHubView(float x, float& y, float w, bool material, Color brand, Color onBrand) {
    // Plugin surface hosts Spotify-specific settings only. All music browsing lives natively
    // in Home, Explore (Charts / Releases / Moods), Radio, Library, Liked, Playlists and Search.
    using Op = spotifyui::Op;
    auto auth = spotifyui::queryAuth(spotify.client);
    if (!auth.signedIn) { spotifyRenderAuthPrompt(x, y, w, L"Sign in to sync Spotify-specific content, listening, and profile visibility settings.", material, brand, onBrand); return; }

        const bool inPrivate = auth.privateSessionSeconds.has_value() && *auth.privateSessionSeconds > 0;
        if (inPrivate) {
            Rect notice{x, y, w, 44};
            canvas.box(notice, material ? 18.f : sur::tileRadius(notice), theme.tint.alpha(.65f));
            canvas.icon(ic::visibility_off, {notice.x + 14, notice.y, 20, notice.h}, 18, theme.onTint);
            canvas.text(L"Private session active on Spotify. Social activity toggles are paused.",
                        {notice.x + 42, notice.y, notice.w - 54, notice.h}, 13.f, theme.onTint, 560);
            y = notice.b() + 14;
        }

        struct ToggleDef { ::yada::spotify::AccountSetting setting; View title; View desc; bool on; bool disabled; };
        auto drawSection = [&](View headingText, std::span<const ToggleDef> defs) {
            canvas.text(headingText, {x + 2, y, w - 4, 24}, material ? 13.5f : 12.f, material ? theme.accent : theme.sub, 660);
            y += 28;
            if (!material) {
                const float rowH = 60.f;
                Rect box{x, y, w, rowH * float(defs.size())};
                canvas.box(box, sur::tileRadius(box), theme.low);
                for (size_t i = 0; i < defs.size(); ++i) {
                    const auto& d = defs[i];
                    float ry = y + float(i) * rowH;
                    Color ink = d.disabled ? theme.sub : theme.ink;
                    canvas.text(d.title, {box.x + 16, ry + 10, box.w - 92, 22}, 14.f, ink, 620);
                    canvas.text(d.desc, {box.x + 16, ry + 32, box.w - 92, 18}, 12.f, theme.sub, 480);
                    Rect sw{box.r() - 62, ry + rowH * .5f - 14, 46, 28};
                    auto& n = node({A::Spotify, Id(Op::ToggleSetting), int(d.setting)}, sw, d.title, d.on);
                    n.disabled = spotify.settingBusy || d.disabled;
                    toggle(sw, n);
                    if (i + 1 < defs.size()) canvas.line(box.x + 16, ry + rowH, box.r() - 16, ry + rowH, 1, theme.ink.alpha(.08f));
                }
                y = box.b() + 16;
            } else {
                for (size_t i = 0; i < defs.size(); ++i) {
                    const auto& d = defs[i];
                    Rect row{x, y, w, 66};
                    auto outline = groups::ends(int(i), int(defs.size()), 22.f, 6.f);
                    groupCell(row, outline, theme.low);
                    Color ink = d.disabled ? theme.sub : theme.ink;
                    canvas.text(d.title, {row.x + 18, row.y + 11, row.w - 96, 22}, 15.f, ink, 650);
                    canvas.text(d.desc, {row.x + 18, row.y + 35, row.w - 96, 18}, 12.5f, theme.sub, 490);
                    Rect sw{row.r() - 64, row.cy() - 14, 46, 28};
                    auto& n = node({A::Spotify, Id(Op::ToggleSetting), int(d.setting)}, sw, d.title, d.on);
                    n.disabled = spotify.settingBusy || d.disabled;
                    toggle(sw, n);
                    y = row.b() + 3.f;
                }
                y += 14;
            }
        };

        // Sections modeled directly after Gravify's V2 Spotify account settings (product state).
        const ToggleDef contentDefs[] = {
            {::yada::spotify::AccountSetting::Explicit,
             auth.explicitLocked ? L"Explicit content locked by Family plan" : L"Allow explicit content",
             L"Play music and podcasts marked explicit on Spotify (may take a few minutes).",
             auth.allowExplicit, auth.explicitLocked}
        };
        const ToggleDef listeningDefs[] = {
            {::yada::spotify::AccountSetting::Autoplay,
             L"Autoplay",
             L"Keep playing similar songs when your Spotify queue ends.",
             auth.autoplay, false}
        };
        const ToggleDef activityDefs[] = {
            {::yada::spotify::AccountSetting::Activity,
             L"Share my listening activity",
             L"Show what you're listening to on Spotify.",
             auth.shareActivity && !inPrivate, inPrivate},
            {::yada::spotify::AccountSetting::Audience,
             L"Visible to all followers",
             L"Off restricts listening activity to people you choose.",
             auth.allFollowers.value_or(true) && auth.shareActivity && !inPrivate,
             inPrivate || !auth.shareActivity}
        };
        const ToggleDef profileDefs[] = {
            {::yada::spotify::AccountSetting::TopArtists,
             L"Recently played artists on profile",
             L"Show your top/recent artists on your public Spotify profile.",
             auth.topArtistsPublic && !inPrivate, inPrivate},
            {::yada::spotify::AccountSetting::NewPlaylists,
             L"Publish new playlists on profile",
             L"Automatically display newly created playlists on your profile.",
             auth.newPlaylistsPublic, false}
        };
        drawSection(L"Content Preferences", contentDefs);
        drawSection(L"Listening Controls", listeningDefs);
        drawSection(L"Listening Visibility", activityDefs);
        drawSection(L"Profile Visibility", profileDefs);

        if (!spotify.settingNote.empty()) {
            canvas.text(wide(spotify.settingNote), {x + 4, y - 4, w, 24}, 12.5f, brand, 610); y += 26;
        }
        if (!spotify.settingError.empty()) {
            canvas.text(wide(spotify.settingError), {x + 4, y - 4, w, 36}, 12.5f, theme.red, 560, Left, 0, true); y += 38;
        }

        canvas.text(L"Account & Backend", {x + 2, y, w - 4, 24}, material ? 13.5f : 12.f, material ? theme.accent : theme.sub, 660);
        y += 28;
        float bx = x;
        const float bh = material ? 40.f : 34.f;
        auto btn = [&](Action cmd, wchar_t glyph, View label, float bw, bool tonal) {
            if (bx + bw > x + w + .5f) { bx = x; y += bh + 8; }
            pill(cmd, {bx, y, bw, bh}, glyph, label,
                 tonal ? theme.tint : theme.low, tonal ? theme.onTint : theme.ink, false, 13.f);
            bx += bw + 8;
        };
        btn({A::Plugin, Id(plugins::Preferences), 0}, ic::tune, L"Client token & language", 216, true);
        btn({A::Spotify, Id(Op::OpenExternal), -10}, ic::open_in_new, L"Connected apps", 160, false);
        btn({A::Spotify, Id(Op::OpenExternal), -11}, ic::open_in_new, L"Account privacy", 164, false);
        y += bh + 14;

        Rect note{x, y, w, 54};
        canvas.box(note, material ? 18.f : sur::tileRadius(note), theme.ink.alpha(.055f));
        canvas.text(L"Playback note: Spotify tracks play by matching your local library or YouTube Music inside YadaMusic (no DRM bypass). Use \"Open in Spotify\" for native playback.",
                    {note.x + 14, note.y + 8, note.w - 28, 38}, 12, theme.sub, 500, Left, 0, true);
        y = note.b() + 12;
}

} // namespace pm
