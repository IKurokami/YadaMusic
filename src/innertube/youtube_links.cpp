#include "innertube/youtube.h"
#include "library.h"
#include "http.h"
#include <shlwapi.h>
#include <xmllite.h>
#include <cwctype>
namespace pm::yt {
namespace {
bool identifier(View value,size_t lo,size_t hi){
    return value.size()>=lo&&value.size()<=hi&&std::ranges::all_of(value,[](wchar_t c){
        return (c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'-'||c==L'_';
    });
}
View parameter(View query,View name){
    while(!query.empty()){
        auto amp=query.find(L'&');auto field=query.substr(0,amp);
        if(field.starts_with(name)&&field.size()>name.size()&&field[name.size()]==L'=')return field.substr(name.size()+1);
        if(amp==View::npos)break;
        query.remove_prefix(amp+1);
    }
    return {};
}
}
bool Entry::valid()const{
    switch(kind){
    case Kind::Song:case Kind::Video:return identifier(id,11,11);
    case Kind::Channel:return (id.starts_with(L"UC")&&identifier(id,24,24))||
        (id.starts_with(L"MPLA")&&identifier(id,8,128));
    case Kind::Playlist:return (id==L"LM"||identifier(id,4,128));
    case Kind::Album:return id.starts_with(L"MPRE")&&identifier(id,8,128);
    case Kind::Category:return identifier(id,3,192)&&params.size()<=4096;
    case Kind::Radio:return identifier(id,4,128);
    case Kind::Import:return !id.empty()&&id.size()<161;
    }
    return false;
}
Str Entry::link(bool radio)const{
    if(!valid()||kind==Kind::Import)return {};
    if(kind==Kind::Playlist||kind==Kind::Radio)return L"https://music.youtube.com/playlist?list="+id;
    if(kind==Kind::Album||kind==Kind::Category)return L"https://music.youtube.com/browse/"+id;
    if(kind==Kind::Channel)return L"https://music.youtube.com/channel/"+id;
    return L"https://music.youtube.com/watch?v="+id+(radio?L"&list=RDAMVM"+id:Str());
}
Str searchUrl(View query){return L"https://music.youtube.com/search?q="+urlEncode(query.substr(0,256));}
bool artworkUrl(View url){
    if(!url.starts_with(L"https://")||url.size()>2048||url.find_first_of(L" \t#\\")!=View::npos)return false;
    auto slash=url.find(L'/',8);
    if(slash==View::npos||url.substr(8,slash-8).find_first_of(L":@")!=View::npos)return false;
    auto host=Http::host(url);
    return host==L"i.ytimg.com"||host==L"i1.ytimg.com"||host==L"i2.ytimg.com"||host==L"i3.ytimg.com"||
        host==L"i4.ytimg.com"||host==L"yt3.ggpht.com"||host==L"yt3.googleusercontent.com"||host==L"lh3.googleusercontent.com"||
        host==L"i.scdn.co"||host==L"mosaic.scdn.co"||host.ends_with(L".scdn.co")||host.ends_with(L".spotifycdn.com");
}
std::optional<Entry> parseLink(View url){
    if(url.size()>2048||!url.starts_with(L"https://")||url.find_first_of(L" \t\r\n\\")!=View::npos)return {};
    url.remove_prefix(8);
    auto slash=url.find(L'/');if(slash==View::npos)return {};
    auto host=lower(Str(url.substr(0,slash)));
    bool shortLink=host==L"youtu.be";
    if(!shortLink&&host!=L"music.youtube.com"&&host!=L"www.youtube.com"&&host!=L"youtube.com"&&host!=L"m.youtube.com")return {};
    url=url.substr(0,url.find(L'#'));if(url.size()<=slash)return {};
    url.remove_prefix(slash+1);auto sep=url.find(L'?');
    auto path=url.substr(0,sep);
    auto query=sep==View::npos?View{}:url.substr(sep+1);
    Entry e;
    if(shortLink)e.id=path;
    else if(path==L"playlist"||(path==L"watch"&&parameter(query,L"v").empty())){
        e.kind=Kind::Playlist;e.id=parameter(query,L"list");
    }else if(path.starts_with(L"channel/")){
        e.kind=Kind::Channel;e.id=path.substr(8);
    }else if(path.starts_with(L"browse/MPRE")){
        e.kind=Kind::Album;e.id=path.substr(7);
    }else if(path.starts_with(L"shorts/"))e.id=path.substr(7);
    else if(path.starts_with(L"embed/"))e.id=path.substr(6);
    else if(path==L"watch")e.id=parameter(query,L"v");
    if(!e.valid())return {};
    return e;
}
namespace detail {
int duration(View text){
    if(!text.starts_with(L"PT"))return 0;
    int total=0,value=0;
    for(auto c:text.substr(2)){
        if(c>=L'0'&&c<=L'9'){
            if(value>100000)return 0;
            value=value*10+c-L'0';continue;
        }
        int multiplier=c==L'H'?3600:c==L'M'?60:c==L'S'?1:0;
        if(!multiplier||value>604800/multiplier)return 0;
        total+=value*multiplier;if(total>604800)return 0;value=0;
    }
    return value?0:total;
}
Result parseFeed(std::string_view xml){
    if(xml.empty()||xml.size()>2*1024*1024)throw std::runtime_error("Invalid YouTube feed");
    ComPtr<IStream> stream;
    stream.Attach(SHCreateMemStream(reinterpret_cast<const BYTE*>(xml.data()),UINT(xml.size())));
    if(!stream)throw std::bad_alloc();
    ComPtr<IXmlReader> reader;
    check(CreateXmlReader(IID_PPV_ARGS(&reader),nullptr));
    check(reader->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit));
    check(reader->SetProperty(XmlReaderProperty_MaxElementDepth,20));
    check(reader->SetInput(stream.Get()));
    Result result;Entry entry;
    XmlNodeType type{};HRESULT hr{};
    bool rss=false,inside=false;
    Str field;
    while((hr=reader->Read(&type))==S_OK){
        if(type==XmlNodeType_Element||type==XmlNodeType_EndElement){
            const wchar_t* local=nullptr;UINT n=0,depth=0;
            check(reader->GetDepth(&depth));check(reader->GetLocalName(&local,&n));
            View name(local,n);field.clear();
            if(type==XmlNodeType_EndElement){
                if(name==L"entry"&&depth==1){
                    if(inside&&entry.valid()&&!entry.title.empty())result.rows.push_back(std::move(entry));
                    inside=false;
                    if(result.rows.size()==50)break;
                }
                continue;
            }
            if(depth==0)rss=name==L"feed";
            if(!rss)throw std::runtime_error("YouTube did not return a public feed");
            if(name==L"entry"&&depth==1){entry={};inside=true;}
            if(name==L"thumbnail"&&inside){
                if(reader->MoveToAttributeByName(L"url",nullptr)==S_OK){
                    check(reader->GetValue(&local,&n));
                    if(artworkUrl(View(local,n)))entry.image.assign(local,n);
                    reader->MoveToElement();
                }
            }
            if(depth==1&&!inside&&name==L"title")field=name;
            if(inside&&((depth==2&&(name==L"title"||name==L"videoId"||name==L"channelId"))||(depth==3&&name==L"name")))field=name;
        }else if((type==XmlNodeType_Text||type==XmlNodeType_CDATA)&&!field.empty()){
            const wchar_t* value=nullptr;UINT size=0;
            check(reader->GetValue(&value,&size));
            Str& target=!inside?result.title:field==L"title"?entry.title:field==L"name"?entry.artist:
                field==L"channelId"?entry.channel:entry.id;
            if(target.size()+size>2048)throw std::runtime_error("Invalid feed metadata");
            target.append(value,size);
        }
    }
    if(FAILED(hr)||!rss)throw std::runtime_error("This feed cannot be read");
    return result;
}
// Google Takeout playlist CSV. Handles CRLF, UTF-8 BOM, quoted cells,
// doubled quotes and embedded newlines without interpreting spreadsheet formulas.
std::vector<Str> readCsv(std::string_view csv){
    if(csv.size()>8*1024*1024)throw std::runtime_error("Import one playlist up to 8 MB at a time");
    if(csv.starts_with("\xef\xbb\xbf"))csv.remove_prefix(3);
    std::vector<Str> ids;
    std::vector<Str> line;std::string field;
    int column=-1;
    bool quoted=false;
    auto finish=[&]{
        int found=-1;
        for(int i=0;i<int(line.size());i++){
            auto k=lower(trim(line[i]));
            if(k==L"video id"||k==L"videoid"||k==L"video url"||k==L"video link"||k==L"id video"){found=i;break;}
        }
        if(found>=0){column=found;return;}
        if(column<0||column>=int(line.size()))return;
        auto id=trim(line[column]);
        if(auto ref=parseLink(id);ref&&ref->kind==Kind::Video)id=ref->id;
        if(identifier(id,11,11)){
            if(ids.size()>=10000)throw std::runtime_error("Import up to 10,000 tracks per playlist");
            ids.push_back(std::move(id));
        }
    };
    for(size_t i=0;i<=csv.size();i++){
        char c=i<csv.size()?csv[i]:'\n';
        if(c=='"'){
            if(quoted&&i+1<csv.size()&&csv[i+1]=='"'){field+='"';++i;}
            else quoted=!quoted;
        }else if(!quoted&&(c==','||c=='\r'||c=='\n')){
            if(line.size()>128)throw std::runtime_error("Invalid Takeout CSV");
            line.push_back(wide(field));field.clear();
            if(c!=','){finish();line.clear();if(c=='\r'&&i+1<csv.size()&&csv[i+1]=='\n')++i;}
        }else{
            if(field.size()>65536)throw std::runtime_error("CSV cell is too long");
            field+=c;
        }
    }
    if(quoted||ids.empty())throw std::runtime_error("Choose a Takeout playlist CSV with a Video ID column");
    return ids;
}
}
}
