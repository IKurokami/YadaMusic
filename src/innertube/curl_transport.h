#pragma once
#include "innertube/music_cache.h"
#include <expected>

namespace pm::yt {
struct HttpResult {
    unsigned status{};
    Str mime;
    long retrySeconds{};
    std::string body;
    std::string setCookies;
};
enum class NetworkFailure { Cancelled,TooLarge,Transient,Tls,Configuration,Failed };
struct CurlRequest {
    View url;
    View headers{};
    std::string_view body{};
    size_t limit=8*1024*1024;
    bool post=false;
};
// Only catalog, metadata and cover requests enter this layer. The media stream
// has a separate seekable byte window and never receives the account headers.
std::expected<HttpResult,NetworkFailure> sendRequest(const CurlRequest&,Counters&,Stop);
const char* message(NetworkFailure);
}
