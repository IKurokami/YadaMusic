// SPDX-License-Identifier: GPL-3.0-only
#include "lan/protocol.h"
#include <cmath>
#include <unordered_set>

namespace pm::lan {
const Member* Status::member(unsigned id)const{
    auto it=std::ranges::find(people,id,&Member::id);
    return it==people.end()?nullptr:&*it;
}
bool Status::can(Access permission)const{
    auto p=member(me);
    return live&&(host||(p&&(p->access&permission)));
}
Access required(Change c){
    switch(c){
    case Change::Jump:case Change::Seek:return SkipSongs;
    case Change::Equalizer:case Change::Remix:return EditSound;
    default:return EditQueue;
    }
}
}
namespace pm::lan::wire {
namespace {
void require(bool condition){
    if(!condition)throw std::invalid_argument("Invalid room message");
}
int bounded(const Json& value,int lo,int hi){
    require(value.is_number_integer());
    auto n=value.get<int64_t>();
    require(n>=lo&&n<=hi);
    return int(n);
}
Str text(const Json& value,size_t limit){
    return label(wide(value.get_ref<const std::string&>()),limit);
}
Json mixInfo(const RemixParams& p){
    return Json::array({p.preset,p.speed,p.wet,p.decay,p.keep,p.custom,p.reverbOff,p.orbit,p.depth,p.hz,p.water,
        p.vintage,p.karaoke,p.overrideBass,p.cutoff,p.drive,p.noise,p.strength,p.bass});
}
Json soundInfo(const Sound& s){
    const auto& fx=s.fx;
    const auto& g=fx.studio;
    const auto& p=s.remix;
    // Leave the original two arrays readable by peers with the old controls.
    // Their speed modes only represent 1.05x and above.
    auto speed=playbackSpeed(g.rendered());
    bool fast=speed.ratio()>=1.05;
    auto f=Json::array({g.eq.enabled,fx.normalize,0,false,g.bass,g.eq.bands,
        fast?int(speed.mode):0,fast?speed.percent:125,g.eq.preset,g.eq.enhance,mixInfo(g),g.intensity,s.global});
    auto r=mixInfo(p);
    if(p.preset>7)r[0]=0;
    r.push_back(s.enabled);r.push_back(s.compare);
    if(p.ownTone)r.push_back(Json::array({p.preset,p.intensity,p.eq.enabled,p.eq.preset,p.eq.bands,p.eq.enhance}));
    return Json::array({std::move(f),std::move(r)});
}
void readBands(const Json& levels,StudioEq& eq){
    require(levels.is_array()&&levels.size()==eq.bands.size());
    for(size_t i=0;i<levels.size();++i){
        float v=levels.at(i).get<float>();
        require(v>=-12&&v<=12);
        eq.bands[i]=v;
    }
}
void readEnhance(const Json& levels,StudioEq& eq){
    require(levels.is_array()&&levels.size()==eq.enhance.size());
    for(size_t i=0;i<levels.size();++i)eq.enhance[i]=bounded(levels.at(i),0,100);
}
void readMix(const Json& r,RemixParams& p,int lastPreset){
    p.preset=bounded(r.at(0),0,lastPreset);p.speed=bounded(r.at(1),70,150);
    p.wet=bounded(r.at(2),0,60);p.decay=bounded(r.at(3),3,60);
    p.keep=r.at(4).get<bool>();p.custom=r.at(5).get<bool>();p.reverbOff=r.at(6).get<bool>();
    p.orbit=r.at(7).get<bool>();p.depth=bounded(r.at(8),0,100);p.hz=bounded(r.at(9),3,30);
    p.water=r.at(10).get<bool>();p.vintage=r.at(11).get<bool>();
    p.karaoke=r.at(12).get<bool>();p.overrideBass=r.at(13).get<bool>();
    p.cutoff=bounded(r.at(14),300,5000);p.drive=bounded(r.at(15),0,100);
    p.noise=bounded(r.at(16),-61,-36);p.strength=bounded(r.at(17),0,100);p.bass=bounded(r.at(18),0,12);
}
Sound readSound(const Json& j){
    auto& f=j.at(0);auto& r=j.at(1);
    Sound s;
    auto& fx=s.fx;auto& g=fx.studio;
    g.eq.enabled=f.at(0).get<bool>();fx.normalize=f.at(1).get<bool>();
    // Legacy clients reserve slots 2 and 3 for the retired transition controls.
    (void)bounded(f.at(2),0,15);(void)f.at(3).get<bool>();
    auto bass=f.at(4).get<float>();require(bass>=0&&bass<=12);
    g.bass=int(std::round(bass));
    readBands(f.at(5),g.eq);
    auto mode=SpeedMode(bounded(f.at(6),0,2));
    int percent=bounded(f.at(7),105,150);
    g.eq.preset=bounded(f.at(8),-1,7);
    if(f.size()>9)readEnhance(f.at(9),g.eq);
    if(f.size()>10){
        readMix(f.at(10),g,studioPresetCount);
        g.intensity=bounded(f.at(11),0,100);
        require(g.overrideBass);
    }else{
        if(mode!=SpeedMode::Normal)g.speed=percent;
        g.keep=mode==SpeedMode::SpeedUp;
        g.custom=g!=studioPreset(0);
    }
    auto& p=s.remix;
    readMix(r,p,7);
    s.enabled=r.at(19).get<bool>();s.compare=r.at(20).get<bool>();
    if(f.size()>12)s.global=f.at(12).get<bool>();
    require(!s.global||!s.enabled);
    if(r.size()>21){
        const auto& tone=r.at(21);
        require(p.overrideBass);
        p.ownTone=true;
        p.preset=bounded(tone.at(0),0,studioPresetCount);p.intensity=bounded(tone.at(1),0,100);
        p.eq.enabled=tone.at(2).get<bool>();p.eq.preset=bounded(tone.at(3),-1,7);
        readBands(tone.at(4),p.eq);readEnhance(tone.at(5),p.eq);
    }
    return s;
}
Json songInfo(const Song& s){
    return Json::array({utf8(label(s.title,128)),utf8(label(s.artist,96)),s.duration});
}
Song readSong(const Json& j){
    return {text(j.at(0),128),text(j.at(1),96),seconds(j.at(2))};
}
Json orderEntry(const Song& song){
    return Json::array({songInfo(song),song.key,utf8(song.video),utf8(label(song.addedBy,24)),utf8(label(song.editedBy,24))});
}
Song readEntry(const Json& item){
    auto song=readSong(item.at(0));
    song.key=unsigned(bounded(item.at(1),1,INT_MAX));
    song.video=text(item.at(2),12);
    require(song.video.empty()||videoId(song.video));
    song.addedBy=text(item.at(3),24);song.editedBy=text(item.at(4),24);
    return song;
}
std::shared_ptr<const Queue> finish(Queue&& queue){
    std::unordered_set<unsigned> keys;
    keys.reserve(queue.size());
    for(auto& song:queue)require(keys.insert(song.key).second);
    return std::make_shared<const Queue>(std::move(queue));
}
}
Str label(View text,size_t limit){
    Str s(text.substr(0,limit));
    std::erase_if(s,[](wchar_t c){return c<32||(c>=0x202a&&c<=0x202e)||(c>=0x2066&&c<=0x2069);});
    if(!s.empty()&&s.back()>=0xd800&&s.back()<=0xdbff)s.pop_back();
    auto first=s.find_first_not_of(L' ');
    return first==Str::npos?L"":s.substr(first,s.find_last_not_of(L' ')-first+1);
}
Str displayName(View name){
    auto friendly=label(name,24);
    return friendly.empty()?L"Listener":friendly;
}
double seconds(const Json& value){
    double d=value.get<double>();
    return std::isfinite(d)?std::clamp(d,0.,604800.):0;
}
bool videoId(View video){
    return video.size()==11&&std::ranges::all_of(video,[](wchar_t c){
        return (c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'_';
    });
}
bool validSuggestion(const Song& s,View video){
    auto safe=[](View v){return !v.contains(L"://")&&!v.contains(L'\\')&&!v.starts_with(L'/');};
    return !s.title.empty()&&safe(s.title)&&safe(s.artist)&&std::isfinite(s.duration)&&videoId(video);
}
std::string suggest(const Song& s,View video,Placement placement,Singing singing){
    auto suggestion=Json::array({songInfo(s),utf8(video),unsigned(placement)});
    if(singing!=Singing::None)suggestion.push_back(unsigned(singing));
    return suggestion.dump();
}
Suggestion readSuggestion(std::string_view bytes){
    auto data=Json::parse(bytes);
    Suggestion r;
    r.song=readSong(data.at(0));
    r.video=wide(data.at(1).get_ref<const std::string&>());
    r.placement=Placement(bounded(data.at(2),0,int(Placement::Now)));
    if(data.size()>3)r.singing=Singing(bounded(data.at(3),0,int(Singing::Duet)));
    require(validSuggestion(r.song,r.video));
    return r;
}
std::string change(const Edit& edit){
    return Json::array({unsigned(edit.kind),edit.key,edit.target,edit.position,soundInfo(edit.sound)}).dump();
}
Edit readChange(std::string_view bytes){
    auto j=Json::parse(bytes);
    return {Change(bounded(j.at(0),0,int(Change::Radio))),unsigned(bounded(j.at(1),0,INT_MAX)),
        unsigned(bounded(j.at(2),0,INT_MAX)),seconds(j.at(3)),readSound(j.at(4))};
}
std::string snapshot(const Music& m,const std::vector<Member>& people,const std::vector<Suggestion>& requests,unsigned revision){
    Json members=Json::array(),inbox=Json::array(),log=Json::array();
    Json filters=Json::array();
    for(auto& f:m.filters)if(filters.size()<24)filters.push_back({utf8(label(f.label,48)),f.selected});
    for(auto& member:people){
        members.push_back({member.id,utf8(member.name),member.access,member.shape,bool(member.photo)});
        if(m.karaoke.interactive){
            members.back().push_back(member.mic);
            if(member.voiceDb||member.voicePercent>=0){
                members.back().push_back(member.voiceDb);
                if(member.voicePercent>=0)members.back().push_back(member.voicePercent);
            }
        }
    }
    for(auto& r:requests){
        inbox.push_back({r.id,r.member,songInfo(r.song),utf8(r.video),r.direct,unsigned(r.placement),r.votes});
        if(m.karaoke.interactive)inbox.back().push_back(unsigned(r.singing));
    }
    for(auto& action:m.activity)log.push_back(utf8(label(action,180)));
    Json state{{"members",members},{"requests",inbox},{"activity",log},{"order",revision},{"cursor",m.cursor},
                {"shuffle",m.shuffled},{"repeat",m.repeat},{"playing",m.playing},{"control",m.shared},
                {"pos",m.position},{"rate",m.rate},{"duration",m.duration},{"sound",soundInfo(m.sound)},{"filters",filters}};
    if(m.queued)state["queued"]=std::min(*m.queued,maxQueue);
    if(m.karaoke.singer)state["karaoke"]={{"singer",m.karaoke.singer},{"reduceVocals",m.karaoke.reduceVocals}};
    if(m.karaoke.singer&&m.karaoke.reduceVocals&&m.karaoke.leadOnly)state["karaoke"]["leadOnly"]=true;
    if(m.karaoke.interactive){
        if(m.karaoke.voiceChat)state["karaoke"]["voiceChat"]=true;
        auto& turns=state["karaoke"]["turns"]=Json::array();
        for(auto& [key,t]:m.karaoke.turns)turns.push_back({key,t.lead,t.partner,t.open});
    }
    return state.dump();
}
unsigned readSnapshot(Status& s,std::string_view bytes){
    auto j=Json::parse(bytes);
    const auto& people=j.at("members");
    const auto& inbox=j.at("requests");
    const auto& actions=j.at("activity");
    require(inbox.is_array()&&inbox.size()<=maxRequests&&people.is_array()&&!people.empty()&&
            people.size()<=maxPeople&&actions.is_array()&&actions.size()<=maxActivity);
    auto old=std::exchange(s.people,{});
    for(auto& person:people){
        auto id=unsigned(bounded(person.at(0),1,INT_MAX));
        auto found=std::ranges::find(old,id,&Member::id);
        require(!s.member(id));
        Photo photo;
        if(person.at(4).get<bool>()&&found!=old.end())photo=found->photo;
        s.people.push_back({id,text(person.at(1),24),photo,person.at(2).get<unsigned>()&allAccess,
            unsigned(bounded(person.at(3),0,shapeCount-1))});
        if(person.size()>5)s.people.back().mic=person.at(5).get<bool>();
        if(person.size()>6)s.people.back().voiceDb=bounded(person.at(6),-Member::maxVoiceDb,Member::maxVoiceDb);
        if(person.size()>7)s.people.back().voicePercent=bounded(person.at(7),0,Member::maxVoicePercent);
    }
    s.requests.clear();
    for(auto& item:inbox){
        Suggestion r{unsigned(bounded(item.at(0),1,INT_MAX)),item.at(1).get<unsigned>(),readSong(item.at(2)),
                     wide(item.at(3).get_ref<const std::string&>()),item.at(4).get<bool>(),
                     Placement(bounded(item.at(5),0,int(Placement::Now))),item.at(6).get<std::vector<unsigned>>()};
        require(s.member(r.member)&&validSuggestion(r.song,r.video)&&r.votes.size()<=maxPeople);
        if(item.size()>7)r.singing=Singing(bounded(item.at(7),0,int(Singing::Duet)));
        s.requests.push_back(std::move(r));
    }
    auto& m=s.music;
    m.karaoke={};
    if(auto k=j.find("karaoke");k!=j.end()){
        auto singer=unsigned(bounded(k->at("singer"),1,INT_MAX));
        require(s.member(singer));
        m.karaoke={singer,k->at("reduceVocals").get<bool>()};
        m.karaoke.leadOnly=m.karaoke.reduceVocals&&k->value("leadOnly",false);
        if(auto turns=k->find("turns");turns!=k->end()){
            require(turns->is_array()&&turns->size()<=maxTurns);
            m.karaoke.interactive=true;
            if(auto vc=k->find("voiceChat");vc!=k->end())m.karaoke.voiceChat=vc->get<bool>();
            for(auto& row:*turns){
                auto key=unsigned(bounded(row.at(0),1,INT_MAX));
                Singers t{unsigned(bounded(row.at(1),1,INT_MAX)),unsigned(bounded(row.at(2),0,INT_MAX)),
                          row.at(3).get<bool>()};
                require(s.member(t.lead)&&(!t.partner||(!t.open&&t.partner!=t.lead&&s.member(t.partner))));
                require(m.karaoke.turns.emplace(key,t).second);
            }
        }
    }
    if(!m.karaoke.interactive){
        for(auto& p:s.people){p.mic=false;p.voiceDb=0;p.voicePercent=-1;}
        for(auto& r:s.requests)r.singing=Singing::None;
    }
    const auto& filters=j.at("filters");
    require(filters.is_array()&&filters.size()<=24);
    m.filters.clear();
    for(auto& f:filters)m.filters.push_back({text(f.at(0),48),f.at(1).get<bool>()});
    m.cursor=unsigned(bounded(j.at("cursor"),0,maxQueue-1));
    m.queued.reset();
    if(auto queued=j.find("queued");queued!=j.end())m.queued=unsigned(bounded(*queued,0,maxQueue));
    m.playing=j.at("playing").get<bool>();m.shared=j.at("control").get<bool>();
    m.shuffled=j.at("shuffle").get<bool>();m.repeat=bounded(j.at("repeat"),0,2);
    m.position=seconds(j.at("pos"));m.duration=seconds(j.at("duration"));
    m.rate=std::clamp(seconds(j.at("rate")),.25,4.);
    m.sound=readSound(j.at("sound"));
    m.activity.clear();
    for(auto& item:actions)m.activity.push_back(text(item,180));
    s.updated=now();
    return j.at("order").get<unsigned>();
}
std::string order(const Queue& list,unsigned revision,size_t from){
    auto songs=Json::array();
    for(auto i=from;i<std::min(from+songsPerChunk,list.size());++i){
        songs.push_back(orderEntry(list[i]));
    }
    return Json::array({revision,from,list.size(),songs}).dump();
}
std::shared_ptr<const Queue> Assembly::append(std::string_view bytes,size_t limit){
    auto data=Json::parse(bytes);
    auto& songs=data.at(3);
    auto total=data.at(2).get<size_t>();
    if(!expected)expected=total;
    require(data.at(0).get<unsigned>()==revision&&total<=limit&&total==expected&&data.at(1).get<size_t>()==queue.size()&&
            songs.is_array()&&!songs.empty()&&songs.size()<=songsPerChunk&&queue.size()+songs.size()<=total);
    for(auto& item:songs)queue.push_back(readEntry(item));
    if(queue.size()<total)return {};
    return finish(std::move(queue));
}
// A move, removal or insertion in a long queue usually changes one row
// and two or three contiguous ranges. Refer to the last complete revision
// by index. Shuffles and new sessions use the ordinary paced full transfer.
std::string queuePatch(const Queue& before,const Queue& after,unsigned revision){
    if(after.size()<=songsPerChunk||before.empty())return {};
    std::unordered_map<unsigned,size_t> slot;
    slot.reserve(before.size());
    for(size_t i=0;i<before.size();++i)slot.emplace(before[i].key,i);
    Json pieces=Json::array();
    size_t changed=0;
    for(size_t i=0;i<after.size();){
        if(pieces.size()>=64)return {};
        auto found=slot.find(after[i].key);
        if(found==slot.end()||before[found->second]!=after[i]){
            if(++changed>songsPerChunk)return {};
            pieces.push_back(orderEntry(after[i++]));continue;
        }
        size_t from=found->second,count=1;
        while(i+count<after.size()&&from+count<before.size()&&before[from+count]==after[i+count])++count;
        pieces.push_back(Json::array({from,count}));i+=count;
    }
    return Json::array({revision,after.size(),std::move(pieces)}).dump();
}
std::shared_ptr<const Queue> applyPatch(const Queue& before,unsigned revision,std::string_view bytes){
    auto data=Json::parse(bytes);
    auto total=size_t(bounded(data.at(1),1,maxQueue));
    const auto& pieces=data.at(2);
    require(data.at(0).get<unsigned>()==revision&&pieces.is_array()&&pieces.size()<=64);
    Queue queue;queue.reserve(total);
    for(auto& part:pieces){
        require(part.is_array()&&queue.size()<total);
        if(part.size()==2){
            size_t from=bounded(part.at(0),0,int(before.size()));
            size_t count=bounded(part.at(1),1,int(before.size()-from));
            require(count<=total-queue.size());
            queue.insert(queue.end(),before.begin()+from,before.begin()+from+count);
        }else queue.push_back(readEntry(part));
    }
    require(queue.size()==total);
    return finish(std::move(queue));
}
std::string profile(const Member& person){
    std::string identity(1,char(person.shape));
    if(person.photo)identity.append(reinterpret_cast<const char*>(person.photo->data()),sizeof(Portrait));
    return identity;
}
bool readProfile(Member& member,std::string_view data){
    if((data.size()!=1&&data.size()!=1+sizeof(Portrait))||uint8_t(data.front())>=shapeCount)return false;
    member.shape=uint8_t(data.front());
    member.photo.reset();
    if(data.size()>1){
        auto photo=std::make_shared<Portrait>();
        std::memcpy(photo->data(),data.data()+1,sizeof(Portrait));
        member.photo=std::move(photo);
    }
    return true;
}
}
