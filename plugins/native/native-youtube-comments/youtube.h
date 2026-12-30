// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>
#include <winhttp.h>
#include <nlohmann/json.hpp>
#include <atomic>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace comments {
using Json=nlohmann::json;
using std::string;
struct Row {string author,text,age,likes,count,replies,avatar;};
struct Page {std::vector<Row> rows;string more;};
struct Failure {string message;};
inline const Json& field(const Json& j,const char* name){
    static const Json empty;
    auto i=j.find(name);return i==j.end()?empty:*i;
}
inline string value(const Json& j,const char* name){
    auto& v=field(j,name);
    return v.is_string()?v.get<string>():"";
}
inline const Json* first(const Json& j,const char* key,int depth=0){
    if(depth>40||!j.is_structured())return nullptr;
    if(auto i=j.find(key);i!=j.end())return &*i;
    for(auto& node:j)if(auto found=first(node,key,depth+1))return found;
    return nullptr;
}
inline string token(const Json& item){
    if(auto c=first(item,"continuationCommand"))return value(*c,"token");
    return {};
}
inline string initialToken(const Json& root,bool newest,int depth=0){
    if(depth>40||!root.is_structured())return {};
    auto& sort=field(field(root,"sortFilterSubMenuRenderer"),"subMenuItems");
    if(sort.is_array()&&sort.size()>=2&&value(sort[0],"title").starts_with("Top")&&
       value(sort[1],"title").starts_with("Newest"))return token(sort[newest?1:0]);
    for(auto& node:root)if(auto t=initialToken(node,newest,depth+1);!t.empty())return t;
    return {};
}
inline string section(const Json& root,int depth=0){
    if(depth>40||!root.is_structured())return {};
    auto& s=field(root,"itemSectionRenderer");
    if(value(s,"sectionIdentifier")=="comment-item-section"||value(s,"targetId")=="comments-section")
        return token(field(s,"contents"));
    for(auto& node:root)if(auto t=section(node,depth+1);!t.empty())return t;
    return {};
}
inline string shorten(string text,size_t limit){
    if(text.size()<=limit)return text;
    while(limit&&(static_cast<unsigned char>(text[limit])&192)==128)--limit;
    return text.substr(0,limit)+"…";
}
inline Page parse(const Json& response){
    Page result;
    std::map<string,Row> byId;
    std::vector<string> order;
    auto& mutations=field(field(field(response,"frameworkUpdates"),"entityBatchUpdate"),"mutations");
    for(auto& m:mutations){
        auto& c=field(field(m,"payload"),"commentEntityPayload");
        auto& p=field(c,"properties");
        auto& bar=field(c,"toolbar");
        auto id=value(p,"commentId");
        auto text=value(field(p,"content"),"content");
        if(id.empty()||text.empty())continue;
        byId[id]={shorten(value(field(c,"author"),"displayName"),96),shorten(text,15500),
                  value(p,"publishedTime"),value(bar,"likeCountNotliked"),value(bar,"replyCount"),{},
                  value(field(c,"author"),"avatarThumbnailUrl")};
        order.push_back(id);
    }
    for(auto name:{"onResponseReceivedEndpoints","onResponseReceivedActions"}){
        for(auto& endpoint:field(response,name)){
            for(auto command:{"reloadContinuationItemsCommand","appendContinuationItemsAction"}){
                for(auto& item:field(field(endpoint,command),"continuationItems")){
                    if(item.contains("continuationItemRenderer"))result.more=token(item);
                    auto& thread=field(item,"commentThreadRenderer");
                    if(thread.is_null())continue;
                    auto id=value(field(field(thread,"commentViewModel"),"commentViewModel"),"commentId");
                    if(auto it=byId.find(id);it!=byId.end())it->second.replies=token(field(thread,"replies"));
                }
            }
        }
    }
    for(auto& id:order)if(auto it=byId.find(id);it!=byId.end()){
        result.rows.push_back(std::move(it->second));byId.erase(it);
        if(result.rows.size()==60)break;
    }
    if(result.rows.empty()&&first(response,"commentThreadRenderer"))
        throw Failure{"YouTube changed the comment format. Check for a plugin update."};
    return result;
}
struct Client {
    using Internet=std::unique_ptr<void,decltype(&WinHttpCloseHandle)>;
    const std::atomic_bool& cancel;
    Internet session{WinHttpOpen(L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,nullptr,nullptr,0),WinHttpCloseHandle};
    Internet connection{nullptr,WinHttpCloseHandle};
    string version;
    explicit Client(const std::atomic_bool& stop,string ver={}):cancel(stop),version(std::move(ver)){
        if(!session)throw Failure{"Cannot start Windows HTTP."};
        WinHttpSetTimeouts(session.get(),4000,4500,5000,8000);
        connection.reset(WinHttpConnect(session.get(),L"www.youtube.com",INTERNET_DEFAULT_HTTPS_PORT,0));
        if(!connection)throw Failure{"Cannot connect to YouTube."};
    }
    string request(string body={}){
        if(cancel)throw Failure{"Cancelled"};
        const bool home=body.empty();
        Internet req{WinHttpOpenRequest(connection.get(),home?L"GET":L"POST",
            home?L"/":L"/youtubei/v1/next?prettyPrint=false",nullptr,nullptr,nullptr,WINHTTP_FLAG_SECURE),WinHttpCloseHandle};
        DWORD options=WINHTTP_DISABLE_COOKIES|WINHTTP_DISABLE_REDIRECTS;
        if(!req||!WinHttpSetOption(req.get(),WINHTTP_OPTION_DISABLE_FEATURE,&options,sizeof(options)))
            throw Failure{"Cannot start a public YouTube request."};
        std::wstring headers=L"Accept-Language: en-US,en;q=0.8\r\n";
        if(!home)headers+=L"Content-Type: application/json\r\nOrigin: https://www.youtube.com\r\nX-YouTube-Client-Name: 1\r\nX-YouTube-Client-Version: "+
            std::wstring(version.begin(),version.end())+L"\r\n";
        auto len=DWORD(body.size());
        if(!WinHttpSendRequest(req.get(),headers.c_str(),DWORD(-1),len?body.data():nullptr,len,len,0)||
           !WinHttpReceiveResponse(req.get(),nullptr))throw Failure{"Cannot reach YouTube. Check your connection and try again."};
        DWORD status{},bytes=sizeof(status);
        WinHttpQueryHeaders(req.get(),WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&status,&bytes,nullptr);
        if(status==429)throw Failure{"YouTube is rate limiting requests. Try again later."};
        if(status!=200)throw Failure{"Public comments unavailable (HTTP "+std::to_string(status)+")."};
        string raw;
        char buf[16384];
        while(!cancel){
            DWORD size=0;
            if(!WinHttpReadData(req.get(),buf,sizeof(buf),&size))throw Failure{"Connection interrupted."};
            if(!size)return raw;
            if(raw.size()+size>8*1024*1024)throw Failure{"Response too large."};
            raw.append(buf,size);
        }
        throw Failure{"Cancelled"};
    }
    Json next(Json params){
        params["context"]["client"]={{"clientName","WEB"},{"clientVersion",version},{"hl","en"}};
        auto body=request(params.dump());
        int depth=0;
        bool quoted=false,escape=false;
        for(char c:body){
            if(escape){escape=false;continue;}
            if(quoted&&c=='\\'){escape=true;continue;}
            if(c=='"')quoted=!quoted;
            if(quoted)continue;
            if(c=='{'||c=='[')++depth;
            else if(c=='}'||c==']')--depth;
            if(depth>100)throw Failure{"Invalid YouTube response."};
        }
        return Json::parse(body);
    }
    Page fetch(const string& id,bool newest,string cursor){
        if(id.size()!=11||id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=id.npos)
            throw Failure{"Choose a YouTube Music track."};
        if(version.empty()){
            auto html=request();
            string prefix="\"INNERTUBE_CLIENT_VERSION\":\"";
            auto pos=html.find(prefix);
            if(pos!=html.npos){
                pos+=prefix.size();
                version=html.substr(pos,html.find('"',pos)-pos);
            }
            if(version.empty()||version.size()>48||version.find_first_not_of("0123456789.")!=version.npos)
                throw Failure{"YouTube web client unavailable. Try again later."};
        }
        if(cursor.empty()){
            auto metadata=next({{"videoId",id}});
            cursor=initialToken(metadata,newest);
            if(cursor.empty()&&!newest)cursor=section(metadata);
            if(cursor.empty())throw Failure{newest?"Newest sorting is unavailable. Try Top.":"Comments are disabled or unavailable for this video."};
        }
        return parse(next({{"continuation",cursor}}));
    }
};
}