#pragma once
#include "innertube/innertube.h"
namespace pm::yt::rust {
struct Request { Str url,headers;std::string body; };
Request prepare(View endpoint,View version,View visitor,View country,std::string_view body,
                std::string_view cookie={},unsigned sessionIndex=0,std::string_view pageId={},View language={});
Str param(unsigned index);
enum ResolveFlags : unsigned {
    PreferHls = 1,
    ForceWebMusic = 2,
    ForceIosProducer = 4,
    IsPremium = 8,
};
StreamLease resolve(InnerTubeClient&,View id,Quality,Stop,unsigned flags=0);
StreamLease resolveVideo(InnerTubeClient&,View id,Quality,Stop,unsigned flags=0);
std::string sessionFromHtml(std::string_view cookie,std::string_view html,std::string_view setCookies);
bool checkPremium(std::string_view cookie,unsigned sessionIndex,std::string_view pageId,Stop);
std::optional<std::string> updateCookies(std::string_view cookie,std::string_view setCookies);
Str signHeaders(std::string_view cookie,unsigned sessionIndex,std::string_view pageId,View origin);
Str secondHost(View url);
}
