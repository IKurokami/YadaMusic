// SPDX-License-Identifier: GPL-3.0-only
#include "storyboard/storyboard.h"
#include <wincodec.h>
#include <fstream>
#include <unzip.h>
#include <iowin32.h>

namespace pm::sb {
namespace {
Str key(Str name){
    std::replace(name.begin(),name.end(),L'\\',L'/');
    while(name.starts_with(L"./"))name.erase(0,2);
    if(name.empty()||name.size()>1024||name[0]=='/'||name.contains(L':')||
       name.contains(L'\0')||name.contains(L"../")||name.contains(L"//"))return {};
    CharLowerBuffW(name.data(),DWORD(name.size()));return name;
}
struct Archive {
    unzFile zip{};
    std::unordered_map<Str,unz64_file_pos> index;
    ~Archive(){if(zip)unzClose(zip);}
    void open(const fs::path& file,std::stop_token stop){
        zlib_filefunc64_def io{};fill_win32_filefunc64W(&io);
        zip=unzOpen2_64(file.c_str(),&io);
        if(!zip)throw std::runtime_error("Invalid .osz");
        unsigned count=0;
        for(int rc=unzGoToFirstFile(zip);rc==UNZ_OK;rc=unzGoToNextFile(zip)){
            if(++count>60000||stop.stop_requested())throw std::runtime_error("Archive limit");
            char name[4096]{};unz_file_info64 stat{};
            if(unzGetCurrentFileInfo64(zip,&stat,name,sizeof(name),nullptr,0,nullptr,0)!=UNZ_OK||
               stat.size_filename>=sizeof(name)||stat.flag&1)continue;
            auto k=key(wide(std::string_view(name,stat.size_filename)));
            if(k.empty()||k.ends_with('/'))continue;
            unz64_file_pos pos{};
            if(unzGetFilePos64(zip,&pos)==UNZ_OK)index.emplace(k,pos);
        }
    }
    std::vector<BYTE> read(Str path,size_t limit){
        auto it=index.find(key(path));
        if(it==index.end()||unzGoToFilePos64(zip,&it->second)!=UNZ_OK)return {};
        unz_file_info64 stat{};
        if(unzGetCurrentFileInfo64(zip,&stat,nullptr,0,nullptr,0,nullptr,0)!=UNZ_OK||
           stat.uncompressed_size>limit||!stat.uncompressed_size)return {};
        std::vector<BYTE> bytes(size_t(stat.uncompressed_size));
        if(unzOpenCurrentFile(zip)!=UNZ_OK)return {};
        int n=unzReadCurrentFile(zip,bytes.data(),unsigned(bytes.size()));
        if(unzCloseCurrentFile(zip)!=UNZ_OK||n!=int(bytes.size()))return {};
        return bytes;
    }
};
// Only relative image references below the selected beatmap folder are read.
// Archives are never extracted and their audio tracks are never opened.
std::vector<BYTE> local(const fs::path& root,const Str& relative,size_t limit){
    if(key(relative).empty())return {};
    fs::path path=root;
    for(auto& part:fs::path(relative)){
        if(part==L".")continue;
        auto name=part.wstring();
        if(name.empty()||name.back()=='.'||name.back()==' '||part.has_root_path())return {};
        path/=part;
        auto attr=GetFileAttributesW(path.c_str());
        if(attr==INVALID_FILE_ATTRIBUTES||attr&FILE_ATTRIBUTE_REPARSE_POINT)return {};
    }
    std::error_code ec;
    auto n=fs::file_size(path,ec);if(ec||!n||n>limit)return {};
    std::vector<BYTE> data(static_cast<size_t>(n));
    if(!std::ifstream(path,std::ios::binary).read(reinterpret_cast<char*>(data.data()),std::streamsize(n)))return {};
    return data;
}
bool decodeImage(IWICImagingFactory* wic,std::vector<BYTE> bytes,Image& image,size_t& budget){
    if(bytes.empty())return false;
    ComPtr<IWICStream> stream;ComPtr<IWICBitmapDecoder> decoder;ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> converter;
    if(FAILED(wic->CreateStream(&stream))||FAILED(stream->InitializeFromMemory(bytes.data(),DWORD(bytes.size())))||
       FAILED(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder))||
       FAILED(decoder->GetFrame(0,&frame))||FAILED(frame->GetSize(&image.width,&image.height))||
       !image.width||!image.height||image.width>8192||image.height>8192)return false;
    size_t pixels=size_t(image.width)*image.height;
    if(pixels>budget/4||FAILED(wic->CreateFormatConverter(&converter))||
       FAILED(converter->Initialize(frame.Get(),GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,
            nullptr,0,WICBitmapPaletteTypeCustom)))return false;
    image.pixels.resize(pixels);
    if(FAILED(converter->CopyPixels(nullptr,image.width*4,UINT(pixels*4),reinterpret_cast<BYTE*>(image.pixels.data())))){
        image.pixels.clear();return false;
    }
    budget-=pixels*4;return true;
}
}
Str frameName(const Sprite& s,int i){
    if(!s.delay)return s.path;
    auto dot=s.path.rfind('.');
    if(dot<s.path.rfind('/')&&s.path.contains(L'/'))dot=Str::npos;
    auto name=s.path;name.insert(dot==Str::npos?name.size():dot,std::to_wstring(i));return name;
}
std::shared_ptr<Scene> load(const fs::path& path,std::stop_token stop){
    auto scene=std::make_shared<Scene>();
    Archive archive;auto root=path.parent_path();
    Str selected=path.filename().wstring(),base;
    bool packed=key(selected).ends_with(L".osz");
    std::vector<Str> names;
    if(packed){
        archive.open(path,stop);
        for(auto& [k,pos]:archive.index)if(k.ends_with(L".osb")||k.ends_with(L".osu"))names.push_back(k);
        std::sort(names.begin(),names.end());
        if(names.empty())throw std::runtime_error("No beatmap");
        auto it=std::ranges::find_if(names,[](auto& k){return k.ends_with(L".osb");});
        selected=it==names.end()?names.front():*it;
        base=selected.substr(0,selected.rfind('/')+1);
    }else{
        for(auto& file:fs::directory_iterator(root)){
            auto name=file.path().filename().wstring(),k=key(name);
            if(k.ends_with(L".osb")||k.ends_with(L".osu"))names.push_back(name);
            if(names.size()>2048)break;
        }
        std::sort(names.begin(),names.end());
    }
    auto read=[&](const Str& name,size_t limit){
        return packed?archive.read(name,limit):local(root,name,limit);
    };
    auto script=[&](const Str& name){
        auto bytes=read(name,32<<20);
        if(bytes.empty())throw std::runtime_error("Missing script");
        auto text=wide({reinterpret_cast<const char*>(bytes.data()),bytes.size()});
        parse(*scene,text,stop);
    };
    auto sibling=[&](View ext){
        for(auto& name:names)if(key(name).ends_with(ext)&&name.substr(0,name.rfind('/')+1)==base)return name;
        return Str{};
    };
    bool osb=key(selected).ends_with(L".osb");
    if(!osb&&!key(selected).ends_with(L".osu"))throw std::runtime_error("Invalid extension");
    if(osb){
        auto osu=sibling(L".osu");
        if(!osu.empty()&&(packed||sibling(L".osb")==selected))script(osu);
        script(selected);
    }else{
        script(selected);
        auto shared=sibling(L".osb");
        if(!shared.empty())script(shared);
    }
    scene->info.path=path.wstring();
    if(scene->info.title.empty())scene->info.title=path.stem().wstring();
    // A storyboard that animates the beatmap background owns it entirely.
    // Keeping the legacy backdrop as well would hide its fade-out.
    Str background;
    for(auto& item:scene->sprites)if(item.cover){background=key(item.path);break;}
    if(!background.empty()&&std::ranges::any_of(scene->sprites,[&](const Sprite& item){
        return item.layer==0&&key(item.path)==background;
    }))std::erase_if(scene->sprites,[](const Sprite& item){return item.cover;});
    std::stable_sort(scene->sprites.begin(),scene->sprites.end(),[](auto& a,auto& b){return a.layer<b.layer;});
    ComPtr<IWICImagingFactory> factory;
    check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)));
    size_t budget=192u<<20;
    bool playable=false;
    size_t refs=0;
    for(auto& sprite:scene->sprites){
        if(sprite.layer==1||(!sprite.cover&&sprite.end<=sprite.start))continue;
        for(int i=0;i<sprite.frames;++i){
            if(stop.stop_requested()||++refs>250000||scene->images.size()>20000)throw std::runtime_error("Resource limit");
            Str name=frameName(sprite,i);
            auto [it,fresh]=scene->images.try_emplace(name);
            if(fresh){
                auto ext=key(name);
                if(ext.empty()){++scene->missing;continue;}
                std::vector<Str> variants;
                if(ext.ends_with(L".png")||ext.ends_with(L".jpg")||ext.ends_with(L".jpeg")||
                   ext.ends_with(L".bmp")||ext.ends_with(L".webp"))variants.push_back(name);
                else if(!fs::path(name).has_extension())
                    for(auto suffix:{L".png",L".jpg",L".jpeg"})variants.push_back(name+suffix);
                bool decoded=false;
                for(auto prefix:{L"",L"sb/"}){
                    for(auto& variant:variants){
                        if(stop.stop_requested())throw std::runtime_error("Cancelled");
                        if(budget&&decodeImage(factory.Get(),read(base+prefix+variant,32<<20),it->second,budget)){
                            decoded=true;break;
                        }
                    }
                    if(decoded)break;
                }
                if(!decoded)++scene->missing;
            }
            if(!sprite.cover&&!it->second.pixels.empty())playable=true;
        }
    }
    if(!playable)throw std::runtime_error("No playable sprites");
    return scene;
}
}
