// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/runtime.h"
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <cstdlib>
#include <cstring>
#include <cmath>

namespace pm::plugins {
namespace {
struct Sandbox {
    const Entry& entry;
    const Context& ctx;
    size_t used{};
    int remaining=80;
    struct Output {char key[24];char text[2049];};
    Output out[12]{};
    int count{};
    double until{};
    Stroke strokes[180]{};
    int usedStrokes{},imports{};
    std::array<double,32> memory{};
};
void* budget(void* opaque,void* pointer,size_t old,size_t bytes){
    auto& s=*static_cast<Sandbox*>(opaque);
    if(!pointer)old=0;
    if(!bytes){std::free(pointer);s.used-=old;return nullptr;}
    if(bytes>2*1024*1024-(s.used-old))return nullptr;
    auto p=std::realloc(pointer,bytes);
    if(p)s.used=s.used-old+bytes;
    return p;
}
Sandbox& state(lua_State* L){return **static_cast<Sandbox**>(lua_getextraspace(L));}
void limit(lua_State* L,lua_Debug*){
    auto& s=state(L);
    if(--s.remaining<=0||now()>s.until)luaL_error(L,"Execution limit reached");
}
int emit(lua_State* L){
    auto& s=state(L);
    if(s.count>=12)return luaL_error(L,"Too many outputs");
    auto& output=s.out[s.count++];
    size_t n{},m{};
    auto k=luaL_checklstring(L,1,&n);
    auto v=luaL_checklstring(L,2,&m);
    if(n>=sizeof(output.key)||m>=sizeof(output.text)||std::memchr(k,0,n)||std::memchr(v,0,m)||
       (m&&!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,v,int(m),nullptr,0)))
        return luaL_error(L,"Invalid output");
    std::memcpy(output.key,k,n);std::memcpy(output.text,v,m);
    return 0;
}
void put(lua_State* L,const char* k,const std::string& v){lua_pushlstring(L,v.data(),v.size());lua_setfield(L,-2,k);}
void number(lua_State* L,const char* k,double v){lua_pushnumber(L,v);lua_setfield(L,-2,k);}
void flag(lua_State* L,const char* k,bool v){lua_pushboolean(L,v);lua_setfield(L,-2,k);}
void liveData(lua_State* L,const Package& p,const YadaLiveV1& data){
    // Context is shared by one batch. Filter every field for this recipient.
    if(p.allows("audio.spectrum")){
        auto values=[&](const char* key,const auto& samples){
            lua_createtable(L,int(std::size(samples)),0);int i=0;
            for(float v:samples){lua_pushnumber(L,v);lua_rawseti(L,-2,++i);}
            lua_setfield(L,-2,key);
        };
        values("spectrum",data.bands);values("waveform",data.wave);
        number(L,"bass",data.bass);number(L,"mid",data.mid);number(L,"high",data.high);number(L,"energy",data.energy);
    }
    if(p.allows("audio.beat"))number(L,"beat",data.beat);
    if(p.allows("track.palette")){
        lua_newtable(L);
        number(L,"seed",data.seed);number(L,"accent",data.accent);
        number(L,"background",data.background);number(L,"foreground",data.foreground);
        lua_setfield(L,-2,"palette");
    }
    if(p.allows("stats.read")){
        lua_newtable(L);number(L,"plays",double(data.plays));number(L,"songs",double(data.songs));
        number(L,"liked",double(data.liked));lua_setfield(L,-2,"stats");
    }
    if(p.allows("room.read")){
        flag(L,"roomLive",data.live!=0);number(L,"people",data.people);number(L,"requests",data.requests);
    }
    if(p.allows("playback.speed"))number(L,"speed",data.speed);
    if(p.allows("playback.loop")){number(L,"loopStart",data.loopStart);number(L,"loopEnd",data.loopEnd);}
    if(p.allows("remix.read")&&(data.available&YADA_DECKS)){
        lua_newtable(L);number(L,"cross",data.cross);
        for(int i=0;i<2;++i){
            auto& d=data.decks[i];lua_newtable(L);
            flag(L,"loaded",d.loaded!=0);flag(L,"playing",d.playing!=0);flag(L,"loop",d.loop!=0);
            number(L,"position",d.position);number(L,"bpm",d.bpm);number(L,"level",d.level);
            number(L,"low",d.low);number(L,"mid",d.mid);number(L,"high",d.high);number(L,"filter",d.filter);
            lua_setfield(L,-2,i?"B":"A");
        }
        lua_setfield(L,-2,"decks");
    }
}
void song(lua_State* L,const Song& t){
    lua_newtable(L);
    put(L,"title",t.title);put(L,"artist",t.artist);put(L,"album",t.album);
    put(L,"genre",t.genre);put(L,"format",t.format);number(L,"duration",t.duration);flag(L,"liked",t.liked);
}
void songs(lua_State* L,const char* name,const std::vector<Song>& list){
    lua_newtable(L);
    int i=0;
    for(auto& t:list){song(L,t);lua_rawseti(L,-2,++i);}
    lua_setfield(L,-2,name);
}
// All allocating Lua API calls execute under lua_pcall. No C++ objects
// requiring unwinding are live across a Lua error inside this callback.
int module(lua_State* L){
    auto& s=state(L);
    auto& b=s.entry.installed.bundle;
    if(!b||++s.imports>24)return luaL_error(L,"Module limit");
    size_t size{};
    auto name=luaL_checklstring(L,1,&size);
    for(const auto& [key,source]:b->files){
        if(!key.ends_with(".lua")||key=="main.lua"||key!=std::string_view(name,size))continue;
        if(luaL_loadbufferx(L,source.data(),source.size(),key.c_str(),"t")!=LUA_OK)return lua_error(L);
        lua_pushvalue(L,lua_upvalueindex(1));lua_setupvalue(L,-2,1);
        lua_call(L,0,1);return 1;
    }
    return luaL_error(L,"Unknown Lua module");
}
double scalar(lua_State* L,int i){
    auto v=luaL_checknumber(L,i);
    if(!std::isfinite(v)||std::abs(v)>1.e10)luaL_error(L,"Invalid scalar");
    return v;
}
int remember(lua_State* L){
    auto i=luaL_checkinteger(L,1);
    if(i<1||i>32)return luaL_error(L,"Memory index out of range");
    state(L).memory[i-1]=scalar(L,2);return 0;
}
int draw(lua_State* L){
    auto& s=state(L);
    if(s.usedStrokes>=180)return luaL_error(L,"Drawing budget reached");
    auto& p=s.strokes[s.usedStrokes++];
    auto kind=luaL_checkstring(L,1);
    if(!std::strcmp(kind,"model"))p.kind=Stroke::Model;
    else if(!std::strcmp(kind,"line"))p.kind=Stroke::Line;
    else if(!std::strcmp(kind,"image"))p.kind=Stroke::Image;
    else if(!std::strcmp(kind,"sprite"))p.kind=Stroke::Sprite;
    else if(std::strcmp(kind,"box"))return luaL_error(L,"Unknown primitive");
    auto coord=[&](int i){return float(std::clamp(scalar(L,i),-32768.,32768.));};
    p.x=coord(2);p.y=coord(3);p.w=coord(4);p.h=coord(5);p.r=std::clamp(coord(6),0.f,600.f);
    if(p.kind==Stroke::Image||p.kind==Stroke::Sprite||p.kind==Stroke::Model){
        size_t n{};auto name=luaL_checklstring(L,7,&n);
        if(n>=sizeof(p.image))return luaL_error(L,"Invalid image");
        if(!n||std::memchr(name,0,n))return luaL_error(L,"Invalid texture name");
        std::memcpy(p.image,name,n);
        if(p.kind==Stroke::Model){
            if(!YADA_FULL||std::strcmp(name,"b2"))return luaL_error(L,"Unknown model");
            p.r=std::clamp(coord(6),-1.f,1.f);
            p.index=int(coord(9));p.phase=coord(10);
            p.animating=lua_isboolean(L,11)&&lua_toboolean(L,11);
            if(p.index<0||p.index>2||p.phase<0||p.phase>1||p.w<=0||p.w>4)
                return luaL_error(L,"Invalid model pose");
        }else if(p.kind==Stroke::Sprite){
            p.cols=int(coord(9));p.rows=int(coord(10));p.index=int(coord(11));
            if(p.cols<1||p.cols>64||p.rows<1||p.rows>64||p.index<0||p.index>=p.cols*p.rows)
                return luaL_error(L,"Sprite outside sheet");
        }
    }else p.color=unsigned(luaL_checkinteger(L,7))&0xffffff;
    p.alpha=lua_isnoneornil(L,8)?1:std::clamp(coord(8),0.f,1.f);
    return 0;
}
int dispatch(lua_State* L){
    auto& s=state(L);auto& c=s.ctx;
    auto& e=s.entry;auto& p=e.installed;
    luaopen_base(L);lua_pop(L,1);
    if(luaL_loadbufferx(L,p.source.data(),p.source.size(),"plugin","t")!=LUA_OK)return lua_error(L);
    lua_newtable(L);
    for(auto name:{"type","tonumber","tostring","ipairs","pairs","next","select","assert","error"}){
        lua_getglobal(L,name);lua_setfield(L,-2,name);
    }
    luaopen_math(L);lua_setfield(L,-2,"math");
    if(p.api>=3){
        luaopen_string(L);
        // Limit C-library work. Lua hooks do not preempt pattern matching,
        // arbitrary repeat counts, binary packing or user-driven sorting.
        for(auto key:{"dump","find","match","gmatch","gsub","rep","format","pack","unpack","packsize"}){
            lua_pushnil(L);lua_setfield(L,-2,key);
        }
        lua_setfield(L,-2,"string");
        luaopen_table(L);
        for(auto key:{"move","sort"}){lua_pushnil(L);lua_setfield(L,-2,key);}
        lua_setfield(L,-2,"table");
        luaopen_utf8(L);lua_setfield(L,-2,"utf8");
    }
    if(p.bundle){lua_pushvalue(L,-1);lua_pushcclosure(L,module,1);lua_setfield(L,-2,"use");}
    if(c.event=="frame"&&p.allows("overlay")){
        lua_pushcfunction(L,draw);lua_setfield(L,-2,"draw");
        lua_pushcfunction(L,remember);lua_setfield(L,-2,"remember");
    }else{lua_pushcfunction(L,emit);lua_setfield(L,-2,"emit");}
    lua_newtable(L);
    put(L,"event",c.event);number(L,"api",p.api);
    if(c.event=="frame"&&p.allows("overlay")){
        auto& f=c.frame;
        if(f.stageWidth>0){
            number(L,"stageX",f.stageX);number(L,"stageY",f.stageY);
            number(L,"stageWidth",f.stageWidth);number(L,"stageHeight",f.stageHeight);
        }
        number(L,"time",f.time);number(L,"dt",f.dt);number(L,"x",f.x);number(L,"y",f.y);
        number(L,"width",f.w);number(L,"height",f.h);number(L,"pressed",f.pressed);
        number(L,"click",f.click);number(L,"wheel",f.wheel);flag(L,"inside",f.inside);
        flag(L,"refreshing",c.pausedOverlay);
        if(f.click){number(L,"clickX",f.clickX);number(L,"clickY",f.clickY);}
        lua_newtable(L);int index=0;
        for(double v:f.memory){lua_pushnumber(L,v);lua_rawseti(L,-2,++index);}
        lua_setfield(L,-2,"memory");
    }
    flag(L,"full",c.full);
    if(p.api>=3)liveData(L,p,c.live);
    lua_newtable(L);
    for(auto& o:p.options){
        put(L,o.key.c_str(),e.option(o));
    }
    lua_setfield(L,-2,"settings");
    number(L,"command",c.command);
    if(p.allows("window.read")){
        number(L,"width",c.frame.w);number(L,"height",c.frame.h);flag(L,"focused",c.focused);
    }
    if(p.allows("room.read")){flag(L,"room",c.room);flag(L,"guest",c.guest);}
    if(p.allows("player.layout")||p.allows("theme")){
        flag(L,"glass",c.glass);flag(L,"apple",c.apple);
    }
    if(p.allows("playlists.read")){
        lua_newtable(L);int i=0;
        for(auto& item:c.playlists){
            lua_newtable(L);put(L,"name",item.first);number(L,"count",double(item.second));
            lua_rawseti(L,-2,++i);
        }
        lua_setfield(L,-2,"playlists");
    }
    if(p.allows("ui")||p.allows("theme")){put(L,"page",c.page);flag(L,"dark",c.dark);flag(L,"reduced",c.reduced);}
    if(p.allows("storage"))put(L,"data",e.data);
    if(p.allows("track.read")&&c.track){song(L,*c.track);lua_setfield(L,-2,"track");}
    if(p.allows("track.read")||p.allows("playback.control")){
        number(L,"position",c.position);number(L,"duration",c.duration);flag(L,"playing",c.playing);
    }
    if(p.allows("audio")){flag(L,"muted",c.muted);number(L,"volume",c.volume);flag(L,"normalized",c.normalized);}
    if(p.allows("queue.read")){
        number(L,"repeatMode",c.repeat);number(L,"cursor",double(c.cursor)+1);number(L,"total",double(c.total));songs(L,"queue",c.queue);
    }
    if(p.allows("library.read")){number(L,"libraryCount",double(c.libraryCount));songs(L,"library",c.library);}
    if(p.allows("lyrics.read")){
        number(L,"lineIndex",c.lineIndex+1);number(L,"lineStart",c.lineTime);number(L,"lineEnd",c.lineEnd);
        put(L,"line",c.line);lua_newtable(L);
        int i=0;
        for(auto& line:c.lyrics){
            lua_newtable(L);number(L,"time",line.first);put(L,"text",line.second);lua_rawseti(L,-2,++i);
        }
        lua_setfield(L,-2,"lyrics");
    }
    lua_setfield(L,-2,"yada");
    lua_setupvalue(L,-2,1);
    lua_call(L,0,0);return 0;
}
bool permitted(const Package& p,std::string_view k,bool command){
    if(k=="timer"||k=="button"||k=="note"||k=="title"||k=="toast")return p.allows("ui");
    if(k.size()==7&&k.starts_with("button")&&k.back()>='1'&&k.back()<='8')return p.api==3&&p.allows("ui");
    if(k=="like"||k=="bookmark")return command&&p.allows("library.control");
    if(k=="playLibrary"||k=="queueLibrary"||k=="nextLibrary")
        return command&&p.allows("library.read")&&p.allows(k=="playLibrary"?"playback.control":"queue.control");
    if(k=="accent")return p.allows("theme");
    if(k=="save")return command&&p.allows("storage");
    if(!command)return false;
    if(k=="speed")return p.api>=3&&p.allows("playback.speed");
    if(k=="loop")return p.api>=3&&p.allows("playback.loop");
    if(k=="deck")return p.api>=3&&p.allows("remix.control");
    if(k=="play"||k=="pause"||k=="seek"||k=="next"||k=="previous")return p.allows("playback.control");
    if(k=="navigate")return p.allows("navigation");
    if(k=="volume"||k=="normalize")return p.allows("audio");
    if(k=="jump"||k=="shuffle"||k=="repeat")return p.allows("queue.control");
    return false;
}
}
Result run(const Entry& e,const Context& c){
    Result result;
    if(!e.active()||e.installed.api<2||e.installed.allows("native"))return result;
    Sandbox s{e,c};s.memory=c.frame.memory;
    std::unique_ptr<lua_State,decltype(&lua_close)> vm(lua_newstate(budget,&s),lua_close);
    if(!vm)return {"Could not start Lua"};
    auto L=vm.get();
    *static_cast<Sandbox**>(lua_getextraspace(L))=&s;
    s.until=now()+.05;
    lua_sethook(L,limit,LUA_MASKCOUNT,1000);
    lua_pushcfunction(L,dispatch);
    if(lua_pcall(L,0,0,0)!=LUA_OK){
        auto error=lua_type(L,-1)==LUA_TSTRING?lua_tostring(L,-1):nullptr;
        return {error?std::string(error).substr(0,160):"Plugin failed"};
    }
    result.memory=s.memory;
    result.strokes.assign(s.strokes,s.strokes+s.usedStrokes);
    for(int i=0;i<s.count;++i){
        auto& row=s.out[i];
        if(!permitted(e.installed,row.key,c.event=="command"))return {"Undeclared permission or invalid event"};
        result.outputs.emplace_back(row.key,row.text);
    }
    return result;
}
}
