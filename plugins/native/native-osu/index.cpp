// SPDX-License-Identifier: GPL-3.0-only
// Local, read-only worker. No player process state or managed runtime.
#include <realm/group.hpp>
#include <realm/table.hpp>
#include <realm/list.hpp>
#include <realm/obj.hpp>
#include <nlohmann/json.hpp>
#include <windows.h>
#include <shlobj.h>
#include <fcntl.h>
#include <io.h>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <cmath>

namespace {
namespace fs=std::filesystem;
using namespace std;
using Json=nlohmann::json;
using realm::Obj;

string utf(const fs::path& path){
    auto bytes=path.u8string();
    return {reinterpret_cast<const char*>(bytes.data()),bytes.size()};
}
string trim(string s){
    auto i=s.find_first_not_of(" \t\r\n\"");
    return i==string::npos?"":s.substr(i,s.find_last_not_of(" \t\r\n\"")-i+1);
}
wstring key(fs::path p){
    auto s=p.lexically_normal().wstring();
    for(auto& c:s)c=c=='/'?L'\\':towlower(c);
    return s;
}
bool local(const fs::path& p){
    auto s=p.native();
    return s.size()>=3&&iswalpha(s[0])&&s[1]==':'&&p.is_absolute()&&s.find(L':',2)==wstring::npos;
}
bool regular(const fs::path& path){
    if(!local(path))return false;
    auto attr=GetFileAttributesW(path.c_str());
    return attr!=INVALID_FILE_ATTRIBUTES&&!(attr&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY));
}
string setting(const fs::path& file,string field,bool first=false){
    if(!regular(file))return {};
    ifstream input(file,ios::binary);
    string s,head;
    for(int i=0;i<4096&&getline(input,s);i++){
        if(!i){if(s.starts_with("\xef\xbb\xbf"))s.erase(0,3);head=trim(s);}
        auto at=s.find('=');
        if(at!=string::npos&&!_stricmp(trim(s.substr(0,at)).c_str(),field.c_str()))return trim(s.substr(at+1));
    }
    return first?head:"";
}
string text(const Obj& row,const char* field){
    if(!row)return {};
    auto column=row.get_table()->get_column_key(field);
    if(!column)return {};
    auto value=row.get_any(column);
    if(!value.is_type(realm::type_String))return {};
    return string(value.get_string());
}
double number(const Obj& row,const char* field){
    auto column=row.get_table()->get_column_key(field);
    if(!column)return 0;
    auto value=row.get_any(column);
    if(value.is_type(realm::type_Double))return value.get_double();
    if(value.is_type(realm::type_Float))return value.get_float();
    if(value.is_type(realm::type_Int))return double(value.get_int());
    if(value.is_type(realm::type_Bool))return value.get_bool();
    return 0;
}
Obj linked(const Obj& row,const char* field){
    auto col=row.get_table()->get_column_key(field);
    if(!col||row.is_null(col))return {};
    return row.get_linked_object(col);
}
struct Index {
    map<wstring,Json> songs;
    set<wstring> charts,roots,folders;
    int failures{};
    template<class F> void attempt(F work){
        try{work();}catch(const exception&){++failures;}
    }
    void add(fs::path audio,string name,string artist,string title,fs::path chart,fs::path bg,
             string diff,string mode,double stars,double duration,string mapper,string grade={},vector<string> collections={}){
        if(!regular(audio)||!regular(chart)||!charts.insert(key(chart)).second)return;
        auto& song=songs[key(audio)];
        if(song.is_null())song={{"audio",utf(audio)},{"name",name},{"artist",artist},{"title",title},{"maps",Json::array()}};
        song["maps"].push_back({{"path",utf(chart)},{"background",regular(bg)?utf(bg):""},
            {"difficulty",diff},{"mode",mode},{"stars",isfinite(stars)?stars:0.},{"length",isfinite(duration)?duration:0.},
            {"mapper",mapper},{"grade",grade},{"collections",collections}});
    }
    void stable(const fs::path& file){
        ifstream input(file,ios::binary);
        string line,section,background;
        map<string,string> fields;
        while(input.tellg()<4*1024*1024&&getline(input,line)){
            line=trim(line);
            if(line.starts_with("[")){section=line;if(section=="[HitObjects]")break;continue;}
            if(section=="[Events]"&&(line.starts_with("0,0,")||line.starts_with("Background,"))){
                auto a=line.find('"'),b=line.find('"',a+1);
                if(a!=string::npos&&b!=string::npos)background=line.substr(a+1,b-a-1);
            }
            if(section=="[General]"||section=="[Metadata]"){
                auto pos=line.find(':');
                if(pos!=string::npos)fields[trim(line.substr(0,pos))]=trim(line.substr(pos+1));
            }
        }
        auto resolve=[&](const string& name)->fs::path{
            if(name.empty()||name.find_first_of(":\0",0,2)!=string::npos)return {};
            auto child=fs::u8path(name).lexically_normal();
            if(child.has_root_path())return {};
            auto path=file.parent_path();
            for(auto& part:child){
                if(part=="..")return {};
                path/=part;
                if(GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)return {};
            }
            return path;
        };
        auto mode=fields["Mode"],audio=fields["AudioFilename"];
        add(resolve(audio),audio,fields["Artist"],fields["Title"],file,resolve(background),fields["Version"],
            mode=="1"?"taiko":mode=="2"?"fruits":mode=="3"?"mania":"osu",0,0,fields["Creator"]);
    }
    void lazer(const fs::path& root){
        auto file=root/"client.realm";
        if(!regular(file))return;
        // Group borrows a private snapshot, never creating locks next to osu!
        ifstream input(file,ios::binary|ios::ate);
        auto length=streamoff(input.tellg());
        if(length<=0||length>2ll*1024*1024*1024)throw runtime_error("Invalid Realm size");
        vector<char> bytes(static_cast<size_t>(length));
        input.seekg(0);
        if(!input.read(bytes.data(),length))throw runtime_error("Short Realm read");
        realm::Group db(realm::BinaryData(bytes.data(),bytes.size()),false);
        auto blob=[&](string hash)->fs::path{
            if(hash.size()!=64||hash.find_first_not_of("0123456789abcdefABCDEF")!=string::npos)return {};
            return root/"files"/hash.substr(0,1)/hash.substr(0,2)/hash;
        };
        struct Best {double points;realm::Timestamp date;string rank;};
        map<pair<string,string>,Best> scores;
        map<wstring,vector<string>> groups;
        if(auto table=db.get_table("class_Score"))attempt([&]{
            for(auto row:*table){
                if(number(row,"DeletePending"))continue;
                auto rule=linked(row,"Ruleset");
                if(!rule)continue;
                static const char* ranks[]={"D","C","B","A","S","SH","SS","SSH"};
                int rank=int(number(row,"Rank"));
                if(rank<0||rank>=int(size(ranks)))continue;
                auto id=make_pair(text(row,"BeatmapHash"),text(rule,"ShortName"));
                auto date=row.get<realm::Timestamp>("Date");
                auto points=number(row,"TotalScore");
                auto it=scores.find(id);
                if(it==scores.end()||points>it->second.points||(points==it->second.points&&date<it->second.date))
                    scores[id]={points,date,ranks[rank]};
            }
        });
        if(auto table=db.get_table("class_BeatmapCollection"))attempt([&]{
            for(auto row:*table){
                auto hashes=row.get_list<realm::StringData>("BeatmapMD5Hashes");
                for(size_t i=0;i<hashes.size();++i)groups[key(string(hashes.get(i)))].push_back(text(row,"Name"));
            }
        });
        auto sets=db.get_table("class_BeatmapSet");
        if(!sets)throw runtime_error("Unsupported osu!lazer schema");
        for(auto set:*sets)attempt([&]{
            if(number(set,"DeletePending"))return;
            map<wstring,fs::path> files;
            auto links=set.get_linklist("Files");
            for(size_t i=0;i<links.size();++i){
                auto link=links.get_object(i);
                files[key(fs::u8path(text(link,"Filename")))]=blob(text(linked(link,"File"),"Hash"));
            }
            auto maps=set.get_linklist("Beatmaps");
            for(size_t i=0;i<maps.size();++i)attempt([&]{
                auto chart=maps.get_object(i),meta=linked(chart,"Metadata");
                if(!meta)return;
                auto audio=text(meta,"AudioFile"),hash=text(chart,"Hash");
                auto mode=text(linked(chart,"Ruleset"),"ShortName");
                add(files[key(fs::u8path(audio))],audio,text(meta,"Artist"),text(meta,"Title"),blob(hash),
                    files[key(fs::u8path(text(meta,"BackgroundFile")))],text(chart,"DifficultyName"),mode,
                    number(chart,"StarRating"),number(chart,"Length"),text(linked(meta,"Author"),"Username"),
                    scores[{hash,mode}].rank,groups[key(text(chart,"MD5Hash"))]);
            });
        });
    }
    void includeRoot(fs::path root){
        error_code ec;
        if(!local(root)||!fs::is_directory(root,ec))return;
        roots.insert(key(root));
        auto custom=setting(root/"storage.ini","FullPath",true);
        if(!custom.empty()){
            auto path=root/fs::u8path(custom);
            if(local(path)&&fs::is_directory(path,ec))roots.insert(key(path));
        }
    }
    void detect(){
        for(auto folder:{&FOLDERID_RoamingAppData,&FOLDERID_LocalAppData,&FOLDERID_ProgramFiles,
                         &FOLDERID_ProgramFilesX86,&FOLDERID_Documents}){
            PWSTR path=nullptr;
            if(SUCCEEDED(SHGetKnownFolderPath(*folder,0,nullptr,&path))){
                fs::path base=path;CoTaskMemFree(path);includeRoot(base/"osu");includeRoot(base/"osu!");
            }
        }
        auto drives=GetLogicalDrives();
        for(int i=0;i<26;++i)if(drives&(1u<<i)){
            wstring d=L"A:\\";d[0]+=wchar_t(i);
            if(GetDriveTypeW(d.c_str())==DRIVE_FIXED){
                includeRoot(d+L"osu!");includeRoot(d+L"osu");includeRoot(d+L"Games\\osu!");
            }
        }
        auto read=[](const wstring& sub){
            wchar_t buffer[4096]{};DWORD n=sizeof(buffer);
            return RegGetValueW(HKEY_CLASSES_ROOT,sub.c_str(),nullptr,RRF_RT_REG_SZ,nullptr,buffer,&n)==ERROR_SUCCESS?
                wstring(buffer):wstring{};
        };
        auto command=[&](wstring s){
            auto start=s.starts_with(L'"')?1u:0u;
            auto end=key(s).find(L".exe");
            if(end!=wstring::npos)includeRoot(fs::path(s.substr(start,end+4-start)).parent_path());
        };
        for(auto ext:{L".osu",L".osz"}){
            auto type=read(ext);if(!type.empty())command(read(type+L"\\shell\\open\\command"));
        }
        for(auto sub:{L"osu\\shell\\open\\command",L"osu!\\shell\\open\\command",L"osu!\\DefaultIcon",
                      L"osu! beatmap\\shell\\open\\command"})command(read(sub));
    }
    void scan(){
        constexpr auto opts=fs::directory_options::skip_permission_denied;
        for(auto& path:roots){
            fs::path root(path);
            attempt([&]{lazer(root);});
            folders.insert(key(root/"Songs"));
            attempt([&]{
                for(auto& item:fs::directory_iterator(root,opts)){
                    auto name=key(item.path().filename());
                    if(!name.starts_with(L"osu!.")||!name.ends_with(L".cfg"))continue;
                    auto dir=setting(item.path(),"BeatmapDirectory");
                    if(!dir.empty())folders.insert(key(root/fs::u8path(dir)));
                }
            });
        }
        for(auto& path:folders)attempt([&]{
            if(!local(path)||!fs::is_directory(path)||GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)return;
            for(fs::recursive_directory_iterator it(path,opts),end;it!=end;++it){
                const auto& file=it->path();
                if(GetFileAttributesW(file.c_str())&FILE_ATTRIBUTE_REPARSE_POINT){it.disable_recursion_pending();continue;}
                if(key(file.extension())==L".osu"&&regular(file))attempt([&]{stable(file);});
            }
        });
    }
};
}
int wmain(int argc,wchar_t** argv)try{
    Index index;
    if(argc==2)index.includeRoot(fs::absolute(argv[1]));
    else if(argc==1)index.detect();
    else return 2;
    index.scan();
    Json result={{"failures",index.failures},{"songs",Json::array()}};
    for(auto& [path,song]:index.songs)result["songs"].push_back(std::move(song));
    auto bytes=result.dump(-1,' ',false,Json::error_handler_t::replace);
    _setmode(_fileno(stdout),_O_BINARY);
    return fwrite(bytes.data(),1,bytes.size(),stdout)==bytes.size()?0:3;
}catch(...){return 1;}
