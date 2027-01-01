// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "parsers.h"
#include "session.h"
#include "wire.h"
#include <array>
#include <bcrypt.h>
#include <chrono>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_set>

namespace yada::spotify {

inline constexpr std::string_view kDefaultDesktopVersion = "1.3.14.3042";
inline constexpr std::string_view kDefaultApiPartnerBase = "https://api-partner.spotify.com";
inline constexpr std::string_view kDefaultSpclientBase = "https://spclient.wg.spotify.com";
inline constexpr std::string_view kDefaultClientTokenUrl = "https://clienttoken.spotify.com/v1/clienttoken";

inline std::string_view defaultAppPlatform() noexcept {
#if defined(_M_X64) || defined(__x86_64__)
    return "Win32_x86_64";
#elif defined(_M_ARM64) || defined(__aarch64__)
    return "Win32_ARM64";
#else
    return "Win32";
#endif
}

// 40 lowercase hex digits matching Spotify's desktop device identifier format.
inline std::string generateDeviceId() {
    std::array<unsigned char, 20> bytes{};
    if (BCryptGenRandom(nullptr, bytes.data(), static_cast<ULONG>(bytes.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0) {
        uint64_t seed = nowUnixMs() ^ (static_cast<uint64_t>(GetCurrentProcessId()) << 32) ^ GetTickCount64();
        for (size_t i = 0; i < bytes.size(); ++i) {
            seed = seed * 6364136223846793005ull + 1442695040888963407ull;
            bytes[i] = static_cast<unsigned char>(seed >> 56);
        }
    }
    static constexpr char hex[] = "0123456789abcdef";
    std::string out;
    out.reserve(40);
    for (unsigned char b : bytes) {
        out.push_back(hex[b >> 4]);
        out.push_back(hex[b & 0x0Fu]);
    }
    return out;
}

inline uint64_t randomU64() noexcept {
    uint64_t v = 0;
    if (BCryptGenRandom(nullptr, reinterpret_cast<PUCHAR>(&v), sizeof(v), BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0) {
        v = nowUnixMs() ^ GetTickCount64();
    }
    return v;
}

struct PersistedOperation {
    std::string_view name;
    bool isQuery;
    std::string_view sha256;
};

// Exact persisted Pathfinder query hashes from Gravify's operations.rs.
inline constexpr PersistedOperation kOpProfileAttributes{
    "profileAttributes", true, "08ffb4730af3746e04a8301396f20875dbbce10c75243803091a9274eacc8ac0"
};
inline constexpr PersistedOperation kOpAccountAttributes{
    "accountAttributes", true, "be4ce359daee01463ddb8e77536220e108e3d28105e12199f244d7a5954e9d14"
};
inline constexpr PersistedOperation kOpHome{
    "home", true, "b15801631eddd11480e2ffff75f2e7e68678c3f2fa4e9893829ee6b7dff1ff0b"
};
inline constexpr PersistedOperation kOpBrowseAll{
    "browseAll", true, "dbd8b55e09a58afc52eab438bc228ba28fd72ac2f2148c6c26354980e4579001"
};
inline constexpr PersistedOperation kOpBrowsePage{
    "browsePage", true, "6725ed9af4252225fb94a93debf333e019889f1e2ee732642a3285d0f342ed2d"
};
inline constexpr PersistedOperation kOpBrowseSection{
    "browseSection", true, "eec3907047e0e3b0810507547000fde97b499bb9cb8ea48ae96ea91a8a9dc220"
};
inline constexpr PersistedOperation kOpSearchTopResultsList{
    "searchTopResultsList", true, "9b9c72708a3011ad2d446250be050e7bb195e92feb7dd31a33852b4ecfdeebbd"
};
inline constexpr PersistedOperation kOpSearchTracks{
    "searchTracks", true, "b02683192a98dde7966b5e6655a79eeb62713eab703eda9902c932818dd52751"
};
inline constexpr PersistedOperation kOpSearchAlbums{
    "searchAlbums", true, "202cb3305e31e5a0767ba7925f28bd728cf8f8b0217e6da43909056071cd70e9"
};
inline constexpr PersistedOperation kOpSearchArtists{
    "searchArtists", true, "7bf95d754fdbe32c8b161fbbe54d1ae50974900df4dce4c8f1afcbcad153224d"
};
inline constexpr PersistedOperation kOpSearchPlaylists{
    "searchPlaylists", true, "d520014e748f9ea44f7707d8df1819867ac1205e8b7f3e28f22fe5fc858921b1"
};
inline constexpr PersistedOperation kOpGetAlbum{
    "getAlbum", true, "0b6ce3511e1b02e4a40fa95440f992acbe85080eb308af9194322d708fc1914f"
};
inline constexpr PersistedOperation kOpArtistOverview{
    "queryArtistOverview", true, "eafb1620d783ece118e72fbfede2b0064483e029d3c1aafafa1c2de0e25a89e7"
};
inline constexpr PersistedOperation kOpFetchPlaylist{
    "fetchPlaylist", true, "9d10e82a075b6d371a5a8161fc8b1b802ca55971d52bb79d127a0251a432c57e"
};
inline constexpr PersistedOperation kOpFetchLibraryTracks{
    "fetchLibraryTracks", true, "087278b20b743578a6262c2b0b4bcd20d879c503cc359a2285baf083ef944240"
};
inline constexpr PersistedOperation kOpLibraryV3{
    "libraryV3", true, "83c39c86ce0bd2f045ba068154ef1bf7a75483951fa1c7f1bf28a77b9540f38c"
};
inline constexpr PersistedOperation kOpUserTopContent{
    "userTopContent", true, "61b7353d3625780022dbc63d459eb64cd609e7e5e2a820f9160d65030efe2e15"
};
inline constexpr PersistedOperation kOpWhatsNew{
    "queryWhatsNewFeed", true, "d889c8c936ab192af8ced595427f5ba2acdf63478fdc0a181c8d477f8322630e"
};
inline constexpr PersistedOperation kOpAddToLibrary{
    "addToLibrary", false, "896ebcb47815681340860d121cb5d494e157e2a78d3950385cd54e0393c67148"
};
inline constexpr PersistedOperation kOpRemoveFromLibrary{
    "removeFromLibrary", false, "896ebcb47815681340860d121cb5d494e157e2a78d3950385cd54e0393c67148"
};

inline std::string encodeUriComponent(std::string_view input) {
    static constexpr char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(input.size() * 2);
    for (unsigned char c : input) {
        bool unreserved = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                          (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~';
        if (unreserved) out.push_back(static_cast<char>(c));
        else {
            out.push_back('%');
            out.push_back(hex[c >> 4]);
            out.push_back(hex[c & 0x0Fu]);
        }
    }
    return out;
}

struct AccountProfile {
    std::string uri;
    std::string username;
    std::string displayName;
    std::string accountId;
    std::string product;
    std::string country;
    std::string avatarUrl;
    std::optional<uint32_t> avatarColor;
};

inline bool parseAccountProfile(const nlohmann::json& profileJson,
                                const nlohmann::json* accountJson,
                                AccountProfile& out,
                                ApiError& err) {
    if (!profileJson.contains("data") || !profileJson["data"].is_object() ||
        !profileJson["data"].contains("me") || !profileJson["data"]["me"].is_object() ||
        !profileJson["data"]["me"].contains("profile") || !profileJson["data"]["me"]["profile"].is_object()) {
        err = ApiError::make(ErrorKind::Decode, "profileAttributes response missing profile.");
        return false;
    }
    const auto& p = profileJson["data"]["me"]["profile"];
    AccountProfile res;
    res.uri = p.value("uri", std::string{});
    res.username = p.value("username", std::string{});
    res.displayName = p.value("name", std::string{});
    if (p.contains("accountId") && p["accountId"].is_string()) {
        res.accountId = p["accountId"].get<std::string>();
    }
    if (p.contains("avatarBackgroundColor") && p["avatarBackgroundColor"].is_number_unsigned()) {
        res.avatarColor = static_cast<uint32_t>(p["avatarBackgroundColor"].get<uint64_t>() & 0xFFFFFFu);
    }
    if (p.contains("avatar") && p["avatar"].is_object() &&
        p["avatar"].contains("sources") && p["avatar"]["sources"].is_array()) {
        int bestWidth = -1;
        for (const auto& src : p["avatar"]["sources"]) {
            if (!src.is_object() || !src.contains("url") || !src["url"].is_string()) continue;
            int w = src.contains("width") && src["width"].is_number_integer() ? src["width"].get<int>() : 0;
            if (w >= bestWidth) {
                bestWidth = w;
                res.avatarUrl = src["url"].get<std::string>();
            }
        }
    }
    if (accountJson && accountJson->contains("data") && (*accountJson)["data"].is_object() &&
        (*accountJson)["data"].contains("me") && (*accountJson)["data"]["me"].is_object() &&
        (*accountJson)["data"]["me"].contains("account") && (*accountJson)["data"]["me"]["account"].is_object()) {
        const auto& a = (*accountJson)["data"]["me"]["account"];
        if (a.contains("product") && a["product"].is_string()) res.product = a["product"].get<std::string>();
        if (a.contains("country") && a["country"].is_string()) res.country = a["country"].get<std::string>();
    }
    out = std::move(res);
    return true;
}

inline bool parseWebApiProfile(const nlohmann::json& j, AccountProfile& out, ApiError& err) {
    if (!j.is_object()) {
        err = ApiError::make(ErrorKind::Decode, "Spotify /v1/me response was not an object.");
        return false;
    }
    auto strField = [&](const char* key) -> std::string {
        auto it = j.find(key);
        return (it != j.end() && it->is_string()) ? it->get<std::string>() : std::string{};
    };
    AccountProfile res;
    res.username = strField("id");
    res.displayName = strField("display_name");
    if (res.displayName.empty()) res.displayName = res.username;
    res.uri = strField("uri");
    res.country = strField("country");
    res.product = strField("product");
    if (auto it = j.find("images"); it != j.end() && it->is_array()) {
        int bestWidth = -1;
        for (const auto& img : *it) {
            if (!img.is_object()) continue;
            auto urlIt = img.find("url");
            if (urlIt == img.end() || !urlIt->is_string()) continue;
            int w = 0;
            if (auto wIt = img.find("width"); wIt != img.end() && wIt->is_number_integer()) w = wIt->get<int>();
            if (w >= bestWidth) {
                bestWidth = w;
                res.avatarUrl = urlIt->get<std::string>();
            }
        }
    }
    if (res.username.empty() && res.displayName.empty()) {
        err = ApiError::make(ErrorKind::Decode, "Spotify /v1/me response missing user id.");
        return false;
    }
    out = std::move(res);
    return true;
}

struct ClientConfig {
    std::string apiPartnerBase = std::string(kDefaultApiPartnerBase);
    std::string spclientBase = std::string(kDefaultSpclientBase);
    std::string webApiBase = "https://api.spotify.com";
    std::string clientTokenUrl = std::string(kDefaultClientTokenUrl);
    std::string desktopVersion = std::string(kDefaultDesktopVersion);
    std::string appPlatform = std::string(defaultAppPlatform());
    std::string clientId = std::string(kSpotifyClientId);
    std::string deviceId = generateDeviceId();
    std::string acceptLanguage = "en";
    bool useClientToken = true;
    size_t maxTransientRetries = 2;
    size_t maxRateLimitRetries = 1;
    uint64_t baseBackoffMs = 250;
    uint64_t maxBackoffMs = 10000;
    uint64_t maxRetryAfterMs = 30000;
    uint64_t minRateLimitWaitMs = 500;
    HttpFn http = defaultHttpSend;
    std::function<uint64_t()> clockMs = nowUnixMs;
};

struct ClientDiagnostics {
    bool clientTokenReady = false;
    bool clientTokenEnabled = true;
    uint64_t clientTokenExpiresAtMs = 0;
    unsigned lastHttpStatus = 0;
    std::string deviceIdPrefix;
    std::string profileSource;
    std::string lastErrorEndpoint;
    std::string lastClientTokenError;
    std::string lastPathfinderError;
};

class SpotifyClient {
    ClientConfig config_;
    std::shared_ptr<SessionManager> session_;
    mutable std::mutex mu_;
    std::optional<SecretString> clientToken_;
    uint64_t clientTokenRefreshAtMs_ = 0;
    std::string profileSource_;
    std::string lastErrorEndpoint_;
    std::string lastClientTokenError_;
    std::string lastPathfinderError_;
    unsigned lastHttpStatus_ = 0;

    uint64_t jitteredBackoffMs(size_t attempt) const noexcept {
        size_t shift = attempt > 10 ? 10 : attempt;
        uint64_t factor = uint64_t{1} << shift;
        uint64_t base = config_.baseBackoffMs;
        if (factor > 0 && base > config_.maxBackoffMs / factor) base = config_.maxBackoffMs;
        else base *= factor;
        if (base == 0) return 0;
        uint64_t half = std::max<uint64_t>(base / 2, 1);
        uint64_t span = base - half + 1;
        return half + (randomU64() % span);
    }

    static bool isGraphQlError(const nlohmann::json& j, std::string& outMsg) {
        if (!j.contains("errors") || !j["errors"].is_array() || j["errors"].empty()) return false;
        outMsg.clear();
        for (const auto& item : j["errors"]) {
            if (!item.is_object()) continue;
            auto m = item.value("message", std::string{});
            if (m.empty()) continue;
            if (!outMsg.empty()) outMsg += "; ";
            outMsg += m;
        }
        if (outMsg.empty()) outMsg = "GraphQL query returned errors.";
        return true;
    }

    bool fetchClientToken(std::stop_token stop, SecretString& out, uint64_t& outRefreshAtMs, ApiError& err) {
        auto payload = wire::buildClientTokenRequest(config_.desktopVersion, config_.clientId, config_.deviceId);
        HttpRequest req;
        req.url = config_.clientTokenUrl;
        req.method = "POST";
        req.headers = {
            {"User-Agent", std::string(kDefaultUserAgent)},
            {"Content-Type", "application/x-protobuf"},
            {"Accept", "application/x-protobuf"}
        };
        req.body.assign(reinterpret_cast<const char*>(payload.data()), payload.size());
        req.maxBytes = 256 * 1024;
        req.stop = stop;

        auto res = config_.http(req);
        if (res.cancelled) { err = ApiError::cancelled(); return false; }
        if (res.offline) { err = ApiError::make(ErrorKind::Offline, redactText(res.error)); return false; }
        if (res.networkError) { err = ApiError::make(ErrorKind::Network, redactText(res.error)); return false; }
        if (res.status != 200) {
            err = ApiError::httpStatus(res.status, "Client token request failed.");
            return false;
        }
        wire::ClientTokenReply parsed;
        auto bytes = std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(res.body.data()), res.body.size());
        if (!wire::parseClientTokenResponse(bytes, parsed, err)) return false;
        out = std::move(parsed.token);
        outRefreshAtMs = config_.clockMs() + parsed.refreshAfterSeconds * 1000ull;
        return true;
    }

    bool sendInternal(const std::string& endpointLabel,
                      const std::string& url,
                      const std::string& method,
                      const std::vector<std::pair<std::string, std::string>>& extraHeaders,
                      const std::string& body,
                      bool idempotent,
                      bool needsClientToken,
                      bool globalHeaders,
                      std::stop_token stop,
                      HttpResponse& outResp,
                      ApiError& err) {
        bool refreshedOn401 = false;
        size_t rateLimitAttempts = 0;
        size_t transientAttempts = 0;
        const uint64_t signInSnapshot = session_ ? session_->signInNumber() : 0;

        for (;;) {
            if (stop.stop_requested()) { err = ApiError::cancelled(); return false; }
            if (!session_) { err = ApiError::missingSession(); return false; }

            SecretString bearer;
            if (!session_->accessToken(bearer, stop, err)) return false;

            SecretString ct;
            bool hasCt = false;
            if (needsClientToken && config_.useClientToken && !config_.clientTokenUrl.empty()) {
                ApiError ctErr;
                if (getClientToken(false, stop, ct, ctErr)) {
                    hasCt = !ct.empty();
                } else {
                    err = ctErr;
                    return false;
                }
            }

            HttpRequest req;
            req.url = url;
            req.method = method;
            req.body = body;
            req.stop = stop;
            req.headers = {
                {"User-Agent", std::string(kDefaultUserAgent)},
                {"Authorization", "Bearer " + std::string(bearer.expose())}
            };
            if (globalHeaders) {
                req.headers.emplace_back("App-Platform", config_.appPlatform);
                req.headers.emplace_back("Spotify-App-Version", config_.desktopVersion);
            }
            if (hasCt) req.headers.emplace_back("client-token", std::string(ct.expose()));
            std::string lang;
            {
                std::lock_guard lock(mu_);
                lang = config_.acceptLanguage;
            }
            if (!lang.empty()) req.headers.emplace_back("Accept-Language", lang);
            for (const auto& h : extraHeaders) req.headers.push_back(h);

            auto res = config_.http(req);
            for (auto& [k, v] : req.headers) {
                if (k == "Authorization" || k == "client-token") SecureZeroMemory(v.data(), v.size());
            }
            {
                std::lock_guard lock(mu_);
                lastHttpStatus_ = res.status;
                if (res.status >= 400 || res.networkError || res.offline) lastErrorEndpoint_ = endpointLabel;
                else if (res.status >= 200 && res.status < 300) lastErrorEndpoint_.clear();
            }

            if (res.cancelled) { err = ApiError::cancelled(); return false; }
            if (res.offline || res.networkError) {
                if (idempotent && transientAttempts < config_.maxTransientRetries) {
                    if (!sleepInterruptible(jitteredBackoffMs(transientAttempts++), stop)) {
                        err = ApiError::cancelled();
                        return false;
                    }
                    continue;
                }
                err = ApiError::make(res.offline ? ErrorKind::Offline : ErrorKind::Network,
                                     redactText(res.error, {bearer.expose(), ct.expose()}));
                return false;
            }

            if (res.status == 401) {
                if (!refreshedOn401 && session_->signInNumber() == signInSnapshot) {
                    refreshedOn401 = true;
                    SecretString replaced;
                    if (!session_->refreshAfterUnauthorized(bearer.expose(), stop, replaced, err)) return false;
                    continue;
                }
                err = ApiError::unauthorized();
                return false;
            }
            if (res.status == 403) {
                auto detail = redactText(res.body, {bearer.expose(), ct.expose()});
                while (!detail.empty() && (detail.front() == ' ' || detail.front() == '\r' || detail.front() == '\n'))
                    detail.erase(detail.begin());
                while (!detail.empty() && (detail.back() == ' ' || detail.back() == '\r' || detail.back() == '\n'))
                    detail.pop_back();
                if (detail.empty()) detail = "empty response";
                err = ApiError::forbidden(endpointLabel + ": " + detail);
                return false;
            }
            if (res.status == 429) {
                auto retryMs = parseRetryAfterMs(res.retryAfter);
                if (rateLimitAttempts >= config_.maxRateLimitRetries ||
                    (retryMs && *retryMs > config_.maxRetryAfterMs)) {
                    err = ApiError::rateLimited(retryMs.value_or(0));
                    return false;
                }
                uint64_t waitMs = retryMs
                    ? std::max(*retryMs, config_.minRateLimitWaitMs)
                    : std::max(jitteredBackoffMs(rateLimitAttempts), config_.minRateLimitWaitMs);
                ++rateLimitAttempts;
                if (!sleepInterruptible(waitMs, stop)) { err = ApiError::cancelled(); return false; }
                continue;
            }
            if (res.status == 408 || res.status == 500 || res.status == 502 || res.status == 503 || res.status == 504) {
                if (idempotent && transientAttempts < config_.maxTransientRetries) {
                    if (!sleepInterruptible(jitteredBackoffMs(transientAttempts++), stop)) {
                        err = ApiError::cancelled();
                        return false;
                    }
                    continue;
                }
                err = ApiError::httpStatus(res.status, "request failed");
                return false;
            }
            if (res.status < 200 || res.status >= 300) {
                err = ApiError::httpStatus(res.status, redactText(res.body, {bearer.expose(), ct.expose()}));
                return false;
            }
            outResp = std::move(res);
            return true;
        }
    }

public:
    SpotifyClient(ClientConfig config, std::shared_ptr<SessionManager> session)
        : config_(std::move(config)), session_(std::move(session)) {}

    std::shared_ptr<SessionManager> session() const noexcept { return session_; }

    void setLanguage(std::string lang) {
        std::lock_guard lock(mu_);
        config_.acceptLanguage = std::move(lang);
    }

    void setUseClientToken(bool enabled) {
        std::lock_guard lock(mu_);
        config_.useClientToken = enabled;
    }

    ClientDiagnostics diagnostics() const {
        std::lock_guard lock(mu_);
        ClientDiagnostics d;
        d.clientTokenEnabled = config_.useClientToken;
        d.clientTokenReady = clientToken_.has_value() && config_.clockMs() < clientTokenRefreshAtMs_;
        d.clientTokenExpiresAtMs = clientTokenRefreshAtMs_;
        d.lastHttpStatus = lastHttpStatus_;
        d.deviceIdPrefix = config_.deviceId.substr(0, std::min<size_t>(config_.deviceId.size(), 10));
        d.profileSource = profileSource_;
        d.lastErrorEndpoint = lastErrorEndpoint_;
        d.lastClientTokenError = lastClientTokenError_;
        d.lastPathfinderError = lastPathfinderError_;
        return d;
    }

    bool getClientToken(bool forceRefresh, std::stop_token stop, SecretString& out, ApiError& err) {
        if (!forceRefresh) {
            std::lock_guard lock(mu_);
            if (clientToken_ && config_.clockMs() < clientTokenRefreshAtMs_) {
                out = *clientToken_;
                return true;
            }
        }
        SecretString token;
        uint64_t refreshAtMs = 0;
        if (!fetchClientToken(stop, token, refreshAtMs, err)) {
            std::lock_guard lock(mu_);
            lastClientTokenError_ = err.message;
            return false;
        }
        {
            std::lock_guard lock(mu_);
            clientToken_ = token;
            clientTokenRefreshAtMs_ = refreshAtMs;
            lastClientTokenError_.clear();
        }
        out = std::move(token);
        return true;
    }

    bool graphql(const PersistedOperation& op, const nlohmann::json& variables,
                 std::stop_token stop, nlohmann::json& out, ApiError& err) {
        return graphqlWithHeaders(op, variables, {}, stop, out, err);
    }

    bool graphqlWithHeaders(const PersistedOperation& op, const nlohmann::json& variables,
                            const std::vector<std::pair<std::string, std::string>>& extraHeaders,
                            std::stop_token stop, nlohmann::json& out, ApiError& err) {
        std::string url = trimEndSlash(config_.apiPartnerBase) + "/pathfinder/v2/query";
        nlohmann::json payload{
            {"variables", variables},
            {"operationName", op.name},
            {"extensions", {
                {"persistedQuery", {
                    {"version", 1},
                    {"sha256Hash", op.sha256}
                }}
            }}
        };
        HttpResponse resp;
        std::vector<std::pair<std::string, std::string>> headers{
            {"Content-Type", "application/json"},
            {"Accept", "application/json"}
        };
        for (const auto& h : extraHeaders) headers.push_back(h);
        if (!sendInternal(std::string(op.name), url, "POST", headers, payload.dump(),
                          op.isQuery, true, true, stop, resp, err)) return false;
        try {
            auto j = nlohmann::json::parse(resp.body);
            std::string gqlErr;
            if (isGraphQlError(j, gqlErr)) {
                err = ApiError::make(ErrorKind::GraphQl, std::format("GraphQL error in {}: {}", op.name, redactText(gqlErr)));
                return false;
            }
            out = std::move(j);
            return true;
        } catch (...) {
            err = ApiError::make(ErrorKind::Decode, std::format("Invalid JSON from {}.", op.name));
            return false;
        }
    }

    bool fetchWebApiJson(const std::string& label, const std::string& pathAndQuery,
                         std::stop_token stop, nlohmann::json& out, ApiError& err) {
        std::string url = trimEndSlash(config_.webApiBase) + pathAndQuery;
        std::vector<std::pair<std::string, std::string>> headers{{"Accept", "application/json"}};
        HttpResponse resp;
        if (!sendInternal(label, url, "GET", headers, {}, true, false, false, stop, resp, err)) return false;
        try {
            out = nlohmann::json::parse(resp.body);
            return true;
        } catch (...) {
            err = ApiError::make(ErrorKind::Decode, "Invalid JSON from Spotify " + label + ".");
            return false;
        }
    }

    bool fetchWebApiProfile(std::stop_token stop, AccountProfile& out, ApiError& err) {
        nlohmann::json j;
        if (!fetchWebApiJson("v1/me", "/v1/me", stop, j, err)) return false;
        return parseWebApiProfile(j, out, err);
    }

    bool fetchAccountProfile(std::stop_token stop, AccountProfile& out, ApiError& err) {
        const uint64_t signIn = session_ ? session_->signInNumber() : 0;
        nlohmann::json profJson, acctJson;
        if (graphql(kOpProfileAttributes, nlohmann::json::object(), stop, profJson, err)) {
            {
                std::lock_guard lock(mu_);
                profileSource_ = "pathfinder";
                lastPathfinderError_.clear();
            }
            ApiError acctErr;
            bool hasAcct = graphql(kOpAccountAttributes, nlohmann::json::object(), stop, acctJson, acctErr);
            if (!hasAcct && acctErr.kind == ErrorKind::Cancelled) {
                err = acctErr;
                return false;
            }
            if (parseAccountProfile(profJson, hasAcct ? &acctJson : nullptr, out, err)) {
                if (session_ && !out.username.empty()) {
                    bool wrote = false;
                    ApiError nameErr;
                    session_->nameAccount(signIn, out.username, wrote, nameErr);
                }
                return true;
            }
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) {
            return false;
        }
        // Record why Gravify's Pathfinder call failed, then fall back to Spotify Web API /v1/me
        // using the user-read-private scope already granted by Device Authorization.
        const ApiError pathfinderErr = err;
        {
            std::lock_guard lock(mu_);
            lastPathfinderError_ = pathfinderErr.message;
        }
        ApiError webErr;
        if (fetchWebApiProfile(stop, out, webErr)) {
            {
                std::lock_guard lock(mu_);
                profileSource_ = "v1/me (fallback)";
            }
            if (session_ && !out.username.empty()) {
                bool wrote = false;
                ApiError nameErr;
                session_->nameAccount(signIn, out.username, wrote, nameErr);
            }
            err = ApiError::none();
            return true;
        }
        {
            std::lock_guard lock(mu_);
            profileSource_ = "none";
        }
        if (webErr.kind == ErrorKind::Cancelled) err = webErr;
        else err = ApiError::make(pathfinderErr.kind, pathfinderErr.message + " | " + webErr.message, pathfinderErr.status);
        return false;
    }

    bool fetchProductState(std::stop_token stop, wire::ProductState& out, ApiError& err) {
        std::string url = trimEndSlash(config_.spclientBase) + "/nebula/v1/configuration/attributes";
        std::vector<std::pair<std::string, std::string>> headers{
            {"Accept", "application/x-protobuf"},
            {"Cache-Control", "no-cache"}
        };
        HttpResponse resp;
        if (!sendInternal("nebula", url, "GET", headers, {}, true, true, true, stop, resp, err)) return false;
        auto bytes = std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(resp.body.data()), resp.body.size());
        return wire::parseProductState(bytes, out, err);
    }

    bool putProductAttribute(const char* key, const char* val, std::stop_token stop, ApiError& err) {
        std::vector<uint8_t> inner, body;
        wire::writeStringField(inner, 4, val);
        wire::writeStringField(body, 1, key);
        wire::writeBytesField(body, 2, inner);
        std::string url = trimEndSlash(config_.spclientBase) + "/clientsettings/api/v1/";
        std::vector<std::pair<std::string, std::string>> headers{
            {"Content-Type", "application/x-protobuf"},
            {"Accept", "application/x-protobuf"}
        };
        std::string bodyStr(reinterpret_cast<const char*>(body.data()), body.size());
        HttpResponse resp;
        return sendInternal("clientsettings", url, "PUT", headers, bodyStr, false, true, true, stop, resp, err);
    }

    bool setProductSetting(AccountSetting setting, bool value, std::stop_token stop, ApiError& err) {
        switch (setting) {
        case AccountSetting::Explicit:
            return putProductAttribute("filter-explicit-content", value ? "0" : "1", stop, err);
        case AccountSetting::Autoplay:
            return putProductAttribute("autoplay", value ? "1" : "0", stop, err);
        case AccountSetting::Activity:
            return putProductAttribute("share-listening-activity", value ? "true" : "false", stop, err);
        case AccountSetting::Audience:
            if (!putProductAttribute("publish-activity", value ? "1" : "0", stop, err)) return false;
            return putProductAttribute("share-listening-activity", "true", stop, err);
        case AccountSetting::TopArtists:
            return putProductAttribute("public-toplist", value ? "1" : "0", stop, err);
        case AccountSetting::NewPlaylists:
            return putProductAttribute("publish-playlist", value ? "1" : "0", stop, err);
        }
        err = ApiError::make(ErrorKind::InvalidInput, "Unknown Spotify setting.");
        return false;
    }

    bool fetchHome(std::string_view facet, std::string_view timeZone,
                   std::stop_token stop, SpotifyHome& out, ApiError& err) {
        nlohmann::json vars{
            {"includeHomeChapterVideoCards", false},
            {"homeEndUserIntegration", "INTEGRATION_DESKTOP"},
            {"timeZone", timeZone.empty() ? "UTC" : std::string(timeZone)},
            {"sp_t", ""},
            {"facet", std::string(facet)},
            {"sectionItemsLimit", 20},
            {"includeEpisodeContentRatingsV2", true}
        };
        nlohmann::json j;
        if (graphql(kOpHome, vars, stop, j, err)) {
            if (parsers::parseHome(j, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        // Fallback: build a useful Home view from Web API top tracks, recently played, and user playlists.
        const ApiError pfErr = err;
        SpotifyHome fb;
        fb.greeting = "Spotify";
        nlohmann::json topJ, plJ;
        ApiError webErr;
        if (fetchWebApiJson("v1/me/top/tracks", "/v1/me/top/tracks?limit=20&time_range=short_term", stop, topJ, webErr)) {
            SpotifyShelf s;
            s.title = "Heavy rotation";
            if (auto arr = parsers::ptr(topJ, {"items"}); arr && arr->is_array()) {
                for (const auto& t : *arr) {
                    auto it = parsers::parseWebTrack(t);
                    if (!it.title.empty()) s.items.push_back(std::move(it));
                }
            }
            if (!s.items.empty()) fb.shelves.push_back(std::move(s));
        }
        if (webErr.kind == ErrorKind::Cancelled) { err = webErr; return false; }
        if (fetchWebApiJson("v1/me/playlists", "/v1/me/playlists?limit=30", stop, plJ, webErr)) {
            SpotifyShelf s;
            s.title = "Your playlists";
            if (auto arr = parsers::ptr(plJ, {"items"}); arr && arr->is_array()) {
                for (const auto& p : *arr) {
                    auto it = parsers::parseWebPlaylist(p);
                    if (!it.title.empty()) s.items.push_back(std::move(it));
                }
            }
            if (!s.items.empty()) fb.shelves.push_back(std::move(s));
        }
        if (!fb.shelves.empty()) {
            out = std::move(fb);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchBrowseCategories(std::stop_token stop, std::vector<SpotifyCategory>& out, ApiError& err) {
        nlohmann::json vars{
            {"pagePagination", {{"offset", 0}, {"limit", 10}}},
            {"sectionPagination", {{"offset", 0}, {"limit", 99}}},
            {"browseEndUserIntegration", "INTEGRATION_DESKTOP"}
        };
        nlohmann::json j;
        if (graphql(kOpBrowseAll, vars, stop, j, err)) {
            if (parsers::parseBrowseCategories(j, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        nlohmann::json wj;
        ApiError webErr;
        if (fetchWebApiJson("v1/browse/categories", "/v1/browse/categories?limit=40", stop, wj, webErr)) {
            std::vector<SpotifyCategory> res;
            if (auto arr = parsers::ptr(wj, {"categories", "items"}); arr && arr->is_array()) {
                for (const auto& c : *arr) {
                    SpotifyCategory cat;
                    std::string id = parsers::strAt(c, "id");
                    cat.uri = "spotify:genre:" + id;
                    cat.title = parsers::strAt(c, "name");
                    cat.imageUrl = parsers::pickImage(parsers::ptr(c, {"icons"}));
                    if (!id.empty() && !cat.title.empty()) res.push_back(std::move(cat));
                }
            }
            if (!res.empty()) { out = std::move(res); err = ApiError::none(); return true; }
        }
        err = pfErr;
        return false;
    }

    bool fetchBrowsePage(std::string_view uri, std::stop_token stop,
                         std::vector<SpotifyShelf>& out, std::string& pageTitle, ApiError& err) {
        const bool isSection = uri.starts_with("spotify:section:");
        nlohmann::json vars = isSection
            ? nlohmann::json{
                {"pagination", {{"offset", 0}, {"limit", 24}}},
                {"uri", std::string(uri)},
                {"browseEndUserIntegration", "INTEGRATION_DESKTOP"},
                {"includeEpisodeContentRatingsV2", true}
            }
            : nlohmann::json{
                {"pagePagination", {{"offset", 0}, {"limit", 10}}},
                {"sectionPagination", {{"offset", 0}, {"limit", 12}}},
                {"uri", std::string(uri)},
                {"browseEndUserIntegration", "INTEGRATION_DESKTOP"},
                {"includeEpisodeContentRatingsV2", true}
            };
        nlohmann::json j;
        if (!graphql(isSection ? kOpBrowseSection : kOpBrowsePage, vars, stop, j, err)) return false;
        return parsers::parseBrowsePage(j, out, pageTitle, err);
    }

    bool search(std::string_view query, SearchTab tab, uint64_t offset, uint64_t limit,
                std::stop_token stop, SpotifySearchResults& out, ApiError& err) {
        nlohmann::json vars;
        PersistedOperation op = kOpSearchTopResultsList;
        if (tab == SearchTab::All) {
            vars = {
                {"query", std::string(query)},
                {"offset", offset},
                {"limit", limit},
                {"numberOfTopResults", 50},
                {"includeAudiobooks", true},
                {"includeArtistHasConcertsField", false},
                {"includePreReleases", true},
                {"includeAlbumPreReleases", false},
                {"includeAuthors", true},
                {"includeEpisodeContentRatingsV2", true},
                {"isPrefix", nullptr},
                {"sectionFilters", nlohmann::json::array({"GENERIC", "VIDEO_CONTENT"})}
            };
        } else {
            switch (tab) {
            case SearchTab::Tracks: op = kOpSearchTracks; break;
            case SearchTab::Albums: op = kOpSearchAlbums; break;
            case SearchTab::Artists: op = kOpSearchArtists; break;
            case SearchTab::Playlists: op = kOpSearchPlaylists; break;
            default: break;
            }
            vars = {
                {"searchTerm", std::string(query)},
                {"offset", offset},
                {"limit", limit},
                {"numberOfTopResults", 50},
                {"includeAudiobooks", true},
                {"includePreReleases", false},
                {"includeAlbumPreReleases", false},
                {"includeAuthors", true},
                {"includeEpisodeContentRatingsV2", true}
            };
        }
        nlohmann::json j;
        if (graphql(op, vars, stop, j, err)) {
            out = parsers::parseSearch(j, query, tab);
            return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        std::string typeParam = "track,album,artist,playlist";
        if (tab == SearchTab::Tracks) typeParam = "track";
        else if (tab == SearchTab::Albums) typeParam = "album";
        else if (tab == SearchTab::Artists) typeParam = "artist";
        else if (tab == SearchTab::Playlists) typeParam = "playlist";
        std::string path = "/v1/search?q=" + encodeUriComponent(query) +
                           "&type=" + typeParam + "&offset=" + std::to_string(offset) +
                           "&limit=" + std::to_string(std::clamp<uint64_t>(limit, 1, 50));
        nlohmann::json wj;
        ApiError webErr;
        if (fetchWebApiJson("v1/search", path, stop, wj, webErr)) {
            parsers::parseWebSearch(wj, query, tab, out);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchLikedSongs(uint64_t offset, uint64_t limit, std::stop_token stop,
                         std::vector<SpotifyItem>& out, uint64_t& total, ApiError& err) {
        nlohmann::json j;
        if (graphql(kOpFetchLibraryTracks, {{"offset", offset}, {"limit", limit}}, stop, j, err)) {
            if (parsers::parseLikedSongs(j, out, total, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        std::string path = "/v1/me/tracks?offset=" + std::to_string(offset) +
                           "&limit=" + std::to_string(std::clamp<uint64_t>(limit, 1, 50));
        nlohmann::json wj;
        ApiError webErr;
        if (fetchWebApiJson("v1/me/tracks", path, stop, wj, webErr)) {
            total = parsers::u64Loose(parsers::ptr(wj, {"total"}));
            std::vector<SpotifyItem> res;
            if (auto arr = parsers::ptr(wj, {"items"}); arr && arr->is_array()) {
                for (const auto& row : *arr) {
                    if (auto t = parsers::ptr(row, {"track"})) {
                        auto it = parsers::parseWebTrack(*t);
                        if (!it.title.empty()) res.push_back(std::move(it));
                    }
                }
            }
            out = std::move(res);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchRecentlyPlayed(uint64_t limit, std::stop_token stop,
                             std::vector<SpotifyItem>& out, ApiError& err) {
        std::string path = "/v1/me/player/recently-played?limit=" +
                           std::to_string(std::clamp<uint64_t>(limit, 1, 50));
        nlohmann::json wj;
        if (!fetchWebApiJson("v1/me/player/recently-played", path, stop, wj, err)) return false;
        std::vector<SpotifyItem> res;
        std::unordered_set<std::string> seen;
        if (auto arr = parsers::ptr(wj, {"items"}); arr && arr->is_array()) {
            for (const auto& row : *arr) {
                if (auto t = parsers::ptr(row, {"track"})) {
                    auto it = parsers::parseWebTrack(*t);
                    if (it.title.empty()) continue;
                    if (!it.uri.empty() && !seen.insert(it.uri).second) continue;
                    res.push_back(std::move(it));
                }
            }
        }
        out = std::move(res);
        err = ApiError::none();
        return true;
    }

    bool fetchLibrary(uint64_t offset, uint64_t limit, std::stop_token stop,
                      SpotifyLibraryPage& out, ApiError& err) {
        nlohmann::json vars{
            {"filters", nullptr},
            {"order", nullptr},
            {"textFilter", nullptr},
            {"features", nlohmann::json::array({"LIKED_SONGS", "YOUR_EPISODES_V2", "PRERELEASES", "PRERELEASES_V2", "EVENTS"})},
            {"limit", limit},
            {"offset", offset},
            {"flatten", false},
            {"expandedFolders", nullptr},
            {"folderUri", nullptr},
            {"includeFoldersWhenFlattening", true}
        };
        nlohmann::json j;
        if (graphql(kOpLibraryV3, vars, stop, j, err)) {
            if (parsers::parseLibraryV3(j, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        std::string path = "/v1/me/playlists?offset=" + std::to_string(offset) +
                           "&limit=" + std::to_string(std::clamp<uint64_t>(limit, 1, 50));
        nlohmann::json wj;
        ApiError webErr;
        if (fetchWebApiJson("v1/me/playlists", path, stop, wj, webErr)) {
            SpotifyLibraryPage res;
            res.totalCount = parsers::u64Loose(parsers::ptr(wj, {"total"}));
            SpotifyItem liked;
            liked.uri = "spotify:collection:tracks";
            liked.id = "tracks";
            liked.kind = SpotifyKind::LikedSongs;
            liked.title = "Liked Songs";
            liked.subtitle = "Collection";
            liked.pinned = true;
            res.items.push_back(std::move(liked));
            if (auto arr = parsers::ptr(wj, {"items"}); arr && arr->is_array()) {
                for (const auto& p : *arr) {
                    if (!p.is_object()) continue;
                    auto it = parsers::parseWebPlaylist(p);
                    if (!it.title.empty()) res.items.push_back(std::move(it));
                }
            }
            out = std::move(res);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchPlaylist(std::string_view uri, uint64_t offset, uint64_t limit,
                       std::stop_token stop, SpotifyPlaylist& out, ApiError& err) {
        std::string canonical = canonicalSpotifyPlaylistUri(uri);
        nlohmann::json vars{
            {"uri", canonical},
            {"offset", offset},
            {"limit", limit},
            {"enableWatchFeedEntrypoint", true},
            {"includeEpisodeContentRatingsV2", true}
        };
        nlohmann::json j;
        if (graphql(kOpFetchPlaylist, vars, stop, j, err)) {
            if (parsers::parsePlaylist(j, canonical, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        std::string id = spotifyIdFromUri(canonical);
        nlohmann::json wj;
        ApiError webErr;
        if (!id.empty() && fetchWebApiJson("v1/playlists", "/v1/playlists/" + encodeUriComponent(id), stop, wj, webErr)) {
            SpotifyPlaylist res;
            res.uri = canonical;
            res.name = parsers::strAt(wj, "name");
            res.description = parsers::stripHtmlTags(parsers::strAt(wj, "description"));
            if (auto on = parsers::ptr(wj, {"owner", "display_name"}); on && on->is_string()) res.owner = on->get<std::string>();
            res.imageUrl = parsers::pickImage(parsers::ptr(wj, {"images"}));
            res.followers = parsers::u64Loose(parsers::ptr(wj, {"followers", "total"}));
            res.totalCount = parsers::u64Loose(parsers::ptr(wj, {"tracks", "total"}));
            if (auto arr = parsers::ptr(wj, {"tracks", "items"}); arr && arr->is_array()) {
                for (const auto& row : *arr) {
                    if (auto t = parsers::ptr(row, {"track"})) {
                        if (!t->is_object()) continue;
                        auto it = parsers::parseWebTrack(*t);
                        if (!it.title.empty()) res.items.push_back(std::move(it));
                    }
                }
            }
            out = std::move(res);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchAlbum(std::string_view uri, uint64_t offset, uint64_t limit,
                    std::stop_token stop, SpotifyAlbum& out, ApiError& err) {
        nlohmann::json vars{
            {"uri", std::string(uri)},
            {"locale", ""},
            {"offset", offset},
            {"limit", limit}
        };
        nlohmann::json j;
        if (graphqlWithHeaders(kOpGetAlbum, vars, {{"spotify-app-version", "896000000"}}, stop, j, err)) {
            if (parsers::parseAlbum(j, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        std::string id = spotifyIdFromUri(uri);
        nlohmann::json wj;
        ApiError webErr;
        if (!id.empty() && fetchWebApiJson("v1/albums", "/v1/albums/" + encodeUriComponent(id), stop, wj, webErr)) {
            SpotifyAlbum res;
            res.uri = std::string(uri);
            res.name = parsers::strAt(wj, "name");
            res.artist = parsers::joinArtists(wj);
            res.imageUrl = parsers::pickImage(parsers::ptr(wj, {"images"}));
            res.releaseKind = parsers::strAt(wj, "album_type");
            res.label = parsers::strAt(wj, "label");
            res.totalTracks = parsers::u64Loose(parsers::ptr(wj, {"total_tracks"}));
            auto rd = parsers::strAt(wj, "release_date");
            if (rd.size() >= 4) {
                uint32_t y = 0;
                if (std::from_chars(rd.data(), rd.data() + 4, y).ec == std::errc{}) res.year = y;
            }
            if (auto arr = parsers::ptr(wj, {"tracks", "items"}); arr && arr->is_array()) {
                for (const auto& t : *arr) {
                    auto it = parsers::parseWebTrack(t);
                    it.album = res.name;
                    it.albumUri = res.uri;
                    it.imageUrl = res.imageUrl;
                    if (!it.title.empty()) res.tracks.push_back(std::move(it));
                }
            }
            out = std::move(res);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchArtist(std::string_view uri, std::stop_token stop, SpotifyArtist& out, ApiError& err) {
        nlohmann::json vars{
            {"uri", std::string(uri)},
            {"locale", ""},
            {"preReleaseV2", true},
            {"includeMusicVideoPreviews", false}
        };
        nlohmann::json j;
        if (graphqlWithHeaders(kOpArtistOverview, vars, {{"spotify-app-version", "896000000"}}, stop, j, err)) {
            if (parsers::parseArtist(j, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        std::string id = spotifyIdFromUri(uri);
        nlohmann::json wj, topJ;
        ApiError webErr;
        if (!id.empty() && fetchWebApiJson("v1/artists", "/v1/artists/" + encodeUriComponent(id), stop, wj, webErr)) {
            SpotifyArtist res;
            res.uri = std::string(uri);
            res.name = parsers::strAt(wj, "name");
            res.imageUrl = parsers::pickImage(parsers::ptr(wj, {"images"}));
            res.followers = parsers::u64Loose(parsers::ptr(wj, {"followers", "total"}));
            if (fetchWebApiJson("v1/artists/top-tracks", "/v1/artists/" + encodeUriComponent(id) + "/top-tracks", stop, topJ, webErr)) {
                if (auto arr = parsers::ptr(topJ, {"tracks"}); arr && arr->is_array()) {
                    for (const auto& t : *arr) {
                        auto it = parsers::parseWebTrack(t);
                        if (!it.title.empty()) res.topTracks.push_back(std::move(it));
                    }
                }
            }
            out = std::move(res);
            err = ApiError::none();
            return true;
        }
        err = pfErr;
        return false;
    }

    bool fetchTopContent(TimeRange range, uint64_t limit, std::stop_token stop,
                         SpotifyTopContent& out, ApiError& err) {
        std::string apiRange(timeRangeApi(range));
        nlohmann::json vars{
            {"includeTopArtists", true},
            {"topArtistsInput", {{"offset", 0}, {"limit", limit}, {"sortBy", "AFFINITY"}, {"timeRange", apiRange}}},
            {"includeTopTracks", true},
            {"topTracksInput", {{"offset", 0}, {"limit", limit}, {"sortBy", "AFFINITY"}, {"timeRange", apiRange}}}
        };
        nlohmann::json j;
        if (graphql(kOpUserTopContent, vars, stop, j, err)) {
            if (parsers::parseTopContent(j, range, out, err)) return true;
        }
        if (err.kind == ErrorKind::Cancelled || err.kind == ErrorKind::SessionRevoked ||
            err.kind == ErrorKind::MissingSession || err.kind == ErrorKind::Offline) return false;
        const ApiError pfErr = err;
        SpotifyTopContent res;
        res.range = range;
        std::string webRange(timeRangeWebApi(range));
        nlohmann::json tj, aj;
        ApiError webErr;
        bool gotAny = false;
        if (fetchWebApiJson("v1/me/top/tracks",
                            "/v1/me/top/tracks?time_range=" + webRange + "&limit=" + std::to_string(std::clamp<uint64_t>(limit, 1, 50)),
                            stop, tj, webErr)) {
            gotAny = true;
            if (auto arr = parsers::ptr(tj, {"items"}); arr && arr->is_array()) {
                for (const auto& t : *arr) {
                    auto it = parsers::parseWebTrack(t);
                    if (!it.title.empty()) res.tracks.push_back(std::move(it));
                }
            }
        }
        if (webErr.kind == ErrorKind::Cancelled) { err = webErr; return false; }
        if (fetchWebApiJson("v1/me/top/artists",
                            "/v1/me/top/artists?time_range=" + webRange + "&limit=" + std::to_string(std::clamp<uint64_t>(limit, 1, 50)),
                            stop, aj, webErr)) {
            gotAny = true;
            if (auto arr = parsers::ptr(aj, {"items"}); arr && arr->is_array()) {
                for (const auto& a : *arr) {
                    auto it = parsers::parseWebArtist(a);
                    if (!it.title.empty()) res.artists.push_back(std::move(it));
                }
            }
        }
        if (gotAny) { out = std::move(res); err = ApiError::none(); return true; }
        err = pfErr;
        return false;
    }

    bool fetchWhatsNew(NewsKind kind, std::stop_token stop,
                       std::vector<SpotifyNewsItem>& out, ApiError& err) {
        nlohmann::json types = nlohmann::json::array();
        if (kind == NewsKind::Music) types.push_back("ALBUM");
        else if (kind == NewsKind::Episodes) types.push_back("EPISODE");
        nlohmann::json vars{
            {"offset", 0},
            {"limit", 40},
            {"onlyUnPlayedItems", false},
            {"includedContentTypes", std::move(types)},
            {"includeEpisodeContentRatingsV2", false}
        };
        nlohmann::json j;
        if (!graphql(kOpWhatsNew, vars, stop, j, err)) return false;
        return parsers::parseWhatsNew(j, out, err);
    }

    bool fetchRadio(std::string_view seedUri, std::stop_token stop,
                    std::string& outPlaylistUri, ApiError& err) {
        std::string url = trimEndSlash(config_.spclientBase) +
                          "/inspiredby-mix/v2/seed_to_playlist/" + std::string(seedUri) +
                          "?response-format=json";
        std::vector<std::pair<std::string, std::string>> headers{{"Accept", "application/json"}};
        HttpResponse resp;
        if (!sendInternal("inspiredby-mix", url, "GET", headers, {}, true, true, true, stop, resp, err)) return false;
        try {
            auto j = nlohmann::json::parse(resp.body);
            auto uri = parsers::ptr(j, {"mediaItems"});
            if (uri && uri->is_array() && !uri->empty() && (*uri)[0].is_object()) {
                outPlaylistUri = parsers::strAt((*uri)[0], "uri");
            }
            if (outPlaylistUri.empty()) {
                err = ApiError::make(ErrorKind::Decode, "Spotify radio returned no playlist.");
                return false;
            }
            return true;
        } catch (...) {
            err = ApiError::make(ErrorKind::Decode, "Invalid JSON from Spotify radio.");
            return false;
        }
    }

    bool fetchLyrics(std::string_view trackUri, std::string_view imageUrl,
                     std::stop_token stop, SpotifyLyrics& out, ApiError& err) {
        std::string id = spotifyIdFromUri(trackUri);
        if (id.empty()) { err = ApiError::make(ErrorKind::InvalidInput, "Empty track id."); return false; }
        std::string path = "/color-lyrics/v2/track/" + encodeUriComponent(id);
        if (!imageUrl.empty()) path += "/image/" + encodeUriComponent(imageUrl);
        path += "?format=json&vocalRemoval=false&market=from_token";
        std::string url = trimEndSlash(config_.spclientBase) + path;
        std::vector<std::pair<std::string, std::string>> headers{{"Accept", "application/json"}};
        HttpResponse resp;
        if (!sendInternal("color-lyrics", url, "GET", headers, {}, true, true, true, stop, resp, err)) return false;
        try {
            auto j = nlohmann::json::parse(resp.body);
            return parsers::parseLyrics(j, out, err);
        } catch (...) {
            err = ApiError::make(ErrorKind::Decode, "Invalid JSON from Spotify color-lyrics.");
            return false;
        }
    }

    bool setLibrarySaved(const std::vector<std::string>& uris, bool save,
                         std::stop_token stop, ApiError& err) {
        if (uris.empty()) return true;
        nlohmann::json vars{{"libraryItemUris", uris}};
        if (save) vars["interactionId"] = nullptr;
        nlohmann::json j;
        return graphql(save ? kOpAddToLibrary : kOpRemoveFromLibrary, vars, stop, j, err);
    }

    std::string fetchArtworkBytes(std::string_view url, std::stop_token stop) const {
        if (!isSafeSpotifyArtworkUrl(url) || stop.stop_requested()) return {};
        HttpRequest req;
        req.url = std::string(url);
        req.method = "GET";
        req.headers = {
            {"Accept", "image/jpeg,image/png,image/webp"},
            {"User-Agent", std::string(kDefaultUserAgent)}
        };
        req.maxBytes = 4 * 1024 * 1024;
        req.stop = stop;
        auto res = config_.http(req);
        if (res.status != 200 || res.cancelled || res.networkError || res.offline) return {};
        return std::move(res.body);
    }
};

} // namespace yada::spotify
