#pragma once
#include "platform.h"
#include <stop_token>
namespace pm {
struct HttpReply {
    unsigned status{};
    Str mime,range,length,etag,retryAfter;
};
// Portable interface to the WinHTTP worker. cancel() never waits for DNS or a
// response. Requests never follow redirects or send ambient credentials/cookies.
class Http {
public:
    struct Pending;
    Http(View url,View method=L"GET",View headers={},std::string_view body={},std::stop_token stop={});
    Http(const Http&)=delete;
    Http& operator=(const Http&)=delete;
    ~Http();
    std::span<const char> read();
    HttpReply reply;
    static Str host(View url);
    static bool audioOrigin(View url);
    static bool mediaOrigin(View url);
    static bool hlsOrigin(View url);
private:
    std::unique_ptr<Pending> p;
};
Str urlEncode(View);
struct Response {unsigned status{};std::string data;};
Response request(View url,View method=L"GET",View headers={},std::string_view body={},size_t limit=2*1024*1024,std::stop_token stop={});
}
