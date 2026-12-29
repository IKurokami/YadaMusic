// SPDX-License-Identifier: GPL-3.0-only
#include "youtube.h"
#include "yada.hpp"
#include <mutex>
#include <charconv>

namespace comments {
struct Result {
    std::atomic_bool cancel=false;
    std::mutex mutex;
    bool done{};
    string version,error;
    Page page;
};
struct View {
    string cursor,author;
    std::shared_ptr<Result> result;
    void stop(){if(result)result->cancel=true;}
};
struct Session {
    string id,version;
    bool newest{},showReplies{};
    std::vector<View> history;
    ~Session(){for(auto& view:history)view.stop();}
    void reset(){
        for(auto& view:history)view.stop();
        history.clear();history.emplace_back();
    }
    void load(yada::Event event){
        auto& view=history.back();
        auto result=view.result=std::make_shared<Result>();
        if(event.get("offline")=="1"){
            result->done=true;result->error="Network access is disabled in this session.";return;
        }
        if(!event.work([result,id=id,newest=newest,cursor=view.cursor,ver=version](auto wake){
            Page page;string error,version;
            try{
                Client client(result->cancel,ver);
                page=client.fetch(id,newest,cursor);
                version=client.version;
            }catch(const Failure& e){error=e.message;}
            catch(...){error="YouTube returned an unreadable response. Please try again.";}
            if(result->cancel)return;
            {
                std::lock_guard lock(result->mutex);
                result->page=std::move(page);
                result->error=std::move(error);
                result->version=std::move(version);
                result->done=true;
            }
            wake();
        })){
            result->done=true;result->error="Cannot start the comments worker.";
        }
    }
    void show(yada::Event event){
        auto video=event.get("track.videoId");
        if(video!=id){id=video;reset();}
        if(history.empty())reset();
        if(id.empty()){
            event.send("header","YouTube comments","Follow the conversation about the current song.");
            event.send("status","Choose a YouTube Music song","Local files and radio streams do not have a YouTube comment thread.");
            event.button(5,"Settings");
            return;
        }
        auto& view=history.back();
        if(!view.result)load(event);
        auto& result=*view.result;
        std::lock_guard lock(result.mutex);
        const bool replies=!view.author.empty();
        auto title=event.get("track.title");
        event.send("header",replies?"Replies to "+view.author:"YouTube comments",title+"   ·   "+event.get("track.artist"));
        if(history.size()>1)event.button(4,"Back");
        if(!replies){event.button(1,"Top",!newest);event.button(2,"Newest",newest);}
        if(result.done)event.button(3,"Refresh");
        event.button(5,"Settings");
        if(!result.done){event.send("status","Loading comments","Reading the public YouTube thread…");return;}
        if(!result.error.empty()){event.send("status","Comments unavailable",result.error);return;}
        if(!result.version.empty())version=result.version;
        if(result.page.rows.empty())event.send("note","No public comments","There are no messages to show here.");
        int index=0;
        for(auto& row:result.page.rows){
            string label=row.author;
            if(!row.age.empty())label+="   ·   "+row.age;
            if(!row.likes.empty()&&row.likes!="0")label+="   ·   "+row.likes+" likes";
            event.send("item",shorten(label,249),row.text);
            if(!replies&&showReplies&&!row.replies.empty())
                event.button(100+index,row.count.empty()?"View replies":row.count+(row.count=="1"?" reply":" replies"));
            ++index;
        }
        if(!result.page.more.empty())event.button(6,"Next page",true);
    }
    void action(yada::Event event){
        if(history.empty()||id!=event.get("track.videoId"))return;
        int slot=0;
        auto arg=event.target();
        std::from_chars(arg.data(),arg.data()+arg.size(),slot);
        auto& view=history.back();
        if(slot==5){event.send("settings");return;}
        if(slot==1||slot==2){newest=slot==2;reset();}
        else if(slot==3){view.stop();view.result.reset();version.clear();}
        else if(slot==4&&history.size()>1){view.stop();history.pop_back();}
        else if((slot==6||slot>=100)&&view.result){
            auto result=view.result;
            std::lock_guard lock(result->mutex);
            if(!result->done)return;
            View next;
            if(slot==6){next.cursor=result->page.more;next.author=view.author;}
            else if(size_t(slot-100)<result->page.rows.size()){
                auto& row=result->page.rows[slot-100];
                next.cursor=row.replies;next.author=row.author;
            }
            if(next.cursor.empty())return;
            if(history.size()>=10)history.erase(history.begin()+1);
            history.push_back(std::move(next));
        }
        event.send("top");
    }
};
static std::unique_ptr<Session> session;
}
void YadaPluginV1(const YadaEventV1* e){
    yada::Event event{e};
    if(!event.valid())return;
    using namespace comments;
    if(event.name()=="startup"){
        session=std::make_unique<Session>();
        session->newest=event.get("setting.sort")=="Newest";
        session->showReplies=event.get("setting.replies")!="Off";
    }else if(event.name()=="shutdown")session.reset();
    else if(event.name()=="views")event.send("sidebar.comments","comments","Comments",event.get("panel")=="1");
    else if(event.name()=="activate"&&event.target()=="comments")event.send("panel.open");
    else if(session){
        if(event.name()=="panel")session->show(event);
        if(event.name()=="panel.action")session->action(event);
        if(event.name()=="track"&&session->id!=event.get("track.videoId")){
            session->id.clear();
            session->reset();
        }
    }
}