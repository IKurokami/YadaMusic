// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "error.h"
#include <charconv>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace yada::spotify::wire {

struct Field {
    uint32_t number = 0;
    uint8_t type = 0;
    uint64_t varint = 0;
    std::span<const uint8_t> bytes;
};

inline void writeVarint(std::vector<uint8_t>& buf, uint64_t value) {
    do {
        uint8_t byte = static_cast<uint8_t>(value & 0x7Fu);
        value >>= 7;
        if (value) byte |= 0x80u;
        buf.push_back(byte);
    } while (value);
}

inline void writeTag(std::vector<uint8_t>& buf, uint32_t number, uint8_t wireType) {
    writeVarint(buf, (static_cast<uint64_t>(number) << 3) | static_cast<uint64_t>(wireType));
}

inline void writeVarintField(std::vector<uint8_t>& buf, uint32_t number, uint64_t value) {
    writeTag(buf, number, 0);
    writeVarint(buf, value);
}

inline void writeBytesField(std::vector<uint8_t>& buf, uint32_t number, std::span<const uint8_t> data) {
    writeTag(buf, number, 2);
    writeVarint(buf, data.size());
    buf.insert(buf.end(), data.begin(), data.end());
}

inline void writeStringField(std::vector<uint8_t>& buf, uint32_t number, std::string_view text) {
    writeTag(buf, number, 2);
    writeVarint(buf, text.size());
    buf.insert(buf.end(), reinterpret_cast<const uint8_t*>(text.data()),
               reinterpret_cast<const uint8_t*>(text.data()) + text.size());
}

inline bool readVarint(std::span<const uint8_t> input, size_t& pos, uint64_t& out) {
    out = 0;
    uint32_t shift = 0;
    while (pos < input.size()) {
        uint8_t byte = input[pos++];
        if (shift == 63 && byte > 1) return false;
        out |= static_cast<uint64_t>(byte & 0x7Fu) << shift;
        if ((byte & 0x80u) == 0) return true;
        shift += 7;
        if (shift >= 64) return false;
    }
    return false;
}

inline bool decodeFields(std::span<const uint8_t> input, std::vector<Field>& out, ApiError& err) {
    out.clear();
    size_t pos = 0;
    while (pos < input.size()) {
        uint64_t tag = 0;
        if (!readVarint(input, pos, tag) || tag > std::numeric_limits<uint32_t>::max()) {
            err = ApiError::make(ErrorKind::Decode, "Invalid protobuf tag.");
            return false;
        }
        uint32_t number = static_cast<uint32_t>(tag >> 3);
        uint8_t type = static_cast<uint8_t>(tag & 0x07u);
        if (number == 0) {
            err = ApiError::make(ErrorKind::Decode, "Protobuf field number 0.");
            return false;
        }
        Field f{number, type};
        if (type == 0) {
            if (!readVarint(input, pos, f.varint)) {
                err = ApiError::make(ErrorKind::Decode, "Truncated protobuf varint.");
                return false;
            }
        } else if (type == 1) {
            if (input.size() - pos < 8) {
                err = ApiError::make(ErrorKind::Decode, "Truncated 64-bit protobuf field.");
                return false;
            }
            f.bytes = input.subspan(pos, 8);
            pos += 8;
        } else if (type == 2) {
            uint64_t len = 0;
            if (!readVarint(input, pos, len) || len > input.size() - pos) {
                err = ApiError::make(ErrorKind::Decode, "Truncated length-delimited protobuf field.");
                return false;
            }
            f.bytes = input.subspan(pos, static_cast<size_t>(len));
            pos += static_cast<size_t>(len);
        } else if (type == 5) {
            if (input.size() - pos < 4) {
                err = ApiError::make(ErrorKind::Decode, "Truncated 32-bit protobuf field.");
                return false;
            }
            f.bytes = input.subspan(pos, 4);
            pos += 4;
        } else {
            err = ApiError::make(ErrorKind::Decode, "Unsupported protobuf wire type.");
            return false;
        }
        out.push_back(f);
    }
    return true;
}

inline std::optional<uint64_t> firstVarint(const std::vector<Field>& fields, uint32_t number) {
    for (const auto& f : fields) {
        if (f.number == number && f.type == 0) return f.varint;
    }
    return std::nullopt;
}

inline std::optional<std::span<const uint8_t>> firstBytes(const std::vector<Field>& fields, uint32_t number) {
    for (const auto& f : fields) {
        if (f.number == number && f.type == 2) return f.bytes;
    }
    return std::nullopt;
}

inline std::string firstString(const std::vector<Field>& fields, uint32_t number) {
    auto b = firstBytes(fields, number);
    if (!b) return {};
    return std::string(reinterpret_cast<const char*>(b->data()), b->size());
}

// Mirrors Gravify's build_client_token_request for Spotify Desktop clienttoken protobuf.
inline std::vector<uint8_t> buildClientTokenRequest(std::string_view desktopVersion,
                                                    std::string_view clientId,
                                                    std::string_view deviceId) {
    std::vector<uint8_t> win;
    writeVarintField(win, 1, 10);
    writeVarintField(win, 3, 22631);
    writeVarintField(win, 4, 2);
    writeVarintField(win, 6, 9);
    writeVarintField(win, 7, 34404);
    writeVarintField(win, 8, 34404);
    writeVarintField(win, 10, 1);

    std::vector<uint8_t> platform;
    writeBytesField(platform, 4, win);

    std::vector<uint8_t> connectivity;
    writeBytesField(connectivity, 1, platform);
    writeStringField(connectivity, 2, deviceId);

    std::vector<uint8_t> clientData;
    writeStringField(clientData, 1, desktopVersion);
    writeStringField(clientData, 2, clientId);
    writeBytesField(clientData, 3, connectivity);

    std::vector<uint8_t> request;
    writeVarintField(request, 1, 1); // REQUEST_CLIENT_DATA_REQUEST
    writeBytesField(request, 2, clientData);
    return request;
}

struct ClientTokenReply {
    SecretString token;
    uint64_t refreshAfterSeconds = 7200;
};

inline bool parseClientTokenResponse(std::span<const uint8_t> bytes, ClientTokenReply& out, ApiError& err) {
    std::vector<Field> outer;
    if (!decodeFields(bytes, outer, err)) return false;
    auto granted = firstBytes(outer, 2);
    if (!granted) {
        err = ApiError::make(ErrorKind::Decode, "Client token response missing granted_token.");
        return false;
    }
    std::vector<Field> fields;
    if (!decodeFields(*granted, fields, err)) return false;
    auto tokenBytes = firstBytes(fields, 1);
    if (!tokenBytes || tokenBytes->empty()) {
        err = ApiError::make(ErrorKind::Decode, "Client token response missing token.");
        return false;
    }
    std::string tokenStr(reinterpret_cast<const char*>(tokenBytes->data()), tokenBytes->size());
    for (unsigned char c : tokenStr) {
        if (c < 33 || c > 126) {
            err = ApiError::make(ErrorKind::Decode, "Client token contains invalid characters.");
            return false;
        }
    }
    uint64_t ttl = firstVarint(fields, 3).value_or(firstVarint(fields, 2).value_or(7200));
    if (ttl > 365ull * 24ull * 3600ull) {
        err = ApiError::make(ErrorKind::Decode, "Client token lifetime out of range.");
        return false;
    }
    out.token = SecretString(std::move(tokenStr));
    out.refreshAfterSeconds = ttl < 60 ? 60 : ttl;
    return true;
}

// Product state parsed from GET /nebula/v1/configuration/attributes (protobuf).
struct ProductState {
    std::string catalogue; // e.g. "premium" or "free"
    bool allowExplicit = true;
    bool explicitLocked = false;
    bool autoplay = true;
    bool shareActivity = false;
    std::optional<bool> allFollowers;
    bool topArtistsPublic = false;
    bool newPlaylistsPublic = true;
    std::optional<uint64_t> privateSessionSeconds;
    size_t attributeCount = 0;
};

inline bool parseProductState(std::span<const uint8_t> bytes, ProductState& out, ApiError& err) {
    std::vector<Field> top;
    if (!decodeFields(bytes, top, err)) return false;
    std::map<std::string, std::string> values;
    for (const auto& f : top) {
        if (f.number != 1 || f.type != 2) continue;
        std::vector<Field> entry;
        if (!decodeFields(f.bytes, entry, err)) return false;
        auto key = firstString(entry, 1);
        if (key.empty()) continue;
        auto valBytes = firstBytes(entry, 2);
        std::string val;
        if (valBytes) {
            std::vector<Field> vfields;
            if (!decodeFields(*valBytes, vfields, err)) return false;
            if (auto b = firstVarint(vfields, 2)) val = std::to_string(*b);
            else if (auto n = firstVarint(vfields, 3)) val = std::to_string(static_cast<int64_t>(*n));
            else val = firstString(vfields, 4);
        }
        values.insert_or_assign(std::move(key), std::move(val));
    }
    if (values.empty()) {
        err = ApiError::make(ErrorKind::Decode, "Product state response was empty.");
        return false;
    }
    auto get = [&](const char* k) -> std::string_view {
        auto it = values.find(k);
        return it == values.end() ? std::string_view{} : std::string_view(it->second);
    };
    auto isOn = [&](const char* k) -> std::optional<bool> {
        auto v = get(k);
        if (v.empty()) return std::nullopt;
        return v == "1" || v == "true";
    };
    out = {};
    out.attributeCount = values.size();
    out.catalogue = toLowerAscii(get("catalogue"));
    out.allowExplicit = isOn("filter-explicit-content").value_or(false) != true;
    out.explicitLocked = isOn("lock-filter-explicit-content").value_or(false);
    out.autoplay = isOn("autoplay").value_or(true);
    auto act = get("share-listening-activity");
    out.shareActivity = (act == "1" || act == "true");
    out.allFollowers = isOn("publish-activity");
    auto topArtists = get("public-toplist");
    if (!topArtists.empty()) {
        int64_t bits = 0;
        auto tr = std::from_chars(topArtists.data(), topArtists.data() + topArtists.size(), bits);
        if (tr.ec == std::errc{}) out.topArtistsPublic = (bits & 1) != 0;
    }
    out.newPlaylistsPublic = isOn("publish-playlist").value_or(true);
    auto timeout = get("incognito_mode_timeout");
    uint64_t secs = 0;
    if (!timeout.empty()) {
        auto r = std::from_chars(timeout.data(), timeout.data() + timeout.size(), secs);
        if (r.ec == std::errc{} && r.ptr == timeout.data() + timeout.size() && secs > 0)
            out.privateSessionSeconds = secs;
    }
    return true;
}

} // namespace yada::spotify::wire
