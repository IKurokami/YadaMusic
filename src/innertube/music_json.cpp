#include "innertube/music_json.h"
namespace pm::yt {
std::expected<Json,JsonError> readDocument(std::string_view bytes){
    if(bytes.size()>8*1024*1024)return std::unexpected(JsonError::TooLarge);
    constexpr std::string_view prefix=")]}'";
    if(bytes.starts_with(prefix))bytes.remove_prefix(prefix.size());
    if(bytes.empty())return std::unexpected(JsonError::Unreadable);
    size_t values{};
    try{
        auto document=Json::parse(bytes.begin(),bytes.end(),[&](int depth,Json::parse_event_t,Json&){
            if(depth>96||++values>1250000)throw JsonError::TooComplex;
            return true;
        },false);
        if(!document.is_discarded())return document;
    }catch(JsonError e){return std::unexpected(e);}
    catch(const Json::exception&){/* No raw JSON, URLs or tokens in errors. */}
    return std::unexpected(JsonError::Unreadable);
}
Json parse(std::string_view bytes){
    auto result=readDocument(bytes);
    if(!result||!result->is_object())throw std::runtime_error("The service returned unreadable data");
    return std::move(*result);
}
}
