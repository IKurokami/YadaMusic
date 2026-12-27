// SPDX-License-Identifier: GPL-3.0-only
#include "osu/library.h"
#include "osu/component.h"
#include "../library.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <charconv>
#include <cmath>

namespace pm::osu {
namespace {
std::string indexJson(std::stop_token stop,const fs::path& fixture){
    auto exe=exeDir()/L"OsuIndex.exe";
    Str cmd=L"\""+exe.wstring()+L"\"";
    if(!fixture.empty()&&!fixture.wstring().contains('"'))cmd+=L" \""+fixture.wstring()+L"\"";
    SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
    Handle read,write;
    if(!CreatePipe(&read.h,&write.h,&sa,65536)||!SetHandleInformation(read,HANDLE_FLAG_INHERIT,0))
        throw std::runtime_error("Cannot create index pipe");
    Handle null(CreateFileW(L"NUL",GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,nullptr));
    STARTUPINFOEXW info{};
    info.StartupInfo.cb=sizeof(info);
    info.StartupInfo.dwFlags=STARTF_USESTDHANDLES;
    info.StartupInfo.hStdOutput=write;info.StartupInfo.hStdInput=info.StartupInfo.hStdError=null;
    SIZE_T bytes=0;
    InitializeProcThreadAttributeList(nullptr,1,0,&bytes);
    std::vector<BYTE> attributes(bytes);
    info.lpAttributeList=reinterpret_cast<PPROC_THREAD_ATTRIBUTE_LIST>(attributes.data());
    if(!InitializeProcThreadAttributeList(info.lpAttributeList,1,0,&bytes))throw std::runtime_error("Process attributes");
    HANDLE inherit[]={write,null};
    PROCESS_INFORMATION child{};
    bool started=UpdateProcThreadAttribute(info.lpAttributeList,0,PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                   inherit,sizeof(inherit),nullptr,nullptr)&&
        CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW|EXTENDED_STARTUPINFO_PRESENT,
                       nullptr,exeDir().c_str(),&info.StartupInfo,&child);
    auto error=GetLastError();
    DeleteProcThreadAttributeList(info.lpAttributeList);
    if(!started){
        if(error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND)
            throw ComponentError("Missing OsuIndex.exe. Extract the Full ZIP, then refresh.");
        throw ComponentError(std::format("Cannot start OsuIndex.exe (Windows {}).",error));
    }
    Handle process(child.hProcess),thread(child.hThread);write.reset();
    std::string result;
    double deadline=now()+180;
    for(;;){
        if(stop.stop_requested()||now()>deadline||result.size()>128u*1024*1024){
            TerminateProcess(process,ERROR_CANCELLED);
            throw std::runtime_error("Index cancelled");
        }
        DWORD ready=0;
        if(!PeekNamedPipe(read,nullptr,0,nullptr,&ready,nullptr))break;
        if(!ready){WaitForSingleObject(process,15);continue;}
        char data[65536];DWORD n{};
        if(!ReadFile(read,data,std::min<DWORD>(ready,sizeof(data)),&n,nullptr)||!n)break;
        result.append(data,n);
    }
    DWORD code{};
    if(WaitForSingleObject(process,5000)!=WAIT_OBJECT_0||!GetExitCodeProcess(process,&code))
        throw std::runtime_error("Index failed");
    if(code==0x80008096u||code==0x80008083u)
        throw ComponentError("OsuIndex needs .NET Runtime x64 8 or later.");
    if(code)throw ComponentError(std::format("OsuIndex.exe exited with code 0x{:08X}.",code));
    return result;
}
}
static Library parseIndex(std::stop_token stop,const std::string& bytes){
    auto json=nlohmann::json::parse(bytes);
    Library result;result.failures=json.value("failures",0);
    result.songs.reserve(json.at("songs").size());
    for(auto& record:json.at("songs")){
        if(stop.stop_requested())return {};
        Song song;
        auto& t=song.audio;
        t.path=wide(record.at("audio").get<std::string>());
        if(!fs::path(t.path).is_absolute()||t.path.starts_with(L"\\\\"))continue;
        t.id=stableId(L"osu-library:"+lower(t.path));
        t.title=wide(record.value("title",""));t.artist=wide(record.value("artist",""));
        auto file=fs::path(wide(record.value("name","")));
        if(t.title.empty())t.title=file.stem().wstring();
        t.album=L"osu!";t.format=file.extension().wstring();
        if(!t.format.empty())t.format.erase(0,1);
        for(auto& m:record.at("maps")){
            Difficulty d{wide(m.at("path").get<std::string>()),wide(m.value("background","")),
                         wide(m.value("difficulty","")),wide(m.value("mode","osu")),m.value("stars",0.)};
            d.mapper=wide(m.value("mapper",""));d.grade=wide(m.value("grade",""));
            if(auto groups=m.find("collections");groups!=m.end()&&groups->is_array())
                for(auto& name:*groups)if(name.is_string())d.collections.push_back(wide(name.get<std::string>()));
            if(d.name.empty())d.name=L"Normal";
            t.duration=std::max(t.duration,m.value("length",0.)*.001);
            song.maps.push_back(std::move(d));
        }
        if(song.maps.empty())continue;
        std::ranges::stable_sort(song.maps,{},&Difficulty::stars);
        t.prepare();
        result.songs.push_back(std::move(song));
    }
    std::ranges::sort(result.songs,{},[](const Song& song)->const Str&{return song.audio.folded;});
    return result;
}

Library discover(std::stop_token stop,const fs::path& fixture){
    return parseIndex(stop,indexJson(stop,fixture));
}
Library cachedIndex(std::stop_token stop,const fs::path& cache,std::string& previous){
    previous.clear();
    if(cache.empty()||stop.stop_requested())return {};
    try{
        std::ifstream file(cache,std::ios::binary|std::ios::ate);
        if(!file)return {};
        auto bytes=std::streamoff(file.tellg());
        if(bytes<=0||bytes>128*1024*1024)return {};
        std::string data(size_t(bytes),'\0');
        file.seekg(0);
        if(!file.read(data.data(),bytes))return {};
        auto result=parseIndex(stop,data);
        if(!result.songs.empty()&&!result.failures)previous=std::move(data);
        return result;
    }catch(const std::exception&){return {};}
}
std::optional<Library> refreshIndex(std::stop_token stop,const fs::path& fixture,
                                    const fs::path& cache,const std::string& previous){
    auto bytes=indexJson(stop,fixture);
    if(stop.stop_requested()||(!previous.empty()&&bytes==previous))return std::nullopt;
    auto result=parseIndex(stop,bytes);
    if(!cache.empty()&&!result.failures&&!stop.stop_requested()){
        // An interrupted scan must leave the last complete library usable.
        std::error_code ec;
        fs::create_directories(cache.parent_path(),ec);
        auto temp=cache;
        temp+=L"."+std::to_wstring(GetCurrentProcessId())+L".tmp";
        std::ofstream file(temp,std::ios::binary|std::ios::trunc);
        if(file){
            file.write(bytes.data(),bytes.size());
            file.close();
            if(!file||stop.stop_requested()||!MoveFileExW(temp.c_str(),cache.c_str(),MOVEFILE_REPLACE_EXISTING))
                fs::remove(temp,ec);
        }
    }
    return result;
}

namespace {
constexpr float tau=6.28318530718f;
void bezier(std::span<const Point> control,std::vector<Point>& out,int depth=0){
    if(control.size()<2||out.size()>=4096)return;
    // Flatten only until the curve is within a quarter playfield pixel
    // of its chord. A repeated control point separates independent curves.
    bool flat=true;
    for(size_t i=1;i+1<control.size();++i){
        auto d=control[i-1]+control[i+1]-control[i]*2;
        if(d.dot(d)>.25f){flat=false;break;}
    }
    if(flat||depth==10){out.push_back(control.back());return;}
    size_t n=control.size();
    if(n>64){
        out.insert(out.end(),control.begin()+1,control.end());
        return;
    }
    Point left[64],right[64],temp[64];
    std::ranges::copy(control,temp);
    for(size_t i=0;i<n;i++){
        left[i]=temp[0];right[n-1-i]=temp[n-1-i];
        for(size_t j=1;j<n-i;j++)temp[j-1]=(temp[j-1]+temp[j])*.5f;
    }
    bezier({left,n},out,depth+1);
    bezier({right,n},out,depth+1);
}
bool circular(std::span<const Point> p,std::vector<Point>& out){
    if(p.size()!=3)return false;
    Point a=p[1]-p[0],b=p[2]-p[0];
    float det=2*a.cross(b);
    if(std::abs(det)<.001f)return false;
    Point origin=p[0]+(a.normal()*b.dot(b)-b.normal()*a.dot(a))*(1/det);
    float radius=(p[0]-origin).len();
    if(radius>100000)return false;
    auto angle=[&](Point v){return std::atan2(v.y-origin.y,v.x-origin.x);};
    float start=angle(p[0]),sweep=angle(p[2])-start;
    if(sweep*det<0)sweep+=std::copysign(tau,det);
    int n=std::clamp(int(std::ceil(std::abs(sweep)*std::sqrt(radius))),2,1024);
    for(int i=1;i<n;i++){
        float t=start+sweep*i/n;
        out.push_back(origin+Point{std::cos(t),std::sin(t)}*radius);
    }
    out.push_back(p.back());return true;
}
}
void makePath(Note& note,char curve,float length){
    auto control=std::move(note.path);
    auto& points=note.path;
    points.clear();note.distances.clear();
    if(control.size()<2||length<=0)return;
    points.push_back(control[0]);
    if(curve=='L')points=std::move(control);
    else if(curve=='C'){
        for(size_t i=1;i<control.size();i++){
            Point a=control[i-1],b=control[i];
            Point prev=i>1?control[i-2]:a,next=i+1<control.size()?control[i+1]:b*2-a;
            Point segment[]={a,a+(b-prev)*(1.f/6),b-(next-a)*(1.f/6),b};
            bezier(segment,points);
        }
    }else if(curve!='P'||!circular(control,points)){
        size_t from=0;
        for(size_t i=1;i<control.size();i++){
            if(i+1<control.size()&&(control[i]-control[i+1]).len()>.001f)continue;
            bezier(std::span(control).subspan(from,i-from+1),points);
            from=i+1;
        }
    }
    // Trim or extend the last segment to the declared beatmap length.
    // Both rendering and ball position use this same arc-length table.
    auto& d=note.distances;
    d.reserve(points.size());d.push_back(0);
    for(size_t i=1;i<points.size()&&d.back()<length;i++){
        Point prev=points[d.size()-1],delta=points[i]-prev;
        float len=delta.len();
        if(len<.0001f)continue;
        float end=std::min(length,d.back()+len);
        points[d.size()]=prev+delta*((end-d.back())/len);
        d.push_back(end);
    }
    points.resize(d.size());
    if(d.size()<2){points.clear();d.clear();return;}
    if(d.back()<length){
        points.back()=points.back()+(points.back()-points[points.size()-2]).unit()*(length-d.back());
        d.back()=length;
    }
}
Point atDistance(const Note& n,float fraction){
    if(n.path.empty())return {float(n.x),float(n.y)};
    if(fraction<=0)return n.path.front();
    if(fraction>=1)return n.path.back();
    auto& d=n.distances;
    float target=fraction*d.back();
    auto i=size_t(std::lower_bound(d.begin()+1,d.end(),target)-d.begin());
    float k=(target-d[i-1])/(d[i]-d[i-1]);
    return n.path[i-1]+(n.path[i]-n.path[i-1])*k;
}
Point location(const Note& n,float ms){
    if(n.path.empty()||ms<=n.time||n.end<=n.time)return {float(n.x),float(n.y)};
    float progress=std::clamp((ms-n.time)/(n.end-n.time),0.f,1.f)*n.repeats;
    float part=std::fmod(progress,2.f);
    return atDistance(n,part<=1?part:2-part);
}
Chart readChart(const Difficulty& map,std::stop_token stop){
    Chart out;out.mode=map.mode;
    std::ifstream file(fs::path(map.chart),std::ios::binary);
    if(!file)throw std::runtime_error("Missing difficulty");
    auto number=[](std::string_view text,int fallback){
        while(!text.empty()&&text.front()==' ')text.remove_prefix(1);
        int n=0;
        return std::from_chars(text.data(),text.data()+text.size(),n).ec==std::errc{}?n:fallback;
    };
    std::string line;
    struct Timing {float time,beat,speed;};
    std::vector<Timing> timing;
    bool notes=false,points=false;
    float multiplier=1.4f,beat=500,tickRate=1,cs=5,stackLeniency=.7f;
    auto decimal=[](std::string_view value,float fallback){
        while(!value.empty()&&value.front()==' ')value.remove_prefix(1);
        float n{};
        return std::from_chars(value.data(),value.data()+value.size(),n).ec==std::errc{}&&std::isfinite(n)?n:fallback;
    };
    float ar=-1,od=5;
    size_t pathBudget=2500000;
    size_t size=0;
    while(std::getline(file,line)){
        if(stop.stop_requested())return {};
        if((size+=line.size()+1)>32u<<20||out.notes.size()>500000)throw std::runtime_error("Chart too large");
        if(line.empty()||line[0]=='/')continue;
        if(line[0]=='['){notes=line.starts_with("[HitObjects]");points=line.starts_with("[TimingPoints]");continue;}
        std::string_view s=line;
        if(points){
            auto comma=s.find(',');
            if(comma==s.npos)continue;
            float time=decimal(s.substr(0,comma),0),value=decimal(s.substr(comma+1),0);
            if(value>0)beat=value;
            timing.push_back({time,beat,value<0?std::clamp(-100/value,.1f,10.f):1.f});
            continue;
        }
        if(!notes){
            if(s.starts_with("SliderMultiplier:"))multiplier=std::clamp(decimal(s.substr(17),1.4f),.1f,10.f);
            if(s.starts_with("SliderTickRate:"))tickRate=std::clamp(decimal(s.substr(15),1),.1f,16.f);
            if(s.starts_with("StackLeniency:"))stackLeniency=std::clamp(decimal(s.substr(14),.7f),0.f,1.f);
            if(s.starts_with("CircleSize:")){
                cs=std::clamp(decimal(s.substr(11),5),0.f,18.f);
                out.keys=std::clamp(int(std::round(cs)),1,18);
            }
            if(s.starts_with("ApproachRate:"))ar=decimal(s.substr(13),5);
            if(s.starts_with("OverallDifficulty:"))od=decimal(s.substr(18),5);
            if(s.starts_with("Combo")&&s.contains(':')&&out.colors.size()<32){
                auto rgb=s.substr(s.find(':')+1);
                uint32_t color=0;
                for(int channel=0;channel<3;channel++){
                    color=(color<<8)|std::clamp(number(rgb,0),0,255);
                    auto comma=rgb.find(',');
                    if(comma!=rgb.npos)rgb.remove_prefix(comma+1);
                }
                out.colors.push_back(color);
            }
            continue;
        }
        auto next=[&]{
            auto comma=s.find(',');
            int v=number(s.substr(0,comma),-1);
            s=comma==s.npos?std::string_view{}:s.substr(comma+1);
            return v;
        };
        int x=next(),y=next(),time=next(),type=next(),sound=next();
        if(type<=0||time<0||time>86400000)continue;
        int end=time;
        if(type&(128|8))end=std::clamp(next(),time,86400000);
        Note note{time,std::clamp(x,0,512),std::clamp(y,0,384),end};
        note.type=type;note.sound=sound;
        if(type&2){
            auto curve=s.substr(0,s.find(','));
            char kind=curve.empty()?'B':curve.front();
            next();
            note.repeats=std::clamp(next(),1,1000);
            float pixels=std::clamp(decimal(s,0),0.f,100000.f);
            auto after=std::ranges::upper_bound(timing,float(time),{},&Timing::time);
            auto tempo=after==timing.begin()?Timing{0,500,1}:*std::prev(after);
            note.end=time+int(std::clamp(pixels*tempo.beat*note.repeats/(100*multiplier*tempo.speed),0.f,600000.f));
            note.path.push_back({float(note.x),float(note.y)});
            while(note.path.size()<512){
                auto bar=curve.find('|');
                if(bar==curve.npos)break;
                curve.remove_prefix(bar+1);
                auto pair=curve.substr(0,curve.find('|'));
                auto colon=pair.find(':');
                if(colon==pair.npos)continue;
                note.path.push_back({std::clamp(decimal(pair.substr(0,colon),0),-4096.f,4096.f),
                                     std::clamp(decimal(pair.substr(colon+1),0),-4096.f,4096.f)});
            }
            makePath(note,kind,pixels);
            if(note.path.size()>pathBudget)throw std::runtime_error("Too many slider vertices");
            pathBudget-=note.path.size();
            if(pixels>0)note.tickStep=100*multiplier*tempo.speed/(tickRate*pixels);
        }
        out.longest=std::max(out.longest,note.end-time);
        out.notes.push_back(std::move(note));
    }
    ar=std::clamp(ar<0?od:ar,0.f,10.f);
    out.radius=std::clamp(54.4f-4.48f*cs,9.6f,54.4f);
    if(out.colors.empty())out.colors={0xf17400,0x00f135,0x0052f1,0xf10000,0xe8eb00,0x5c00f1};
    out.lead=ar<5?1800.f-120*ar:1200.f-150*(ar-5);
    std::ranges::stable_sort(out.notes,{},&Note::time);
    if(out.notes.empty())throw std::runtime_error("No timed notes");
    out.fade=400*std::min(1.f,out.lead/450);
    int combo=0,numberInCombo=0;
    for(size_t i=0;i<out.notes.size();i++){
        auto& n=out.notes[i];
        if(i&&((n.type&4)||(out.notes[i-1].type&8))){
            combo+=1+((n.type>>4)&7);numberInCombo=0;
        }
        n.combo=combo;n.number=++numberInCombo;
    }
    // Keep rapid repeated circles individually visible at identical positions.
    if(out.mode==L"osu")for(size_t i=out.notes.size()-1;i>0;--i){
        auto& n=out.notes[i];auto& prev=out.notes[i-1];
        if(((prev.type|n.type)&8)||n.time-prev.end>out.lead*stackLeniency)continue;
        if(std::hypot(n.x-prev.x,n.y-prev.y)<3)prev.stack=std::max(-48.f,n.stack-out.radius*.1f);
    }
    return out;
}
}
