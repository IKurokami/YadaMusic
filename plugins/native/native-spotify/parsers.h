// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "error.h"
#include "models.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <charconv>
#include <cctype>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace yada::spotify::parsers {

inline std::string stripHtmlTags(std::string_view input) {
    std::string out;
    out.reserve(input.size());
    bool inTag = false;
    for (char c : input) {
        if (c == '<') { inTag = true; continue; }
        if (c == '>') { inTag = false; continue; }
        if (!inTag) out.push_back(c);
    }
    // Decode minimal common entities.
    auto replaceAll = [&](std::string_view from, std::string_view to) {
        size_t pos = 0;
        while ((pos = out.find(from, pos)) != std::string::npos) {
            out.replace(pos, from.size(), to);
            pos += to.size();
        }
    };
    replaceAll("&amp;", "&");
    replaceAll("&quot;", "\"");
    replaceAll("&#x27;", "'");
    replaceAll("&#39;", "'");
    replaceAll("&lt;", "<");
    replaceAll("&gt;", ">");
    return out;
}

inline std::optional<uint32_t> parseHexColor(std::string_view hex) {
    if (!hex.empty() && hex.front() == '#') hex.remove_prefix(1);
    if (hex.size() != 6) return std::nullopt;
    uint32_t val = 0;
    auto r = std::from_chars(hex.data(), hex.data() + hex.size(), val, 16);
    if (r.ec != std::errc{} || r.ptr != hex.data() + hex.size()) return std::nullopt;
    return val & 0xFFFFFFu;
}

inline const nlohmann::json* ptr(const nlohmann::json& root, std::initializer_list<const char*> path) {
    const nlohmann::json* cur = &root;
    for (const char* k : path) {
        if (!cur->is_object()) return nullptr;
        auto it = cur->find(k);
        if (it == cur->end()) return nullptr;
        cur = &(*it);
    }
    return cur;
}

inline const nlohmann::json* ptrIdx(const nlohmann::json& root, const char* key, size_t idx) {
    if (!root.is_object()) return nullptr;
    auto it = root.find(key);
    if (it == root.end() || !it->is_array() || idx >= it->size()) return nullptr;
    return &(*it)[idx];
}

inline std::string strAt(const nlohmann::json& j, const char* key) {
    if (!j.is_object()) return {};
    auto it = j.find(key);
    return (it != j.end() && it->is_string()) ? it->get<std::string>() : std::string{};
}

inline uint64_t u64Loose(const nlohmann::json* j) {
    if (!j) return 0;
    if (j->is_number_unsigned()) return j->get<uint64_t>();
    if (j->is_number_integer()) {
        auto v = j->get<int64_t>();
        return v > 0 ? static_cast<uint64_t>(v) : 0;
    }
    if (j->is_string()) {
        auto s = j->get<std::string>();
        uint64_t v = 0;
        auto r = std::from_chars(s.data(), s.data() + s.size(), v);
        if (r.ec == std::errc{}) return v;
    }
    return 0;
}

inline std::string pickImage(const nlohmann::json* v) {
    if (!v) return {};
    const nlohmann::json* arr = nullptr;
    if (v->is_array()) arr = v;
    else if (auto p = ptr(*v, {"sources"}); p && p->is_array()) arr = p;
    else if (auto p2 = ptr(*v, {"data", "sources"}); p2 && p2->is_array()) arr = p2;
    else if (auto p3 = ptr(*v, {"image", "data", "sources"}); p3 && p3->is_array()) arr = p3;
    else if (auto p4 = ptr(*v, {"image", "sources"}); p4 && p4->is_array()) arr = p4;
    else if (auto p5 = ptr(*v, {"items"}); p5 && p5->is_array() && !p5->empty()) {
        if (auto p6 = ptr((*p5)[0], {"sources"}); p6 && p6->is_array()) arr = p6;
    }
    if (!arr) return {};
    std::string best;
    int bestScore = -1;
    for (const auto& it : *arr) {
        if (!it.is_object()) continue;
        std::string url = strAt(it, "url");
        if (!isSafeSpotifyArtworkUrl(url)) continue;
        int w = static_cast<int>(u64Loose(it.contains("width") ? &it["width"] : (it.contains("maxWidth") ? &it["maxWidth"] : nullptr)));
        // Prefer 300-640px crisp covers for UI cards without downloading huge 2000px images unnecessarily.
        int score = (w >= 300 && w <= 640) ? (10000 + w) : (w > 640 ? (5000 - std::min(w, 4000)) : w);
        if (score >= bestScore) {
            bestScore = score;
            best = std::move(url);
        }
    }
    return best;
}

inline std::optional<uint32_t> findColor(const nlohmann::json* v) {
    if (!v || !v->is_object()) return std::nullopt;
    for (const char* setKey : {"extractedColors", "extractedColorSet"}) {
        if (auto s = ptr(*v, {setKey})) {
            for (const char* cKey : {"colorRaw", "colorDark", "colorLight"}) {
                if (auto hex = ptr(*s, {cKey, "hex"}); hex && hex->is_string()) {
                    if (auto c = parseHexColor(hex->get<std::string>())) return c;
                }
            }
        }
    }
    if (auto hex = ptr(*v, {"hex"}); hex && hex->is_string()) {
        if (auto c = parseHexColor(hex->get<std::string>())) return c;
    }
    for (const char* childKey : {"coverArt", "images", "avatar", "avatarImage", "visuals"}) {
        if (auto child = ptr(*v, {childKey})) {
            if (auto c = findColor(child)) return c;
        }
    }
    if (auto first = ptrIdx(*v, "items", 0)) {
        if (auto c = findColor(first)) return c;
    }
    return std::nullopt;
}

inline std::string joinArtists(const nlohmann::json& v) {
    std::string out;
    auto addArr = [&](const nlohmann::json* arr) {
        if (!arr || !arr->is_array()) return;
        for (const auto& item : *arr) {
            if (!item.is_object()) continue;
            const auto& d = (item.contains("data") && item["data"].is_object()) ? item["data"] : item;
            std::string name;
            if (auto pn = ptr(d, {"profile", "name"}); pn && pn->is_string()) name = pn->get<std::string>();
            else name = strAt(d, "name");
            if (name.empty()) continue;
            if (!out.empty()) out += ", ";
            out += name;
        }
    };
    addArr(ptr(v, {"artists", "items"}));
    if (out.empty()) {
        addArr(ptr(v, {"firstArtist", "items"}));
        addArr(ptr(v, {"otherArtists", "items"}));
    }
    if (out.empty() && v.contains("artists") && v["artists"].is_array()) {
        addArr(&v["artists"]);
    }
    return out;
}

inline bool isExplicit(const nlohmann::json& v) {
    if (auto label = ptr(v, {"contentRating", "label"}); label && label->is_string() && label->get<std::string>() == "EXPLICIT")
        return true;
    if (auto b = v.find("explicit"); b != v.end() && b->is_boolean() && b->get<bool>())
        return true;
    for (auto p : {ptr(v, {"contentRatingsV2", "labels"}), ptr(v, {"contentRatingV2", "labels"})}) {
        if (p && p->is_array()) {
            for (const auto& l : *p) {
                if (l.is_string() && l.get<std::string>() == "EXPLICIT") return true;
            }
        }
    }
    return false;
}

inline SpotifyItem parseTrack(const nlohmann::json& v, std::string_view fallbackUri = {}) {
    SpotifyItem item;
    item.kind = SpotifyKind::Track;
    item.uri = strAt(v, "uri");
    if (item.uri.empty()) item.uri = strAt(v, "_uri");
    if (item.uri.empty()) item.uri = std::string(fallbackUri);
    item.id = spotifyIdFromUri(item.uri);
    item.title = strAt(v, "name");
    item.artists = joinArtists(v);
    item.subtitle = item.artists;
    if (auto a = ptr(v, {"albumOfTrack"})) {
        item.album = strAt(*a, "name");
        item.albumUri = strAt(*a, "uri");
        item.imageUrl = pickImage(ptr(*a, {"coverArt"}));
        item.colorRgb = findColor(a);
    } else if (auto a2 = ptr(v, {"album"})) {
        item.album = strAt(*a2, "name");
        item.albumUri = strAt(*a2, "uri");
        if (auto imgs = ptr(*a2, {"images"})) item.imageUrl = pickImage(imgs);
    }
    if (item.imageUrl.empty()) item.imageUrl = pickImage(ptr(v, {"coverArt"}));
    if (item.imageUrl.empty()) item.imageUrl = pickImage(ptr(v, {"images"}));
    if (!item.colorRgb) item.colorRgb = findColor(&v);
    item.durationMs = u64Loose(ptr(v, {"duration", "totalMilliseconds"}));
    if (!item.durationMs) item.durationMs = u64Loose(ptr(v, {"trackDuration", "totalMilliseconds"}));
    if (!item.durationMs) item.durationMs = u64Loose(ptr(v, {"duration_ms"}));
    item.explicitContent = isExplicit(v);
    if (auto p = ptr(v, {"playability", "playable"}); p && p->is_boolean()) item.playable = p->get<bool>();
    else item.playable = !item.id.empty() && spotifyKindFromUri(item.uri) == SpotifyKind::Track;
    return item;
}

inline std::pair<const nlohmann::json*, const nlohmann::json*> unwrapEntity(const nlohmann::json& wrapper) {
    const nlohmann::json* w = ptr(wrapper, {"content"});
    if (!w) w = ptr(wrapper, {"item"});
    if (!w) w = &wrapper;
    const nlohmann::json* entity = w;
    if (auto d = ptr(*w, {"data"}); d && d->is_object() && d->contains("__typename")) entity = d;
    for (int i = 0; i < 2; ++i) {
        std::string tn = strAt(*entity, "__typename");
        if (tn.ends_with("ResponseWrapper")) {
            if (auto inner = ptr(*entity, {"data"}); inner && inner->is_object() && inner->contains("__typename")) {
                entity = inner;
                continue;
            }
        }
        break;
    }
    return {w, entity};
}

inline std::optional<SpotifyItem> parseEntityCard(const nlohmann::json& wrapper) {
    auto [outer, entityPtr] = unwrapEntity(wrapper);
    const auto& entity = *entityPtr;
    if (!entity.is_object()) return std::nullopt;
    std::string tn = strAt(entity, "__typename");
    if (tn == "NotFound" || tn == "RestrictedContent" || tn == "BrowseClientFeature" || tn == "GenericError")
        return std::nullopt;

    std::string uri = strAt(entity, "uri");
    if (uri.empty()) uri = strAt(*outer, "uri");
    if (uri.empty()) uri = strAt(*outer, "_uri");
    if (uri.empty()) uri = strAt(wrapper, "uri");
    if (uri.empty()) return std::nullopt;

    SpotifyKind kind = spotifyKindFromUri(uri);
    if (tn == "Track") kind = SpotifyKind::Track;
    else if (tn == "Album") kind = SpotifyKind::Album;
    else if (tn == "Artist") kind = SpotifyKind::Artist;
    else if (tn == "Playlist") kind = SpotifyKind::Playlist;
    else if (tn == "Show" || tn == "Podcast") kind = SpotifyKind::Show;
    else if (tn == "Episode") kind = SpotifyKind::Episode;
    else if (tn == "Genre") kind = SpotifyKind::Category;

    if (kind == SpotifyKind::Track) {
        auto tr = parseTrack(entity, uri);
        if (tr.title.empty()) return std::nullopt;
        return tr;
    }

    SpotifyItem card;
    card.uri = uri;
    card.id = spotifyIdFromUri(uri);
    card.kind = kind;
    card.colorRgb = findColor(&entity);

    if (kind == SpotifyKind::Album) {
        card.title = strAt(entity, "name");
        card.artists = joinArtists(entity);
        card.subtitle = card.artists.empty() ? "Album" : card.artists;
        card.imageUrl = pickImage(ptr(entity, {"coverArt"}));
        if (card.imageUrl.empty()) card.imageUrl = pickImage(ptr(entity, {"visualIdentity", "squareCoverImage"}));
        if (card.imageUrl.empty()) card.imageUrl = pickImage(ptr(entity, {"images"}));
        card.year = static_cast<uint32_t>(u64Loose(ptr(entity, {"date", "year"})));
    } else if (kind == SpotifyKind::Artist) {
        if (auto pn = ptr(entity, {"profile", "name"}); pn && pn->is_string()) card.title = pn->get<std::string>();
        else card.title = strAt(entity, "name");
        card.subtitle = "Artist";
        card.imageUrl = pickImage(ptr(entity, {"visuals", "avatarImage"}));
        if (card.imageUrl.empty()) card.imageUrl = pickImage(ptr(entity, {"visualIdentity", "squareCoverImage"}));
        if (card.imageUrl.empty()) card.imageUrl = pickImage(ptr(entity, {"images"}));
    } else if (kind == SpotifyKind::Playlist) {
        card.title = strAt(entity, "name");
        if (auto on = ptr(entity, {"ownerV2", "data", "name"}); on && on->is_string()) card.owner = on->get<std::string>();
        else if (auto on2 = ptr(entity, {"owner", "display_name"}); on2 && on2->is_string()) card.owner = on2->get<std::string>();
        card.subtitle = card.owner.empty() ? "Playlist" : card.owner;
        card.description = stripHtmlTags(strAt(entity, "description"));
        card.imageUrl = pickImage(ptr(entity, {"images"}));
        if (card.imageUrl.empty()) card.imageUrl = pickImage(ptr(entity, {"visualIdentity", "squareCoverImage"}));
        card.trackCount = u64Loose(ptr(entity, {"tracks", "total"}));
    } else if (kind == SpotifyKind::Show || kind == SpotifyKind::Episode) {
        card.title = strAt(entity, "name");
        if (auto pub = ptr(entity, {"publisher", "name"}); pub && pub->is_string()) card.subtitle = pub->get<std::string>();
        else card.subtitle = std::string(spotifyKindLabel(kind));
        card.imageUrl = pickImage(ptr(entity, {"coverArt"}));
        card.durationMs = u64Loose(ptr(entity, {"duration", "totalMilliseconds"}));
    } else {
        return std::nullopt;
    }
    if (card.title.empty()) return std::nullopt;
    return card;
}

inline std::string chipLabel(const nlohmann::json& j) {
    for (auto p : {ptr(j, {"label", "transformedLabel"}), ptr(j, {"label", "translatedBaseText"})}) {
        if (p && p->is_string()) return p->get<std::string>();
    }
    return {};
}

inline bool parseHome(const nlohmann::json& v, SpotifyHome& out, ApiError& err) {
    const auto* home = ptr(v, {"data", "home"});
    if (!home) {
        err = ApiError::make(ErrorKind::Decode, "Spotify home response missing home object.");
        return false;
    }
    SpotifyHome res;
    if (auto g = ptr(*home, {"greeting", "transformedLabel"}); g && g->is_string()) res.greeting = g->get<std::string>();
    else if (auto g2 = ptr(*home, {"greeting", "translatedBaseText"}); g2 && g2->is_string()) res.greeting = g2->get<std::string>();

    if (auto chips = ptr(*home, {"homeChips"}); chips && chips->is_array()) {
        for (const auto& ch : *chips) {
            std::string id = strAt(ch, "id");
            std::string label = chipLabel(ch);
            if (!id.empty() && !label.empty()) res.chips.push_back({std::move(id), std::move(label)});
        }
    }
    auto sections = ptr(*home, {"sectionContainer", "sections", "items"});
    if (!sections || !sections->is_array()) {
        err = ApiError::make(ErrorKind::Decode, "Spotify home response missing sections.");
        return false;
    }
    for (const auto& sec : *sections) {
        if (!sec.is_object()) continue;
        SpotifyShelf shelf;
        shelf.uri = strAt(sec, "uri");
        if (auto t = ptr(sec, {"data", "title", "transformedLabel"}); t && t->is_string()) shelf.title = t->get<std::string>();
        else if (auto t2 = ptr(sec, {"data", "title", "translatedBaseText"}); t2 && t2->is_string()) shelf.title = t2->get<std::string>();
        if (auto st = ptr(sec, {"data", "subtitle", "transformedLabel"}); st && st->is_string()) shelf.subtitle = st->get<std::string>();
        shelf.isShorts = (strAt(sec.value("data", nlohmann::json::object()), "__typename") == "HomeShortsSectionData");
        if (auto items = ptr(sec, {"sectionItems", "items"}); items && items->is_array()) {
            for (const auto& raw : *items) {
                if (auto tn = ptr(raw, {"content", "data", "__typename"}); tn && tn->is_string() && tn->get<std::string>() == "List") {
                    if (auto nested = ptr(raw, {"content", "data", "items", "items"}); nested && nested->is_array()) {
                        for (const auto& li : *nested) {
                            if (auto ent = ptr(li, {"entity"})) {
                                if (auto c = parseEntityCard(*ent)) shelf.items.push_back(std::move(*c));
                            }
                        }
                    }
                } else if (auto c = parseEntityCard(raw)) {
                    shelf.items.push_back(std::move(*c));
                }
            }
        }
        if (!shelf.items.empty()) {
            if (shelf.title.empty()) shelf.title = shelf.isShorts ? "Jump back in" : "Made for you";
            res.shelves.push_back(std::move(shelf));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseBrowseCategories(const nlohmann::json& v, std::vector<SpotifyCategory>& out, ApiError& err) {
    auto sections = ptr(v, {"data", "browseStart", "sections", "items"});
    if (!sections || !sections->is_array()) {
        err = ApiError::make(ErrorKind::Decode, "Spotify browse categories missing sections.");
        return false;
    }
    std::vector<SpotifyCategory> res;
    for (const auto& sec : *sections) {
        if (auto tn = ptr(sec, {"data", "__typename"}); tn && tn->is_string() && tn->get<std::string>() != "BrowseGridSectionData")
            continue;
        auto items = ptr(sec, {"sectionItems", "items"});
        if (!items || !items->is_array()) continue;
        for (const auto& it : *items) {
            auto content = ptr(it, {"content", "data"});
            if (!content) continue;
            std::string uri;
            const nlohmann::json* card = nullptr;
            if (strAt(*content, "__typename") == "BrowseClientFeature") {
                uri = strAt(*content, "featureUri");
                card = content;
            } else {
                uri = strAt(it, "uri");
                if (uri.empty()) uri = strAt(*content, "uri");
                card = ptr(*content, {"data", "cardRepresentation"});
            }
            if (uri.empty() || !card) continue;
            auto title = ptr(*card, {"title", "transformedLabel"});
            if (!title || !title->is_string()) continue;
            SpotifyCategory cat;
            cat.uri = std::move(uri);
            cat.title = title->get<std::string>();
            if (auto hex = ptr(*card, {"backgroundColor", "hex"}); hex && hex->is_string())
                cat.colorRgb = parseHexColor(hex->get<std::string>());
            cat.imageUrl = pickImage(ptr(*card, {"artwork"}));
            res.push_back(std::move(cat));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseBrowsePage(const nlohmann::json& v, std::vector<SpotifyShelf>& out, std::string& pageTitle, ApiError& err) {
    const nlohmann::json* secArr = ptr(v, {"data", "browse", "sections", "items"});
    if (auto t = ptr(v, {"data", "browse", "header", "title", "transformedLabel"}); t && t->is_string())
        pageTitle = t->get<std::string>();
    std::vector<SpotifyShelf> res;
    auto parseSec = [&](const nlohmann::json& sec) {
        SpotifyShelf s;
        s.uri = strAt(sec, "uri");
        if (auto t = ptr(sec, {"data", "title", "transformedLabel"}); t && t->is_string()) s.title = t->get<std::string>();
        if (auto items = ptr(sec, {"sectionItems", "items"}); items && items->is_array()) {
            for (const auto& it : *items) {
                if (auto c = parseEntityCard(it)) s.items.push_back(std::move(*c));
            }
        }
        if (!s.items.empty()) res.push_back(std::move(s));
    };
    if (secArr && secArr->is_array()) {
        for (const auto& sec : *secArr) parseSec(sec);
    } else if (auto single = ptr(v, {"data", "browseSection"})) {
        if (auto t = ptr(*single, {"data", "title", "transformedLabel"}); t && t->is_string())
            pageTitle = t->get<std::string>();
        parseSec(*single);
    } else {
        err = ApiError::make(ErrorKind::Decode, "Spotify browse page missing sections.");
        return false;
    }
    out = std::move(res);
    return true;
}

inline SpotifySearchResults parseSearch(const nlohmann::json& v, std::string_view query, SearchTab tab) {
    SpotifySearchResults out;
    out.query = std::string(query);
    out.tab = tab;
    const auto* s = ptr(v, {"data", "searchV2"});
    if (!s) return out;
    auto pushUnique = [](std::vector<SpotifyItem>& dst, SpotifyItem item) {
        if (item.title.empty()) return;
        if (!item.uri.empty()) {
            for (const auto& existing : dst) if (existing.uri == item.uri) return;
        }
        dst.push_back(std::move(item));
    };
    auto parseCardArr = [&](const nlohmann::json* grp, std::vector<SpotifyItem>& dst) {
        auto items = grp ? ptr(*grp, {"items"}) : nullptr;
        if (!items || !items->is_array()) return;
        for (const auto& raw : *items) {
            if (auto c = parseEntityCard(raw)) pushUnique(dst, std::move(*c));
        }
    };
    for (auto topPath : {ptr(*s, {"topResultsV2", "itemsV2"}), ptr(*s, {"topResults", "itemsV2"})}) {
        if (!topPath || !topPath->is_array()) continue;
        for (const auto& entry : *topPath) {
            const auto* item = ptr(entry, {"item"});
            if (!item) item = &entry;
            if (strAt(*item, "__typename") == "SearchSectionEntity") {
                if (auto secItems = ptr(*item, {"data", "items"}); secItems && secItems->is_array()) {
                    for (const auto& sub : *secItems) {
                        if (auto c = parseEntityCard(sub)) pushUnique(out.topResults, std::move(*c));
                    }
                }
            } else if (auto c = parseEntityCard(entry)) {
                pushUnique(out.topResults, std::move(*c));
            }
        }
        break;
    }
    if (auto tracks = ptr(*s, {"tracksV2", "items"}); tracks && tracks->is_array()) {
        for (const auto& entry : *tracks) {
            const auto* wrap = ptr(entry, {"item"});
            const auto* item = wrap ? ptr(*wrap, {"data"}) : ptr(entry, {"data"});
            if (!item) item = wrap ? wrap : &entry;
            std::string fallbackUri = wrap ? strAt(*wrap, "_uri") : std::string{};
            auto tr = parseTrack(*item, fallbackUri);
            pushUnique(out.tracks, std::move(tr));
        }
    }
    parseCardArr(ptr(*s, {"albumsV2"}), out.albums);
    parseCardArr(ptr(*s, {"artists"}), out.artists);
    parseCardArr(ptr(*s, {"playlists"}), out.playlists);
    // searchTopResultsList populates topResultsV2 (including SearchSectionEntity) instead of the typed arrays.
    for (const auto& card : out.topResults) {
        switch (card.kind) {
        case SpotifyKind::Track: pushUnique(out.tracks, card); break;
        case SpotifyKind::Album: pushUnique(out.albums, card); break;
        case SpotifyKind::Artist: pushUnique(out.artists, card); break;
        case SpotifyKind::Playlist: pushUnique(out.playlists, card); break;
        default: break;
        }
    }
    return out;
}

inline bool parseLikedSongs(const nlohmann::json& v, std::vector<SpotifyItem>& out, uint64_t& total, ApiError& err) {
    const auto* page = ptr(v, {"data", "me", "library", "tracks"});
    if (!page) {
        err = ApiError::make(ErrorKind::Decode, "fetchLibraryTracks missing tracks page.");
        return false;
    }
    total = u64Loose(ptr(*page, {"totalCount"}));
    std::vector<SpotifyItem> res;
    if (auto items = ptr(*page, {"items"}); items && items->is_array()) {
        for (const auto& row : *items) {
            const auto* data = ptr(row, {"track", "data"});
            if (!data) data = ptr(row, {"track"});
            if (!data) continue;
            auto tr = parseTrack(*data, strAt(row.value("track", nlohmann::json::object()), "_uri"));
            if (!tr.title.empty()) res.push_back(std::move(tr));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseLibraryV3(const nlohmann::json& v, SpotifyLibraryPage& out, ApiError& err) {
    const auto* lib = ptr(v, {"data", "me", "libraryV3"});
    if (!lib) {
        err = ApiError::make(ErrorKind::Decode, "libraryV3 missing libraryV3 object.");
        return false;
    }
    SpotifyLibraryPage res;
    res.totalCount = u64Loose(ptr(*lib, {"totalCount"}));
    if (auto filters = ptr(*lib, {"availableFilters"}); filters && filters->is_array()) {
        for (const auto& f : *filters) {
            auto n = strAt(f, "name");
            if (!n.empty()) res.availableFilters.push_back(std::move(n));
        }
    }
    if (auto items = ptr(*lib, {"items"}); items && items->is_array()) {
        for (const auto& row : *items) {
            const auto* wrapper = ptr(row, {"item"});
            const auto* data = wrapper ? ptr(*wrapper, {"data"}) : nullptr;
            if (!data) continue;
            std::string tn = strAt(*data, "__typename");
            if (tn == "GenericError" || tn == "NotFound") continue;
            std::string uri = wrapper ? strAt(*wrapper, "_uri") : std::string{};
            if (uri.empty()) uri = strAt(*data, "uri");
            SpotifyItem entry;
            entry.uri = uri;
            entry.id = spotifyIdFromUri(uri);
            entry.pinned = row.value("pinned", false);
            if (tn == "PseudoPlaylist") {
                if (uri.find("episode") != std::string::npos) continue;
                entry.kind = SpotifyKind::LikedSongs;
                entry.title = strAt(*data, "name");
                if (entry.title.empty()) entry.title = "Liked Songs";
                entry.trackCount = u64Loose(ptr(*data, {"count"}));
                entry.subtitle = entry.trackCount > 0 ? std::to_string(entry.trackCount) + " songs" : "Collection";
                entry.imageUrl = pickImage(ptr(*data, {"image"}));
            } else if (tn == "Playlist") {
                entry.kind = SpotifyKind::Playlist;
                entry.title = strAt(*data, "name");
                if (auto on = ptr(*data, {"ownerV2", "data", "name"}); on && on->is_string()) entry.owner = on->get<std::string>();
                entry.subtitle = entry.owner.empty() ? "Playlist" : entry.owner;
                entry.imageUrl = pickImage(ptr(*data, {"images"}));
                entry.colorRgb = findColor(ptr(*data, {"images"}));
            } else if (tn == "Artist") {
                entry.kind = SpotifyKind::Artist;
                if (auto pn = ptr(*data, {"profile", "name"}); pn && pn->is_string()) entry.title = pn->get<std::string>();
                entry.subtitle = "Artist";
                entry.imageUrl = pickImage(ptr(*data, {"visuals", "avatarImage"}));
            } else if (tn == "Album") {
                entry.kind = SpotifyKind::Album;
                entry.title = strAt(*data, "name");
                entry.artists = joinArtists(*data);
                entry.subtitle = entry.artists.empty() ? "Album" : entry.artists;
                entry.imageUrl = pickImage(ptr(*data, {"coverArt"}));
                entry.year = static_cast<uint32_t>(u64Loose(ptr(*data, {"date", "year"})));
            } else {
                continue;
            }
            if (!entry.title.empty()) res.items.push_back(std::move(entry));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parsePlaylist(const nlohmann::json& v, std::string_view fallbackUri, SpotifyPlaylist& out, ApiError& err) {
    const auto* pl = ptr(v, {"data", "playlistV2"});
    if (!pl || strAt(*pl, "__typename") != "Playlist") {
        err = ApiError::make(ErrorKind::Decode, "fetchPlaylist returned no Playlist.");
        return false;
    }
    SpotifyPlaylist res;
    res.uri = strAt(*pl, "uri");
    if (res.uri.empty()) res.uri = std::string(fallbackUri);
    res.name = strAt(*pl, "name");
    res.description = stripHtmlTags(strAt(*pl, "description"));
    if (auto on = ptr(*pl, {"ownerV2", "data", "name"}); on && on->is_string()) res.owner = on->get<std::string>();
    res.imageUrl = pickImage(ptr(*pl, {"images"}));
    res.colorRgb = findColor(ptr(*pl, {"images"}));
    res.followers = u64Loose(ptr(*pl, {"followers"}));
    res.totalCount = u64Loose(ptr(*pl, {"content", "totalCount"}));
    if (auto items = ptr(*pl, {"content", "items"}); items && items->is_array()) {
        for (const auto& row : *items) {
            const auto* data = ptr(row, {"itemV2", "data"});
            if (!data) continue;
            if (strAt(*data, "__typename") != "Track") continue;
            auto tr = parseTrack(*data, strAt(row.value("itemV2", nlohmann::json::object()), "_uri"));
            if (!tr.title.empty()) res.items.push_back(std::move(tr));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseAlbum(const nlohmann::json& v, SpotifyAlbum& out, ApiError& err) {
    const auto* a = ptr(v, {"data", "albumUnion"});
    if (!a) {
        err = ApiError::make(ErrorKind::Decode, "getAlbum missing albumUnion.");
        return false;
    }
    SpotifyAlbum res;
    res.uri = strAt(*a, "uri");
    res.name = strAt(*a, "name");
    res.artist = joinArtists(*a);
    if (auto first = ptrIdx(*a, "artists", 0)) res.artistUri = strAt(*first, "uri");
    if (res.artistUri.empty()) {
        if (auto firstItem = ptr(*a, {"artists", "items"}); firstItem && firstItem->is_array() && !firstItem->empty())
            res.artistUri = strAt((*firstItem)[0], "uri");
    }
    res.releaseKind = strAt(*a, "type");
    res.label = strAt(*a, "label");
    res.year = static_cast<uint32_t>(u64Loose(ptr(*a, {"date", "year"})));
    res.imageUrl = pickImage(ptr(*a, {"coverArt"}));
    res.colorRgb = findColor(ptr(*a, {"coverArt"}));
    res.saved = a->value("saved", false);
    const auto* tracksNode = ptr(*a, {"tracksV2"});
    if (!tracksNode) tracksNode = ptr(*a, {"tracks"});
    if (tracksNode) {
        res.totalTracks = u64Loose(ptr(*tracksNode, {"totalCount"}));
        if (auto items = ptr(*tracksNode, {"items"}); items && items->is_array()) {
            for (const auto& row : *items) {
                const auto* t = ptr(row, {"track"});
                if (!t) t = &row;
                auto tr = parseTrack(*t);
                if (tr.album.empty()) tr.album = res.name;
                if (tr.albumUri.empty()) tr.albumUri = res.uri;
                if (tr.imageUrl.empty()) tr.imageUrl = res.imageUrl;
                if (tr.artists.empty()) { tr.artists = res.artist; tr.subtitle = res.artist; }
                if (!tr.title.empty()) res.tracks.push_back(std::move(tr));
            }
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseArtist(const nlohmann::json& v, SpotifyArtist& out, ApiError& err) {
    const auto* a = ptr(v, {"data", "artistUnion"});
    if (!a) {
        err = ApiError::make(ErrorKind::Decode, "queryArtistOverview missing artistUnion.");
        return false;
    }
    SpotifyArtist res;
    res.uri = strAt(*a, "uri");
    if (auto n = ptr(*a, {"profile", "name"}); n && n->is_string()) res.name = n->get<std::string>();
    res.verified = a->contains("profile") && (*a)["profile"].is_object() && (*a)["profile"].value("verified", false);
    if (auto bio = ptr(*a, {"profile", "biography", "text"}); bio && bio->is_string())
        res.bio = stripHtmlTags(bio->get<std::string>());
    res.monthlyListeners = u64Loose(ptr(*a, {"stats", "monthlyListeners"}));
    res.followers = u64Loose(ptr(*a, {"stats", "followers"}));
    res.imageUrl = pickImage(ptr(*a, {"visuals", "avatarImage"}));
    res.headerUrl = pickImage(ptr(*a, {"visuals", "headerImage"}));
    res.colorRgb = findColor(ptr(*a, {"visuals", "avatarImage"}));
    res.saved = a->value("saved", false);
    if (auto top = ptr(*a, {"discography", "topTracks", "items"}); top && top->is_array()) {
        for (const auto& it : *top) {
            const auto* t = ptr(it, {"track"});
            if (!t) t = &it;
            auto tr = parseTrack(*t);
            if (!tr.title.empty()) res.topTracks.push_back(std::move(tr));
        }
    }
    auto parseReleases = [&](const nlohmann::json* arr, std::vector<SpotifyItem>& dst) {
        if (!arr || !arr->is_array()) return;
        for (const auto& group : *arr) {
            const nlohmann::json* inner = ptr(group, {"releases", "items"});
            if (inner && inner->is_array()) {
                for (const auto& r : *inner) {
                    if (auto c = parseEntityCard(r)) dst.push_back(std::move(*c));
                }
            } else if (auto c = parseEntityCard(group)) {
                dst.push_back(std::move(*c));
            }
        }
    };
    parseReleases(ptr(*a, {"discography", "albums", "items"}), res.albums);
    parseReleases(ptr(*a, {"discography", "singles", "items"}), res.singles);
    if (auto rel = ptr(*a, {"relatedContent", "relatedArtists", "items"}); rel && rel->is_array()) {
        for (const auto& r : *rel) {
            if (auto c = parseEntityCard(r)) res.relatedArtists.push_back(std::move(*c));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseTopContent(const nlohmann::json& v, TimeRange range, SpotifyTopContent& out, ApiError& err) {
    const auto* profile = ptr(v, {"data", "me", "profile"});
    if (!profile) {
        err = ApiError::make(ErrorKind::Decode, "userTopContent missing profile.");
        return false;
    }
    SpotifyTopContent res;
    res.range = range;
    if (auto aItems = ptr(*profile, {"topArtists", "items"}); aItems && aItems->is_array()) {
        for (const auto& it : *aItems) {
            if (auto c = parseEntityCard(it)) res.artists.push_back(std::move(*c));
        }
    }
    if (auto tItems = ptr(*profile, {"topTracks", "items"}); tItems && tItems->is_array()) {
        for (const auto& it : *tItems) {
            const auto* data = ptr(it, {"data"});
            if (!data) data = &it;
            auto tr = parseTrack(*data);
            if (!tr.title.empty()) res.tracks.push_back(std::move(tr));
        }
    }
    out = std::move(res);
    return true;
}

inline bool parseWhatsNew(const nlohmann::json& v, std::vector<SpotifyNewsItem>& out, ApiError& err) {
    const auto* items = ptr(v, {"data", "whatsNewFeedItems", "items"});
    if (!items || !items->is_array()) {
        err = ApiError::make(ErrorKind::Decode, "queryWhatsNewFeed missing items.");
        return false;
    }
    std::vector<SpotifyNewsItem> res;
    for (const auto& row : *items) {
        const auto* data = ptr(row, {"content", "data"});
        if (!data) continue;
        std::string tn = strAt(*data, "__typename");
        SpotifyNewsItem item;
        item.id = strAt(row, "id");
        if (auto st = ptr(row, {"state", "state"}); st && st->is_string() && st->get<std::string>() == "NEW") item.unseen = true;
        if (tn == "Album") {
            item.kind = SpotifyKind::Album;
            item.uri = strAt(*data, "uri");
            item.title = strAt(*data, "name");
            item.subtitle = joinArtists(*data);
            item.albumType = strAt(*data, "albumType");
            item.imageUrl = pickImage(ptr(*data, {"coverArt"}));
            item.year = static_cast<uint32_t>(u64Loose(ptr(*data, {"date", "year"})));
        } else if (tn == "Episode") {
            item.kind = SpotifyKind::Episode;
            item.uri = strAt(*data, "uri");
            item.title = strAt(*data, "name");
            if (auto s = ptr(*data, {"podcastV2", "data", "name"}); s && s->is_string()) item.subtitle = s->get<std::string>();
            item.imageUrl = pickImage(ptr(*data, {"coverArt"}));
        } else {
            continue;
        }
        if (!item.title.empty() && !item.uri.empty()) res.push_back(std::move(item));
    }
    out = std::move(res);
    return true;
}

inline bool parseLyrics(const nlohmann::json& v, SpotifyLyrics& out, ApiError& err) {
    const auto* l = ptr(v, {"lyrics"});
    if (!l) {
        err = ApiError::make(ErrorKind::Decode, "color-lyrics response missing lyrics.");
        return false;
    }
    SpotifyLyrics res;
    res.synced = (strAt(*l, "syncType") == "LINE_SYNCED");
    res.provider = strAt(*l, "providerDisplayName");
    if (res.provider.empty()) res.provider = strAt(*l, "provider");
    if (auto lines = ptr(*l, {"lines"}); lines && lines->is_array()) {
        for (const auto& row : *lines) {
            SpotifyLyricLine line;
            line.startMs = u64Loose(ptr(row, {"startTimeMs"}));
            line.endMs = u64Loose(ptr(row, {"endTimeMs"}));
            line.words = strAt(row, "words");
            res.lines.push_back(std::move(line));
        }
    }
    out = std::move(res);
    return true;
}

// ---------------------------------------------------------------------------
// Web API /v1/* fallback parsers (when Pathfinder returns 403/unsupported)

inline SpotifyItem parseWebTrack(const nlohmann::json& t) {
    SpotifyItem item;
    item.kind = SpotifyKind::Track;
    item.uri = strAt(t, "uri");
    item.id = strAt(t, "id");
    if (item.uri.empty() && !item.id.empty()) item.uri = "spotify:track:" + item.id;
    item.title = strAt(t, "name");
    item.artists = joinArtists(t);
    item.subtitle = item.artists;
    if (auto a = ptr(t, {"album"})) {
        item.album = strAt(*a, "name");
        item.albumUri = strAt(*a, "uri");
        item.imageUrl = pickImage(ptr(*a, {"images"}));
    }
    item.durationMs = u64Loose(ptr(t, {"duration_ms"}));
    item.explicitContent = t.value("explicit", false);
    item.playable = !item.id.empty();
    return item;
}

inline SpotifyItem parseWebAlbum(const nlohmann::json& a) {
    SpotifyItem item;
    item.kind = SpotifyKind::Album;
    item.uri = strAt(a, "uri");
    item.id = strAt(a, "id");
    if (item.uri.empty() && !item.id.empty()) item.uri = "spotify:album:" + item.id;
    item.title = strAt(a, "name");
    item.artists = joinArtists(a);
    item.subtitle = item.artists.empty() ? "Album" : item.artists;
    item.imageUrl = pickImage(ptr(a, {"images"}));
    auto rd = strAt(a, "release_date");
    if (rd.size() >= 4) {
        uint32_t y = 0;
        if (std::from_chars(rd.data(), rd.data() + 4, y).ec == std::errc{}) item.year = y;
    }
    item.trackCount = u64Loose(ptr(a, {"total_tracks"}));
    return item;
}

inline SpotifyItem parseWebArtist(const nlohmann::json& a) {
    SpotifyItem item;
    item.kind = SpotifyKind::Artist;
    item.uri = strAt(a, "uri");
    item.id = strAt(a, "id");
    if (item.uri.empty() && !item.id.empty()) item.uri = "spotify:artist:" + item.id;
    item.title = strAt(a, "name");
    item.subtitle = "Artist";
    item.imageUrl = pickImage(ptr(a, {"images"}));
    return item;
}

inline SpotifyItem parseWebPlaylist(const nlohmann::json& p) {
    SpotifyItem item;
    item.kind = SpotifyKind::Playlist;
    item.uri = strAt(p, "uri");
    item.id = strAt(p, "id");
    if (item.uri.empty() && !item.id.empty()) item.uri = "spotify:playlist:" + item.id;
    item.title = strAt(p, "name");
    if (auto o = ptr(p, {"owner", "display_name"}); o && o->is_string()) item.owner = o->get<std::string>();
    item.subtitle = item.owner.empty() ? "Playlist" : item.owner;
    item.description = stripHtmlTags(strAt(p, "description"));
    item.imageUrl = pickImage(ptr(p, {"images"}));
    item.trackCount = u64Loose(ptr(p, {"tracks", "total"}));
    return item;
}

inline bool parseWebSearch(const nlohmann::json& v, std::string_view query, SearchTab tab, SpotifySearchResults& out) {
    SpotifySearchResults res;
    res.query = std::string(query);
    res.tab = tab;
    if (auto arr = ptr(v, {"tracks", "items"}); arr && arr->is_array()) {
        for (const auto& t : *arr) {
            if (!t.is_object()) continue;
            auto it = parseWebTrack(t);
            if (!it.title.empty()) {
                if (res.topResults.size() < 4) res.topResults.push_back(it);
                res.tracks.push_back(std::move(it));
            }
        }
    }
    if (auto arr = ptr(v, {"albums", "items"}); arr && arr->is_array()) {
        for (const auto& a : *arr) {
            if (!a.is_object()) continue;
            auto it = parseWebAlbum(a);
            if (!it.title.empty()) res.albums.push_back(std::move(it));
        }
    }
    if (auto arr = ptr(v, {"artists", "items"}); arr && arr->is_array()) {
        for (const auto& a : *arr) {
            if (!a.is_object()) continue;
            auto it = parseWebArtist(a);
            if (!it.title.empty()) {
                if (res.topResults.empty()) res.topResults.push_back(it);
                res.artists.push_back(std::move(it));
            }
        }
    }
    if (auto arr = ptr(v, {"playlists", "items"}); arr && arr->is_array()) {
        for (const auto& p : *arr) {
            if (!p.is_object()) continue;
            auto it = parseWebPlaylist(p);
            if (!it.title.empty()) res.playlists.push_back(std::move(it));
        }
    }
    out = std::move(res);
    return true;
}

} // namespace yada::spotify::parsers
