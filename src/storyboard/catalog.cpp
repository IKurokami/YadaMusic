// SPDX-License-Identifier: GPL-3.0-only
#include "storyboard/storyboard.h"
#include <nlohmann/json.hpp>
#include <winhttp.h>
#include <thread>
#include <atomic>
namespace pm::sb {
namespace {
using Json=nlohmann::json;
Str escape(View query){
    constexpr wchar_t hex[]=L"0123456789ABCDEF";
    Str value;
    for(unsigned char c:utf8(query.substr(0,240))){
        if(isalnum(c)||c=='-'||c=='.'||c=='_'||c=='~')value+=c;
        else{value+='%';value+=hex[c>>4];value+=hex[c&15];}
    }
    return value;
}
struct Net {
    HINTERNET h;
    ~Net(){if(h)WinHttpCloseHandle(h);}
};
// Only fixed metadata routes and small cover images. No accounts, cookies,
// beatmap archives or redirects to hosts supplied by search results.
std::string readBody(HINTERNET server,const Str& request,std::stop_token stop){
    if(stop.stop_requested())return {};
    Net req{WinHttpOpenRequest(server,L"GET",request.c_str(),nullptr,WINHTTP_NO_REFERER,
                               WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE)};
    DWORD disable=WINHTTP_DISABLE_COOKIES|WINHTTP_DISABLE_REDIRECTS;
    if(!req.h||!WinHttpSetOption(req.h,WINHTTP_OPTION_DISABLE_FEATURE,&disable,sizeof(disable))||
       !WinHttpSendRequest(req.h,WINHTTP_NO_ADDITIONAL_HEADERS,0,nullptr,0,0,0)||
       !WinHttpReceiveResponse(req.h,nullptr))return {};
    DWORD status=0,size=sizeof(status);
    if(!WinHttpQueryHeaders(req.h,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX,&status,&size,WINHTTP_NO_HEADER_INDEX)||status!=200)return {};
    std::string body;char temp[16384];DWORD got=0;
    while(!stop.stop_requested()&&WinHttpReadData(req.h,temp,sizeof(temp),&got)&&got){
        if(body.size()+got>2*1024*1024)return {};
        body.append(temp,got);
    }
    if(stop.stop_requested())return {};
    return body;
}
Json get(HINTERNET server,const Str& request,std::stop_token stop){
    auto body=readBody(server,request,stop);
    if(request.starts_with(L"/beatmapsets/")&&request!=L"/beatmapsets/search"){
        const auto tag=body.find("id=\"json-beatmapset\"");
        if(tag==body.npos)return {};
        auto start=body.find('>',tag);
        if(start==body.npos)return {};
        auto end=body.find("</script>",++start);
        if(end==body.npos)return {};
        return Json::parse(body.begin()+start,body.begin()+end,nullptr,false);
    }
    return Json::parse(body,nullptr,false);
}
Str field(const Json& j,const char* key){
    return j.contains(key)&&j.at(key).is_string()?wide(j.at(key).get<std::string>()).substr(0,512):Str{};
}
int integer(const Json& j,const char* key){
    return j.contains(key)&&j.at(key).is_number_integer()?j.at(key).get<int>():0;
}
}
std::vector<Entry> browse(std::stop_token stop){
    Net session{WinHttpOpen(L"YadaMusic storyboard catalog",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    if(!session.h||stop.stop_requested())return {};
    WinHttpSetTimeouts(session.h,2000,2500,2500,3500);
    Net official{WinHttpConnect(session.h,L"osu.ppy.sh",INTERNET_DEFAULT_HTTPS_PORT,0)};
    if(!official.h)return {};
    // The guest listing can ignore filters. Validate each flag locally.
    auto data=get(official.h,L"/beatmapsets/search",stop);
    std::vector<Entry> entries;
    if(!data.contains("beatmapsets")||!data["beatmapsets"].is_array())return {};
    for(auto& map:data["beatmapsets"]){
        int id=integer(map,"id");
        if(id<=0||!map.contains("storyboard")||map["storyboard"]!=true||
           !map.contains("nsfw")||map["nsfw"]!=false)continue;
        entries.push_back({field(map,"title"),field(map,"artist"),field(map,"creator"),{},0,id});
        if(entries.size()==12)break;
    }
    return entries;
}

std::string thumbnail(int set,std::stop_token stop){
    if(set<=0||stop.stop_requested())return {};
    Net session{WinHttpOpen(L"YadaMusic storyboard covers",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    if(!session.h)return {};
    WinHttpSetTimeouts(session.h,1800,2000,2000,3000);
    Net assets{WinHttpConnect(session.h,L"assets.ppy.sh",INTERNET_DEFAULT_HTTPS_PORT,0)};
    if(!assets.h)return {};
    return readBody(assets.h,std::format(L"/beatmaps/{}/covers/list@2x.jpg",set),stop);
}
Str searchURL(View query){return L"https://osu.ppy.sh/beatmapsets?e=storyboard&q="+escape(query);}
std::vector<Entry> search(View query,std::stop_token stop){
    Net session{WinHttpOpen(L"YadaMusic storyboard catalog",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0)};
    if(!session.h)throw std::runtime_error("Offline");
    WinHttpSetTimeouts(session.h,3500,4000,4000,5500);
    Net server{WinHttpConnect(session.h,L"api.sayobot.cn",INTERNET_DEFAULT_HTTPS_PORT,0)};
    if(!server.h)throw std::runtime_error("Offline");
    std::vector<int> ids;
    if(!query.empty()&&query.size()<10&&query.find_first_not_of(L"0123456789")==View::npos)
        ids.push_back(_wtoi(Str(query).c_str()));
    else{
        auto data=get(server.h,L"/beatmaplist?0=18&1=0&2=4&3="+escape(query),stop);
        if(!data.contains("data")||!data["data"].is_array())throw std::runtime_error("Catalog unavailable");
        for(auto& item:data["data"]){
            if(auto id=integer(item,"sid");id>0)ids.push_back(id);
            if(ids.size()>=18)break;
        }
    }
    Net official{WinHttpConnect(session.h,L"osu.ppy.sh",INTERNET_DEFAULT_HTTPS_PORT,0)};
    if(!official.h)throw std::runtime_error("Offline");
    std::vector<Entry> items(ids.size());
    std::atomic<size_t> next{};
    std::atomic<unsigned> valid{};
    auto checkSet=[&]{
        while(!stop.stop_requested()){
            size_t i=next++;
            if(i>=ids.size())break;
            auto map=get(official.h,L"/beatmapsets/"+std::to_wstring(ids[i]),stop);
            if(integer(map,"id")!=ids[i])continue;
            ++valid;
            if(!map.contains("storyboard")||map["storyboard"]!=true)continue;
            items[i]={field(map,"title"),field(map,"artist"),field(map,"creator"),{},0,ids[i]};
        }
    };
    {std::jthread first(checkSet);checkSet();}
    if(!ids.empty()&&!valid&&!stop.stop_requested())throw std::runtime_error("No metadata");
    std::erase_if(items,[](auto& e){return !e.set;});
    return items;
}
Str encode(const std::vector<Entry>& list){
    Json j=Json::array();
    for(auto& e:list)j.push_back({{"title",utf8(e.title)},{"artist",utf8(e.artist)},{"creator",utf8(e.creator)},
        {"path",utf8(e.path)},{"track",e.track},{"set",e.set},{"offset",e.offset}});
    return wide(j.dump());
}
std::vector<Entry> decode(View value){
    std::vector<Entry> entries;
    auto j=Json::parse(utf8(value),nullptr,false);
    if(j.is_array())for(auto& v:j){
        if(!v.is_object()||entries.size()>=1000)continue;
        Entry e{field(v,"title"),field(v,"artist"),field(v,"creator")};
        if(v.contains("path")&&v["path"].is_string())e.path=wide(v["path"].get<std::string>());
        if(v.contains("track")&&v["track"].is_number_unsigned())e.track=v["track"].get<uint64_t>();
        e.set=integer(v,"set");e.offset=std::clamp(integer(v,"offset"),-60000,60000);
        if(!e.path.empty()||e.set>0)entries.push_back(std::move(e));
    }
    return entries;
}
}
