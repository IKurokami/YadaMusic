// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "journal.h"
#include "http.h"
#include <bcrypt.h>
#include <atomic>
#include <map>

namespace yada::scrobbler::lastfm {
using Params=std::map<std::string,std::string>;
enum class Method {Token,Session,Now,Scrobble};
enum class Result {Retry,Limited,Blocked,Rejected,Waiting,Expired,OK};

// Last.fm's API signature covers the original UTF-8 values, before form encoding.
// The format field is excluded. The shared secret never goes into the request.
inline std::string form(Params values,const LastAccount& app){
    values["api_key"]=app.key;
    std::string input,body;
    for(auto& [name,value]:values){
        input+=name;input+=value;
        body+=name+"="+pm::utf8(pm::urlEncode(pm::wide(value)))+"&";
    }
    input+=app.secret;
    BCRYPT_ALG_HANDLE alg{};
    if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_MD5_ALGORITHM,nullptr,0)<0)
        throw std::runtime_error("Last.fm signing unavailable");
    UCHAR digest[16]{};
    auto rc=BCryptHash(alg,nullptr,0,reinterpret_cast<PUCHAR>(input.data()),ULONG(input.size()),digest,sizeof(digest));
    BCryptCloseAlgorithmProvider(alg,0);
    SecureZeroMemory(input.data(),input.size());
    if(rc<0)throw std::runtime_error("Last.fm signing failed");
    body+="format=json&api_sig=";
    for(auto byte:digest)body+=std::format("{:02x}",byte);
    return body;
}
inline Params parameters(Method method,const LastAccount& app,const std::string& token,const Listen& l){
    if(method==Method::Token)return {{"method","auth.getToken"}};
    if(method==Method::Session)return {{"method","auth.getSession"},{"token",token}};
    Params fields={{"method",method==Method::Now?"track.updateNowPlaying":"track.scrobble"},
                   {"sk",app.session},{"track",l.title},{"artist",l.artist}};
    if(!l.album.empty()&&l.album!="Unknown album")fields["album"]=l.album;
    if(l.seconds>0&&l.seconds<2147483647.)fields["duration"]=std::to_string(std::lround(l.seconds));
    if(method==Method::Scrobble)fields["timestamp"]=std::to_string(l.started);
    return fields;
}
inline int number(const Json& v){
    if(v.is_number_integer())return v.get<int>();
    if(v.is_string()){
        auto s=v.get<std::string>();
        if(!s.empty()&&s.size()<6&&s.find_first_not_of("0123456789")==s.npos)return std::stoi(s);
    }
    return -1;
}
struct Job {
    Method method;
    std::string body,token,session,user;
    std::stop_source stop;
    std::atomic<bool> done{};
    Result result=Result::Retry;
    bool auth()const{return method==Method::Token||method==Method::Session;}
    Result parse(const pm::Response& r){
        if(r.status==429)return Result::Limited;
        if(r.status>=500)return Result::Retry;
        auto data=Json::parse(r.data,nullptr,false);
        if(data.contains("error")){
            switch(number(data["error"])){
            case 4:case 9:case 10:case 13:case 26:return Result::Blocked;
            case 14:return Result::Waiting;
            case 15:return Result::Expired;
            case 6:case 7:return Result::Rejected;
            case 29:return Result::Limited;
            default:return Result::Retry;
            }
        }
        if(r.status==401||r.status==403)return Result::Blocked;
        if(r.status!=200||!data.is_object())return Result::Retry;
        if(method==Method::Token){
            token=data.value("token","");
            return token.empty()?Result::Retry:Result::OK;
        }
        if(method==Method::Session){
            const auto& s=data.at("session");
            user=s.value("name","");session=s.value("key","");
            return user.empty()||session.empty()?Result::Retry:Result::OK;
        }
        if(method==Method::Now){
            const auto& msg=data.at("nowplaying").at("ignoredMessage");
            return number(msg.at("code"))==0?Result::OK:Result::Rejected;
        }
        const auto& counts=data.at("scrobbles").at("@attr");
        if(number(counts.at("accepted"))==1&&number(counts.at("ignored"))==0)return Result::OK;
        if(number(counts.at("ignored"))==1)return Result::Rejected;
        return Result::Retry;
    }
    void run(){
        try{
            pm::Str endpoint=L"https://ws.audioscrobbler.com/2.0/";
            if(auth())endpoint+=L"?"+pm::wide(body);
            auto r=pm::request(endpoint,auth()?L"GET":L"POST",auth()?L"":L"Content-Type: application/x-www-form-urlencoded; charset=UTF-8\r\n",
                               auth()?std::string_view{}:std::string_view(body),65536,stop.get_token());
            result=parse(r);
        }catch(...){result=Result::Retry;}
        done=true;
    }
};
struct Connection {
    LastAccount draft;
    std::string token,message;
    std::shared_ptr<Job> job;
    bool blocked{};
    double retryAt{};
    unsigned delay=15;
    void cancel(){
        if(job)job->stop.request_stop();
        job.reset();draft={};token.clear();message.clear();
    }
    void send(Event e,Method method,const LastAccount& account,const Listen& listen={}){
        if(job||!account.configured())return;
        auto request=std::make_shared<Job>();
        request->method=method;
        try{request->body=form(parameters(method,account,token,listen),account);}
        catch(...){message="Windows could not sign this request.";blocked=true;return;}
        message.clear();
        if(e.work([request](auto wake){request->run();wake();}))job=request;
        else{message="Worker unavailable. Try again.";retryAt=pm::now()+30;}
    }
    bool ready(const Journal& book,double time)const{
        return book.last.active()&&!blocked&&!job&&time>=retryAt;
    }
    // Called only on the UI thread. Each service advances its own FIFO.
    bool finish(Journal& book){
        if(!job||!job->done.load())return false;
        auto response=std::exchange(job,{});
        auto result=response->result;
        if(response->auth()){
            if(result==Result::OK){
                if(response->method==Method::Token)token=response->token;
                else{
                    token.clear();
                    if(!book.last.user.empty()&&book.last.user!=response->user){
                        message="Disconnect the previous Last.fm account before switching users.";
                    }else{
                        draft.user=response->user;draft.session=response->session;
                    }
                }
            }else if(result==Result::Waiting)message="Approve access on Last.fm, then try again.";
            else if(result==Result::Expired){token.clear();message="Authorization expired. Start again.";}
            else if(result==Result::Blocked||result==Result::Rejected)message="Check the Last.fm API key and shared secret.";
            else message="Last.fm is unavailable. Try again later.";
            return false;
        }
        if(result==Result::Blocked){
            blocked=true;message="Authorization required. Reconnect in Account.";
        }else if(result==Result::OK||result==Result::Rejected){
            delay=15;retryAt=pm::now()+1;
            if(result==Result::Rejected)message="Last.fm ignored this track.";
            if(response->method==Method::Scrobble){
                auto row=std::ranges::find(book.rows,Listen::Queued,&Listen::last);
                if(row!=book.rows.end()){
                    row->last=result==Result::OK?Listen::Sent:Listen::Rejected;
                    return true;
                }
            }
        }else{
            if(result==Result::Limited)delay=std::max(delay,60u);
            retryAt=pm::now()+delay;delay=std::min(900u,delay*2);
            message=result==Result::Limited?"Rate limited. Retrying later.":"Unavailable. Retrying later.";
        }
        return false;
    }
};
}
