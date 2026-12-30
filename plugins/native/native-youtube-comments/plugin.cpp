// SPDX-License-Identifier: GPL-3.0-only
#include "youtube.h"
#include "yada.hpp"
#include <mutex>
#include <charconv>
#include <bitset>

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
    Row parent;
    std::bitset<61> expanded;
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
    static string metric(const Row& row){
        if(row.likes.find_first_of("123456789")==string::npos)return {};
        return shorten(row.likes,64)+(row.likes=="1"?" like":" likes");
    }
    void show(yada::Event event){
        auto video=event.get("track.videoId");
        if(video!=id){id=video;reset();}
        if(history.empty())reset();
        const bool rich=event.panelUI();
        if(id.empty()){
            if(rich){
                event.send("header","Comments");
                event.tool(5,"Settings","settings");
                event.send("empty","Play a YouTube Music song","Comments will appear here as you listen.");
                return;
            }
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
        auto artist=event.get("track.artist");
        auto subtitle=shorten(title+(artist.empty()?"":"  ·  "+artist),500);
        if(rich){
            event.send("track.header",replies?"Replies":"Comments",subtitle);
            if(history.size()>1)event.tool(4,"Back","back");
            if(result.done)event.tool(3,"Refresh","refresh");
            event.tool(5,"Settings","settings");
            if(!replies){
                event.tab(1,"Top",!newest);
                event.tab(2,"Newest",newest);
            }else{
                auto& parent=view.parent;
                event.post(parent.author,parent.avatar,parent.age,parent.text,metric(parent),{},0,1060,view.expanded[60]);
                event.send("section","Replies to "+view.author);
            }
        }else{
            event.send("header",replies?"Replies to "+view.author:"YouTube comments",subtitle);
            if(history.size()>1)event.button(4,"Back");
            if(!replies){event.button(1,"Top",!newest);event.button(2,"Newest",newest);}
            if(result.done)event.button(3,"Refresh");
            event.button(5,"Settings");
        }
        if(!result.done){event.send(rich?"empty":"status","Loading comments","Reading the public YouTube thread…");return;}
        if(!result.error.empty()){event.send(rich?"empty":"status","Comments unavailable",result.error);return;}
        if(!result.version.empty())version=result.version;
        if(result.page.rows.empty())event.send(rich?"empty":"note","No public comments","There are no messages to show here.");
        int index=0;
        for(auto& row:result.page.rows){
            if(rich){
                string link;
                if(!replies&&showReplies&&!row.replies.empty())
                    link=row.count.empty()?"View replies":row.count+(row.count=="1"?" reply":" replies");
                event.post(row.author,row.avatar,shorten(row.age,128),row.text,
                           metric(row),link,link.empty()?0:100+index,1000+index,view.expanded[index]);
                ++index;
                continue;
            }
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
        if(slot>=1000&&slot<=1060){view.expanded.flip(slot-1000);return;}
        if(slot==5){event.send("settings");return;}
        if(slot==1||slot==2){newest=slot==2;reset();}
        else if(slot==3){view.stop();view.result.reset();view.expanded.reset();version.clear();}
        else if(slot==4&&history.size()>1){view.stop();history.pop_back();}
        else if((slot==6||slot>=100)&&view.result){
            auto result=view.result;
            std::lock_guard lock(result->mutex);
            if(!result->done)return;
            View next;
            if(slot==6){next.cursor=result->page.more;next.author=view.author;next.parent=view.parent;}
            else if(size_t(slot-100)<result->page.rows.size()){
                auto& row=result->page.rows[slot-100];
                next.cursor=row.replies;next.author=row.author;next.parent=row;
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
    else if(event.name()=="views"){
        bool selected=event.get("panel")=="1";
        if(!event.panelUI()||!event.sidebar("comments","Comments","comments",selected))
            event.send("sidebar.comments","comments","Comments",selected);
    }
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