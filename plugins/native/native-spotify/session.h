// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "error.h"
#include "http.h"
#include "vault.h"
#include <winhttp.h>
#include <nlohmann/json.hpp>
#include <atomic>
#include <charconv>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <mutex>
#include <optional>
#include <stop_token>
#include <string>
#include <string_view>

namespace yada::spotify {

// Public desktop client ID and endpoints matching Gravify (never touches official Spotify files).
inline constexpr std::string_view kSpotifyClientId = "65b708073fc0480ea92a077233ca87bd";
inline constexpr std::string_view kDefaultAccountsBase = "https://accounts.spotify.com";
inline constexpr std::string_view kDefaultUserAgent = "Spotify/1.3.14.3042";
inline constexpr std::string_view kProductMutexName = "Local\\YadaSpotifySessionRefresh";
inline constexpr pm::View kVaultPurpose = L"YadaMusic Spotify session v1";
inline constexpr std::string_view kDefaultDeviceScopes =
    "streaming "
    "playlist-read-private playlist-modify-private playlist-modify-public "
    "ugc-image-upload user-read-private user-read-email "
    "user-library-read user-library-modify "
    "user-follow-read user-follow-modify "
    "user-read-playback-state user-modify-playback-state app-remote-control";
inline constexpr uint64_t kSlowDownIncrementMs = 5000;
inline constexpr uint64_t kRefreshTimeoutMs = 45000;

inline uint64_t nowUnixMs() noexcept {
    using namespace std::chrono;
    return static_cast<uint64_t>(duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count());
}

// RFC 3986 percent-encoding (leaves A-Z a-z 0-9 - _ . ~ unencoded).
inline std::string formEncode(std::string_view input) {
    static constexpr char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(input.size() + 16);
    for (unsigned char c : input) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<char>(c));
        } else {
            out.push_back('%');
            out.push_back(hex[c >> 4]);
            out.push_back(hex[c & 0x0Fu]);
        }
    }
    return out;
}

inline std::string trimEndSlash(std::string_view s) {
    while (!s.empty() && s.back() == '/') s.remove_suffix(1);
    return std::string(s);
}

// Validates that a verification URL points strictly to HTTPS on a Spotify host.
inline bool isSpotifyVerificationUrl(std::string_view url) {
    if (url.empty() || url.size() > 1024 || !url.starts_with("https://")) return false;
    if (url.find_first_of("\r\n\t \"'<>\\") != std::string_view::npos) return false;
    auto wideUrl = pm::wide(url);
    auto host = pm::Http::host(wideUrl);
    if (host.empty()) return false;
    return host == L"spotify.com" || host == L"www.spotify.com" || host == L"accounts.spotify.com";
}

// Lightweight HTTP response carrying Retry-After for Gravify-style transport handling.
struct HttpRequest {
    std::string url;
    std::string method = "GET";
    std::vector<std::pair<std::string, std::string>> headers;
    std::string body;
    size_t maxBytes = 4 * 1024 * 1024;
    std::stop_token stop{};
};

struct HttpResponse {
    unsigned status = 0;
    std::string body;
    std::string retryAfter;
    bool networkError = false;
    bool offline = false;
    bool cancelled = false;
    std::string error;
};

using HttpFn = std::function<HttpResponse(const HttpRequest&)>;

inline HttpResponse defaultHttpSend(const HttpRequest& req) {
    HttpResponse res;
    if (req.stop.stop_requested()) {
        res.cancelled = true;
        res.error = "Request cancelled.";
        return res;
    }
    if (GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE", nullptr, 0)) {
        res.offline = true;
        res.error = "Network access is disabled in offline mode.";
        return res;
    }
    if (req.url.empty() || req.url.size() > 16384 ||
        req.url.find_first_of("\r\n\\") != std::string::npos || req.url.find('\0') != std::string::npos) {
        res.networkError = true;
        res.error = "Invalid URL.";
        return res;
    }

    auto wideUrl = pm::wide(req.url);
    URL_COMPONENTS spec{};
    spec.dwStructSize = sizeof(spec);
    spec.dwHostNameLength = spec.dwUrlPathLength = spec.dwExtraInfoLength =
        spec.dwUserNameLength = spec.dwPasswordLength = DWORD(-1);
    if (!WinHttpCrackUrl(wideUrl.c_str(), DWORD(wideUrl.size()), 0, &spec) ||
        !spec.dwHostNameLength || spec.dwUserNameLength || spec.dwPasswordLength) {
        res.networkError = true;
        res.error = "Use an HTTPS URL without embedded credentials.";
        return res;
    }
    pm::Str host(spec.lpszHostName, spec.dwHostNameLength);
    CharLowerBuffW(host.data(), DWORD(host.size()));
    while (!host.empty() && host.back() == L'.') host.pop_back();
    const bool secure = (spec.nScheme == INTERNET_SCHEME_HTTPS);
    if (host.empty() || (!secure && !(spec.nScheme == INTERNET_SCHEME_HTTP && host == L"127.0.0.1"))) {
        res.networkError = true;
        res.error = "Use HTTPS for remote Spotify connections.";
        return res;
    }
    pm::Str path = spec.dwUrlPathLength ? pm::Str(spec.lpszUrlPath, spec.dwUrlPathLength) : pm::Str(L"/");
    if (spec.dwExtraInfoLength) path.append(spec.lpszExtraInfo, spec.dwExtraInfoLength);
    if (auto hash = path.find(L'#'); hash != pm::Str::npos) path.resize(hash);

    // Strip any duplicate User-Agent header because the session sets Spotify's User-Agent directly.
    // Also detect whether the caller supplied Accept-Encoding explicitly.
    pm::Str hdrs;
    bool hasAcceptEncoding = false;
    bool hasRange = false;
    for (const auto& [k, v] : req.headers) {
        if (k.find_first_of("\r\n:") != std::string::npos || v.find_first_of("\r\n") != std::string::npos) continue;
        auto lk = toLowerAscii(k);
        if (lk == "user-agent") continue;
        if (lk == "accept-encoding") hasAcceptEncoding = true;
        if (lk == "range") hasRange = true;
        hdrs += pm::wide(k);
        hdrs += L": ";
        hdrs += pm::wide(v);
        hdrs += L"\r\n";
    }

    // Dedicated WinHTTP session with Spotify's desktop User-Agent (mirrors Gravify's LiveTransport).
    struct WinHttpHandle {
        HINTERNET h = nullptr;
        WinHttpHandle() = default;
        WinHttpHandle(const WinHttpHandle&) = delete;
        ~WinHttpHandle() { if (h) WinHttpCloseHandle(h); }
        operator HINTERNET() const noexcept { return h; }
    };
    struct SpotifyHttpSession : WinHttpHandle {
        struct Origin { pm::Str host; INTERNET_PORT port; std::shared_ptr<WinHttpHandle> handle; };
        std::mutex mu;
        std::vector<Origin> pool;
        SpotifyHttpSession() {
            h = WinHttpOpen(pm::wide(kDefaultUserAgent).c_str(),
                            WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, WINHTTP_FLAG_ASYNC);
            if (h) {
                WinHttpSetTimeouts(h, 5000, 8000, 12000, 20000);
#ifdef WINHTTP_OPTION_ENABLE_HTTP_PROTOCOL
                DWORD http2 = WINHTTP_PROTOCOL_FLAG_HTTP2;
                WinHttpSetOption(h, WINHTTP_OPTION_ENABLE_HTTP_PROTOCOL, &http2, sizeof(http2));
#endif
            }
        }
        std::shared_ptr<WinHttpHandle> connect(const pm::Str& targetHost, INTERNET_PORT port) {
            if (!h) return {};
            std::scoped_lock lock(mu);
            for (const auto& entry : pool) {
                if (entry.host == targetHost && entry.port == port) return entry.handle;
            }
            auto conn = std::make_shared<WinHttpHandle>();
            conn->h = WinHttpConnect(h, targetHost.c_str(), port, 0);
            if (!conn->h) return {};
            if (pool.size() == 8) pool.erase(pool.begin());
            pool.push_back({targetHost, port, conn});
            return conn;
        }
    };
    struct Callbacks {
        HANDLE signal = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        std::atomic<DWORD> result{0}, count{0};
        std::string body;
        pm::Str headers;
        std::array<char, 65536> buf{};
        ~Callbacks() {
            if (!headers.empty()) SecureZeroMemory(headers.data(), headers.size() * sizeof(wchar_t));
            if (!body.empty()) SecureZeroMemory(body.data(), body.size());
            SecureZeroMemory(buf.data(), buf.size());
            if (signal) CloseHandle(signal);
        }
        static void CALLBACK status(HINTERNET, DWORD_PTR context, DWORD code, void*, DWORD len) noexcept {
            auto* c = reinterpret_cast<Callbacks*>(context);
            if (!c) return;
            if (code == WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING) { delete c; return; }
            if (code == WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE ||
                code == WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE ||
                code == WINHTTP_CALLBACK_STATUS_READ_COMPLETE ||
                code == WINHTTP_CALLBACK_STATUS_REQUEST_ERROR) {
                c->count = len;
                c->result = code;
                if (c->signal) SetEvent(c->signal);
            }
        }
    };
    auto queryHeader = [](HINTERNET handle, DWORD key) -> pm::Str {
        DWORD size = 0;
        WinHttpQueryHeaders(handle, key, nullptr, nullptr, &size, nullptr);
        if (size <= sizeof(wchar_t) || size > 65536) return {};
        pm::Str out(size / sizeof(wchar_t), L'\0');
        if (!WinHttpQueryHeaders(handle, key, nullptr, out.data(), &size, nullptr)) return {};
        out.resize(size / sizeof(wchar_t));
        while (!out.empty() && out.back() == L'\0') out.pop_back();
        return out;
    };

    static SpotifyHttpSession session;
    auto connection = session.connect(host, spec.nPort);
    if (!connection) {
        if (!hdrs.empty()) SecureZeroMemory(hdrs.data(), hdrs.size() * sizeof(wchar_t));
        res.networkError = true;
        res.error = "Could not open Spotify HTTPS connection.";
        return res;
    }
    WinHttpHandle request;
    auto wideMethod = pm::wide(req.method);
    request.h = WinHttpOpenRequest(*connection, wideMethod.c_str(), path.c_str(), nullptr, nullptr, nullptr,
                                   secure ? WINHTTP_FLAG_SECURE : 0);
    if (!request.h) {
        if (!hdrs.empty()) SecureZeroMemory(hdrs.data(), hdrs.size() * sizeof(wchar_t));
        res.networkError = true;
        res.error = "Could not create Spotify HTTP request.";
        return res;
    }
    DWORD disable = WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_AUTHENTICATION;
    if (!WinHttpSetOption(request.h, WINHTTP_OPTION_DISABLE_FEATURE, &disable, sizeof(disable))) {
        if (!hdrs.empty()) SecureZeroMemory(hdrs.data(), hdrs.size() * sizeof(wchar_t));
        res.networkError = true;
        res.error = "Could not configure Spotify HTTPS options.";
        return res;
    }
    if (!hasRange && !hasAcceptEncoding) {
        DWORD decompress = WINHTTP_DECOMPRESSION_FLAG_GZIP | WINHTTP_DECOMPRESSION_FLAG_DEFLATE;
        WinHttpSetOption(request.h, WINHTTP_OPTION_DECOMPRESSION, &decompress, sizeof(decompress));
    }

    auto* state = new Callbacks();
    state->body = req.body;
    state->headers = std::move(hdrs);
    DWORD_PTR ctx = reinterpret_cast<DWORD_PTR>(state);
    constexpr DWORD notify = WINHTTP_CALLBACK_FLAG_SENDREQUEST_COMPLETE |
                             WINHTTP_CALLBACK_FLAG_HEADERS_AVAILABLE |
                             WINHTTP_CALLBACK_FLAG_READ_COMPLETE |
                             WINHTTP_CALLBACK_FLAG_REQUEST_ERROR |
                             WINHTTP_CALLBACK_FLAG_HANDLES;
    if (!state->signal ||
        !WinHttpSetOption(request.h, WINHTTP_OPTION_CONTEXT_VALUE, &ctx, sizeof(ctx)) ||
        WinHttpSetStatusCallback(request.h, Callbacks::status, notify, 0) == WINHTTP_INVALID_STATUS_CALLBACK) {
        delete state;
        res.networkError = true;
        res.error = "Could not configure asynchronous Spotify HTTPS.";
        return res;
    }

    auto waitFor = [&](BOOL started, DWORD expected) -> bool {
        if (!started) return false;
        std::stop_callback cancel(req.stop, [state] { if (state->signal) SetEvent(state->signal); });
        DWORD r = WaitForSingleObject(state->signal, 25000);
        if (req.stop.stop_requested()) return false;
        return r == WAIT_OBJECT_0 && state->result.exchange(0) == expected;
    };

    const DWORD bodyLen = static_cast<DWORD>(state->body.size());
    const DWORD hdrLen = static_cast<DWORD>(state->headers.size());
    if (!waitFor(WinHttpSendRequest(request.h, hdrLen ? state->headers.c_str() : WINHTTP_NO_ADDITIONAL_HEADERS,
                                    hdrLen, bodyLen ? state->body.data() : WINHTTP_NO_REQUEST_DATA,
                                    bodyLen, bodyLen, ctx),
                 WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE) ||
        !waitFor(WinHttpReceiveResponse(request.h, nullptr), WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE)) {
        if (req.stop.stop_requested()) {
            res.cancelled = true;
            res.error = "Request cancelled.";
        } else {
            res.networkError = true;
            res.error = "Connection interrupted or timed out.";
        }
        return res;
    }

    DWORD statusSize = sizeof(res.status);
    if (!WinHttpQueryHeaders(request.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             nullptr, &res.status, &statusSize, nullptr)) {
        res.networkError = true;
        res.error = "Missing HTTP status from Spotify.";
        return res;
    }
    res.retryAfter = pm::utf8(queryHeader(request.h, WINHTTP_QUERY_RETRY_AFTER));
    for (;;) {
        if (req.stop.stop_requested()) {
            res.cancelled = true;
            res.error = "Request cancelled.";
            return res;
        }
        if (!waitFor(WinHttpReadData(request.h, state->buf.data(), DWORD(state->buf.size()), nullptr),
                     WINHTTP_CALLBACK_STATUS_READ_COMPLETE)) {
            if (req.stop.stop_requested()) {
                res.cancelled = true;
                res.error = "Request cancelled.";
            } else {
                res.networkError = true;
                res.error = "Interrupted while reading Spotify response.";
            }
            return res;
        }
        DWORD n = state->count.load();
        if (n == 0) break;
        if (n > req.maxBytes - res.body.size()) {
            res.networkError = true;
            res.error = "Response exceeded the size limit.";
            return res;
        }
        res.body.append(state->buf.data(), n);
    }
    return res;
}

// Parses HTTP Retry-After delta-seconds or IMF-fixdate into milliseconds.
inline std::optional<uint64_t> parseImfFixdateUnix(std::string_view input) {
    auto skipWs = [](std::string_view& s) {
        while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    };
    auto takeToken = [&](std::string_view& s) -> std::string_view {
        skipWs(s);
        size_t i = 0;
        while (i < s.size() && s[i] != ' ' && s[i] != '\t') ++i;
        auto tok = s.substr(0, i);
        s.remove_prefix(i);
        return tok;
    };
    auto parseUInt = [](std::string_view tok, uint64_t& out) {
        if (tok.empty()) return false;
        auto r = std::from_chars(tok.data(), tok.data() + tok.size(), out);
        return r.ec == std::errc{} && r.ptr == tok.data() + tok.size();
    };
    auto s = input;
    auto dow = takeToken(s);
    auto dayTok = takeToken(s);
    auto monTok = takeToken(s);
    auto yearTok = takeToken(s);
    auto timeTok = takeToken(s);
    auto tzTok = takeToken(s);
    skipWs(s);
    if (dow.empty() || !s.empty() || (tzTok != "GMT" && tzTok != "gmt")) return std::nullopt;
    uint64_t day = 0, year = 0;
    if (!parseUInt(dayTok, day) || !parseUInt(yearTok, year)) return std::nullopt;
    if (day == 0 || day > 31 || year < 1970 || year > 9999) return std::nullopt;
    unsigned month = 0;
    constexpr std::string_view months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    for (unsigned i = 0; i < 12; ++i) {
        if (monTok == months[i]) { month = i + 1; break; }
    }
    if (!month || timeTok.size() != 8 || timeTok[2] != ':' || timeTok[5] != ':') return std::nullopt;
    uint64_t hh = 0, mm = 0, ss = 0;
    if (!parseUInt(timeTok.substr(0, 2), hh) ||
        !parseUInt(timeTok.substr(3, 2), mm) ||
        !parseUInt(timeTok.substr(6, 2), ss)) return std::nullopt;
    if (hh >= 24 || mm >= 60 || ss >= 60) return std::nullopt;
    // Howard Hinnant civil-to-days algorithm.
    int64_t y = static_cast<int64_t>(year) - (month <= 2 ? 1 : 0);
    int64_t era = y / 400;
    uint64_t yoe = static_cast<uint64_t>(y - era * 400);
    uint64_t doy = (153 * (month > 2 ? month - 3 : month + 9) + 2) / 5 + day - 1;
    uint64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    int64_t days = era * 146097 + static_cast<int64_t>(doe) - 719468;
    if (days < 0) return std::nullopt;
    return static_cast<uint64_t>(days) * 86400ull + hh * 3600ull + mm * 60ull + ss;
}

inline std::optional<uint64_t> parseRetryAfterMs(std::string_view raw) {
    while (!raw.empty() && (raw.front() == ' ' || raw.front() == '\t' || raw.front() == '\r' || raw.front() == '\n'))
        raw.remove_prefix(1);
    while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\t' || raw.back() == '\r' || raw.back() == '\n'))
        raw.remove_suffix(1);
    if (raw.empty()) return std::nullopt;
    uint64_t secs = 0;
    auto r = std::from_chars(raw.data(), raw.data() + raw.size(), secs);
    if (r.ec == std::errc{} && r.ptr == raw.data() + raw.size()) {
        if (secs > 86400) secs = 86400;
        return secs * 1000ull;
    }
    if (auto target = parseImfFixdateUnix(raw)) {
        uint64_t nowSec = nowUnixMs() / 1000ull;
        return (*target > nowSec ? *target - nowSec : 0ull) * 1000ull;
    }
    return std::nullopt;
}

inline bool sleepInterruptible(uint64_t ms, std::stop_token stop) {
    constexpr uint64_t step = 80;
    uint64_t waited = 0;
    while (waited < ms) {
        if (stop.stop_requested()) return false;
        uint64_t chunk = std::min(step, ms - waited);
        Sleep(static_cast<DWORD>(chunk));
        waited += chunk;
    }
    return !stop.stop_requested();
}

// Persisted Spotify credentials. Secrets are redacted and zeroed on destruction.
struct StoredSession {
    SecretString accessToken;
    SecretString refreshToken;
    uint64_t expiresAtMs = 0;
    std::string scope;
    std::string username;

    bool isValidAt(uint64_t nowMs, uint64_t marginMs) const noexcept {
        if (accessToken.empty()) return false;
        uint64_t cutoff = nowMs > UINT64_MAX - marginMs ? UINT64_MAX : nowMs + marginMs;
        return expiresAtMs > cutoff;
    }
};

// Non-secret session summary safe to expose to UI threads and diagnostics.
struct SessionInfo {
    bool hasSession = false;
    bool hasRefreshToken = false;
    bool pendingPersist = false;
    uint64_t expiresAtMs = 0;
    uint64_t signInNumber = 0;
    uint64_t refreshCount = 0;
    std::string username;
    std::string scope;
};

enum class PersistStage {
    BeforeStageWrite,
    AfterStageVerifiedBeforeReplace,
    AfterReplaceBeforeBackupDelete
};

struct SessionConfig {
    pm::fs::path dataDir;
    std::string mutexName = std::string(kProductMutexName);
    std::string accountsBase = std::string(kDefaultAccountsBase);
    std::string clientId = std::string(kSpotifyClientId);
    std::string userAgent = std::string(kDefaultUserAgent);
    uint64_t refreshMarginMs = 60000;
    uint64_t lockTimeoutMs = 60000;
    HttpFn http = defaultHttpSend;
    std::function<uint64_t()> clockMs = nowUnixMs;
    std::function<ApiError(PersistStage)> persistHook;

    pm::fs::path sessionPath() const { return dataDir / L"session.dat"; }
    pm::fs::path stagedPath() const { return dataDir / L"session.dat.new"; }
    pm::fs::path backupPath() const { return dataDir / L"session.dat.prev"; }
};

// Synchronous Win32 named mutex guard (thread-affinity safe because acquisition
// and release execute strictly on the same worker thread).
class NamedMutexGuard {
    HANDLE handle_ = nullptr;
    bool abandoned_ = false;
public:
    NamedMutexGuard() = default;
    NamedMutexGuard(const NamedMutexGuard&) = delete;
    NamedMutexGuard& operator=(const NamedMutexGuard&) = delete;
    NamedMutexGuard(NamedMutexGuard&& other) noexcept
        : handle_(std::exchange(other.handle_, nullptr)), abandoned_(other.abandoned_) {}
    NamedMutexGuard& operator=(NamedMutexGuard&& other) noexcept {
        if (this != &other) {
            release();
            handle_ = std::exchange(other.handle_, nullptr);
            abandoned_ = other.abandoned_;
        }
        return *this;
    }
    ~NamedMutexGuard() { release(); }

    void release() noexcept {
        if (handle_) {
            ReleaseMutex(handle_);
            CloseHandle(handle_);
            handle_ = nullptr;
        }
    }
    bool acquired() const noexcept { return handle_ != nullptr; }
    bool wasAbandoned() const noexcept { return abandoned_; }

    static bool acquire(std::string_view name, uint64_t timeoutMs, NamedMutexGuard& out, ApiError& err) {
        auto wideName = pm::wide(name);
        HANDLE h = CreateMutexW(nullptr, FALSE, wideName.c_str());
        if (!h) {
            err = ApiError::make(ErrorKind::SessionLock, "CreateMutexW failed.");
            return false;
        }
        DWORD waitMs = timeoutMs >= INFINITE ? (INFINITE - 1) : static_cast<DWORD>(timeoutMs);
        DWORD rc = WaitForSingleObject(h, waitMs);
        if (rc == WAIT_OBJECT_0 || rc == WAIT_ABANDONED) {
            out.release();
            out.handle_ = h;
            out.abandoned_ = (rc == WAIT_ABANDONED);
            return true;
        }
        CloseHandle(h);
        if (rc == WAIT_TIMEOUT) {
            err = ApiError::make(ErrorKind::SessionLock, "Timed out waiting for session refresh lock.");
        } else {
            err = ApiError::make(ErrorKind::SessionLock, "WaitForSingleObject failed for session lock.");
        }
        return false;
    }
};

namespace detail {

inline bool encodeSession(const StoredSession& session, std::string& outBytes, ApiError& err) {
    nlohmann::json j{
        {"access_token", session.accessToken.expose()},
        {"refresh_token", session.refreshToken.expose()},
        {"expires_at_ms", session.expiresAtMs},
        {"scope", session.scope},
        {"username", session.username}
    };
    std::string plain = j.dump();
    try {
        outBytes = pm::vault::seal(plain, kVaultPurpose);
        SecureZeroMemory(plain.data(), plain.size());
        return true;
    } catch (const std::exception& e) {
        SecureZeroMemory(plain.data(), plain.size());
        err = ApiError::make(ErrorKind::SessionStorage, std::string("DPAPI protect failed: ") + e.what());
        return false;
    }
}

inline bool decodeSession(std::string_view sealed, StoredSession& out, ApiError& err) {
    std::string plain;
    try {
        plain = pm::vault::open(sealed, kVaultPurpose);
    } catch (const std::exception& e) {
        err = ApiError::make(ErrorKind::SessionStorage, std::string("DPAPI unprotect failed: ") + e.what());
        return false;
    }
    try {
        auto j = nlohmann::json::parse(plain);
        SecureZeroMemory(plain.data(), plain.size());
        if (!j.is_object()) {
            err = ApiError::make(ErrorKind::SessionStorage, "Corrupt Spotify session payload.");
            return false;
        }
        StoredSession s;
        s.accessToken = SecretString(j.value("access_token", std::string{}));
        s.refreshToken = SecretString(j.value("refresh_token", std::string{}));
        s.expiresAtMs = j.value("expires_at_ms", uint64_t{0});
        s.scope = j.value("scope", std::string{});
        s.username = j.value("username", std::string{});
        out = std::move(s);
        return true;
    } catch (...) {
        SecureZeroMemory(plain.data(), plain.size());
        err = ApiError::make(ErrorKind::SessionStorage, "Corrupt Spotify session JSON.");
        return false;
    }
}

inline bool verifyEncodedMatches(std::string_view bytes, const StoredSession& expected, ApiError& err) {
    StoredSession decoded;
    if (!decodeSession(bytes, decoded, err)) return false;
    if (decoded.accessToken != expected.accessToken ||
        decoded.refreshToken != expected.refreshToken ||
        decoded.expiresAtMs != expected.expiresAtMs ||
        decoded.username != expected.username ||
        decoded.scope != expected.scope) {
        err = ApiError::make(ErrorKind::SessionStorage, "Session verification mismatch after encoding.");
        return false;
    }
    return true;
}

inline bool readAllBytes(const pm::fs::path& path, std::optional<std::string>& out, ApiError& err) {
    out.reset();
    for (int attempt = 0; attempt < 6; ++attempt) {
        std::error_code ec;
        if (!pm::fs::exists(path, ec)) {
            if (ec) {
                err = ApiError::make(ErrorKind::SessionStorage, "Cannot inspect session file.");
                return false;
            }
            return true; // Not found -> out remains nullopt.
        }
        std::ifstream in(path, std::ios::binary | std::ios::ate);
        if (in) {
            auto size = in.tellg();
            if (size < 0 || size > 1024 * 1024) {
                out = std::string{}; // Unusable content, let recovery handle backup.
                return true;
            }
            std::string buf(static_cast<size_t>(size), '\0');
            in.seekg(0);
            if (size == 0 || in.read(buf.data(), size)) {
                out = std::move(buf);
                return true;
            }
        }
        if (attempt < 5) Sleep(40);
    }
    err = ApiError::make(ErrorKind::SessionStorage, "Cannot open existing Spotify session file.");
    return false;
}

inline bool writeAndFlushFile(const pm::fs::path& path, std::string_view bytes, ApiError& err) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_WRITE_THROUGH, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        err = ApiError::make(ErrorKind::SessionStorage, "Failed to open staged session file for writing.");
        return false;
    }
    DWORD total = 0;
    while (total < bytes.size()) {
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(bytes.size() - total, 65536));
        DWORD written = 0;
        if (!WriteFile(h, bytes.data() + total, chunk, &written, nullptr) || written == 0) {
            CloseHandle(h);
            err = ApiError::make(ErrorKind::SessionStorage, "Failed writing Spotify session file.");
            return false;
        }
        total += written;
    }
    if (!FlushFileBuffers(h)) {
        CloseHandle(h);
        err = ApiError::make(ErrorKind::SessionStorage, "Failed flushing Spotify session file.");
        return false;
    }
    CloseHandle(h);
    return true;
}

inline bool atomicReplace(const pm::fs::path& src, const pm::fs::path& dst, ApiError& err) {
    for (int attempt = 0; attempt < 5; ++attempt) {
        if (MoveFileExW(src.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
        DWORD code = GetLastError();
        if (attempt == 4 || (code != ERROR_SHARING_VIOLATION && code != ERROR_LOCK_VIOLATION && code != ERROR_ACCESS_DENIED))
            break;
        Sleep(10u << attempt);
    }
    err = ApiError::make(ErrorKind::SessionStorage, "Atomic session replace failed.");
    return false;
}

inline bool tryReadSessionFile(const pm::fs::path& path, std::optional<StoredSession>& out, ApiError& err) {
    out.reset();
    std::optional<std::string> raw;
    if (!readAllBytes(path, raw, err)) return false;
    if (!raw || raw->empty()) return true;
    StoredSession parsed;
    ApiError decodeErr;
    if (!decodeSession(*raw, parsed, decodeErr)) return true; // Corrupt file treated as unusable for recovery.
    if (parsed.refreshToken.empty() && parsed.accessToken.empty()) return true;
    out = std::move(parsed);
    return true;
}

// Crash-safe atomic persistence matching Gravify's persist_session_atomic().
inline bool persistSessionAtomic(const SessionConfig& cfg, const StoredSession& session, ApiError& err) {
    std::error_code ec;
    pm::fs::create_directories(cfg.dataDir, ec);
    if (ec) {
        err = ApiError::make(ErrorKind::SessionStorage, "Failed to create Spotify session directory.");
        return false;
    }
    std::string encoded;
    if (!encodeSession(session, encoded, err)) return false;
    if (!verifyEncodedMatches(encoded, session, err)) return false;

    if (cfg.persistHook) {
        if (auto hookErr = cfg.persistHook(PersistStage::BeforeStageWrite)) { err = hookErr; return false; }
    }
    const auto staged = cfg.stagedPath();
    const auto live = cfg.sessionPath();
    const auto backup = cfg.backupPath();

    if (!writeAndFlushFile(staged, encoded, err)) return false;

    std::optional<std::string> stagedRead;
    if (!readAllBytes(staged, stagedRead, err) || !stagedRead) {
        if (!err) err = ApiError::make(ErrorKind::SessionStorage, "Failed reading back staged session.");
        return false;
    }
    if (!verifyEncodedMatches(*stagedRead, session, err)) return false;

    if (cfg.persistHook) {
        if (auto hookErr = cfg.persistHook(PersistStage::AfterStageVerifiedBeforeReplace)) { err = hookErr; return false; }
    }
    if (pm::fs::exists(live, ec) && !ec) {
        std::optional<std::string> prevBytes;
        if (!readAllBytes(live, prevBytes, err)) return false;
        if (prevBytes && !prevBytes->empty()) {
            if (!writeAndFlushFile(backup, *prevBytes, err)) return false;
        }
    }
    if (!atomicReplace(staged, live, err)) return false;

    std::optional<std::string> liveRead;
    if (!readAllBytes(live, liveRead, err) || !liveRead) {
        if (!err) err = ApiError::make(ErrorKind::SessionStorage, "Failed verifying replaced session file.");
        return false;
    }
    if (!verifyEncodedMatches(*liveRead, session, err)) return false;

    if (cfg.persistHook) {
        if (auto hookErr = cfg.persistHook(PersistStage::AfterReplaceBeforeBackupDelete)) { err = hookErr; return false; }
    }
    pm::fs::remove(backup, ec);
    return true;
}

// Crash recovery matching Gravify's read_session_with_recovery().
inline bool readSessionWithRecovery(const SessionConfig& cfg, std::optional<StoredSession>& out, ApiError& err) {
    out.reset();
    const auto livePath = cfg.sessionPath();
    const auto stagedPath = cfg.stagedPath();
    const auto backupPath = cfg.backupPath();

    std::optional<StoredSession> live, staged, backup;
    if (!tryReadSessionFile(livePath, live, err)) return false;
    if (!tryReadSessionFile(stagedPath, staged, err)) return false;
    if (!tryReadSessionFile(backupPath, backup, err)) return false;

    std::error_code ec;
    if (staged) {
        bool promote = false;
        if (!live) {
            promote = true;
        } else {
            bool differs = (staged->refreshToken != live->refreshToken) || (staged->accessToken != live->accessToken);
            auto stTime = pm::fs::last_write_time(stagedPath, ec);
            bool hasSt = !ec;
            ec.clear();
            auto ltTime = pm::fs::last_write_time(livePath, ec);
            bool hasLt = !ec;
            ec.clear();
            bool notOlder = (hasSt && hasLt) ? (stTime >= ltTime) : (staged->expiresAtMs >= live->expiresAtMs);
            promote = differs && (notOlder || staged->expiresAtMs >= live->expiresAtMs);
        }
        if (promote) {
            ApiError repErr;
            if (atomicReplace(stagedPath, livePath, repErr)) {
                pm::fs::remove(backupPath, ec);
            }
            out = std::move(staged);
            return true;
        }
        pm::fs::remove(stagedPath, ec);
    } else if (pm::fs::exists(stagedPath, ec) && !ec) {
        pm::fs::remove(stagedPath, ec);
    }

    if (live) {
        if (pm::fs::exists(backupPath, ec) && !ec) pm::fs::remove(backupPath, ec);
        out = std::move(live);
        return true;
    }

    if (backup) {
        std::optional<std::string> rawBackup;
        ApiError readErr;
        if (readAllBytes(backupPath, rawBackup, readErr) && rawBackup && !rawBackup->empty()) {
            ApiError writeErr;
            writeAndFlushFile(livePath, *rawBackup, writeErr);
        }
        out = std::move(backup);
        return true;
    }
    return true;
}

} // namespace detail

// Manages rotating Spotify OAuth sessions with DPAPI protection, atomic persistence,
// and cross-process locking (single-flight refresh token rotation).
class SessionManager {
    SessionConfig config_;
    mutable std::mutex mu_;
    std::optional<StoredSession> session_;
    bool pendingPersist_ = false;
    std::atomic<uint64_t> signInNumber_{0};
    std::atomic<uint64_t> refreshCount_{0};

    bool isNotDiskLocked(const std::optional<StoredSession>& disk) const {
        if (!session_) return false;
        if (!disk) return true;
        return disk->refreshToken != session_->refreshToken;
    }

    bool refreshNow(std::optional<std::string_view> failedToken, bool force,
                    std::stop_token stop, SecretString& outToken, ApiError& err) {
        std::lock_guard lock(mu_);
        NamedMutexGuard guard;
        if (!NamedMutexGuard::acquire(config_.mutexName, config_.lockTimeoutMs, guard, err)) return false;

        // Retry persisting a rotated in-memory token before consulting disk.
        if (pendingPersist_ && session_) {
            ApiError pErr;
            if (detail::persistSessionAtomic(config_, *session_, pErr)) {
                pendingPersist_ = false;
            }
            bool matchesFailed = failedToken && (*failedToken == session_->accessToken.expose());
            if (!force && !matchesFailed && session_->isValidAt(config_.clockMs(), config_.refreshMarginMs)) {
                outToken = session_->accessToken;
                return true;
            }
        }

        // Re-read disk inside the cross-process mutex so another process's refresh is picked up.
        std::optional<StoredSession> disk;
        if (!detail::readSessionWithRecovery(config_, disk, err)) return false;
        if (!pendingPersist_ && disk && isNotDiskLocked(disk)) {
            signInNumber_.fetch_add(1, std::memory_order_acq_rel);
        }

        std::optional<StoredSession> current = pendingPersist_
            ? (session_ ? session_ : disk)
            : (disk ? disk : session_);
        if (!current) {
            err = ApiError::missingSession();
            return false;
        }

        const uint64_t now = config_.clockMs();
        bool anotherRefreshed = false;
        if (!force) {
            if (failedToken) {
                anotherRefreshed = (current->accessToken.expose() != *failedToken) &&
                                   current->isValidAt(now, config_.refreshMarginMs);
            } else {
                anotherRefreshed = current->isValidAt(now, config_.refreshMarginMs);
            }
        }
        if (anotherRefreshed) {
            session_ = current;
            outToken = current->accessToken;
            return true;
        }

        if (current->refreshToken.empty()) {
            err = ApiError::missingSession();
            return false;
        }

        if (stop.stop_requested()) {
            err = ApiError::cancelled();
            return false;
        }

        SecretString newAccess;
        std::optional<SecretString> rotatedRefresh;
        std::optional<std::string> newScope;
        uint64_t expiresInSec = 3600;
        if (!exchangeRefreshToken(current->refreshToken, stop, newAccess, rotatedRefresh, newScope, expiresInSec, err)) {
            return false;
        }

        current->accessToken = std::move(newAccess);
        if (rotatedRefresh && !rotatedRefresh->empty()) {
            current->refreshToken = std::move(*rotatedRefresh);
        }
        if (newScope) {
            current->scope = std::move(*newScope);
        }
        uint64_t lifetimeMs = std::max<uint64_t>(expiresInSec * 1000ull, 60000ull);
        current->expiresAtMs = config_.clockMs() + lifetimeMs;

        // CRITICAL: store rotated token in memory BEFORE touching disk so a write failure never loses it.
        session_ = current;
        pendingPersist_ = true;
        refreshCount_.fetch_add(1, std::memory_order_acq_rel);

        ApiError persistErr;
        pendingPersist_ = !detail::persistSessionAtomic(config_, *current, persistErr);
        outToken = current->accessToken;
        return true;
    }

    bool exchangeRefreshToken(const SecretString& refreshToken, std::stop_token stop,
                              SecretString& outAccess, std::optional<SecretString>& outRefresh,
                              std::optional<std::string>& outScope, uint64_t& outExpiresIn,
                              ApiError& err) const {
        HttpRequest req;
        req.url = trimEndSlash(config_.accountsBase) + "/api/token";
        req.method = "POST";
        req.headers = {
            {"User-Agent", config_.userAgent},
            {"Content-Type", "application/x-www-form-urlencoded"}
        };
        req.body = "grant_type=refresh_token&refresh_token=" + formEncode(refreshToken.expose()) +
                   "&client_id=" + formEncode(config_.clientId);
        req.maxBytes = 256 * 1024;
        req.stop = stop;

        auto res = config_.http(req);
        SecureZeroMemory(req.body.data(), req.body.size());
        if (res.cancelled) { err = ApiError::cancelled(); return false; }
        if (res.offline) { err = ApiError::make(ErrorKind::Offline, redactText(res.error, {refreshToken.expose()})); return false; }
        if (res.networkError) { err = ApiError::make(ErrorKind::Network, redactText(res.error, {refreshToken.expose()})); return false; }

        if (res.status != 200) {
            auto sanitized = redactText(res.body, {refreshToken.expose()});
            bool invalidGrant = false;
            try {
                auto j = nlohmann::json::parse(res.body);
                invalidGrant = j.is_object() && j.value("error", std::string{}) == "invalid_grant";
            } catch (...) {}
            if (res.status == 400 && invalidGrant) err = ApiError::sessionRevoked();
            else if (res.status == 401) err = ApiError::unauthorized();
            else if (res.status == 403) err = ApiError::forbidden(sanitized);
            else if (res.status == 429) err = ApiError::rateLimited(parseRetryAfterMs(res.retryAfter).value_or(0));
            else err = ApiError::httpStatus(res.status, sanitized);
            if (!res.body.empty()) SecureZeroMemory(res.body.data(), res.body.size());
            return false;
        }

        try {
            auto j = nlohmann::json::parse(res.body);
            SecureZeroMemory(res.body.data(), res.body.size());
            auto access = j.value("access_token", std::string{});
            if (access.empty()) {
                err = ApiError::make(ErrorKind::Decode, "Token refresh response missing access_token.");
                return false;
            }
            outAccess = SecretString(std::move(access));
            auto rotated = j.value("refresh_token", std::string{});
            if (!rotated.empty()) outRefresh = SecretString(std::move(rotated));
            else outRefresh.reset();
            if (j.contains("scope") && j["scope"].is_string()) outScope = j["scope"].get<std::string>();
            else outScope.reset();
            outExpiresIn = j.value("expires_in", uint64_t{3600});
            return true;
        } catch (...) {
            if (!res.body.empty()) SecureZeroMemory(res.body.data(), res.body.size());
            err = ApiError::make(ErrorKind::Decode, "Invalid refresh token JSON.");
            return false;
        }
    }

public:
    explicit SessionManager(SessionConfig config) : config_(std::move(config)) {}

    const SessionConfig& config() const noexcept { return config_; }
    uint64_t signInNumber() const noexcept { return signInNumber_.load(std::memory_order_acquire); }

    bool open(ApiError& err) {
        std::lock_guard lock(mu_);
        NamedMutexGuard guard;
        if (!NamedMutexGuard::acquire(config_.mutexName, config_.lockTimeoutMs, guard, err)) return false;
        std::optional<StoredSession> loaded;
        if (!detail::readSessionWithRecovery(config_, loaded, err)) return false;
        session_ = std::move(loaded);
        pendingPersist_ = false;
        return true;
    }

    SessionInfo info() const {
        std::lock_guard lock(mu_);
        SessionInfo s;
        s.signInNumber = signInNumber_.load(std::memory_order_acquire);
        s.refreshCount = refreshCount_.load(std::memory_order_acquire);
        s.pendingPersist = pendingPersist_;
        if (session_) {
            s.hasSession = !session_->accessToken.empty() || !session_->refreshToken.empty();
            s.hasRefreshToken = !session_->refreshToken.empty();
            s.expiresAtMs = session_->expiresAtMs;
            s.username = session_->username;
            s.scope = session_->scope;
        }
        return s;
    }

    bool saveSession(StoredSession session, ApiError& err) {
        std::lock_guard lock(mu_);
        signInNumber_.fetch_add(1, std::memory_order_acq_rel);
        NamedMutexGuard guard;
        if (!NamedMutexGuard::acquire(config_.mutexName, config_.lockTimeoutMs, guard, err)) return false;
        session_ = session;
        if (detail::persistSessionAtomic(config_, session, err)) {
            pendingPersist_ = false;
            return true;
        }
        pendingPersist_ = true;
        return false;
    }

    bool loadSession(std::optional<StoredSession>& out, ApiError& err) {
        std::lock_guard lock(mu_);
        NamedMutexGuard guard;
        if (!NamedMutexGuard::acquire(config_.mutexName, config_.lockTimeoutMs, guard, err)) return false;
        if (pendingPersist_ && session_) {
            ApiError pErr;
            if (detail::persistSessionAtomic(config_, *session_, pErr)) pendingPersist_ = false;
            out = session_;
            return true;
        }
        std::optional<StoredSession> disk;
        if (!detail::readSessionWithRecovery(config_, disk, err)) return false;
        if (isNotDiskLocked(disk)) signInNumber_.fetch_add(1, std::memory_order_acq_rel);
        session_ = disk;
        out = std::move(disk);
        return true;
    }

    bool nameAccount(uint64_t expectedSignIn, std::string_view username, bool& wrote, ApiError& err) {
        wrote = false;
        if (username.empty()) return true;
        std::lock_guard lock(mu_);
        if (expectedSignIn != signInNumber_.load(std::memory_order_acquire) || !session_ ||
            session_->username == username) {
            return true;
        }
        NamedMutexGuard guard;
        uint64_t patience = std::min<uint64_t>(config_.lockTimeoutMs, 1000);
        if (!NamedMutexGuard::acquire(config_.mutexName, patience, guard, err)) return false;
        std::optional<StoredSession> current;
        if (pendingPersist_) {
            current = session_;
        } else {
            std::optional<StoredSession> disk;
            if (!detail::readSessionWithRecovery(config_, disk, err)) return false;
            if (disk && disk->refreshToken == session_->refreshToken) current = std::move(disk);
        }
        if (!current) return true;
        current->username = std::string(username);
        if (!detail::persistSessionAtomic(config_, *current, err)) return false;
        session_ = std::move(current);
        pendingPersist_ = false;
        wrote = true;
        return true;
    }

    bool flushPending(bool& flushed, ApiError& err) {
        flushed = false;
        std::lock_guard lock(mu_);
        if (!pendingPersist_) return true;
        if (!session_) { pendingPersist_ = false; return true; }
        NamedMutexGuard guard;
        if (!NamedMutexGuard::acquire(config_.mutexName, config_.lockTimeoutMs, guard, err)) return false;
        if (!detail::persistSessionAtomic(config_, *session_, err)) return false;
        pendingPersist_ = false;
        flushed = true;
        return true;
    }

    bool hasPendingPersist() const {
        std::lock_guard lock(mu_);
        return pendingPersist_;
    }

    bool logout(ApiError& err) {
        std::lock_guard lock(mu_);
        signInNumber_.fetch_add(1, std::memory_order_acq_rel);
        NamedMutexGuard guard;
        if (!NamedMutexGuard::acquire(config_.mutexName, config_.lockTimeoutMs, guard, err)) return false;
        session_.reset();
        pendingPersist_ = false;
        for (const auto& path : {config_.sessionPath(), config_.stagedPath(), config_.backupPath()}) {
            std::error_code ec;
            if (pm::fs::exists(path, ec) && !ec) {
                pm::fs::remove(path, ec);
                if (ec) {
                    err = ApiError::make(ErrorKind::SessionStorage, "Failed to remove Spotify session file.");
                    return false;
                }
            }
        }
        return true;
    }

    bool accessToken(SecretString& out, std::stop_token stop, ApiError& err) {
        {
            std::lock_guard lock(mu_);
            if (session_ && !pendingPersist_ && session_->isValidAt(config_.clockMs(), config_.refreshMarginMs)) {
                out = session_->accessToken;
                return true;
            }
        }
        return refreshNow(std::nullopt, false, stop, out, err);
    }

    bool refreshAfterUnauthorized(std::string_view failedAccessToken, std::stop_token stop,
                                  SecretString& out, ApiError& err) {
        return refreshNow(failedAccessToken, false, stop, out, err);
    }

    bool forceRefresh(std::stop_token stop, SecretString& out, ApiError& err) {
        return refreshNow(std::nullopt, true, stop, out, err);
    }
};

// --- OAuth 2.0 Device Authorization Flow (ported from Gravify device_auth.rs) ---

struct DeviceAuthorization {
    SecretString deviceCode;
    std::string userCode;
    std::string verificationUri;
    std::string verificationUriComplete;
    uint64_t expiresIn = 300;
    uint64_t interval = 5;
};

enum class DevicePollStatus { Pending, SlowDown, Approved, Expired, Denied };

struct DevicePollResult {
    DevicePollStatus status = DevicePollStatus::Pending;
    std::optional<StoredSession> session;
};

inline bool startDeviceLogin(const SessionConfig& cfg, std::string_view scope,
                             std::stop_token stop, DeviceAuthorization& out, ApiError& err) {
    HttpRequest req;
    req.url = trimEndSlash(cfg.accountsBase) + "/oauth2/device/authorize";
    req.method = "POST";
    req.headers = {
        {"User-Agent", cfg.userAgent},
        {"Content-Type", "application/x-www-form-urlencoded"}
    };
    req.body = "client_id=" + formEncode(cfg.clientId) + "&scope=" + formEncode(scope);
    req.maxBytes = 256 * 1024;
    req.stop = stop;

    auto res = cfg.http(req);
    if (res.cancelled) { err = ApiError::cancelled(); return false; }
    if (res.offline) { err = ApiError::make(ErrorKind::Offline, redactText(res.error)); return false; }
    if (res.networkError) { err = ApiError::make(ErrorKind::Network, redactText(res.error)); return false; }
    if (res.status != 200) {
        err = ApiError::httpStatus(res.status, redactText(res.body));
        return false;
    }
    try {
        auto j = nlohmann::json::parse(res.body);
        auto code = j.value("device_code", std::string{});
        if (code.empty()) {
            err = ApiError::make(ErrorKind::DeviceAuthInvalid, "Device authorization response missing device_code.");
            return false;
        }
        DeviceAuthorization auth;
        auth.deviceCode = SecretString(std::move(code));
        auth.userCode = j.value("user_code", std::string{});
        auth.verificationUri = j.value("verification_uri", std::string("https://spotify.com/pair"));
        auth.verificationUriComplete = j.value("verification_uri_complete", std::string{});
        auth.expiresIn = j.value("expires_in", uint64_t{300});
        auth.interval = j.value("interval", uint64_t{5});
        if (auth.userCode.empty() || !isSpotifyVerificationUrl(auth.verificationUri)) {
            err = ApiError::make(ErrorKind::DeviceAuthInvalid, "Device authorization returned an unexpected link or code.");
            return false;
        }
        if (!auth.verificationUriComplete.empty() && !isSpotifyVerificationUrl(auth.verificationUriComplete)) {
            auth.verificationUriComplete.clear();
        }
        out = std::move(auth);
        return true;
    } catch (...) {
        err = ApiError::make(ErrorKind::Decode, "Invalid device authorize JSON.");
        return false;
    }
}

inline bool pollDeviceAuthorization(const SessionConfig& cfg, const SecretString& deviceCode,
                                    std::stop_token stop, DevicePollResult& out, ApiError& err) {
    HttpRequest req;
    req.url = trimEndSlash(cfg.accountsBase) + "/api/token";
    req.method = "POST";
    req.headers = {
        {"User-Agent", cfg.userAgent},
        {"Content-Type", "application/x-www-form-urlencoded"}
    };
    req.body = "grant_type=urn%3Aietf%3Aparams%3Aoauth%3Agrant-type%3Adevice_code&device_code=" +
               formEncode(deviceCode.expose()) + "&client_id=" + formEncode(cfg.clientId);
    req.maxBytes = 256 * 1024;
    req.stop = stop;

    auto res = cfg.http(req);
    SecureZeroMemory(req.body.data(), req.body.size());
    if (res.cancelled) { err = ApiError::cancelled(); return false; }
    if (res.offline) { err = ApiError::make(ErrorKind::Offline, redactText(res.error, {deviceCode.expose()})); return false; }
    if (res.networkError) { err = ApiError::make(ErrorKind::Network, redactText(res.error, {deviceCode.expose()})); return false; }

    nlohmann::json j = nlohmann::json::object();
    try { j = nlohmann::json::parse(res.body); } catch (...) {}
    if (res.status != 200) {
        auto code = j.is_object() ? j.value("error", std::string{}) : std::string{};
        if (code == "authorization_pending") { out = {DevicePollStatus::Pending}; return true; }
        if (code == "slow_down") { out = {DevicePollStatus::SlowDown}; return true; }
        if (code == "expired_token") { out = {DevicePollStatus::Expired}; return true; }
        if (code == "access_denied") { out = {DevicePollStatus::Denied}; return true; }
        err = ApiError::httpStatus(res.status, redactText(res.body, {deviceCode.expose()}));
        if (!res.body.empty()) SecureZeroMemory(res.body.data(), res.body.size());
        return false;
    }

    auto access = j.value("access_token", std::string{});
    auto refresh = j.value("refresh_token", std::string{});
    if (!res.body.empty()) SecureZeroMemory(res.body.data(), res.body.size());
    if (access.empty()) {
        err = ApiError::make(ErrorKind::DeviceAuthInvalid, "Device token response missing access_token.");
        return false;
    }
    if (refresh.empty()) {
        err = ApiError::make(ErrorKind::DeviceAuthInvalid, "Device token response missing refresh_token.");
        return false;
    }
    StoredSession s;
    s.accessToken = SecretString(std::move(access));
    s.refreshToken = SecretString(std::move(refresh));
    s.expiresAtMs = cfg.clockMs() + j.value("expires_in", uint64_t{3600}) * 1000ull;
    if (j.contains("scope") && j["scope"].is_string()) s.scope = j["scope"].get<std::string>();
    out = {DevicePollStatus::Approved, std::move(s)};
    return true;
}

inline bool isRetryablePollError(const ApiError& err) noexcept {
    if (err.kind == ErrorKind::Network || err.kind == ErrorKind::Offline || err.kind == ErrorKind::RateLimited)
        return true;
    if (err.kind == ErrorKind::HttpStatus)
        return err.status == 408 || err.status == 429 || (err.status >= 500 && err.status <= 599);
    return false;
}

} // namespace yada::spotify
