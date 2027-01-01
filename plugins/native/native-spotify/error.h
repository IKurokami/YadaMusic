// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace yada::spotify {

// Opaque secret wrapper (access token, refresh token, device code, client token).
// Zeroed with SecureZeroMemory on destruction and never printed in diagnostics.
class SecretString {
    std::string value_;
    void wipe() noexcept {
        if (!value_.empty()) {
            SecureZeroMemory(value_.data(), value_.size());
            value_.clear();
        }
    }
public:
    SecretString() = default;
    explicit SecretString(std::string v) : value_(std::move(v)) {}
    explicit SecretString(std::string_view v) : value_(v) {}
    explicit SecretString(const char* v) : value_(v ? v : "") {}
    SecretString(const SecretString&) = default;
    SecretString& operator=(const SecretString& other) {
        if (this != &other) {
            wipe();
            value_ = other.value_;
        }
        return *this;
    }
    SecretString(SecretString&& other) noexcept : value_(std::move(other.value_)) {
        other.value_.clear();
    }
    SecretString& operator=(SecretString&& other) noexcept {
        if (this != &other) {
            wipe();
            value_ = std::move(other.value_);
            other.value_.clear();
        }
        return *this;
    }
    ~SecretString() { wipe(); }

    std::string_view expose() const noexcept { return value_; }
    bool empty() const noexcept { return value_.empty(); }
    size_t size() const noexcept { return value_.size(); }
    bool operator==(const SecretString& other) const noexcept { return value_ == other.value_; }
    bool operator!=(const SecretString& other) const noexcept { return value_ != other.value_; }
};

inline bool isTokenChar(unsigned char c) noexcept {
    return std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '+' || c == '/' || c == '=';
}

inline std::string toLowerAscii(std::string_view s) {
    std::string out(s);
    for (char& c : out) c = char(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

inline std::string replaceAll(std::string_view input, std::string_view needle, std::string_view replacement) {
    if (needle.empty()) return std::string(input);
    std::string out;
    out.reserve(input.size());
    size_t pos = 0;
    while (pos < input.size()) {
        auto found = input.find(needle, pos);
        if (found == std::string_view::npos) {
            out.append(input.substr(pos));
            break;
        }
        out.append(input.substr(pos, found - pos));
        out.append(replacement);
        pos = found + needle.size();
    }
    return out;
}

inline std::string scrubBearer(std::string_view input) {
    auto lower = toLowerAscii(input);
    std::string out;
    out.reserve(input.size());
    size_t pos = 0;
    constexpr std::string_view prefix = "bearer ";
    while (pos < input.size()) {
        auto found = lower.find(prefix, pos);
        if (found == std::string::npos) {
            out.append(input.substr(pos));
            break;
        }
        size_t tokStart = found + prefix.size();
        out.append(input.substr(pos, tokStart - pos));
        size_t end = tokStart;
        while (end < input.size() && isTokenChar(static_cast<unsigned char>(input[end]))) ++end;
        if (end > tokStart) {
            out.append("<redacted>");
            pos = end;
        } else {
            pos = tokStart;
        }
    }
    return out;
}

inline std::string scrubJsonSecretFields(std::string current) {
    constexpr std::string_view keys[] = {
        "access_token", "refresh_token", "device_code", "client_token", "client-token", "authorization"
    };
    for (auto key : keys) {
        std::string needle = "\"" + std::string(key) + "\"";
        std::string lower = toLowerAscii(current);
        std::string next;
        next.reserve(current.size());
        size_t pos = 0;
        while (pos < current.size()) {
            auto found = lower.find(needle, pos);
            if (found == std::string::npos) {
                next.append(current.substr(pos));
                break;
            }
            size_t afterKey = found + needle.size();
            size_t cursor = afterKey;
            while (cursor < current.size() && std::isspace(static_cast<unsigned char>(current[cursor]))) ++cursor;
            if (cursor < current.size() && current[cursor] == ':') {
                ++cursor;
                while (cursor < current.size() && std::isspace(static_cast<unsigned char>(current[cursor]))) ++cursor;
                if (cursor < current.size() && current[cursor] == '"') {
                    size_t valStart = cursor + 1;
                    bool escaped = false;
                    size_t closeIdx = std::string::npos;
                    for (size_t i = valStart; i < current.size(); ++i) {
                        char ch = current[i];
                        if (escaped) escaped = false;
                        else if (ch == '\\') escaped = true;
                        else if (ch == '"') { closeIdx = i; break; }
                    }
                    if (closeIdx != std::string::npos) {
                        next.append(current.substr(pos, valStart - pos));
                        next.append("<redacted>");
                        pos = closeIdx;
                        continue;
                    }
                }
            }
            next.append(current.substr(pos, afterKey - pos));
            pos = afterKey;
        }
        current = std::move(next);
    }
    return current;
}

inline std::string scrubFormSecretFields(std::string current) {
    constexpr std::string_view keys[] = {
        "access_token=", "refresh_token=", "device_code=", "client_token="
    };
    for (auto key : keys) {
        std::string lower = toLowerAscii(current);
        std::string next;
        next.reserve(current.size());
        size_t pos = 0;
        while (pos < current.size()) {
            auto found = lower.find(key, pos);
            if (found == std::string::npos) {
                next.append(current.substr(pos));
                break;
            }
            size_t valStart = found + key.size();
            next.append(current.substr(pos, valStart - pos));
            size_t end = valStart;
            while (end < current.size()) {
                char ch = current[end];
                if (ch == '&' || ch == ' ' || ch == '\r' || ch == '\n' || ch == '"' || ch == '\'' || ch == '}' || ch == ']')
                    break;
                ++end;
            }
            if (end > valStart) {
                next.append("<redacted>");
                pos = end;
            } else {
                pos = valStart;
            }
        }
        current = std::move(next);
    }
    return current;
}

inline std::string scrubSpotifyTokenPrefixes(std::string_view input) {
    std::string out;
    out.reserve(input.size());
    size_t i = 0;
    while (i < input.size()) {
        bool boundary = (i == 0) || !isTokenChar(static_cast<unsigned char>(input[i - 1]));
        if (boundary && i + 24 <= input.size()) {
            auto tail = input.substr(i);
            if (tail.starts_with("BQ") || tail.starts_with("AQ")) {
                size_t end = i;
                while (end < input.size() && isTokenChar(static_cast<unsigned char>(input[end]))) ++end;
                if (end - i >= 24) {
                    out.append("<redacted>");
                    i = end;
                    continue;
                }
            }
        }
        out.push_back(input[i]);
        ++i;
    }
    return out;
}

// Truncates cleanly on a UTF-8 codepoint boundary to at most maxBytes.
inline std::string truncateUtf8(std::string_view input, size_t maxBytes) {
    if (input.size() <= maxBytes) return std::string(input);
    size_t n = maxBytes;
    while (n > 0 && (static_cast<unsigned char>(input[n]) & 0xC0) == 0x80) --n;
    return std::string(input.substr(0, n));
}

// Scrubs known secrets, Bearer credentials, JSON/form token fields, and Spotify-shaped tokens.
inline std::string redactText(std::string_view input, const std::vector<std::string_view>& knownSecrets = {}) {
    std::string out(input);
    for (auto secret : knownSecrets) {
        if (!secret.empty() && out.find(secret) != std::string::npos) {
            out = replaceAll(out, secret, "<redacted>");
        }
    }
    out = scrubBearer(out);
    out = scrubJsonSecretFields(std::move(out));
    out = scrubFormSecretFields(std::move(out));
    out = scrubSpotifyTokenPrefixes(out);
    constexpr size_t maxLen = 512;
    if (out.size() > maxLen) {
        out = truncateUtf8(out, maxLen) + "...";
    }
    return out;
}

enum class ErrorKind {
    None,
    MissingSession,
    SessionRevoked,
    Unauthorized,
    Forbidden,
    RateLimited,
    HttpStatus,
    GraphQl,
    SessionLock,
    SessionStorage,
    DeviceAuthExpired,
    DeviceAuthDenied,
    DeviceAuthInvalid,
    Network,
    Offline,
    Decode,
    InvalidInput,
    Cancelled
};

struct ApiError {
    ErrorKind kind = ErrorKind::None;
    unsigned status = 0;
    uint64_t retryAfterMs = 0;
    std::string message;

    explicit operator bool() const noexcept { return kind != ErrorKind::None; }
    bool ok() const noexcept { return kind == ErrorKind::None; }

    static ApiError none() { return {}; }
    static ApiError make(ErrorKind k, std::string msg, unsigned httpStatus = 0, uint64_t retryMs = 0) {
        return {k, httpStatus, retryMs, std::move(msg)};
    }
    static ApiError missingSession() {
        return make(ErrorKind::MissingSession, "No Spotify session found. Sign in first.");
    }
    static ApiError sessionRevoked() {
        return make(ErrorKind::SessionRevoked, "Spotify ended this session. Sign in again.");
    }
    static ApiError unauthorized() {
        return make(ErrorKind::Unauthorized, "Unauthorized (HTTP 401).", 401);
    }
    static ApiError forbidden(std::string msg) {
        return make(ErrorKind::Forbidden, "Forbidden (HTTP 403): " + std::move(msg), 403);
    }
    static ApiError rateLimited(uint64_t retryMs) {
        std::string msg = retryMs > 0
            ? std::format("Rate limited (HTTP 429). Retry after {}s.", (retryMs + 999) / 1000)
            : "Rate limited (HTTP 429).";
        return make(ErrorKind::RateLimited, std::move(msg), 429, retryMs);
    }
    static ApiError httpStatus(unsigned code, std::string msg) {
        return make(ErrorKind::HttpStatus, std::format("HTTP {}: {}", code, msg), code);
    }
    static ApiError cancelled() {
        return make(ErrorKind::Cancelled, "Request cancelled.");
    }
};

} // namespace yada::spotify
