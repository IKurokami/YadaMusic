#include "library.h"
#include "audio/decoder.h"
#include <shlobj.h>
#include <propsys.h>
#include <propkey.h>
#include <propvarutil.h>
#include <fstream>
#include <cwctype>
#include <cstddef>
namespace pm {
void Worker::push(Task task,bool front){
    std::scoped_lock lock(mutex);
    if(stopped)return;
    if(!thread.joinable())thread=std::thread(&Worker::run,this);
    if(task.replaceable&&!tasks.empty()&&tasks.back().replaceable&&tasks.back().series==task.series)
        tasks.back()=std::move(task);
    else if(front)tasks.emplace_front(std::move(task));
    else tasks.emplace_back(std::move(task));
    cv.notify_one();
}
void Worker::finish(bool discard){
    {
        std::scoped_lock lock(mutex);
        stopped=true;
        if(discard)tasks.clear();
        // The UI now waits for cancellation or pending writes. A saturated
        // machine can otherwise starve a below-normal worker during join.
        if(thread.joinable())SetThreadPriority(thread.native_handle(),THREAD_PRIORITY_NORMAL);
    }
    cv.notify_one();if(thread.joinable())thread.join();
}
void Worker::run(){
    const auto initialized=CoInitializeEx(nullptr,apartment);
    int priority=THREAD_PRIORITY_NORMAL;
    for(;;){
        Task task;
        {
            std::unique_lock lock(mutex);cv.wait(lock,[&]{return stopped||!tasks.empty();});
            if(tasks.empty())break;
            task=std::move(tasks.front());tasks.pop_front();
            int desired=stopped||task.interactive?THREAD_PRIORITY_NORMAL:THREAD_PRIORITY_BELOW_NORMAL;
            if(priority!=desired&&SetThreadPriority(GetCurrentThread(),desired))priority=desired;
        }
        try{task.work();}catch(const std::exception& e){if(error)error(wide(e.what()));}
        catch(...){if(error)error(L"Unexpected background error");}
    }
    if(SUCCEEDED(initialized))CoUninitialize();
}
Str readText(const fs::path& path,size_t limit){
    std::ifstream in(path,std::ios::binary|std::ios::ate);if(!in)return {};
    auto n=in.tellg();if(n<=0||size_t(n)>limit)return {};
    std::string bytes(size_t(n),0);in.seekg(0);if(!in.read(bytes.data(),n))return {};
    if(bytes.starts_with("\xff\xfe")){
        Str result((bytes.size()-2)/2,L'\0');std::memcpy(result.data(),bytes.data()+2,result.size()*2);return result;
    }
    if(bytes.starts_with("\xef\xbb\xbf"))bytes.erase(0,3);
    return wide(bytes);
}
bool writeText(const fs::path& path,View value){
    std::ofstream stream(path,std::ios::binary);stream<<utf8(value);stream.close();return !!stream;
}
Id stableId(View key){
    Id id=14695981039346656037ull;for(auto ch:key)id=(id^uint16_t(ch))*1099511628211ull;
    return (id&0x7fffffffffffffffull)|0x100000000ull;
}
Str suffix(const fs::path& p){return lower(p.extension().wstring());}
bool audioPath(const fs::path& p){
    static const std::unordered_set<Str> formats{L".mp3",L".wav",L".flac",L".m4a",L".aac",L".wma",L".mp4",L".ogg",L".opus",L".aif",L".aiff",L".alac",L".ape",L".m4b",L".oga",L".webm"};
    return formats.contains(suffix(p));
}
bool playlistPath(const fs::path& p){
    auto ext=suffix(p);return ext==L".m3u8"||ext==L".m3u"||ext==L".pls";
}
static Str property(IPropertyStore* store,const PROPERTYKEY& key){
    if(!store)return {};
    PROPVARIANT v{};Str result;
    if(SUCCEEDED(store->GetValue(key,&v))){
        if(key==PKEY_Music_Artist&&v.vt==(VT_VECTOR|VT_LPWSTR)){
            for(ULONG i=0;i<v.calpwstr.cElems&&i<48;++i){
                auto s=v.calpwstr.pElems[i];if(!s)continue;
                auto name=trim(s);if(name.empty())continue;
                if(!result.empty())result+=L"; ";
                result+=name;
            }
        }else{
            PWSTR s=nullptr;
            if(SUCCEEDED(PropVariantToStringAlloc(v,&s))&&s){result=trim(s);CoTaskMemFree(s);}
        }
        PropVariantClear(&v);
    }
    return result;
}
static uint64_t numeric(IPropertyStore* store,const PROPERTYKEY& key){
    if(!store)return 0;
    PROPVARIANT v{};ULONGLONG n=0;
    if(SUCCEEDED(store->GetValue(key,&v))){PropVariantToUInt64(v,&n);PropVariantClear(&v);}
    return n;
}
static float replayGain(const fs::path& path){
    // Vorbis comments in FLAC and TXXX tags in ID3v2 use the same identifier.
    std::ifstream f(path,std::ios::binary);if(!f)return 0;
    std::string buf(65536,0);f.read(buf.data(),buf.size());buf.resize(size_t(f.gcount()));
    auto n=buf.find("REPLAYGAIN_TRACK_GAIN");if(n==Str::npos)n=buf.find("replaygain_track_gain");
    if(n==Str::npos)return 0;
    n=buf.find_first_of("+-0123456789",n+21);
    if(n==Str::npos)return 0;
    float value=std::strtof(buf.c_str()+n,nullptr);return std::isfinite(value)?std::clamp(value,-36.f,18.f):0;
}
Track inspect(const fs::path& file){
    auto full=fs::absolute(file).lexically_normal();
    Track t;t.path=full.wstring();t.id=stableId(lower(t.path));
    std::error_code ec;t.modified=fs::last_write_time(full,ec).time_since_epoch().count();
    ComPtr<IPropertyStore> props;
    SHGetPropertyStoreFromParsingName(t.path.c_str(),nullptr,GPS_BESTEFFORT,IID_PPV_ARGS(&props));
    t.title=property(props.Get(),PKEY_Title);t.artist=property(props.Get(),PKEY_Music_Artist);
    t.album=property(props.Get(),PKEY_Music_AlbumTitle);t.genre=property(props.Get(),PKEY_Music_Genre);
    t.duration=numeric(props.Get(),PKEY_Media_Duration)/1.e7;
    t.hz=unsigned(numeric(props.Get(),PKEY_Audio_SampleRate));t.bits=unsigned(numeric(props.Get(),PKEY_Audio_SampleSize));
    if(t.duration<=0||!t.hz){
        auto info=probe(t.path);
        if(!t.hz)t.hz=info.hz;if(!t.bits)t.bits=info.bits;
        if(t.duration<=0)t.duration=info.duration;
    }
    t.format=full.extension().wstring();if(!t.format.empty())t.format.erase(0,1);
    CharUpperBuffW(t.format.data(),DWORD(t.format.size()));
    if(t.title.empty()){
        t.title=full.stem().wstring();auto split=t.title.find(L" - ");
        if(t.artist.empty()&&split!=Str::npos){t.artist=t.title.substr(0,split);t.title.erase(0,split+3);}
    }
    if(t.artist.empty())t.artist=L"Unknown artist";
    if(t.album.empty())t.album=full.parent_path().filename().wstring();
    if(t.genre.empty())t.genre=L"Unclassified";
    t.gain=replayGain(full);return t;
}
}
