#pragma once
#include "innertube/google.h"
#include "innertube/music_cache.h"
#include "audio/decoder.h"
namespace pm::yt {
// Discriminants shared with ytm::payload.
enum class Endpoint : unsigned { Search=0,Browse=1,Next=2,Suggestions=3,Radio=4,Mix=5,Song=6 };
struct Request {
    Endpoint endpoint;
    std::string body;
    bool publicDisk=false;
    bool refresh=false;
    MetadataCache::DiskUse diskUse=MetadataCache::DiskUse::Normal;
    MetadataCache::Preview preview;
    Request(Endpoint,View key,View params={},View continuation={},bool disk=false,bool refresh=false);
};
struct Compatibility {
    static constexpr View origin=L"https://music.youtube.com";
    static constexpr View name=L"WEB_REMIX",clientNumber=L"67";
    static constexpr size_t responseLimit=8*1024*1024;
    static View endpoint(Endpoint);
    static Str filter(Filter);
    static View page(Page);
    static Str version();
};
class SessionManager {
    fs::path root;
    mutable std::mutex mutex;
    std::unique_ptr<AuthenticationService> auth;
    std::atomic<uint64_t> generation{};
    std::atomic<bool> selected{},webSignedIn{},hlsMode{};
    std::mutex visitorMutex;
    std::condition_variable_any versionReady;
    bool loadingVersion{};
    Str visitor,version,region;
    double validUntil{},checkVersion{},deniedUntil{},lastRotate{};
public:
    explicit SessionManager(fs::path folder):root(std::move(folder)){}
    uint64_t epoch()const{return generation.load();}
    const fs::path& profileDir()const{return root;}
    Grant grant(Stop);
    Status status();
    Str apply(const Command&,Stop);
    void expire(uint64_t);
    bool hasWebSession()const{return webSignedIn.load();}
    WebSession webSession()const;
    void setWebIdentity(View name,View picture,uint64_t epoch);
    void updateWebCookies(std::string_view setCookies,uint64_t epoch);
    bool rotateWebCookies(Stop,Counters&,uint64_t epoch);
    bool visionosHls()const{return hlsMode.load();}
    void setVisionosHls(bool v){hlsMode.store(v);}
    Str visitorId();
    Str country();
    Str clientVersion(Stop,Counters&);
    void rememberVisitor(View);
};
class InnerTubeClient {
    std::atomic<double> retryAt{};
    struct VerifiedResponse { Json data; std::string bytes; };
    VerifiedResponse perform(View endpointName,const std::string& rawBody,bool publicDisk,bool signedWeb,uint64_t,Stop);
public:
    SessionManager session;
    Counters counters;
    MetadataCache cache;
    ArtworkCache covers;
    explicit InnerTubeClient(const fs::path& dir):session(dir),cache(dir,counters),covers(cache,counters){}
    Json call(const Request&,Stop);
    Json callSignedIn(View endpointName,const Json& body,Stop);
};

namespace detail {
bool isLoggedOut(Node response);
Channel accountHeader(Node response);
struct UnknownCatalog final:std::runtime_error {
    UnknownCatalog():std::runtime_error("YouTube Music returned an unrecognized page"){}
};
struct MissingPage final:std::runtime_error {
    MissingPage():std::runtime_error("This music page is unavailable"){}
};
struct WatchTabs { Str lyrics,related; };
WatchTabs watchTabs(Node);
Str songCounterpart(Node,View videoId);
VideoInfo videoTarget(Node,View videoId);
std::string radioBody(const Query&);
Result catalog(Node,const Query&);
Result accountRows(Node,const Query&);
Suggestions suggest(Node);
Str lyricsText(Node);
std::expected<StreamLease,MediaError> audioFormat(Node,View videoId,Quality,Counters* stats=nullptr);
}
struct SearchService {
    InnerTubeClient& api;
    Result find(const Query&,Stop);
    Suggestions suggest(View,Stop);
};
struct BrowseService {
    InnerTubeClient& api;
    Result get(const Query&,Stop,const YouTubeMusic::FeedPreview& preview={});
};
struct RecommendationService {
    InnerTubeClient& api;
    Result song(const Query&,Stop);
    Result next(const Query&,Stop);
    Result related(const Query&,Stop);
    Str lyrics(View videoId,Stop);
    VideoInfo video(View videoId,Stop);
};
struct LibraryService {
    InnerTubeClient& api;
    Result get(const Query&,Stop);
    Str apply(const Command&,Stop);
};
class StreamResolver : public std::enable_shared_from_this<StreamResolver> {
    std::shared_ptr<InnerTubeClient> api;
    std::mutex mutex;
    Str videoId;
    Quality quality;
    StreamLease last;
    std::optional<MediaError> unavailable;
    double retryAfter{};
    uint64_t session{};
    bool progressiveRefused{};
    bool video{};
public:
    StreamResolver(std::shared_ptr<InnerTubeClient> c,Str id,Quality q,bool isVideo=false)
        :api(std::move(c)),videoId(std::move(id)),quality(q),video(isVideo){}
    StreamLease get(Stop);
    void markRefused();
};
}
