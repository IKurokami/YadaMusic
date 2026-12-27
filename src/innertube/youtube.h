#pragma once
#include "audio/audio.h"
#include "models/catalog.h"
namespace pm::yt {
using Stop=std::stop_token;
class InnerTubeClient;
class YouTubeMusic final {
    std::shared_ptr<InnerTubeClient> api;
public:
    explicit YouTubeMusic(const fs::path& profile);
    Status status()const;
    using FeedPreview=std::function<void(Result)>;
    Result get(const Query&,Stop,const FeedPreview& preview={});
    void refreshIdentity(Stop);
    Str apply(const Command&,Stop);
    Suggestions suggestions(View,Stop);
    Str lyrics(View videoId,Stop);
    VideoInfo videoInfo(View videoId,Stop);
    ResolveStream resolver(View videoId,Quality);
    ResolveStream videoResolver(View videoId,Quality);
    std::string artwork(View url,Stop);
    std::shared_ptr<const std::string> sharedArtwork(View url,Stop);
    void releaseMemory();
    Statistics stats()const;
    void cacheLimit(size_t megabytes);
    void clearCache();
};
std::unique_ptr<YouTubeMusic> connect(const fs::path& profile);
namespace detail {
Result parseFeed(std::string_view xml);
std::vector<Str> readCsv(std::string_view csv);
int duration(View iso8601);
}
}
