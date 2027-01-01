// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada.hpp"
#include "journal.h"
#include "lastfm.h"
#include "http.h"
#include <atomic>
#include <ctime>
#include <set>
#include <shellapi.h>

namespace yada::scrobbler {
struct Task {
    enum Kind {Validate,Submit,Announce} kind;
    std::stop_source cancel;
    std::string token,user,body;
    unsigned status{};
    std::atomic<bool> done{};
    void run(){
        try{
            auto headers=L"Authorization: Token "+pm::wide(token)+L"\r\nContent-Type: application/json\r\n";
            bool check=kind==Validate;
            auto r=pm::request(check?L"https://api.listenbrainz.org/1/validate-token":
                                     L"https://api.listenbrainz.org/1/submit-listens",
                               check?L"GET":L"POST",headers,body,65536,cancel.get_token());
            receive(r);
        }catch(...){status=0;}
        done=true;
    }
    void receive(const pm::Response& r){
        status=r.status;
        if(kind==Validate&&status==200){
            auto data=Json::parse(r.data);
            if(data.value("valid",false))user=data.value("user_name","");
            if(user.empty())status=401;
        }
    }
};
inline std::string pastedToken(bool last=false){
    if(!OpenClipboard(nullptr))return {};
    struct Close {~Close(){CloseClipboard();}} close;
    auto data=GetClipboardData(CF_UNICODETEXT);
    size_t length=last?32:36;
    if(!data||GlobalSize(data)<(length+1)*sizeof(wchar_t))return {};
    auto text=static_cast<const wchar_t*>(GlobalLock(data));
    if(!text)return {};
    std::string token;
    if(!text[length])token=pm::utf8({text,length});
    GlobalUnlock(data);
    return (last?LastAccount::credential(token):validToken(token))?token:"";
}
inline std::string duration(double seconds){
    auto t=int(std::clamp(std::ceil(seconds),0.,359999.));
    return std::format("{}:{:02}",t/60,t%60);
}
inline std::string date(int64_t stamp){
    time_t t=stamp;
    std::tm parts{};
    if(localtime_s(&parts,&t))return {};
    char value[40]{};
    std::strftime(value,sizeof(value),"%b %d   %H:%M",&parts);
    return value;
}
struct Applet {
    Journal book;
    lastfm::Connection fm;
    Play play;
    pm::fs::path path;
    std::shared_ptr<Task> task,verified;
    std::string message,confirm;
    bool privacy{},local{},announce{},locked{},dirty{},blocked{},preview{};
    double retryAt{};
    unsigned delay=15;
    int tab=1,page=0;
    void stop(){
        fm.cancel();
        stopBrainz();
    }
    void stopBrainz(){
        if(task)task->cancel.request_stop();
        task.reset();verified.reset();
    }
    bool save(){
        if(locked)return false;
        try{book.save(path);dirty=false;return true;}
        catch(...){dirty=true;return false;}
    }
    void start(Event e){
        stop();
        auto file=pm::fs::path(pm::wide(e.get("data.directory")))/L"journal.dat";
        bool same=path==file;
        if(!same)*this={};
        privacy=e.get("setting.private")=="On";
        preview=e.get("preview")=="1";
        local=e.get("setting.local")=="On";
        announce=e.get("setting.now")=="On";
        path=file;
        confirm.clear();message.clear();play.sampling=false;
        if(privacy&&!play.counted)play={};
        if(!e.heartbeat()){locked=true;return;}
        try{
            if(!dirty)book=Journal::load(path);
            locked=false;
            if(!local){
                auto before=book.pending();
                book.forget(true);
                if(before!=book.pending())save();
            }
        }catch(...){locked=true;}
    }
    void submit(Event e,Task::Kind kind,std::string token,std::string body={}){
        if(task||locked||privacy||dirty||preview||!validToken(token))return;
        auto job=std::make_shared<Task>();
        job->kind=kind;job->token=std::move(token);job->body=std::move(body);
        if(e.work([job](auto wake){job->run();wake();}))task=job;
        else{message="Worker unavailable. Try again.";retryAt=pm::now()+30;}
    }
    auto next(){return std::ranges::find(book.rows,Listen::Queued,&Listen::state);}
    void finish(){
        if(!task||!task->done.load())return;
        auto result=std::exchange(task,{});
        auto code=result->status;
        if(result->kind==Task::Validate){
            if(code==200){verified=result;message.clear();}
            else message=code==401?"Invalid token. Copy your user token again.":"Could not verify token. Check your connection.";
            return;
        }
        bool upload=result->kind==Task::Submit;
        if(code==401||code==403){
            blocked=true;message="Token expired. Verify a new token for this account.";
        }else if(code==200||code==400||code==413||code==422){
            if(upload)if(auto i=next();i!=book.rows.end()){
                i->state=code==200?Listen::Sent:Listen::Rejected;
                save();
            }
            message=code==200?"":"ListenBrainz rejected the track metadata.";
            delay=15;retryAt=pm::now()+1;
        }else{
            message=code==429?"Rate limited. Retrying later.":"Offline or unavailable. Retrying later.";
            if(code==429)delay=std::max(60u,delay);
            retryAt=pm::now()+delay;delay=std::min(900u,delay*2);
        }
    }
    void update(Event e){
        finish();
        if(fm.finish(book))save();
        if(locked||privacy)return;
        auto id=e.get("track.id");
        if(id!=play.id){play={};play.id=id;}
        auto position=e.get("playback.position");
        bool running=!id.empty()&&e.get("playing")=="1"&&!position.empty();
        double time=pm::now();
        double seconds=std::atof(e.get("duration").c_str());
        bool enough=play.sample(time,std::time(nullptr),running?std::atof(position.c_str()):-1,
            seconds,running,std::atof(e.get("playback.speed").c_str()));
        if(preview)return;
        bool online=!dirty&&e.get("offline")!="1";
        bool brainz=online&&!book.token.empty()&&!blocked&&!task&&time>=retryAt;
        bool last=online&&fm.ready(book,time);
        bool now=running&&announce&&!play.counted&&play.heard>=2;
        if(running&&(enough||(now&&((brainz&&!play.announced)||(last&&!play.lastAnnounced))))){
            Listen l{e.get("track.title"),e.get("track.artist"),e.get("track.album"),play.started,
                     e.get("track.online")!="1"};
            l.seconds=seconds;
            auto eligible=l.shareable(local)&&l.title.size()<=512&&l.artist.size()<=512&&l.album.size()<=512;
            if(enough&&!l.title.empty()&&l.title.size()+l.artist.size()+l.album.size()>2048)
                message="Track details too long to save.";
            else if(enough&&!l.title.empty()){
                play.counted=book.add(l,eligible);
                if(play.counted)save();
                else message="Queue full. Sync or clear your journal to record new plays.";
            }else if(eligible&&now){
                if(brainz&&!play.announced){
                    play.announced=true;
                    submit(e,Task::Announce,book.token,submission(l,true));
                }
                if(last&&!play.lastAnnounced&&l.lastEligible()){
                    play.lastAnnounced=true;
                    fm.send(e,lastfm::Method::Now,book.last,l);
                }
            }
        }
        if(dirty)return;
        if(brainz&&!task)if(auto i=next();i!=book.rows.end())submit(e,Task::Submit,book.token,submission(*i,false));
        if(last&&!fm.job){
            auto i=std::ranges::find(book.rows,Listen::Queued,&Listen::last);
            if(i!=book.rows.end())fm.send(e,lastfm::Method::Scrobble,book.last,*i);
        }
    }
    void action(Event e){
        auto key=e.target();
        bool yes=confirm==key;
        confirm.clear();
        if(key=="9"){e.send("settings");return;}
        if(key=="1"||key=="2"||key=="3"||key=="8"){
            tab=key=="8"?3:key[0]-'0';page=0;e.send("top");return;
        }
        if(locked||preview)return;
        if(key=="4"){++page;e.send("top");}
        if(key=="5"){page=std::max(0,page-1);e.send("top");}
        if(key=="6")retryAt=fm.retryAt=0;
        if(key=="7")save();
        if(key=="10")ShellExecuteW(nullptr,L"open",L"https://listenbrainz.org/settings/",nullptr,nullptr,SW_SHOWNORMAL);
        if(key=="11"&&!task&&!privacy){
            auto value=pastedToken();
            if(value.empty())message="Copy a ListenBrainz user token first.";
            else{message.clear();submit(e,Task::Validate,value);}
        }
        if(key=="12"&&verified&&!privacy){
            if(book.user.empty()||book.user==verified->user){
                book.token=verified->token;book.user=verified->user;
                blocked=false;retryAt=0;delay=15;message.clear();save();
            }else message="Disconnect the previous account first. Its queue will stay local.";
            verified.reset();
        }
        if(key=="13")verified.reset();
        if(key=="14"||key=="15"){
            if(!yes){confirm=key;return;}
            if(key=="14"){stopBrainz();book.forget();blocked=false;}
            else{stop();book.rows.clear();page=0;}
            message.clear();save();
        }
        if(key=="27"){
            if(!yes){confirm=key;return;}
            fm.cancel();fm={};book.forgetLast();save();return;
        }
        if(key=="26"){fm.cancel();return;}
        if(privacy||dirty||fm.job||(book.last.active()&&!fm.blocked))return;
        if(key=="20")ShellExecuteW(nullptr,L"open",L"https://www.last.fm/api/account/create",nullptr,nullptr,SW_SHOWNORMAL);
        if(key=="21"||key=="22"){
            auto value=pastedToken(true);
            if(value.empty()){fm.message="Copy the 32-character value from your Last.fm API account first.";return;}
            fm.message.clear();
            if(key=="21"){fm.draft={};fm.draft.key=value;}
            else if(value!=fm.draft.key)fm.draft.secret=value;
            else fm.message="Copy the shared secret, not the API key.";
        }
        if(key=="28"&&fm.blocked){
            fm.draft={book.last.key,book.last.secret};
            fm.message.clear();
        }
        if(key=="23"&&fm.draft.configured()&&fm.token.empty())
            fm.send(e,lastfm::Method::Token,fm.draft);
        if(key=="24"&&!fm.token.empty()){
            auto url=L"https://www.last.fm/api/auth/?api_key="+pm::wide(fm.draft.key)+L"&token="+pm::urlEncode(pm::wide(fm.token));
            if(INT_PTR(ShellExecuteW(nullptr,L"open",url.c_str(),nullptr,nullptr,SW_SHOWNORMAL))<=32)
                fm.message="Could not open your browser.";
        }
        if(key=="25"&&!fm.token.empty())fm.send(e,lastfm::Method::Session,fm.draft);
        if(key=="29"&&fm.draft.active()&&(book.last.user.empty()||book.last.user==fm.draft.user)){
            book.last=fm.draft;fm={};save();
        }
    }
    void lastAccount(Event e)const{
        e.send("section","Last.fm");
        if(book.last.active()){
            e.send("status",book.last.user,privacy?"Sync paused":fm.blocked?"Authorization required":"Syncing new eligible scrobbles");
            if(confirm=="27")e.send("note","Disconnect Last.fm?","Remove saved Last.fm credentials and cancel pending Last.fm uploads. ListenBrainz is unaffected.");
            e.button(27,confirm=="27"?"Confirm disconnect":"Disconnect Last.fm");
            if(confirm=="27")e.button(30,"Cancel");
        }
        if(privacy||dirty||(book.last.active()&&!fm.blocked))return;
        if(fm.job){
            e.send("status","Contacting Last.fm…");
        }else if(fm.draft.active()){
            e.send("status","Connect as "+fm.draft.user+"?","New scrobbles may appear on your public Last.fm profile. Older local entries stay private.");
            e.button(29,"Enable Last.fm sync",true);
        }else if(!fm.token.empty()){
            e.send("note","Approve Yada Scrobbler","Open Last.fm in your browser and allow access. Return here to finish signing in.");
            e.button(24,"Open Last.fm",true);e.button(25,"Finish sign-in");
        }else if(fm.draft.configured()){
            e.send("note","Ready to connect","Request a sign-in link, then approve access on Last.fm. Your shared secret stays on this device.");
            e.button(23,"Get sign-in link",true);
        }else if(!fm.draft.key.empty()){
            e.send("note","API key added","Copy the shared secret from the same Last.fm API account. YadaMusic never needs your password.");
            e.button(22,"Paste shared secret",true);
        }else{
            e.send("note","Connect Last.fm","Create a Last.fm API account or use an existing one. Copy its API key, then paste it here to begin.");
            if(fm.blocked)e.button(28,"Reconnect",true);
            e.button(20,"Create API account");e.button(21,"Paste API key",!fm.blocked);
            return;
        }
        e.button(26,"Cancel");
    }
    void account(Event e)const{
        lastAccount(e);
        e.send("section","ListenBrainz");
        if(!book.user.empty()){
            e.send("status",book.user,privacy?"Sync paused":blocked?"Authorization required":"Syncing new eligible listens");
            if(confirm=="14")e.send("note","Disconnect account?","Remove your token and keep queued listens local.");
            e.button(14,confirm=="14"?"Confirm disconnect":"Disconnect");
            if(confirm=="14")e.button(16,"Cancel");
        }
        if((book.user.empty()||blocked)&&!privacy){
            if(verified){
                e.send("status","Connect as "+verified->user+"?","New eligible listens may appear on your public ListenBrainz profile. Your existing local history stays private.");
                e.button(12,"Enable sync",true);e.button(13,"Cancel");
            }else{
                e.send("note","Connect your account","Copy your user token from ListenBrainz settings. Paste it here to verify the account, then confirm to share new listens.");
                e.button(10,"Get user token");
                if(!task)e.button(11,"Paste token",true);
                else e.send("status","Verifying token…");
            }
        }
        e.send("section","On this device");
        e.send("note",std::format("{} of 250 entries",book.rows.size()),confirm=="15"?
            "This removes the journal and pending uploads from this device.":"Windows protects the journal and saved credentials for this profile.");
        if(!book.rows.empty()){
            e.button(15,confirm=="15"?"Confirm clear":"Clear journal");
            if(confirm=="15")e.button(16,"Cancel");
        }
    }
    void panel(Event e){
        std::string status=book.last.active()?"Last.fm  ·  "+book.last.user:"";
        if(!book.user.empty())status+=(status.empty()?"":"     /     ")+std::string("ListenBrainz  ·  ")+book.user;
        if(privacy||status.empty())status=privacy?"Private mode":"Local journal";
        e.send("header","Yada Scrobbler",status);
        e.tool(9,"Scrobbler settings","settings");
        if(locked){e.send("status","Journal unavailable","Check your Windows profile and restart the plugin.");return;}
        e.region("progress",164);
        if(tab==1&&!book.rows.empty())e.region("week",94);
        e.tab(1,"Recent",tab==1);
        e.tab(2,"Queue  "+std::to_string(book.pending()),tab==2);
        e.tab(3,"Account",tab==3);
        if(dirty){e.send("status","Could not save changes","Sync paused. Check free space and profile access.");e.button(7,"Retry save");}
        else if(!message.empty())e.send("status",message);
        if(!fm.message.empty())e.send("status","Last.fm",fm.message);
        if(tab==3){account(e);return;}
        auto count=int(tab==1?book.rows.size():book.pending());
        if(tab==2&&count&&!privacy&&!dirty&&((!task&&!blocked&&!book.token.empty())||
            (!fm.job&&!fm.blocked&&book.last.active())))e.button(6,"Retry now");
        if(!count){
            if(tab==1){
                e.send("note","Your first listen","Play half a track or four minutes, whichever comes first. Seeking and paused time are excluded.");
                if(book.user.empty()&&!book.last.active()&&!privacy)e.button(8,"Connect a service",true);
            }else e.send("empty","Queue is empty","New listens that could not sync will appear here.");
            return;
        }
        constexpr int perPage=10;
        page=std::clamp(page,0,(count-1)/perPage);
        if(page)e.button(5,"Newer");
        if((page+1)*perPage<count)e.button(4,"Older");
        int index=0;
        for(auto it=book.rows.rbegin();it!=book.rows.rend();++it){
            auto& l=*it;
            if(tab==2&&!l.pending())continue;
            if(index++<page*perPage)continue;
            if(index>(page+1)*perPage)break;
            const char* states[]={"Local","Queued","Synced","Rejected"};
            std::string destinations;
            if(l.last!=Listen::Private)destinations=std::string("Last.fm ")+states[l.last];
            if(l.state!=Listen::Private){
                if(!destinations.empty())destinations+="   ·   ";
                destinations+="ListenBrainz ";destinations+=states[l.state];
            }
            if(destinations.empty())destinations="Local";
            auto length=std::min<size_t>(l.title.size(),252);
            while(length<l.title.size()&&(l.title[length]&0xc0)==0x80)--length;
            e.send("item",length==l.title.size()?l.title:l.title.substr(0,length)+"…",
                   l.artist+"   ·   "+date(l.started)+"   ·   "+destinations);
        }
    }
    void paint(Event e)const{
        float w=e.e->width,h=e.e->height;
        bool wide=w>=420;
        auto label=[&](std::string text,float x,float y,float width,float size,uint32_t color){
            e.e->draw(e.e->context,text.c_str(),x,y,width,30,size,color);
        };
        auto box=[&](float x,float y,float width,float height,float r,uint32_t color){
            e.e->draw(e.e->context,nullptr,x,y,width,height,r,color);
        };
        if(e.target()=="week"){
            using namespace std::chrono;
            auto day=[](time_t t){
                std::tm localTime{};
                localtime_s(&localTime,&t);
                return sys_days{year{localTime.tm_year+1900}/(localTime.tm_mon+1)/localTime.tm_mday};
            };
            auto today=day(std::time(nullptr));
            int counts[7]{},total=0;
            std::set<std::string_view> artists;
            for(auto& row:book.rows){
                auto ago=(today-day(row.started)).count();
                if(ago<0||ago>6)continue;
                ++counts[6-ago];++total;
                if(!row.artist.empty()&&row.artist!="Unknown artist")artists.insert(row.artist);
            }
            uint32_t ink=std::strtoul(e.get("theme.ink").c_str(),nullptr,10);
            uint32_t sub=std::strtoul(e.get("theme.sub").c_str(),nullptr,10);
            uint32_t accent=std::strtoul(e.get("theme.accent").c_str(),nullptr,10);
            box(0,0,w,h,15,(ink&0xffffff)|0x0c000000);
            float split=w*.48f;
            label(std::to_string(total),0,15,split*.5f,24,ink);
            label("Last 7 days",0,48,split*.5f,13,sub);
            label(std::to_string(artists.size()),split*.5f,15,split*.5f,24,ink);
            label("Artists",split*.5f,48,split*.5f,13,sub);
            box(split*.5f,27,1,40,0,(ink&0xffffff)|0x19000000);
            float step=(w-split-14)/7;
            constexpr const char* names[]={"Su","Mo","Tu","We","Th","Fr","Sa"};
            int peak=std::max(1,std::ranges::max(counts));
            for(int i=0;i<7;++i){
                float x=split+step*i;
                float height=counts[i]?std::max(5.f,42.f*counts[i]/peak):3.f;
                box(x+step*.24f,57-height,step*.52f,height,3,counts[i]?accent:(ink&0xffffff)|0x25000000);
                label(names[weekday{today-days{6-i}}.c_encoding()],x,57,step,12,i==6?accent:sub);
            }
            return;
        }
        e.shape(YADA_GRADIENT,0,0,w,h,18,0xff13273b,0xff19192f);
        e.shape(YADA_GLOW,-40,-120,320,350,0,0x372ce3bd);
        bool active=!e.get("track.title").empty()&&!privacy;
        float p=active&&play.goal>0?std::clamp(float(play.heard/play.goal),0.f,1.f):0;
        uint32_t mint=0xff73efd0;
        float left=wide?155:8,span=w-left-10;
        if(wide){
            // Radial minute marks around the current artwork.
            for(int i=0;i<72;++i){
                float a=i*6.2831853f/72,dx=std::sin(a),dy=-std::cos(a);
                float length=i%6==0?9.f:5.f;
                e.shape(YADA_LINE,82+53*dx,82+53*dy,length*dx,length*dy,2.3f,
                    i<72*p?mint:0x50d8f7ff);
            }
            box(36,36,92,92,46,0xff111b2d);
            if(active)e.shape(YADA_COVER,36,36,92,92,46);
            else for(int i=-2;i<=2;++i){
                float height=42-12*std::abs(i);
                box(79+10.f*i,82-height/2,6,height,3,mint);
            }
        }
        label(privacy?"PRIVATE MODE":!active?"LISTENING JOURNAL":play.counted?"LISTEN SAVED":
              e.get("playing")=="1"?"NOW PLAYING":"PAUSED",left,9,span,12,mint);
        label(privacy?"Tracking paused":active?e.get("track.title"):"Ready to listen",left,38,span,22,0xfff5fbff);
        label(privacy?"Resume in Settings":active?e.get("track.artist"):"Start a song to track your progress",left,65,span,14,0xffbed0e0);
        float width=span*.82f,x=left+(span-width)/2;
        box(x,107,width,5,2.5f,0x35ffffff);
        if(p>0)box(x,107,std::max(4.f,p*width),5,2.5f,mint);
        std::string hint=std::format("{} saved    ·    {} queued",book.rows.size(),book.pending());
        if(active&&!play.counted&&play.goal>0)hint=duration(std::floor(play.heard))+" listened    ·    "+duration(play.goal-play.heard)+" to go";
        label(hint,left,119,span,13,0xffd9e3f1);
    }
};
inline void handle(const YadaEventV1* raw){
    Event e{raw};if(!e.valid())return;
    static Applet app;
    auto event=e.name();
    if(event=="startup")app.start(e);
    else if(event=="shutdown"){app.stop();if(app.dirty)app.save();}
    else if(event=="views"){
        e.send("panel.available");
        e.sidebar("scrobbler","Scrobbler","scrobble",e.get("panel")=="1");
    }else if(event=="activate"&&e.target()=="scrobbler")e.send("panel.open");
    else if(event=="panel")app.panel(e);
    else if(event=="panel.action")app.action(e);
    else if(event=="paint"&&(e.target()=="progress"||e.target()=="week"))app.paint(e);
    else if(event=="track")app.play={};
    else if(event=="seek"||event=="playback")app.play.sampling=false;
    else if(event=="heartbeat")app.update(e);
}
}
