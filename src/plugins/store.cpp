// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/market.h"
#include "plugins/studio.h"
#include <nlohmann/json.hpp>
#include <charconv>
#include <fstream>
#include <ranges>

namespace pm::plugins {
namespace {
using Json=nlohmann::json;
void require(bool b){if(!b)throw std::runtime_error("Invalid plugin data");}
Json decode(std::string_view text){
    return Json::parse(text,[](int depth,auto,auto&){require(depth<18);return true;});
}
std::string field(const Json& j,const char* key,size_t max=80){
    auto s=j.at(key).get<std::string>();
    require(!s.empty()&&s.size()<=max&&s.find_first_of("\r\n\t")==s.npos&&s.find('\0')==s.npos);
    return s;
}
bool validId(std::string_view id){
    return !id.empty()&&id.size()<=48&&id.front()>='a'&&id.front()<='z'&&
        id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")==id.npos;
}
std::array<unsigned,3> version(std::string_view text){
    std::array<unsigned,3> v{};
    for(size_t i=0;i<3;++i){
        auto end=text.find('.');
        require((i==2)==(end==text.npos));
        auto part=text.substr(0,end);
        require(part.size()&&part.size()<=6&&(part.size()==1||part[0]!='0'));
        auto r=std::from_chars(part.data(),part.data()+part.size(),v[i]);
        require(r.ec==std::errc{}&&r.ptr==part.data()+part.size());
        if(i<2)text.remove_prefix(end+1);
    }
    return v;
}
uint32_t rgb(std::string_view hex){
    require(hex.size()==7&&hex.front()=='#');
    uint32_t value{};
    auto r=std::from_chars(hex.data()+1,hex.data()+7,value,16);
    require(r.ec==std::errc{}&&r.ptr==hex.data()+7);
    return value;
}
std::string png(std::string_view s){
    constexpr std::string_view chars="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    require(!s.empty()&&s.size()%4==0&&s.size()<=131072);
    std::string raw;
    unsigned word=0,bits=0;
    for(auto c:s){
        if(c=='=')break;
        auto index=chars.find(c);require(index!=chars.npos);
        word=(word<<6)|unsigned(index);bits+=6;
        if(bits>=8){bits-=8;raw.push_back(char(word>>bits));}
    }
    require(raw.size()>24&&raw.starts_with("\x89PNG\r\n\x1a\n")&&raw.substr(12,4)=="IHDR");
    for(auto i:{16,20})require(!raw[i]&&!raw[i+1]&&((uint8_t(raw[i+2])<<8)|uint8_t(raw[i+3]))<=1024);
    return raw;
}
void unpack(Package& p,const Json& j){
    auto& files=j.at("files");
    require(files.is_object()&&files.size()<=24&&!j.contains("source"));
    auto b=std::make_shared<Bundle>();
    for(auto& [name,data]:files.items()){
        auto dot=name.find('.');
        require(dot!=name.npos&&validId(name.substr(0,dot))&&name.size()<=52);
        auto value=data.get<std::string>();
        if(name.substr(dot)==".png"){
            require(b->images.size()<8);b->images.emplace(name,png(value));
        }else{
            require((name.substr(dot)==".lua"||name.substr(dot)==".md")&&!value.empty()&&
                value.size()<=32768&&value.find('\0')==value.npos&&value.find('\x1b')==value.npos);
            b->files.emplace(name,std::move(value));
        }
    }
    p.source=b->files.at("main.lua");
    if(j.contains("events")){
        require(j.at("events").is_array()&&j.at("events").size()<=32);
        for(auto& token:j.at("events")){
            auto name=token.get<std::string>();
            require(validId(name)&&b->events.insert(name).second);
        }
    }
    if(j.contains("sources")){
        auto& rows=j.at("sources");
        require(p.allows("music.source")&&rows.is_array()&&rows.size()<=64);
        for(auto& row:rows){
            auto url=field(row,"url",512);
            require(url.starts_with("https://")&&url.find_first_of("\\ @#")==url.npos);
            auto slash=url.find('/',8);auto host=url.substr(8,slash-8);
            require(slash!=url.npos&&host.contains('.')&&host.back()>='a'&&host.back()<='z'&&
                host.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789.-")==host.npos&&
                !host.ends_with(".local")&&!host.ends_with(".localhost"));
            b->stations.push_back({field(row,"title"),url});
        }
    }
    if(j.contains("panels")){
        auto& blocks=j.at("panels");
        require(p.allows("ui")&&blocks.is_array()&&blocks.size()<=12);
        for(auto& block:blocks){
            auto& row=b->panels.emplace_back();
            row.heading=field(block,"heading",64);
            if(block.contains("text"))row.text=field(block,"text",512);
            if(block.contains("image")){
                row.image=field(block,"image",52);
                require(b->images.contains(row.image));
            }
        }
    }
    Json info=j;info.erase("files");info.erase("review");
    b->files.emplace("plugin.json",info.dump(2));p.bundle=std::move(b);
}
Package parseFields(const Json& j,bool local){
    Package p;
    p.id=field(j,"id",48);require(validId(p.id));
    p.name=field(j,"name",72);p.author=field(j,"author",39);
    require(p.author.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-")==p.author.npos);
    p.version=field(j,"version",20);version(p.version);
    p.description=field(j,"description",360);p.license=field(j,"license",40);
    p.changes=field(j,"changes",480);p.category=field(j,"category",24);
    require(j.at("review").is_number_integer()&&j.at("review")>=-1&&j.at("review")<=INT32_MAX);
    p.review=j.at("review").get<int>();require(p.review>0||(p.review==0&&p.author=="IKurokami")||(local&&p.review==-1));
    require(j.at("api").is_number_unsigned()&&(j.at("api")==1||j.at("api")==2||j.at("api")==3));
    p.api=j.at("api").get<unsigned>();
    p.edition=field(j,"edition");require(p.edition=="both"||p.edition=="full"||p.edition=="lite");
    p.permissions=j.at("permissions").get<std::vector<std::string>>();
    static const std::set<std::string> allowed={"theme","player.layout","track.read","playback.control",
        "queue.read","queue.control","lyrics.read","library.read","ui","navigation","audio","storage","native","overlay","music.source","playlists.read","library.control","window.read","room.read","local.textures",
        "audio.spectrum","audio.beat","track.palette","stats.read","remix.read","remix.control","playback.loop","playback.speed"};
    require(p.permissions.size()<=allowed.size());
    for(auto& k:p.permissions)require(allowed.contains(k));
    if(j.contains("services")){
        p.services=j.at("services").get<std::vector<std::string>>();
        require(p.allows("native")&&p.services.size()<=8);
        std::set<std::string> names;
        for(auto& service:p.services)require(validId(service)&&names.insert(service).second);
    }
    const auto& settings=j.at("settings");require(settings.is_array()&&settings.size()<=48);
    std::set<std::string> keys;
    for(auto& item:settings){
        Option o{field(item,"key",32),field(item,"label",56),item.at("choices").get<std::vector<std::string>>()};
        require(validId(o.key)&&keys.insert(o.key).second&&!o.choices.empty()&&o.choices.size()<=64);
        if(p.api==3||p.allows("native")){
            if(item.contains("type"))o.kind=field(item,"type",12);
            if(item.contains("when")){
                o.when=field(item,"when",97);
                auto split=o.when.find('=');
                auto dep=std::ranges::find(p.options,o.when.substr(0,split),&Option::key);
                require(split!=o.when.npos&&dep!=p.options.end()&&
                    std::ranges::find(dep->choices,o.when.substr(split+1))!=dep->choices.end());
            }
            if(item.contains("fullOnly")){
                auto full=field(item,"fullOnly",64);
                require(o.kind=="choice"&&o.choices.size()>2&&o.choices.back()==full);
                if(!YADA_FULL)o.choices.pop_back();
            }
            if(item.contains("default")){
                o.initial=field(item,"default",64);
                require(std::ranges::find(o.choices,o.initial)!=o.choices.end());
            }
            if(item.contains("group"))o.group=field(item,"group",48);
            if(item.contains("hint"))o.hint=field(item,"hint",160);
            require((o.kind=="font"&&p.id=="native-fonts"&&p.allows("native"))||o.kind=="text"||o.kind=="choice"||o.kind=="range"||o.kind=="color"||o.kind=="toggle");
            if(o.kind=="toggle")require(o.choices.size()==2);
            if(o.kind=="color")for(auto& v:o.choices)rgb(v);
        }
        require((o.kind=="text"||o.kind=="font")?o.choices.size()==1:o.choices.size()>=2);
        for(auto& v:o.choices)require(!v.empty()&&v.size()<=64&&v.find('\0')==v.npos);
        p.options.push_back(std::move(o));
    }
    p.effects=j.at("effects").get<Values>();
    for(auto& [k,v]:p.effects){
        if(k=="dock")require(p.allows("player.layout")&&v=="bottom");
        else if(k=="order")require(p.allows("player.layout")&&v=="artist");
        else{
            require(k=="accent"&&p.allows("theme"));
            if(v.starts_with('$')){
                auto o=std::ranges::find(p.options,v.substr(1),&Option::key);
                require(o!=p.options.end()&&o->kind!="text");
                for(auto& value:o->choices)rgb(value);
            }else rgb(v);
        }
    }
    return p;
}
Package parse(const Json& j,bool local=false){
    auto p=parseFields(j,local);
    if(p.api==3)unpack(p,j);
    else if(p.api==2){
        p.source=j.at("source").get<std::string>();
        require(!p.source.empty()&&p.source.size()<=32768&&p.source.find('\0')==p.source.npos);
    }else require(!p.effects.empty()&&!j.contains("source"));
    p.manifest=j.dump();
    if(p.id.starts_with("native-")&&j.contains("signature")){
        require(local&&p.allows("native")&&p.api==2&&p.manifest.size()<=262144);
        authenticate(p);
        if(p.id=="native-fonts"){
            constexpr std::string_view roles[]{"interface","headings","songs","lyrics"};
            require(p.options.size()==std::size(roles));
            for(size_t i=0;i<std::size(roles);++i)
                require(p.options[i].kind=="font"&&p.options[i].key==roles[i]);
        }
        auto project=std::make_shared<Bundle>();
        project->files=j.at("project").get<Values>();
        require(!project->files.empty()&&project->files.size()<=64&&project->files.contains(p.source));
        if(j.contains("images")){
            require(j.at("images").is_object()&&j.at("images").size()<=8);
            for(auto& [name,data]:j.at("images").items()){
                require(name.ends_with(".png")&&validId(name.substr(0,name.size()-4)));
                project->images.emplace(name,png(data.get<std::string>()));
            }
        }
        p.bundle=std::move(project);
        return p;
    }
    require(p.manifest.size()<=(p.api==3?262144:49152));
    require(!p.allows("native")&&!p.id.starts_with("native-")&&!j.contains("signature"));
    return p;
}
constexpr const char* listingKeys[]={"id","name","author","version","description","changes",
    "category","edition","license","api","permissions","review"};
Json listing(const Json& item){
    Json fields;
    for(auto key:listingKeys)fields[key]=item.at(key);
    if(item.contains("services"))fields["services"]=item.at("services");
    return fields;
}
bool hashName(std::string_view s){
    return s.size()==64&&s.find_first_not_of("0123456789abcdef")==s.npos;
}
Package offer(const Json& item){
    auto fields=listing(item);
    require(item.size()==fields.size()+3);
    fields["settings"]=Json::array();fields["effects"]=Json::object();
    auto p=parseFields(fields,false);
    require(p.id.starts_with("native-")==p.allows("native")&&!p.id.starts_with("dev-"));
    require(!p.allows("native")||p.api==2);
    p.object=field(item,"object",64);require(hashName(p.object));
    require(item.at("bytes").is_number_unsigned()&&item.at("bytes")>0&&item.at("bytes")<=(1025ull<<20));
    require(item.at("count").is_number_unsigned()&&item.at("count")>0&&item.at("count")<=128);
    p.bytes=item.at("bytes").get<uint64_t>();
    p.fileCount=item.at("count").get<unsigned>();
    p.manifest=item.dump();
    return p;
}
}
// Called only by the explicit Studio build command. Never used by Store restore,
// catalog parsing, package downloads or startup module discovery.
Package studioPackage(std::string_view manifest,bool cpp){
    auto j=decode(manifest);
    auto p=parseFields(j,true);
    require(p.id.starts_with("dev-")&&p.review==-1&&p.compatible()&&!j.contains("signature"));
    if(cpp){
        require(p.api==2&&p.allows("native"));
        p.source="plugin.cpp";
    }else{
        require(p.api==3&&!p.allows("native")&&manifest.size()<=262144);
        unpack(p,j);
    }
    p.manifest=j.dump();
    return p;
}
bool Package::allows(std::string_view permission)const{return std::ranges::find(permissions,permission)!=permissions.end();}
bool Package::compatible()const{
    if(api>apiLevel()||(edition!="both"&&edition!=(YADA_FULL?"full":"lite")))return false;
    for(auto& name:services)
        if(name!="catalog-v1"&&name!="mix-v1"&&name!="fonts-v1"&&name!="data-v1"&&name!="surface-v1")return false;
    return true;
}
bool Entry::update()const{return installed&&offered&&(legacy||version(offered.version)>version(installed.version));}
bool Entry::active()const{return enabled&&!blocked&&!legacy&&installed&&installed.object.empty()&&installed.compatible()&&error.empty();}
std::string Entry::option(const Option& o)const{
    auto it=options.find(o.key);
    return it!=options.end()&&(o.kind=="text"||o.kind=="font"||std::ranges::find(o.choices,it->second)!=o.choices.end())?it->second:(o.initial.empty()?o.choices.front():o.initial);
}
Entry* Store::find(std::string_view id){
    for(auto& e:entries)if(e.display().id==id)return &e;
    return nullptr;
}
// Production refresh accepts only a signed metadata directory. All sources,
// assets, scripts and DLLs remain on the Store until an explicit installation.
void Store::mergeIndex(std::string_view raw){
    require(!raw.empty()&&raw.size()<=catalogLimit);
    auto data=decode(raw);
    require(data.is_object()&&data.size()==5&&data.at("schema")==2);
    auto identity=verifyDocument(raw);
    require(data.at("revision").is_number_unsigned()&&data.at("revision")>0&&data.at("revision")<=UINT32_MAX);
    auto seq=data.at("revision").get<unsigned>();
    if(seq==revision&&!indexIdentity.empty()){require(indexIdentity==identity);return;}
    require(seq>revision||indexIdentity.empty());
    const auto& list=data.at("plugins");
    require(list.is_array()&&list.size()<=256);
    auto denied=data.at("blocked").get<std::set<std::string>>();
    require(denied.size()<=512);
    for(auto& id:denied)require(validId(id));
    std::vector<Entry> next;
    std::set<std::string> ids;
    for(auto& item:list){
        auto p=offer(item);
        require(ids.insert(p.id).second);
        Entry e;
        if(auto old=find(p.id)){
            require(!old->development);
            for(auto existing:{&old->offered,&old->installed})if(*existing){
                require(existing->author==p.author);
                if(existing==&old->installed&&old->legacy)continue;
                require(version(p.version)>=version(existing->version));
                if(p.version==existing->version){
                    auto sha=existing->object.empty()?sha256(existing->manifest):existing->object;
                    require(sha==p.object);
                }
            }
            e=*old;
        }
        e.offered=std::move(p);next.push_back(std::move(e));
    }
    for(auto& old:entries)if(old.installed&&!ids.contains(old.installed.id)){
        next.push_back(old);next.back().offered={};
    }
    for(auto& e:next){
        e.blocked=denied.contains(e.display().id);
        if(e.blocked){e.enabled=false;e.module.reset();}
    }
    entries=std::move(next);revision=seq;blocked=std::move(denied);indexIdentity=std::move(identity);
    confirm=Cancel;
    if(!find(selected))selected.clear();
}
void Store::resolve(Entry& e,std::stop_token stop)const{
    require(e.installing&&!safe&&!e.blocked&&e.installed&&e.installed.compatible());
    if(e.installed.object.empty())return; // explicit legacy offline kit
    auto raw=object(e.installed.object,262144,stop);
    auto item=decode(raw);
    require(item.dump()==raw&&listing(item)==listing(decode(e.installed.manifest)));
    auto p=parse(item,true);
    require(p.compatible()&&p.review>=0&&(!p.allows("native")||!p.digest.empty()));
    e.installed=std::move(p);
    std::erase_if(e.options,[&](auto& v){return std::ranges::find(e.installed.options,v.first,&Option::key)==e.installed.options.end();});
}
// Schema 1 is only for explicitly supplied legacy Lua kits and Studio tests.
void Store::merge(std::string_view catalog){
    require(catalog.size()<=catalogLimit);
    auto data=decode(catalog);
    const auto& list=data.at("plugins");
    require(data.at("schema")==1&&list.is_array()&&list.size()<=256);
    require(data.at("revision").is_number_unsigned()&&data.at("revision")<=UINT32_MAX);
    auto seq=data.at("revision").get<unsigned>();
    require(seq>revision);
    auto denied=data.at("blocked").get<std::set<std::string>>();
    for(auto& id:denied)require(validId(id));
    std::vector<Entry> next;
    std::set<std::string> ids;
    for(auto& item:list){
        auto p=parse(item);require(!p.allows("native")&&ids.insert(p.id).second);
        Entry e;
        if(auto old=find(p.id)){
            if(old->installed)require(p.author==old->installed.author);
            if(old->offered){
                require(old->offered.author==p.author&&version(p.version)>=version(old->offered.version));
                if(p.version==old->offered.version)require(p.manifest==old->offered.manifest);
            }
            e=*old;
        }
        e.offered=std::move(p);next.push_back(std::move(e));
    }
    for(auto& old:entries)if(!old.offered.digest.empty()&&ids.insert(old.offered.id).second)
        next.push_back(old);
    for(auto& old:entries)if(old.installed&&!ids.contains(old.installed.id)){
        next.push_back(old);next.back().offered={};
    }
    for(auto& e:next){
        e.blocked=denied.contains(e.display().id);
        if(e.blocked)e.enabled=false;
    }
    entries=std::move(next);revision=seq;blocked=std::move(denied);confirm=Cancel;
    if(!find(selected))selected.clear();
}
std::string Store::snapshot()const{
    auto items=Json::array();
    for(auto& e:entries)if(e.installed&&!e.development){
        require(e.installed.object.empty()||e.legacy);
        Json item={{"package",decode(e.installed.manifest)},{"enabled",e.enabled},{"options",e.options},{"data",e.data}};
        if(e.prior)item["prior"]=decode(e.prior.manifest);
        items.push_back(std::move(item));
    }
    Json state={{"schema",1},{"installed",items}};
    for(auto& e:entries)if(e.development&&e.installed&&!e.localBuild.empty())
        state["studio"].push_back({{"id",e.installed.id},{"build",e.localBuild},{"enabled",e.enabled},{"options",e.options},{"data",e.data}});
    return state.dump();
}
void Store::restore(std::string_view serialized){
    auto state=decode(serialized);
    auto& list=state.at("installed");
    require(state.at("schema")==1&&list.is_array()&&list.size()<=32);
    std::set<std::string> ids;
    for(auto& item:list){
        auto& record=item.at("package");
        auto id=field(record,"id",48);
        require(ids.insert(id).second);
        if(blocked.contains(id)&&record.value("review",-1)==0&&!find(id))continue;
        bool legacy=id.starts_with("native-")&&!record.contains("signature");
        Package p;
        if(legacy){
            // Preserve settings for the user's explicit reinstall or removal,
            // never turn an old built-in registration into runnable native code.
            auto row=find(id);
            if(!row||!row->offered||!row->offered.allows("native"))continue;
            p=row->offered;p.object.clear();
            p.manifest=Json{{"id",id},{"legacy",true}}.dump();
        }else{
            try{p=parse(record,true);}
            catch(...){if(id.starts_with("native-"))continue;throw;}
        }
        auto e=find(p.id);
        if(!e){entries.emplace_back();e=&entries.back();}
        if(e->offered)require(e->offered.author==p.author);
        e->blocked=blocked.contains(p.id);
        e->legacy=legacy;
        e->installed=std::move(p);
        if(!legacy&&e->offered&&version(e->offered.version)<version(e->installed.version))e->offered={};
        e->options=item.at("options").get<Values>();
        e->data=item.value("data",std::string{});
        require(e->data.size()<=(id=="native-smart-mix"?65536u:2048u)&&e->options.size()<=48);
        for(auto& [k,v]:e->options)require(validId(k)&&v.size()<=512&&v.find_first_of("\r\n")==v.npos);
        e->enabled=!legacy&&!e->blocked&&item.at("enabled").get<bool>();
        if(legacy)e->error="Download the standalone plugin to use your previous settings.";
        if(!legacy&&item.contains("prior")){
            e->prior=parse(item.at("prior"),true);
            require(e->prior.id==e->installed.id&&e->prior.author==e->installed.author);
        }
    }
}
bool Store::mutate(Operation op,size_t index,int choice){
    if(op==AllOff){for(auto& e:entries)e.enabled=false;return true;}
    if(index>=entries.size())return false;
    auto& e=entries[index];
    if(op==Remove&&e.installed){
        removals.push_back({e.installed.id,e.installed.digest,e.prior.digest,e.localBuild});
        e.legacy=e.installing=false;e.localBuild.clear();e.commands={};e.title.clear();e.note.clear();e.button.clear();e.accent.reset();
        draft.clear();
        e.module.reset();e.installed={};e.prior={};e.options.clear();e.enabled=false;e.error.clear();e.data.clear();
        if(!e.offered)entries.erase(entries.begin()+index);
        selected.clear();return true;
    }
    if(e.blocked||safe)return false;
    if(op==Install&&e.offered&&e.offered.compatible()&&(!e.installed||e.update())){
        if(!e.installed&&std::ranges::count_if(entries,[](auto& row){return bool(row.installed);})>=32)return false;
        if(!e.installed||e.legacy)e.enabled=true;
        e.prior=e.legacy?Package{}:std::move(e.installed);
        e.legacy=false;e.installing=true;e.installed=e.offered;
        if(e.installed.object.empty())std::erase_if(e.options,[&](auto& v){return std::ranges::find(e.installed.options,v.first,&Option::key)==e.installed.options.end();});
    }else if(op==Rollback&&e.prior&&e.prior.compatible()){
        e.installed=std::exchange(e.prior,{});e.options.clear();
    }else if(op==Toggle&&!e.legacy&&e.installed&&e.installed.compatible())e.enabled=!e.enabled;
    else if(op==ResetOptions&&e.installed)e.options.clear();
    else if(op==SaveField&&e.installed&&choice>=0&&size_t(choice)<e.installed.options.size()){
        auto& o=e.installed.options[choice];
        if((o.kind!="text"&&o.kind!="font")||draft.size()>512)return false;
        auto value=utf8(draft);
        if(value.size()>512||value.find_first_of("\r\n")!=value.npos)return false;
        if(o.kind=="font"&&value.empty())e.options.erase(o.key);
        else e.options[o.key]=std::move(value);
        draft.clear();
    }
    else if(op==Choose&&e.installed&&choice>=0&&size_t(choice/64)<e.installed.options.size()){
        auto& o=e.installed.options[choice/64];
        if(size_t(choice%64)>=o.choices.size())return false;
        e.options[o.key]=o.choices[choice%64];
    }else if(op==Configure&&e.installed&&choice>=0&&size_t(choice)<e.installed.options.size()){
        auto& o=e.installed.options[choice];
        auto i=std::ranges::find(o.choices,e.option(o))-o.choices.begin();
        e.options[o.key]=o.choices[(i+1)%o.choices.size()];
    }else return false;
    if(!e.enabled||op==Install||op==Rollback)e.module.reset();
    e.error.clear();return true;
}
void Store::style(Theme& t)const{
    if(safe)return;
    for(auto& e:entries)if(e.active()){
        if(e.accent){
            t.accent=Color::rgb(*e.accent);
            t.onAccent=Color::rgb(t.accent.g*.72f+t.accent.r*.21f+t.accent.b*.07f>.55f?0:0xffffff);
            t.tint=mix(t.surface,t.accent,.22f);t.onTint=t.ink;
        }
        for(auto& [k,v]:e.installed.effects)if(k=="accent"){
            auto value=v;
            if(v.starts_with('$'))for(auto& o:e.installed.options)if(o.key==v.substr(1))value=e.option(o);
            t.accent=Color::rgb(rgb(value));
            t.onAccent=Color::rgb(t.accent.g*.72f+t.accent.r*.21f+t.accent.b*.07f>.55f?0:0xffffff);
            t.tint=mix(t.surface,t.accent,.22f);t.onTint=t.ink;
        }
    }
}
bool Store::hasOverlay()const{
    return !safe&&std::ranges::any_of(entries,[](auto& e){return e.active()&&e.installed.allows("overlay");});
}
bool Store::dockBottom()const{
    return !safe&&std::ranges::any_of(entries,[](auto& e){return e.active()&&e.installed.effects.contains("dock");});
}
bool Store::artistFirst()const{
    return !safe&&std::ranges::any_of(entries,[](auto& e){return e.active()&&e.installed.effects.contains("order");});
}
std::string read(const fs::path& path,size_t limit){
    std::ifstream in(path,std::ios::binary|std::ios::ate);
    if(!in){if(!fs::exists(path))return {};throw std::runtime_error("Plugin file unavailable");}
    const auto n=in.tellg();require(n>0&&size_t(n)<=limit);
    std::string result(size_t(n),'\0');
    in.seekg(0);require(bool(in.read(result.data(),n)));return result;
}
void save(const fs::path& path,const std::string& data){
    auto tmp=path;tmp+=L".tmp";
    std::ofstream out(tmp,std::ios::binary|std::ios::trunc);
    out.write(data.data(),data.size());out.close();
    if(!out||!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        std::error_code ec;
        if(fs::is_regular_file(fs::symlink_status(tmp,ec)))fs::remove(tmp,ec);
        throw std::runtime_error("Could not save plugins");
    }
}
void Store::refresh(const fs::path& root,std::stop_token stop){
    if(!market.empty()){refreshMarket();return;}
    auto raw=fetch("index.json",catalogLimit,stop);
    mergeIndex(raw);
    save(root/L"plugin-index.json",raw);
    status=L"GitHub catalog updated · review updates before downloading";
}
void Store::refreshMarket(){
    if(fs::exists(market/L"index.json")){
        mergeIndex(fetch("index.json",catalogLimit,{}));
        status=L"Local Store · signed offline catalog";
        return;
    }
    const auto lua=read(market/L"lua.json",catalogLimit);
    if(!lua.empty()&&decode(lua).at("revision").get<unsigned>()>revision)merge(lua);
    const auto raw=read(market/L"catalog.json",8*catalogLimit);
    if(raw.empty()&&!lua.empty()){status=L"Local Lua catalog";return;}
    if(raw.empty())throw std::runtime_error("Local store unavailable");
    mergeMarket(raw);
    status=L"Local Store · signed C++ packages";
}
void Store::mergeMarket(std::string_view raw){
    require(!raw.empty()&&raw.size()<=8*catalogLimit);
    auto feed=decode(raw);
    const auto& packages=feed.at("packages");
    require(feed.at("schema")==1&&packages.is_array()&&packages.size()<=128);
    auto next=entries;
    std::set<std::string> seen;
    for(auto& item:packages){
        auto p=parse(item,true);
        require(!p.digest.empty()&&seen.insert(p.id).second);
        auto row=std::ranges::find_if(next,[&](auto& e){return e.display().id==p.id;});
        if(row==next.end())row=next.insert(row,Entry{});
        for(auto existing:{&row->offered,&row->installed})if(*existing){
            require(!existing->digest.empty()&&existing->author==p.author);
            if(version(p.version)<version(existing->version))throw std::runtime_error("Outdated package");
            if(p.version==existing->version)require(p.digest==existing->digest);
        }
        row->blocked=blocked.contains(p.id);
        row->offered=std::move(p);
    }
    for(auto& e:next)if(!e.offered.digest.empty()&&!seen.contains(e.offered.id))e.offered={};
    std::erase_if(next,[](auto& e){return !e.installed&&!e.offered;});
    entries=std::move(next);
    if(!find(selected))selected.clear();
    confirm=Cancel;
}
void Store::load(const fs::path& root,bool safeMode){
    safe=safeMode;
    if(market.empty())market=exeDir()/L"PluginStore";
    try{
        const bool local=fs::exists(market/L"index.json")||fs::exists(market/L"catalog.json")||fs::exists(market/L"lua.json");
        if(!local)market.clear();
        status=L"Plugin Store · refresh to check GitHub";
        if(local){
            try{refreshMarket();}catch(...){status=L"Invalid local Store · check the offline kit";}
        }else{
            if(!bundled().empty())mergeIndex(bundled());
            try{
                auto cache=read(root/L"plugin-index.json",catalogLimit);
                if(!cache.empty()&&decode(cache).at("revision").get<unsigned>()>=revision)mergeIndex(cache);
            }catch(...){status=L"Saved catalog rejected · refresh to check GitHub";}
        }
        // Older builds cached complete projects and images outside the install record.
        for(auto name:{L"plugin-catalog.json",L"plugin-market.json",L"plugin-catalog.json.tmp",L"plugin-market.json.tmp"}){
            std::error_code ec;
            if(fs::is_regular_file(fs::symlink_status(root/name,ec)))fs::remove(root/name,ec);
        }
        auto saved=read(root/L"plugins.json",10*catalogLimit);
        if(!saved.empty())restore(saved);
        if(!saved.empty()){
            auto state=decode(saved);
            if(state.contains("studio")&&state["studio"].is_array()&&state["studio"].size()<=32)
                for(auto& item:state["studio"])try{
                    auto id=field(item,"id",48);
                    if(find(id)||blocked.contains(id)||std::ranges::count_if(entries,[](auto& e){return bool(e.installed);})>=32)continue;
                    auto project=studio::restore(root,id,field(item,"build",64),false);
                    project.enabled=item.at("enabled").get<bool>();
                    project.options=item.at("options").get<Values>();
                    project.data=item.value("data",std::string{});
                    require(project.data.size()<=2048&&project.options.size()<=48);
                    for(auto& [key,val]:project.options)require(validId(key)&&val.size()<=512&&val.find_first_of("\r\n")==val.npos);
                    entries.push_back(std::move(project));
                }catch(...){status=L"Local build unavailable. Rebuild in Plugin Studio.";}
        }
        if(safe)status=L"Safe mode · plugins are disabled";
        else {prepareModules(root,false);collectPackages(root,*this);}
    }catch(...){
        safe=true;status=L"Invalid plugin data · safe mode";
    }
    ready=true;
}
}
