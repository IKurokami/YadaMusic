// SPDX-License-Identifier: GPL-3.0-only
#define YADA_HOST
#include "../plugins/native/native-spotify/plugin.inl"
#include <cstdio>
#include <fstream>
#include <map>
#include <set>

using namespace yada::spotify;

#define CHECK(x) do { if (!(x)) { std::printf("FAILED at line %d: %s\n", __LINE__, #x); return 1; } } while (false)

namespace {

void writeRawFile(const pm::fs::path& path, std::string_view bytes) {
    pm::fs::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
}

std::string readRawFile(const pm::fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

std::string makeClientTokenProtobuf(std::string_view token, uint64_t refreshAfter = 3600) {
    std::vector<uint8_t> granted;
    wire::writeStringField(granted, 1, token);
    wire::writeVarintField(granted, 3, refreshAfter);
    std::vector<uint8_t> outer;
    wire::writeBytesField(outer, 2, granted);
    return std::string(reinterpret_cast<const char*>(outer.data()), outer.size());
}

std::string makeProductStateProtobuf(const std::vector<std::pair<std::string, std::string>>& kvs) {
    std::vector<uint8_t> out;
    for (const auto& [k, v] : kvs) {
        std::vector<uint8_t> val;
        wire::writeStringField(val, 4, v);
        std::vector<uint8_t> entry;
        wire::writeStringField(entry, 1, k);
        wire::writeBytesField(entry, 2, val);
        wire::writeBytesField(out, 1, entry);
    }
    return std::string(reinterpret_cast<const char*>(out.data()), out.size());
}

struct FakeHost {
    std::vector<std::tuple<std::string, std::string, std::string, double>> sent;
    std::map<std::string, std::string> values;
    static uint32_t queryFn(void* ctx, const char* key, char* out, uint32_t cap) {
        auto* self = static_cast<FakeHost*>(ctx);
        auto it = self->values.find(key ? key : "");
        if (it == self->values.end() || it->second.empty()) return 0;
        if (out && cap > it->second.size()) memcpy(out, it->second.c_str(), it->second.size() + 1);
        return static_cast<uint32_t>(it->second.size() + 1);
    }
    static int sendFn(void* ctx, const char* op, const char* key, const char* val, double num) {
        auto* self = static_cast<FakeHost*>(ctx);
        self->sent.emplace_back(op ? op : "", key ? key : "", val ? val : "", num);
        return 1;
    }
    static int bgFn(void*, YadaJobV1, void*) { return 0; }
    YadaEventV1 makeEvent(const char* name, const char* target = "") {
        YadaEventV1 e{};
        e.size = sizeof(YadaEventV1);
        e.abi = 1;
        e.event = name;
        e.target = target;
        e.context = this;
        e.query = queryFn;
        e.send = sendFn;
        e.background = bgFn;
        return e;
    }
};

} // namespace

int main() {
    // 1. Secret redaction & URL validation
    {
        std::string leaked =
            "Authorization: Bearer superSecret123 "
            "{\"access_token\":\"tok_abc\",\"refresh_token\":\"ref_xyz\",\"device_code\":\"dev_1\"} "
            "refresh_token=form_tok&client_id=ok BQabcdefghijklmnopqrstuvwxyz012345";
        auto clean = redactText(leaked, {"custom-secret-999"});
        for (std::string_view bad : {"superSecret123", "tok_abc", "ref_xyz", "dev_1", "form_tok",
                                     "BQabcdefghijklmnopqrstuvwxyz012345"}) {
            CHECK(!clean.contains(bad));
        }
        CHECK(clean.contains("client_id=ok"));

        CHECK(isSpotifyVerificationUrl("https://spotify.com/pair?code=ABCD-EFGH"));
        CHECK(isSpotifyVerificationUrl("https://www.spotify.com/pair"));
        CHECK(isSpotifyVerificationUrl("https://accounts.spotify.com/authorize"));
        CHECK(!isSpotifyVerificationUrl("http://spotify.com/pair"));
        CHECK(!isSpotifyVerificationUrl("https://spotify.com.evil.example/pair"));
        CHECK(!isSpotifyVerificationUrl("https://evil.example/pair"));
        CHECK(!isSpotifyVerificationUrl("https://user:pass@spotify.com/pair"));
    }

    // 2. Protobuf wire encoding/decoding (client-token & product-state)
    {
        auto req = wire::buildClientTokenRequest("1.3.14.3042", kSpotifyClientId, std::string(40, 'a'));
        std::vector<wire::Field> top;
        ApiError err;
        CHECK(wire::decodeFields(req, top, err));
        CHECK(wire::firstVarint(top, 1) == 1);
        auto clientData = wire::firstBytes(top, 2);
        CHECK(clientData.has_value());
        std::vector<wire::Field> cdFields;
        CHECK(wire::decodeFields(*clientData, cdFields, err));
        CHECK(wire::firstString(cdFields, 1) == "1.3.14.3042");
        CHECK(wire::firstString(cdFields, 2) == kSpotifyClientId);

        auto ctRaw = makeClientTokenProtobuf("ct_test_token_value", 1800);
        wire::ClientTokenReply ctReply;
        CHECK(wire::parseClientTokenResponse(
            std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(ctRaw.data()), ctRaw.size()), ctReply, err));
        CHECK(ctReply.token.expose() == "ct_test_token_value");
        CHECK(ctReply.refreshAfterSeconds == 1800);

        auto badCt = makeClientTokenProtobuf("ct_bad", UINT64_MAX);
        CHECK(!wire::parseClientTokenResponse(
            std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(badCt.data()), badCt.size()), ctReply, err));

        auto psRaw = makeProductStateProtobuf({
            {"catalogue", "FREE"},
            {"filter-explicit-content", "1"},
            {"autoplay", "0"},
            {"share-listening-activity", "true"},
            {"incognito_mode_timeout", "21600"}
        });
        wire::ProductState ps;
        CHECK(wire::parseProductState(
            std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(psRaw.data()), psRaw.size()), ps, err));
        CHECK(ps.catalogue == "free");
        CHECK(!ps.allowExplicit);
        CHECK(!ps.autoplay);
        CHECK(ps.shareActivity);
        CHECK(ps.privateSessionSeconds == 21600);
        CHECK(ps.attributeCount == 5);
    }

    // 3. Retry-After parser & device ID generator
    {
        CHECK(parseRetryAfterMs("12") == 12000);
        CHECK(parseImfFixdateUnix("Wed, 21 Oct 2015 07:28:00 GMT") == 1445412480ull);
        CHECK(!parseImfFixdateUnix("Wed, 21 Oct 9223372036854775807 07:28:00 GMT").has_value());
        auto d1 = generateDeviceId();
        auto d2 = generateDeviceId();
        CHECK(d1.size() == 40 && d2.size() == 40 && d1 != d2);
        CHECK(d1.find_first_not_of("0123456789abcdef") == std::string::npos);
    }

    // 4. Device Authorization Flow
    {
        int step = 0;
        SessionConfig cfg;
        cfg.clockMs = [] { return uint64_t{1'000'000}; };
        bool sawClientId = false;
        cfg.http = [&](const HttpRequest& req) -> HttpResponse {
            if (req.url.ends_with("/oauth2/device/authorize")) {
                sawClientId = req.body.contains(std::string(kSpotifyClientId));
                return {200, R"({"device_code":"dev_secret_1","user_code":"ABCD-EFGH","verification_uri":"https://spotify.com/pair","verification_uri_complete":"https://spotify.com/pair?code=ABCD-EFGH","expires_in":300,"interval":5})"};
            }
            if (req.url.ends_with("/api/token")) {
                ++step;
                if (step == 1) return {400, R"({"error":"authorization_pending"})"};
                if (step == 2) return {400, R"({"error":"slow_down"})"};
                if (step == 3) return {400, R"({"error":"expired_token"})"};
                if (step == 4) return {400, R"({"error":"access_denied"})"};
                if (step == 5) return {200, R"({"access_token":"acc_1","expires_in":3600})"}; // missing refresh
                return {200, R"({"access_token":"acc_new","refresh_token":"ref_new","expires_in":3600,"scope":"streaming user-read-private"})"};
            }
            return {404, "{}"};
        };
        DeviceAuthorization auth;
        ApiError err;
        CHECK(startDeviceLogin(cfg, kDefaultDeviceScopes, {}, auth, err));
        CHECK(sawClientId);
        CHECK(auth.userCode == "ABCD-EFGH");
        CHECK(auth.deviceCode.expose() == "dev_secret_1");

        DevicePollResult poll;
        CHECK(pollDeviceAuthorization(cfg, auth.deviceCode, {}, poll, err) && poll.status == DevicePollStatus::Pending);
        CHECK(pollDeviceAuthorization(cfg, auth.deviceCode, {}, poll, err) && poll.status == DevicePollStatus::SlowDown);
        CHECK(pollDeviceAuthorization(cfg, auth.deviceCode, {}, poll, err) && poll.status == DevicePollStatus::Expired);
        CHECK(pollDeviceAuthorization(cfg, auth.deviceCode, {}, poll, err) && poll.status == DevicePollStatus::Denied);
        CHECK(!pollDeviceAuthorization(cfg, auth.deviceCode, {}, poll, err) && err.kind == ErrorKind::DeviceAuthInvalid);
        CHECK(pollDeviceAuthorization(cfg, auth.deviceCode, {}, poll, err) && poll.status == DevicePollStatus::Approved);
        CHECK(poll.session && poll.session->accessToken.expose() == "acc_new");
        CHECK(poll.session->refreshToken.expose() == "ref_new");
        CHECK(poll.session->expiresAtMs == 1'000'000ull + 3600'000ull);

        CHECK(isRetryablePollError(ApiError::httpStatus(503, "down")));
        CHECK(isRetryablePollError(ApiError::rateLimited(1000)));
        CHECK(!isRetryablePollError(ApiError::httpStatus(400, "bad")));
    }

    // 5. SessionManager DPAPI storage, atomic persistence, crash recovery, mutex & rotating refresh
    const auto tempDir = pm::fs::temp_directory_path() /
        std::format(L"yada-spotify-test-{}-{}", GetCurrentProcessId(), GetTickCount64());
    std::error_code ec;
    pm::fs::remove_all(tempDir, ec);
    {
        uint64_t fakeNow = 10'000'000;
        bool failWrite = false;
        int refreshCalls = 0;
        bool revokeNext = false;

        SessionConfig cfg;
        cfg.dataDir = tempDir;
        cfg.mutexName = std::format("Local\\YadaSpotifyTest_{}_{}", GetCurrentProcessId(), GetTickCount64());
        cfg.clockMs = [&] { return fakeNow; };
        cfg.persistHook = [&](PersistStage stage) {
            if (failWrite && stage == PersistStage::AfterStageVerifiedBeforeReplace)
                return ApiError::make(ErrorKind::SessionStorage, "injected disk failure");
            return ApiError::none();
        };
        cfg.http = [&](const HttpRequest& req) -> HttpResponse {
            if (req.url.ends_with("/api/token")) {
                ++refreshCalls;
                if (revokeNext) return {400, R"({"error":"invalid_grant"})"};
                return {200, std::format(R"({{"access_token":"acc_rot_{}","refresh_token":"ref_rot_{}","expires_in":3600,"scope":"streaming"}})", refreshCalls, refreshCalls)};
            }
            return {404, "{}"};
        };

        SessionManager mgr(cfg);
        ApiError err;
        StoredSession initial{SecretString("acc_plain_secret"), SecretString("ref_plain_secret"),
                              fakeNow + 3600'000ull, "streaming user-read-private", ""};
        CHECK(mgr.saveSession(initial, err));

        // Verify on-disk bytes are DPAPI-encrypted (no plaintext secrets!).
        auto rawDisk = readRawFile(cfg.sessionPath());
        CHECK(!rawDisk.empty());
        CHECK(!rawDisk.contains("acc_plain_secret") && !rawDisk.contains("ref_plain_secret"));
        CHECK(!pm::fs::exists(cfg.stagedPath()) && !pm::fs::exists(cfg.backupPath()));

        // Re-open from disk and check cached token returns without HTTP refresh.
        SessionManager reopened(cfg);
        CHECK(reopened.open(err));
        SecretString tok;
        CHECK(reopened.accessToken(tok, {}, err) && tok.expose() == "acc_plain_secret");
        CHECK(refreshCalls == 0);

        // nameAccount writes only for matching signInNumber.
        bool wrote = false;
        CHECK(reopened.nameAccount(reopened.signInNumber(), "alice", wrote, err) && wrote);
        CHECK(reopened.info().username == "alice");
        CHECK(reopened.nameAccount(reopened.signInNumber() + 99, "mallory", wrote, err) && !wrote);
        CHECK(reopened.info().username == "alice");

        // Advance clock past expiry margin and inject disk failure during refresh!
        fakeNow += 3550'000ull;
        failWrite = true;
        CHECK(reopened.accessToken(tok, {}, err) && tok.expose() == "acc_rot_1");
        CHECK(refreshCalls == 1 && reopened.hasPendingPersist());
        CHECK(reopened.info().refreshCount == 1);

        // Subsequent call reuses rotated in-memory token (doesn't re-hit /api/token!).
        CHECK(reopened.accessToken(tok, {}, err) && tok.expose() == "acc_rot_1");
        CHECK(refreshCalls == 1);

        // Storage recovers -> flushPending persists the rotated token!
        failWrite = false;
        bool flushed = false;
        CHECK(reopened.flushPending(flushed, err) && flushed && !reopened.hasPendingPersist());
        SessionManager afterFlush(cfg);
        CHECK(afterFlush.open(err));
        CHECK(afterFlush.accessToken(tok, {}, err) && tok.expose() == "acc_rot_1");

        // Simulate another process already rotating the token on disk before 401 refresh!
        StoredSession otherProc{SecretString("acc_other"), SecretString("ref_other"),
                                fakeNow + 3600'000ull, "streaming", "alice"};
        std::string otherSealed;
        CHECK(detail::encodeSession(otherProc, otherSealed, err));
        writeRawFile(cfg.sessionPath(), otherSealed);
        CHECK(afterFlush.refreshAfterUnauthorized("acc_rot_1", {}, tok, err));
        CHECK(tok.expose() == "acc_other" && refreshCalls == 1); // Zero extra HTTP refresh!

        // Crash recovery: staged .new promoted when live is corrupt.
        writeRawFile(cfg.sessionPath(), "corrupt-bytes");
        writeRawFile(cfg.stagedPath(), otherSealed);
        SessionManager recoverStaged(cfg);
        CHECK(recoverStaged.open(err));
        CHECK(recoverStaged.accessToken(tok, {}, err) && tok.expose() == "acc_other");
        CHECK(!pm::fs::exists(cfg.stagedPath()));

        // Crash recovery: corrupt .new removed without touching valid live.
        writeRawFile(cfg.stagedPath(), "partial-garbage");
        SessionManager ignoreGarbage(cfg);
        CHECK(ignoreGarbage.open(err));
        CHECK(ignoreGarbage.accessToken(tok, {}, err) && tok.expose() == "acc_other");
        CHECK(!pm::fs::exists(cfg.stagedPath()));

        // Crash recovery: corrupt live restored from valid .prev backup.
        writeRawFile(cfg.sessionPath(), "corrupt-live");
        writeRawFile(cfg.backupPath(), otherSealed);
        SessionManager recoverBackup(cfg);
        CHECK(recoverBackup.open(err));
        CHECK(recoverBackup.accessToken(tok, {}, err) && tok.expose() == "acc_other");

        // invalid_grant -> SessionRevoked.
        revokeNext = true;
        CHECK(!recoverBackup.forceRefresh({}, tok, err));
        CHECK(err.kind == ErrorKind::SessionRevoked);

        // Logout deletes all 3 files.
        writeRawFile(cfg.stagedPath(), "x");
        writeRawFile(cfg.backupPath(), "y");
        CHECK(recoverBackup.logout(err));
        CHECK(!pm::fs::exists(cfg.sessionPath()));
        CHECK(!pm::fs::exists(cfg.stagedPath()));
        CHECK(!pm::fs::exists(cfg.backupPath()));
    }

    // 6. SpotifyClient: client-token caching, headers, 401 single retry, 429 Retry-After, profile + product state
    {
        uint64_t fakeNow = 50'000'000;
        int ctCalls = 0, gqlCalls = 0, refreshCalls = 0;
        bool sawPlatform = false, sawVersion = false, sawLang = false, sawCt = false, sawBearer = false, sawUa = false;

        SessionConfig sc;
        sc.dataDir = tempDir / L"client";
        sc.mutexName = std::format("Local\\YadaSpotifyClientTest_{}_{}", GetCurrentProcessId(), GetTickCount64());
        sc.clockMs = [&] { return fakeNow; };
        sc.http = [&](const HttpRequest& req) -> HttpResponse {
            if (req.url.ends_with("/api/token")) {
                ++refreshCalls;
                return {200, R"({"access_token":"acc_fresh","refresh_token":"ref_fresh","expires_in":3600})"};
            }
            return {404, "{}"};
        };
        auto mgr = std::make_shared<SessionManager>(sc);
        ApiError err;
        CHECK(mgr->saveSession({SecretString("acc_stale"), SecretString("ref_init"), fakeNow + 3600'000ull, "streaming", ""}, err));

        ClientConfig cc;
        cc.acceptLanguage = "vi";
        cc.clockMs = [&] { return fakeNow; };
        cc.maxRetryAfterMs = 1000;
        cc.http = [&](const HttpRequest& req) -> HttpResponse {
            if (req.url == kDefaultClientTokenUrl) {
                ++ctCalls;
                return {200, makeClientTokenProtobuf("ct_cached_1", 3600)};
            }
            if (req.url.ends_with("/pathfinder/v2/query")) {
                ++gqlCalls;
                for (const auto& [k, v] : req.headers) {
                    if (k == "User-Agent" && v == kDefaultUserAgent) sawUa = true;
                    if (k == "App-Platform" && v == defaultAppPlatform()) sawPlatform = true;
                    if (k == "Spotify-App-Version" && v == kDefaultDesktopVersion) sawVersion = true;
                    if (k == "Accept-Language" && v == "vi") sawLang = true;
                    if (k == "client-token" && v == "ct_cached_1") sawCt = true;
                    if (k == "Authorization" && v == "Bearer acc_fresh") sawBearer = true;
                }
                if (gqlCalls == 1) return {401, R"({"error":"expired"})"};
                if (req.body.contains("profileAttributes")) {
                    return {200, R"({"data":{"me":{"profile":{"uri":"spotify:user:alice99","username":"alice99","name":"Alice Nguyen","accountId":"acc123","avatarBackgroundColor":1947988,"avatar":{"sources":[{"url":"https://i.scdn.co/image/small","width":64},{"url":"https://i.scdn.co/image/big","width":300}]}}}}})"};
                }
                if (req.body.contains("accountAttributes")) {
                    return {200, R"({"data":{"me":{"account":{"product":"premium","country":"VN"}}}})"};
                }
            }
            if (req.url.ends_with("/nebula/v1/configuration/attributes")) {
                return {200, makeProductStateProtobuf({{"catalogue", "premium"}, {"autoplay", "1"}})};
            }
            return {429, "", "120"};
        };

        SpotifyClient client(cc, mgr);
        AccountProfile prof;
        CHECK(client.fetchAccountProfile({}, prof, err));
        CHECK(ctCalls == 1 && refreshCalls == 1 && gqlCalls == 3);
        CHECK(sawUa && sawPlatform && sawVersion && sawLang && sawCt && sawBearer);
        CHECK(client.diagnostics().profileSource == "pathfinder");
        CHECK(prof.username == "alice99");
        CHECK(prof.displayName == "Alice Nguyen");
        CHECK(prof.country == "VN");
        CHECK(prof.product == "premium");
        CHECK(prof.avatarUrl == "https://i.scdn.co/image/big");
        CHECK(prof.avatarColor == 1947988u);
        CHECK(mgr->info().username == "alice99");

        wire::ProductState ps;
        CHECK(client.fetchProductState({}, ps, err));
        CHECK(ps.catalogue == "premium" && ps.autoplay && ctCalls == 1); // client-token reused!

        // 429 exceeding maxRetryAfterMs returns RateLimited immediately without looping.
        cc.http = [](const HttpRequest& req) -> HttpResponse {
            if (req.url == kDefaultClientTokenUrl) return {200, makeClientTokenProtobuf("ct_2", 3600)};
            return {429, "", "120"};
        };
        SpotifyClient limited(cc, mgr);
        CHECK(!limited.fetchProductState({}, ps, err));
        CHECK(err.kind == ErrorKind::RateLimited && err.retryAfterMs == 120000);

        // Pathfinder 403 surfaces endpoint + redacted body and falls back cleanly to /v1/me.
        cc.http = [](const HttpRequest& req) -> HttpResponse {
            if (req.url == kDefaultClientTokenUrl) return {200, makeClientTokenProtobuf("ct_fb", 3600)};
            if (req.url.ends_with("/pathfinder/v2/query")) {
                return {403, R"({"message":"blocked for client","access_token":"secret_leak"})"};
            }
            if (req.url.ends_with("/v1/me")) {
                return {200, R"({"id":"alice_fb","display_name":null,"country":"VN","product":"free","images":[{"url":"https://i.scdn.co/image/fb300","width":300}]})"};
            }
            return {404, "{}"};
        };
        SpotifyClient fallbackClient(cc, mgr);
        AccountProfile fbProf;
        CHECK(fallbackClient.fetchAccountProfile({}, fbProf, err));
        CHECK(fbProf.username == "alice_fb");
        CHECK(fbProf.displayName == "alice_fb");
        CHECK(fbProf.country == "VN" && fbProf.product == "free");
        CHECK(fbProf.avatarUrl == "https://i.scdn.co/image/fb300");
        auto fbDiag = fallbackClient.diagnostics();
        CHECK(fbDiag.profileSource == "v1/me (fallback)");
        CHECK(fbDiag.lastPathfinderError.contains("profileAttributes"));
        CHECK(!fbDiag.lastPathfinderError.contains("secret_leak"));
    }

    // 7. Phase 2 models, safe artwork URLs, parsers, Web API fallbacks, radio, lyrics, and product settings
    {
        CHECK(isSafeSpotifyArtworkUrl("https://i.scdn.co/image/ab67616d0000b2731234"));
        CHECK(isSafeSpotifyArtworkUrl("https://mosaic.scdn.co/640/abcd"));
        CHECK(isSafeSpotifyArtworkUrl("https://image-cdn-ak.spotifycdn.com/image/xyz"));
        CHECK(!isSafeSpotifyArtworkUrl("http://i.scdn.co/image/ab"));
        CHECK(!isSafeSpotifyArtworkUrl("https://i.scdn.co.evil.example/image/ab"));
        CHECK(!isSafeSpotifyArtworkUrl("https://user:pass@i.scdn.co/image/ab"));
        CHECK(!isSafeSpotifyArtworkUrl("https://i.scdn.co:8443/image/ab"));
        CHECK(spotifyOpenUrl("spotify:track:4uLU6hMCjMI75M1A2tKUQC") ==
              "https://open.spotify.com/track/4uLU6hMCjMI75M1A2tKUQC");
        CHECK(spotifyOpenUrl("spotify:track:../evil").empty());
        CHECK(canonicalSpotifyPlaylistUri("spotify:user:alice:playlist:37i9dQZF1DXcBWIGoYBM5M") ==
              "spotify:playlist:37i9dQZF1DXcBWIGoYBM5M");

        // Home parser
        auto homeJson = nlohmann::json::parse(R"({
            "data": {"home": {
                "greeting": {"transformedLabel": "Good evening"},
                "homeChips": [{"id": "music", "label": {"transformedLabel": "Music"}}],
                "sectionContainer": {"sections": {"items": [{
                    "uri": "spotify:section:s1",
                    "data": {"__typename": "HomeShortsSectionData", "title": {"transformedLabel": "Jump back in"}},
                    "sectionItems": {"items": [{
                        "uri": "spotify:playlist:pl1",
                        "content": {"data": {"__typename": "Playlist", "uri": "spotify:playlist:pl1",
                            "name": "Daily Mix 1", "description": "<b>Chill</b> &amp; Focus",
                            "ownerV2": {"data": {"name": "Spotify"}},
                            "images": {"items": [{"sources": [{"url": "https://i.scdn.co/image/pl1", "width": 300}]}]}}}
                    }]}
                }]}}
            }}
        })");
        SpotifyHome home;
        ApiError perr;
        CHECK(parsers::parseHome(homeJson, home, perr));
        CHECK(home.greeting == "Good evening");
        CHECK(home.chips.size() == 1 && home.chips[0].label == "Music");
        CHECK(home.shelves.size() == 1 && home.shelves[0].isShorts);
        CHECK(home.shelves[0].items[0].title == "Daily Mix 1");
        CHECK(home.shelves[0].items[0].description == "Chill & Focus");
        CHECK(home.shelves[0].items[0].imageUrl == "https://i.scdn.co/image/pl1");

        // Search + Lyrics parsers
        auto lyricsJson = nlohmann::json::parse(R"({
            "lyrics": {"syncType": "LINE_SYNCED", "providerDisplayName": "Musixmatch",
                "lines": [{"startTimeMs": "1200", "endTimeMs": "3400", "words": "Hello world"}]}
        })");
        SpotifyLyrics lyr;
        CHECK(parsers::parseLyrics(lyricsJson, lyr, perr));
        CHECK(lyr.synced && lyr.provider == "Musixmatch" && lyr.lines.size() == 1);
        CHECK(lyr.lines[0].startMs == 1200 && lyr.lines[0].words == "Hello world");

        // Web API fallback for search, liked songs, library, top content, radio, settings
        SessionConfig sc;
        sc.dataDir = tempDir / L"p2";
        sc.accountsBase = "https://accounts.example";
        sc.mutexName = std::format("Local\\YadaSpotifyP2Test_{}_{}", GetCurrentProcessId(), GetTickCount64());
        sc.http = [](const HttpRequest&) -> HttpResponse { return {500, "{}"}; };
        sc.clockMs = []() { return uint64_t{1000000}; };
        auto mgr = std::make_shared<SessionManager>(sc);
        ApiError err;
        CHECK(mgr->open(err));
        CHECK(mgr->saveSession({SecretString("tok_p2"), SecretString("ref_p2"), 1000000 + 3600000, "streaming", ""}, err));

        bool sawPutSettings = false;
        ClientConfig cc;
        cc.clockMs = []() { return uint64_t{1000000}; };
        cc.http = [&](const HttpRequest& req) -> HttpResponse {
            if (req.url == kDefaultClientTokenUrl) return {200, makeClientTokenProtobuf("ct_p2", 3600)};
            if (req.url.ends_with("/pathfinder/v2/query")) return {403, "{}"};
            if (req.url.contains("/v1/search")) {
                return {200, R"({"tracks":{"items":[{"id":"t1","name":"Song One","duration_ms":180000,"artists":[{"name":"Artist A"}],"album":{"name":"Alb","images":[{"url":"https://i.scdn.co/image/t1","width":300}]}}]}})"};
            }
            if (req.url.contains("/v1/me/tracks")) {
                return {200, R"({"total":1,"items":[{"track":{"id":"l1","name":"Liked One","duration_ms":200000,"artists":[{"name":"Artist B"}],"album":{"name":"AlbB","images":[]}}}]})"};
            }
            if (req.url.contains("/v1/me/playlists")) {
                return {200, R"({"total":1,"items":[{"id":"pl2","name":"Roadtrip","owner":{"display_name":"Alice"},"tracks":{"total":12},"images":[]}]})"};
            }
            if (req.url.contains("/inspiredby-mix/v2/seed_to_playlist/")) {
                return {200, R"({"mediaItems":[{"uri":"spotify:playlist:radio123"}]})"};
            }
            if (req.url.ends_with("/clientsettings/api/v1/") && req.method == "PUT") {
                sawPutSettings = true;
                return {204, ""};
            }
            return {404, "{}"};
        };
        SpotifyClient cli(cc, mgr);
        SpotifySearchResults sr;
        CHECK(cli.search("Song", SearchTab::Tracks, 0, 10, {}, sr, err));
        CHECK(sr.tracks.size() == 1 && sr.tracks[0].title == "Song One");

        std::vector<SpotifyItem> liked;
        uint64_t likedTotal = 0;
        CHECK(cli.fetchLikedSongs(0, 20, {}, liked, likedTotal, err));
        CHECK(likedTotal == 1 && liked.size() == 1 && liked[0].title == "Liked One");

        SpotifyLibraryPage lib;
        CHECK(cli.fetchLibrary(0, 20, {}, lib, err));
        CHECK(lib.items.size() == 2 && lib.items[1].title == "Roadtrip");

        std::string radioUri;
        CHECK(cli.fetchRadio("spotify:track:t1", {}, radioUri, err));
        CHECK(radioUri == "spotify:playlist:radio123");

        CHECK(cli.setProductSetting(AccountSetting::Autoplay, false, {}, err));
        CHECK(sawPutSettings);
        int audiencePuts = 0;
        auto prevHttp = cc.http;
        cc.http = [&](const HttpRequest& req) -> HttpResponse {
            if (req.url.ends_with("/clientsettings/api/v1/") && req.method == "PUT") { ++audiencePuts; return {204, ""}; }
            return prevHttp(req);
        };
        SpotifyClient audCli(cc, mgr);
        CHECK(audCli.setProductSetting(AccountSetting::Audience, false, {}, err));
        CHECK(audiencePuts == 2); // publish-activity + share-listening-activity per Gravify

        // Pathfinder searchTopResultsList unwraps SearchSectionEntity and distributes cards into typed lists.
        auto pfSearchJson = nlohmann::json::parse(R"({
            "data": {"searchV2": {"topResultsV2": {"itemsV2": [
                {"item": {"__typename": "TrackResponseWrapper", "data": {"__typename": "Track", "uri": "spotify:track:trTop1", "name": "Top Song", "artists": {"items": [{"profile": {"name": "Singer X"}}]}, "duration": {"totalMilliseconds": 200000}}}},
                {"item": {"__typename": "SearchSectionEntity", "data": {"title": {"transformedLabel": "Albums"}, "items": [
                    {"item": {"__typename": "AlbumResponseWrapper", "data": {"__typename": "Album", "uri": "spotify:album:alTop1", "name": "Top Album", "artists": {"items": [{"profile": {"name": "Singer X"}}]}}}},
                    {"item": {"__typename": "ArtistResponseWrapper", "data": {"__typename": "Artist", "uri": "spotify:artist:arTop1", "profile": {"name": "Singer X"}}}}
                ]}}}
            ]}}}
        })");
        auto pfSr = parsers::parseSearch(pfSearchJson, "Top", SearchTab::All);
        CHECK(pfSr.topResults.size() == 3);
        CHECK(pfSr.tracks.size() == 1 && pfSr.tracks[0].title == "Top Song");
        CHECK(pfSr.albums.size() == 1 && pfSr.albums[0].title == "Top Album");
        CHECK(pfSr.artists.size() == 1 && pfSr.artists[0].title == "Singer X");
    }

    // 8. Native plugin ABI smoke test
    {
        FakeHost host;
        host.values["panel.ui"] = "2";
        host.values["panel"] = "1";
        auto v = host.makeEvent("views");
        yada::spotify::handle(&v);
        CHECK(host.sent.size() == 2);
        CHECK(std::get<0>(host.sent[0]) == "panel.available");
        CHECK(std::get<0>(host.sent[1]) == "sidebar.symbol.spotify");
        CHECK(std::get<1>(host.sent[1]) == "spotify");

        host.sent.clear();
        auto act = host.makeEvent("activate", "spotify");
        yada::spotify::handle(&act);
        CHECK(host.sent.size() == 1 && std::get<0>(host.sent[0]) == "panel.open");

        host.sent.clear();
        auto pnl = host.makeEvent("panel");
        yada::spotify::handle(&pnl);
        CHECK(!host.sent.empty() && std::get<0>(host.sent[0]) == "spotify.auth");
    }

    pm::fs::remove_all(tempDir, ec);
    std::puts("spotify_test: ALL CHECKS PASSED");
    return 0;
}
