#include "online.h"
#include <sstream>
#include <shlwapi.h>
#include <xmllite.h>
namespace pm {
namespace {
double timestamp(View tag){
    if(tag.empty()||tag.size()>32)return -1;
    auto unit=tag.ends_with(L"ms")?.001:1.;
    if(tag.ends_with(L"s"))tag.remove_suffix(unit==1?1:2);
    if(tag.empty()||tag.find_first_not_of(L"0123456789:.")!=View::npos)return -1;
    double time=0;
    for(int field=0;field<3;++field){
        auto split=tag.find(L':');
        auto value=Str(tag.substr(0,split));
        wchar_t* end{};
        double part=wcstod(value.c_str(),&end);
        if(value.empty()||*end||part<0||part>=360000||(field&&part>=60))return -1;
        time=60*time+part;
        if(split==View::npos)return time*unit<360000?time*unit:-1;
        tag.remove_prefix(split+1);
    }
    return -1;
}
void finishLyrics(Lyrics& result){
    if(!result.timed)return;
    auto& lines=result.lines;
    std::stable_sort(lines.begin(),lines.end(),[](auto& a,auto& b){return a.time<b.time;});
    for(size_t i=0;i<lines.size();++i){
        auto& line=lines[i];
        if(line.end<=line.time&&i+1<lines.size())line.end=lines[i+1].time;
        for(size_t j=0;j<line.words.size();++j){
            auto& cue=line.words[j];
            if(cue.end<=cue.start)cue.end=j+1<line.words.size()?line.words[j+1].start:line.end;
        }
    }
}
Lyric richLine(View raw,double time,double first){
    Lyric line{time};
    while(!raw.empty()){
        auto a=raw.find(L'<'),b=raw.find(L'>',a);
        if(b==View::npos){line.text+=raw;break;}
        auto value=timestamp(raw.substr(a+1,b-a-1));
        if(value<0||!raw.substr(a,b-a).contains(L':')){
            line.text+=raw.substr(0,b+1);raw.remove_prefix(b+1);continue;
        }
        line.text+=raw.substr(0,a);raw.remove_prefix(b+1);
        double at=value+time-first;
        if(!line.words.empty()){
            auto& prev=line.words.back();
            prev.last=line.text.size();prev.end=at;
            if(prev.first==prev.last)line.words.pop_back();
        }
        if(!raw.empty())line.words.push_back({at,0,line.text.size(),0});
        else line.end=at;
    }
    if(!line.words.empty())line.words.back().last=line.text.size();
    return line;
}
Lyrics parseTtml(View input){
    Lyrics out;
    if(input.size()>2*1024*1024)return {};
    auto bytes=utf8(input);
    ComPtr<IStream> data;
    data.Attach(SHCreateMemStream(reinterpret_cast<const BYTE*>(bytes.data()),UINT(bytes.size())));
    ComPtr<IXmlReader> reader;
    if(!data||FAILED(CreateXmlReader(IID_PPV_ARGS(&reader),nullptr))||
       FAILED(reader->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit))||
       FAILED(reader->SetProperty(XmlReaderProperty_MaxElementDepth,32))||
       FAILED(reader->SetInput(data.Get())))return {};
    auto attr=[&](const wchar_t* name){
        if(reader->MoveToAttributeByName(name,nullptr)!=S_OK)return -1.;
        const wchar_t* value{};UINT size{};
        double t=SUCCEEDED(reader->GetValue(&value,&size))?timestamp({value,size}):-1.;
        reader->MoveToElement();return t;
    };
    Lyric line;
    bool inLine=false;
    int spans=0,cueDepth=0;
    XmlNodeType type{};HRESULT hr{};
    while((hr=reader->Read(&type))==S_OK){
        if(type==XmlNodeType_Element||type==XmlNodeType_EndElement){
            const wchar_t* local{};UINT size{};
            if(FAILED(reader->GetLocalName(&local,&size)))return {};
            View name{local,size};
            if(type==XmlNodeType_EndElement){
                if(name==L"span"&&cueDepth&&spans==cueDepth){
                    auto& word=line.words.back();word.last=line.text.size();
                    if(word.first==word.last)line.words.pop_back();
                    cueDepth=0;
                }
                if(name==L"span"&&spans>0)--spans;
                if(name==L"p"&&inLine){
                    if(!line.text.empty())out.lines.push_back(std::move(line));
                    if(out.lines.size()>=10000)return {};
                    inLine=false;spans=cueDepth=0;
                }
            }else if(name==L"p"&&!reader->IsEmptyElement()&&!inLine){
                auto begin=attr(L"begin");
                if(begin<0)continue;
                line={begin,{},attr(L"end")};inLine=true;
            }else if(inLine&&name==L"span"&&!reader->IsEmptyElement()){
                ++spans;
                if(cueDepth)continue;
                auto begin=attr(L"begin");
                if(begin>=0){
                    line.words.push_back({begin,attr(L"end"),line.text.size(),0});
                    cueDepth=spans;
                }
            }else if(inLine&&name==L"br")line.text+=L' ';
        }else if(inLine&&(type==XmlNodeType_Text||type==XmlNodeType_Whitespace||type==XmlNodeType_CDATA)){
            const wchar_t* value{};UINT size{};
            if(FAILED(reader->GetValue(&value,&size))||line.text.size()+size>4096)return {};
            line.text.append(value,size);
        }
    }
    if(FAILED(hr))return {};
    out.timed=!out.lines.empty();finishLyrics(out);return out;
}
}
// Fractional UTF-16 position within this line. Real word spans take
// precedence over a continuous line sweep, including pauses between words.
double Lyric::progress(double seconds,double next)const{
    double until=end>time?end:next;
    if(seconds<time)return 0;
    if(words.empty())return text.size()*std::clamp((seconds-time)/std::max(.05,until-time),0.,1.);
    for(auto& word:words){
        if(seconds<word.start)return double(word.first);
        auto stop=word.end>word.start?word.end:until;
        if(seconds<stop)return word.first+(word.last-word.first)*(seconds-word.start)/std::max(.001,stop-word.start);
    }
    return double(text.size());
}
int Lyrics::index(double seconds)const{
    if(!timed)return -1;
    auto it=std::upper_bound(lines.begin(),lines.end(),seconds+offset*.001,[](double t,const Lyric& row){return t<row.time;});
    return int(it-lines.begin())-1;
}
Lyrics parseLyrics(View input){
    if(auto first=input.find_first_not_of(L" \r\n\t\ufeff");first!=View::npos){
        input.remove_prefix(first);
        if(input.starts_with(L"<?xml")||input.starts_with(L"<tt"))return parseTtml(input);
    }
    Lyrics result;std::wistringstream file{Str(input)};Str line;
    while(std::getline(file,line)&&result.lines.size()<30000){
        auto text=trim(line);if(text.empty())continue;
        std::vector<double> times;
        while(text.starts_with(L"[")&&times.size()<64){
            auto last=text.find(L']');if(last==Str::npos)break;
            Str tag=text.substr(1,last-1);
            if(tag.starts_with(L"offset:"))result.offset=std::clamp(_wtoi(tag.c_str()+7),-60000,60000);
            if(double stamp=timestamp(tag);stamp>=0&&tag.contains(L':'))
                times.push_back(stamp);
            else if(!tag.contains(L":"))break;
            text=trim(View(text).substr(last+1));
        }
        if(text.empty()){
            if(!times.empty()&&result.timed&&!result.lines.empty())result.lines.back().end=times.front();
            continue;
        }
        if(times.empty()){
            if(!result.timed)result.lines.push_back({0,text});
        }else{
            if(!result.timed)result.lines.clear();
            result.timed=true;
            for(double t:times){
                auto row=richLine(text,t,times.front());
                if(!row.text.empty())result.lines.push_back(std::move(row));
            }
        }
    }
    finishLyrics(result);
    return result;
}
fs::path lyricPath(const fs::path& root,Id id){return root/L"cache"/std::format(L"{}.lrc",id);}
Lyrics readLyrics(const Track& t,const fs::path& dir){
    if(t.online()){
        auto local=readText(dir/L"lyrics"/std::format(L"{}.lrc",t.id));
        return parseLyrics(local.empty()?readText(lyricPath(dir,t.id)):local);
    }
    auto path=fs::path(t.path);
    for(const auto& file:{dir/L"lyrics"/std::format(L"{}.lrc",t.id),fs::path(path).replace_extension(L".lrc"),
        fs::path(path).replace_extension(L".ttml"),fs::path(path).replace_extension(L".txt"),lyricPath(dir,t.id)}){
        auto s=readText(file);
        if(!s.empty()){auto parsed=parseLyrics(s);if(!parsed.lines.empty())return parsed;}
    }
    return {};
}
void trimCache(const fs::path& dir,size_t limitMb){
    std::error_code ec;
    if(!fs::is_directory(dir,ec))return;
    size_t bytes=0;
    struct Entry {fs::path file;fs::file_time_type age;uintmax_t size;};
    std::vector<Entry> files;
    for(auto& e:fs::directory_iterator(dir,ec)){
        if(!e.is_regular_file(ec)||e.is_symlink(ec))continue;
        auto n=e.file_size(ec);if(ec)continue;bytes+=n;
        files.push_back({e.path(),e.last_write_time(ec),n});
    }
    std::sort(files.begin(),files.end(),[](auto& a,auto& b){return a.age<b.age;});
    for(auto& e:files){
        if(bytes<=limitMb*1024*1024)break;
        if(fs::remove(e.file,ec))bytes-=e.size;
    }
}
}
