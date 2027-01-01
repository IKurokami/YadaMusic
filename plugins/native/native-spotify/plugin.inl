// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada.hpp"
#include "client.h"
#include "qrcodegen.hpp"
#include <atomic>
#include <charconv>
#include <memory>
#include <mutex>
#include <optional>
#include <shellapi.h>

namespace yada::spotify {

enum class AuthStage {
    Loading,
    SignedOut,
    StartingLogin,
    WaitingApproval,
    SignedIn,
    Revoked,
    Error
};

struct UiState {
    AuthStage stage = AuthStage::Loading;
    bool busy = false;
    bool confirmSignOut = false;
    bool offline = false;
    uint64_t generation = 0;

    // Device Authorization prompt state (never contains device_code).
    std::string userCode;
    std::string verificationUri;
    std::string verificationUriComplete;
    uint64_t codeExpiresAtMs = 0;
    uint64_t pollIntervalSec = 5;
    std::string pollNote;
    std::optional<qrcodegen::QrCode> qr;

    // Authenticated metadata (never contains access/refresh tokens).
    SessionInfo session;
    AccountProfile profile;
    bool hasProfile = false;
    wire::ProductState productState;
    bool hasProductState = false;
    ClientDiagnostics diag;

    // Status & redacted error message.
    std::string statusMessage;
    std::string errorMessage;
};

struct Backend {
    pm::fs::path dir;
    std::shared_ptr<SessionManager> session;
    std::shared_ptr<SpotifyClient> client;
    std::mutex mu;
    UiState ui;
    std::shared_ptr<std::stop_source> activeJob;
    uint64_t nextGen = 1;

    ~Backend() { cancelJob(); }

    void cancelJob() {
        std::shared_ptr<std::stop_source> job;
        {
            std::lock_guard lock(mu);
            job = std::exchange(activeJob, {});
        }
        if (job) job->request_stop();
    }

    void shutdown() {
        cancelJob();
        std::lock_guard lock(mu);
        ui = {};
        ui.generation = ++nextGen;
        client.reset();
        session.reset();
        dir.clear();
    }

    static std::string stageCode(AuthStage s) {
        switch (s) {
        case AuthStage::Loading: return "loading";
        case AuthStage::SignedOut: return "signed_out";
        case AuthStage::StartingLogin: return "starting";
        case AuthStage::WaitingApproval: return "waiting";
        case AuthStage::SignedIn: return "signed_in";
        case AuthStage::Revoked: return "revoked";
        case AuthStage::Error: return "error";
        }
        return "signed_out";
    }

    void syncSettings(const Event& e) {
        if (!client) return;
        client->setUseClientToken(e.get("setting.client-token") != "Off");
        auto lang = e.get("setting.language");
        client->setLanguage(lang.empty() ? "en" : lang);
    }

    void init(const Event& e) {
        auto nextDir = pm::fs::path(pm::wide(e.get("data.directory")));
        bool sameDir = (!dir.empty() && dir == nextDir && session && client);
        if (!sameDir) {
            cancelJob();
            dir = nextDir;
            SessionConfig sc;
            sc.dataDir = dir;
            session = std::make_shared<SessionManager>(std::move(sc));
            ClientConfig cc;
            std::lock_guard lock(mu);
            client = std::make_shared<SpotifyClient>(std::move(cc), session);
            ui = {};
            ui.stage = AuthStage::Loading;
            ui.offline = (e.get("offline") == "1");
        } else {
            std::lock_guard lock(mu);
            ui.offline = (e.get("offline") == "1");
        }
        syncSettings(e);
        if (!sameDir) startLoadSession(e);
    }

    void startLoadSession(const Event& e) {
        cancelJob();
        auto stopSrc = std::make_shared<std::stop_source>();
        uint64_t gen = 0;
        {
            std::lock_guard lock(mu);
            activeJob = stopSrc;
            gen = ++nextGen;
            ui.generation = gen;
            ui.busy = true;
            ui.stage = AuthStage::Loading;
            ui.errorMessage.clear();
            ui.statusMessage = "Loading saved Spotify session…";
        }
        auto mgr = session;
        auto cli = client;
        const bool offline = (e.get("offline") == "1");
        auto token = stopSrc->get_token();
        if (!e.work([this, mgr, cli, gen, token, offline](auto wake) {
            ApiError err;
            bool opened = mgr->open(err);
            if (token.stop_requested()) return;
            auto info = mgr->info();
            AccountProfile prof;
            bool hasProf = false;
            wire::ProductState ps;
            bool hasPs = false;
            ApiError profileErr;
            if (opened && info.hasSession && !offline) {
                hasProf = cli->fetchAccountProfile(token, prof, profileErr);
                if (token.stop_requested()) return;
                if (profileErr.kind != ErrorKind::SessionRevoked && profileErr.kind != ErrorKind::Offline) {
                    ApiError psErr;
                    hasPs = cli->fetchProductState(token, ps, psErr);
                    if (token.stop_requested()) return;
                }
            }
            if (token.stop_requested()) return;
            {
                std::lock_guard lock(mu);
                if (ui.generation != gen) return;
                activeJob.reset();
                ui.busy = false;
                ui.offline = offline;
                ui.session = mgr->info();
                ui.diag = cli->diagnostics();
                if (!opened) {
                    ui.stage = AuthStage::Error;
                    ui.errorMessage = err.message;
                    ui.statusMessage.clear();
                } else if (!ui.session.hasSession) {
                    ui.stage = AuthStage::SignedOut;
                    ui.statusMessage.clear();
                } else if (profileErr.kind == ErrorKind::SessionRevoked) {
                    ui.stage = AuthStage::Revoked;
                    ui.errorMessage = profileErr.message;
                    ui.statusMessage.clear();
                } else {
                    ui.stage = AuthStage::SignedIn;
                    if (hasProf) {
                        ui.profile = std::move(prof);
                        ui.hasProfile = true;
                        ui.statusMessage = ui.diag.profileSource == "pathfinder"
                            ? "Connected" : "Connected (v1/me fallback)";
                        ui.errorMessage = ui.diag.lastPathfinderError;
                    } else if (profileErr) {
                        ui.statusMessage = offline ? "Offline · saved session loaded" : "Session loaded";
                        ui.errorMessage = profileErr.message;
                    }
                    if (hasPs) {
                        ui.productState = std::move(ps);
                        ui.hasProductState = true;
                    }
                }
            }
            wake();
        })) {
            std::lock_guard lock(mu);
            ui.busy = false;
            ui.stage = AuthStage::Error;
            ui.errorMessage = "Could not start Spotify session worker.";
        }
    }

    void startLogin(const Event& e) {
        if (!session || !client) return;
        if (e.get("offline") == "1") {
            std::lock_guard lock(mu);
            ui.stage = AuthStage::Error;
            ui.errorMessage = "Network access is disabled in offline mode.";
            return;
        }
        cancelJob();
        auto stopSrc = std::make_shared<std::stop_source>();
        uint64_t gen = 0;
        {
            std::lock_guard lock(mu);
            activeJob = stopSrc;
            gen = ++nextGen;
            ui.generation = gen;
            ui.busy = true;
            ui.confirmSignOut = false;
            ui.stage = AuthStage::StartingLogin;
            ui.userCode.clear();
            ui.verificationUri.clear();
            ui.verificationUriComplete.clear();
            ui.pollNote = "Requesting device code from Spotify…";
            ui.errorMessage.clear();
            ui.statusMessage.clear();
            ui.qr.reset();
        }
        auto mgr = session;
        auto cli = client;
        auto cfg = mgr->config();
        auto token = stopSrc->get_token();
        if (!e.work([this, mgr, cli, cfg, gen, token](auto wake) {
            DeviceAuthorization auth;
            ApiError err;
            if (!startDeviceLogin(cfg, kDefaultDeviceScopes, token, auth, err)) {
                if (token.stop_requested()) return;
                std::lock_guard lock(mu);
                if (ui.generation != gen) return;
                activeJob.reset();
                ui.busy = false;
                ui.stage = AuthStage::Error;
                ui.errorMessage = err.message;
                ui.pollNote.clear();
                wake();
                return;
            }
            if (token.stop_requested()) return;
            std::optional<qrcodegen::QrCode> qr;
            const std::string targetUrl = auth.verificationUriComplete.empty()
                ? auth.verificationUri
                : auth.verificationUriComplete;
            try {
                qr = qrcodegen::QrCode::encodeText(targetUrl.c_str(), qrcodegen::QrCode::Ecc::MEDIUM);
            } catch (...) {}

            const uint64_t deadlineMs = nowUnixMs() + auth.expiresIn * 1000ull;
            uint64_t intervalSec = std::clamp<uint64_t>(auth.interval, 1, 60);
            {
                std::lock_guard lock(mu);
                if (ui.generation != gen) return;
                ui.stage = AuthStage::WaitingApproval;
                ui.userCode = auth.userCode;
                ui.verificationUri = auth.verificationUri;
                ui.verificationUriComplete = auth.verificationUriComplete;
                ui.codeExpiresAtMs = deadlineMs;
                ui.pollIntervalSec = intervalSec;
                ui.pollNote = "Waiting for approval in Spotify…";
                ui.qr = std::move(qr);
            }
            wake();

            while (!token.stop_requested()) {
                if (nowUnixMs() >= deadlineMs) {
                    std::lock_guard lock(mu);
                    if (ui.generation != gen) return;
                    activeJob.reset();
                    ui.busy = false;
                    ui.qr.reset();
                    ui.stage = AuthStage::Error;
                    ui.errorMessage = "Device login code expired. Try again.";
                    ui.pollNote.clear();
                    wake();
                    return;
                }
                if (!sleepInterruptible(intervalSec * 1000ull, token)) return;

                DevicePollResult poll;
                ApiError pollErr;
                if (!pollDeviceAuthorization(cfg, auth.deviceCode, token, poll, pollErr)) {
                    if (token.stop_requested()) return;
                    if (isRetryablePollError(pollErr)) {
                        std::lock_guard lock(mu);
                        if (ui.generation != gen) return;
                        ui.pollNote = "Temporary network issue · retrying…";
                        wake();
                        continue;
                    }
                    std::lock_guard lock(mu);
                    if (ui.generation != gen) return;
                    activeJob.reset();
                    ui.busy = false;
                    ui.qr.reset();
                    ui.stage = AuthStage::Error;
                    ui.errorMessage = pollErr.message;
                    ui.pollNote.clear();
                    wake();
                    return;
                }
                if (poll.status == DevicePollStatus::Pending) continue;
                if (poll.status == DevicePollStatus::SlowDown) {
                    intervalSec = std::min<uint64_t>(intervalSec + kSlowDownIncrementMs / 1000ull, 60);
                    std::lock_guard lock(mu);
                    if (ui.generation != gen) return;
                    ui.pollIntervalSec = intervalSec;
                    ui.pollNote = "Slowing down poll interval…";
                    wake();
                    continue;
                }
                if (poll.status == DevicePollStatus::Expired || poll.status == DevicePollStatus::Denied) {
                    std::lock_guard lock(mu);
                    if (ui.generation != gen) return;
                    activeJob.reset();
                    ui.busy = false;
                    ui.qr.reset();
                    ui.stage = AuthStage::Error;
                    ui.errorMessage = poll.status == DevicePollStatus::Expired
                        ? "Device login code expired. Try again."
                        : "Spotify sign-in was cancelled.";
                    ui.pollNote.clear();
                    wake();
                    return;
                }
                if (poll.status == DevicePollStatus::Approved && poll.session) {
                    ApiError saveErr;
                    bool saved = mgr->saveSession(*poll.session, saveErr);
                    {
                        std::lock_guard lock(mu);
                        if (ui.generation != gen) return;
                        ui.pollNote = "Signed in! Loading account profile…";
                    }
                    wake();

                    AccountProfile prof;
                    ApiError profErr;
                    bool hasProf = cli->fetchAccountProfile(token, prof, profErr);
                    if (token.stop_requested()) return;
                    wire::ProductState ps;
                    ApiError psErr;
                    bool hasPs = (profErr.kind != ErrorKind::SessionRevoked && profErr.kind != ErrorKind::Offline) &&
                                 cli->fetchProductState(token, ps, psErr);
                    if (token.stop_requested()) return;

                    {
                        std::lock_guard lock(mu);
                        if (ui.generation != gen) return;
                        activeJob.reset();
                        ui.busy = false;
                        ui.qr.reset();
                        ui.userCode.clear();
                        ui.verificationUri.clear();
                        ui.verificationUriComplete.clear();
                        ui.pollNote.clear();
                        ui.session = mgr->info();
                        ui.diag = cli->diagnostics();
                        ui.stage = AuthStage::SignedIn;
                        if (hasProf) {
                            ui.profile = std::move(prof);
                            ui.hasProfile = true;
                        }
                        if (hasPs) {
                            ui.productState = std::move(ps);
                            ui.hasProductState = true;
                        }
                        ui.statusMessage = saved ? "Connected" : "Connected (pending disk save)";
                        if (!saved) ui.errorMessage = saveErr.message;
                        else if (profErr) ui.errorMessage = profErr.message;
                        else ui.errorMessage = ui.diag.lastPathfinderError;
                    }
                    wake();
                    return;
                }
            }
        })) {
            std::lock_guard lock(mu);
            activeJob.reset();
            ui.busy = false;
            ui.stage = AuthStage::Error;
            ui.errorMessage = "Could not start device login worker.";
        }
    }

    void startRefreshProfile(const Event& e, bool forceTokenRefresh) {
        if (!session || !client) return;
        if (e.get("offline") == "1") {
            std::lock_guard lock(mu);
            ui.errorMessage = "Network access is disabled in offline mode.";
            return;
        }
        syncSettings(e);
        cancelJob();
        auto stopSrc = std::make_shared<std::stop_source>();
        uint64_t gen = 0;
        {
            std::lock_guard lock(mu);
            activeJob = stopSrc;
            gen = ++nextGen;
            ui.generation = gen;
            ui.busy = true;
            ui.confirmSignOut = false;
            ui.errorMessage.clear();
            ui.statusMessage = forceTokenRefresh ? "Rotating access & refresh tokens…" : "Refreshing Spotify profile…";
        }
        auto mgr = session;
        auto cli = client;
        auto token = stopSrc->get_token();
        if (!e.work([this, mgr, cli, gen, token, forceTokenRefresh](auto wake) {
            ApiError err;
            if (forceTokenRefresh) {
                SecretString fresh;
                if (!mgr->forceRefresh(token, fresh, err)) {
                    if (token.stop_requested()) return;
                    std::lock_guard lock(mu);
                    if (ui.generation != gen) return;
                    activeJob.reset();
                    ui.busy = false;
                    ui.session = mgr->info();
                    ui.diag = cli->diagnostics();
                    if (err.kind == ErrorKind::SessionRevoked) ui.stage = AuthStage::Revoked;
                    ui.errorMessage = err.message;
                    ui.statusMessage.clear();
                    wake();
                    return;
                }
                if (token.stop_requested()) return;
            }
            AccountProfile prof;
            ApiError profErr;
            bool hasProf = cli->fetchAccountProfile(token, prof, profErr);
            if (token.stop_requested()) return;
            wire::ProductState ps;
            ApiError psErr;
            bool hasPs = (profErr.kind != ErrorKind::SessionRevoked && profErr.kind != ErrorKind::Offline) &&
                         cli->fetchProductState(token, ps, psErr);
            if (token.stop_requested()) return;

            // Flush any pending rotated token after the server accepted it.
            bool flushed = false;
            ApiError flushErr;
            mgr->flushPending(flushed, flushErr);

            {
                std::lock_guard lock(mu);
                if (ui.generation != gen) return;
                activeJob.reset();
                ui.busy = false;
                ui.session = mgr->info();
                ui.diag = cli->diagnostics();
                if (profErr.kind == ErrorKind::SessionRevoked) {
                    ui.stage = AuthStage::Revoked;
                    ui.errorMessage = profErr.message;
                    ui.statusMessage.clear();
                } else {
                    ui.stage = AuthStage::SignedIn;
                    if (hasProf) {
                        ui.profile = std::move(prof);
                        ui.hasProfile = true;
                        ui.errorMessage = ui.diag.lastPathfinderError;
                        ui.statusMessage = forceTokenRefresh ? "Token refreshed & saved" : "Profile updated";
                    } else {
                        ui.errorMessage = profErr.message;
                        ui.statusMessage = forceTokenRefresh ? "Token rotated (profile check failed)" : "Refresh failed";
                    }
                    if (hasPs) {
                        ui.productState = std::move(ps);
                        ui.hasProductState = true;
                    }
                }
            }
            wake();
        })) {
            std::lock_guard lock(mu);
            activeJob.reset();
            ui.busy = false;
            ui.errorMessage = "Could not start Spotify worker.";
        }
    }

    void startLogout(const Event& e) {
        if (!session) return;
        cancelJob();
        auto stopSrc = std::make_shared<std::stop_source>();
        uint64_t gen = 0;
        {
            std::lock_guard lock(mu);
            activeJob = stopSrc;
            gen = ++nextGen;
            ui.generation = gen;
            ui.busy = true;
            ui.confirmSignOut = false;
            ui.statusMessage = "Signing out…";
            ui.errorMessage.clear();
        }
        auto mgr = session;
        auto cli = client;
        if (!e.work([this, mgr, cli, gen](auto wake) {
            ApiError err;
            bool ok = mgr->logout(err);
            std::lock_guard lock(mu);
            if (ui.generation != gen) return;
            activeJob.reset();
            ui.busy = false;
            ui.qr.reset();
            ui.userCode.clear();
            ui.verificationUri.clear();
            ui.verificationUriComplete.clear();
            ui.pollNote.clear();
            ui.session = mgr->info();
            ui.diag = cli->diagnostics();
            if (ok) {
                ui.hasProfile = false;
                ui.profile = {};
                ui.hasProductState = false;
                ui.productState = {};
                ui.stage = AuthStage::SignedOut;
                ui.statusMessage.clear();
            } else {
                ui.stage = AuthStage::Error;
                ui.errorMessage = err.message;
            }
            wake();
        })) {
            std::lock_guard lock(mu);
            activeJob.reset();
            ui.busy = false;
            ui.errorMessage = "Could not start sign-out worker.";
        }
    }

    void action(const Event& e) {
        auto target = e.target();
        int slot = 0;
        std::from_chars(target.data(), target.data() + target.size(), slot);
        if (slot == 9) { e.send("settings"); return; }
        if (slot == 1) { startLogin(e); e.send("top"); return; }
        if (slot == 2) {
            cancelJob();
            std::lock_guard lock(mu);
            ui.busy = false;
            ui.qr.reset();
            ui.userCode.clear();
            ui.verificationUri.clear();
            ui.verificationUriComplete.clear();
            ui.pollNote.clear();
            ui.confirmSignOut = false;
            ui.stage = ui.session.hasSession ? AuthStage::SignedIn : AuthStage::SignedOut;
            ui.statusMessage.clear();
            return;
        }
        if (slot == 3) {
            std::string url;
            {
                std::lock_guard lock(mu);
                url = ui.verificationUriComplete.empty() ? ui.verificationUri : ui.verificationUriComplete;
            }
            if (!isSpotifyVerificationUrl(url)) return;
            auto wide = pm::wide(url);
            if (INT_PTR(ShellExecuteW(nullptr, L"open", wide.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) <= 32) {
                std::lock_guard lock(mu);
                ui.errorMessage = "Could not open your default browser.";
            }
            return;
        }
        if (slot == 4) {
            std::string code;
            { std::lock_guard lock(mu); code = ui.userCode; }
            if (!code.empty()) e.send("clipboard.copy", code);
            return;
        }
        if (slot == 5) {
            std::string url;
            {
                std::lock_guard lock(mu);
                url = ui.verificationUriComplete.empty() ? ui.verificationUri : ui.verificationUriComplete;
            }
            if (isSpotifyVerificationUrl(url)) e.send("clipboard.copy", url);
            return;
        }
        if (slot == 6) { startRefreshProfile(e, false); return; }
        if (slot == 7) { startRefreshProfile(e, true); return; }
        if (slot == 8) {
            std::lock_guard lock(mu);
            ui.confirmSignOut = true;
            return;
        }
        if (slot == 10) { startLogout(e); e.send("top"); return; }
        if (slot == 11) {
            std::lock_guard lock(mu);
            ui.confirmSignOut = false;
            return;
        }
        if (slot == 12) {
            startLoadSession(e);
            return;
        }
    }

    void ensureInitialized(const pm::fs::path& nextDir, bool offline, bool useClientToken = true, const std::string& lang = "en") {
        bool sameDir = (!dir.empty() && dir == nextDir && session && client);
        if (!sameDir) {
            cancelJob();
            dir = nextDir;
            SessionConfig sc;
            sc.dataDir = dir;
            session = std::make_shared<SessionManager>(std::move(sc));
            ClientConfig cc;
            std::lock_guard lock(mu);
            client = std::make_shared<SpotifyClient>(std::move(cc), session);
            ui = {};
            ui.stage = AuthStage::Loading;
            ui.offline = offline;
        } else {
            std::lock_guard lock(mu);
            ui.offline = offline;
        }
        if (client) {
            client->setUseClientToken(useClientToken);
            client->setLanguage(lang.empty() ? "en" : lang);
        }
    }

    std::shared_ptr<SpotifyClient> clientPtr() {
        std::lock_guard lock(mu);
        return client;
    }

    std::shared_ptr<SessionManager> sessionPtr() {
        std::lock_guard lock(mu);
        return session;
    }

    UiState snapshot() {
        std::lock_guard lock(mu);
        return ui;
    }

    void updateProductState(const wire::ProductState& ps) {
        std::lock_guard lock(mu);
        ui.productState = ps;
        ui.hasProductState = true;
    }

    void updateDiagnosticsAndError(const ClientDiagnostics& d, const std::string& errMsg) {
        std::lock_guard lock(mu);
        ui.diag = d;
        if (!errMsg.empty()) ui.errorMessage = errMsg;
    }

    static std::string formatRemaining(uint64_t expiresAtMs) {
        uint64_t now = nowUnixMs();
        if (expiresAtMs <= now) return "Expired";
        uint64_t secs = (expiresAtMs - now) / 1000ull;
        if (secs >= 3600) return std::format("{}h {}m", secs / 3600, (secs % 3600) / 60);
        if (secs >= 60) return std::format("{}m {}s", secs / 60, secs % 60);
        return std::format("{}s", secs);
    }

    static int countScopes(std::string_view scope) {
        int count = 0;
        bool inWord = false;
        for (char c : scope) {
            if (c == ' ' || c == '\t') inWord = false;
            else if (!inWord) { inWord = true; ++count; }
        }
        return count;
    }

    void panel(const Event& e) {
        UiState snap;
        {
            std::lock_guard lock(mu);
            snap = ui;
        }
        const int flags =
            (snap.busy ? 1 : 0) |
            (snap.confirmSignOut ? 2 : 0) |
            (snap.offline ? 4 : 0) |
            (snap.hasProfile ? 8 : 0) |
            (snap.hasProductState ? 16 : 0) |
            (snap.session.pendingPersist ? 32 : 0) |
            (snap.qr.has_value() ? 64 : 0);

        // Preferred rich C++ surface (Material 3 Expressive + Apple Music in plugin_spotify.inl).
        if (e.send("spotify.auth", stageCode(snap.stage), snap.statusMessage, flags)) {
            if (snap.stage == AuthStage::WaitingApproval) {
                std::string url = snap.verificationUriComplete.empty()
                    ? snap.verificationUri
                    : snap.verificationUriComplete;
                double interval = std::clamp<double>(double(snap.pollIntervalSec), 1.0, 60.0);
                e.send("spotify.meta", snap.userCode, url, interval);
                uint64_t leftSec = snap.codeExpiresAtMs > nowUnixMs() ? (snap.codeExpiresAtMs - nowUnixMs()) / 1000ull : 0;
                e.send("spotify.diag", snap.pollNote, snap.errorMessage, double(std::min<uint64_t>(leftSec, 65535)));
                return;
            }
            if (snap.stage == AuthStage::SignedIn || snap.stage == AuthStage::Revoked) {
                std::string name = snap.hasProfile && !snap.profile.displayName.empty()
                    ? snap.profile.displayName
                    : (!snap.session.username.empty() ? snap.session.username : "Spotify account");
                std::string tier = snap.hasProductState && !snap.productState.catalogue.empty()
                    ? snap.productState.catalogue
                    : (snap.hasProfile ? snap.profile.product : "");
                std::string username = snap.profile.username.empty() ? snap.session.username : snap.profile.username;
                std::string meta = username;
                if (!snap.profile.country.empty()) meta += (meta.empty() ? "" : "  ·  ") + snap.profile.country;
                if (!tier.empty()) meta += (meta.empty() ? "" : "  ·  ") + tier;
                e.send("spotify.profile", truncateUtf8(name, 250), truncateUtf8(meta, 500), 0);

                std::string summary =
                    "Token TTL: " + formatRemaining(snap.session.expiresAtMs) +
                    "\nScopes: " + std::to_string(countScopes(snap.session.scope)) +
                    "\nRefreshes: " + std::to_string(snap.session.refreshCount) +
                    "\nClient token: " + (snap.diag.clientTokenEnabled
                        ? (snap.diag.clientTokenReady ? "Cached" : (!snap.diag.lastClientTokenError.empty() ? "Error" : "Idle"))
                        : "Off") +
                    "\nProfile API: " + (snap.diag.profileSource.empty() ? "—" : snap.diag.profileSource) +
                    "\nLast HTTP: " + (snap.diag.lastHttpStatus ? std::to_string(snap.diag.lastHttpStatus) : "—") +
                    (!snap.diag.lastErrorEndpoint.empty() ? " (" + snap.diag.lastErrorEndpoint + ")" : "") +
                    "\nStorage: DPAPI + atomic mutex" + (snap.session.pendingPersist ? " (pending flush)" : "");
                e.send("spotify.meta", snap.diag.deviceIdPrefix, summary,
                       double(std::min<uint64_t>(snap.session.refreshCount, 65535)));
                e.send("spotify.diag", tier, snap.errorMessage,
                       double(std::min<size_t>(snap.hasProductState ? snap.productState.attributeCount : 0, 65535)));
                uint32_t avatarRgb = snap.profile.avatarColor.value_or(0x1db954u) & 0xFFFFFFu;
                e.send("spotify.avatar", std::format("{:06x}", avatarRgb), snap.profile.avatarUrl, 0);
                return;
            }
            e.send("spotify.diag", snap.pollNote, snap.errorMessage, 0);
            return;
        }

        // Standard Panel UI 2 fallback for older hosts without spotify.auth.
        e.send("header", "Spotify", snap.stage == AuthStage::SignedIn ? "Connected" : "Sign-in test");
        e.tool(9, "Spotify settings", "settings");
        if (!snap.errorMessage.empty()) e.send("status", "Error", snap.errorMessage);
        if (snap.stage == AuthStage::SignedOut || snap.stage == AuthStage::Error) {
            e.send("note", "Connect Spotify", "Uses OAuth 2.0 Device Authorization with DPAPI session storage.");
            e.button(1, "Sign in with Spotify", true);
        } else if (snap.stage == AuthStage::WaitingApproval) {
            e.region("spotify.qr", 220);
            e.send("status", "Code: " + snap.userCode, snap.pollNote);
            e.button(3, "Open Spotify", true);
            e.button(4, "Copy code");
            e.button(2, "Cancel");
        } else if (snap.stage == AuthStage::SignedIn) {
            e.send("status", snap.hasProfile ? snap.profile.displayName : "Signed in",
                   "TTL: " + formatRemaining(snap.session.expiresAtMs));
            e.button(6, "Refresh profile", true);
            e.button(7, "Test token refresh");
            e.button(snap.confirmSignOut ? 10 : 8, snap.confirmSignOut ? "Confirm sign out" : "Sign out");
            if (snap.confirmSignOut) e.button(11, "Cancel");
        }
    }

    void paintQr(const Event& e) {
        std::optional<qrcodegen::QrCode> qr;
        {
            std::lock_guard lock(mu);
            qr = ui.qr;
        }
        if (!qr) return;
        float w = e.e->width, h = e.e->height;
        int n = qr->getSize();
        float unit = std::floor(std::min(w, h) / float(n + 8));
        if (unit < 1.f) return;
        float edge = float(n + 8) * unit;
        float x = std::floor((w - edge) * 0.5f), y = std::floor((h - edge) * 0.5f);
        auto rect = [&](float a, float b, float rw, float rh, uint32_t ink) {
            e.e->draw(e.e->context, nullptr, a, b, rw, rh, 0, ink);
        };
        rect(x, y, edge, edge, 0xffffffffu);
        for (int row = 0; row < n; ++row) {
            for (int col = 0; col < n;) {
                if (!qr->getModule(col, row)) { ++col; continue; }
                int first = col++;
                while (col < n && qr->getModule(col, row)) ++col;
                rect(x + float(first + 4) * unit, y + float(row + 4) * unit, float(col - first) * unit, unit, 0xff101614u);
            }
        }
    }
};

inline Backend& sharedBackend() {
    static Backend app;
    return app;
}

inline void handle(const YadaEventV1* raw) {
    Event e{raw};
    if (!e.valid()) return;
    auto& app = sharedBackend();
    auto event = e.name();
    if (event == "startup") app.init(e);
    else if (event == "shutdown") app.shutdown();
    else if (event == "views") {
        e.send("panel.available");
        e.sidebar("spotify", "Spotify", "spotify", e.get("panel") == "1");
    } else if (event == "activate" && e.target() == "spotify") {
        e.send("panel.open");
    } else if (event == "panel") {
        app.panel(e);
    } else if (event == "panel.action") {
        app.action(e);
    } else if (event == "paint" && e.target() == "spotify.qr") {
        app.paintQr(e);
    }
}

} // namespace yada::spotify
