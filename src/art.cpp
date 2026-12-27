#include "art.h"
#include "models/catalog.h"
#include "models/profile_photo.h"
#include "http.h"
#include <wincodec.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <propkey.h>
#include "cpp/cam/hct.h"
namespace pm {
Pixels profileArtwork(View url,int size,std::stop_token token){
    if(!yt::profilePhotoUrl(url))return {};
    return fetchArtwork(url,size,token,[&](View src){
        if(!yt::profilePhotoUrl(src))return std::string{};
        auto reply=pm::request(src,L"GET",L"Accept: image/jpeg,image/png,image/webp\r\n",{},2*1024*1024,token);
        return reply.status==200?std::move(reply.data):std::string{};
    });
}
int artworkSize(float edge,bool player){
    // The mini player, dock and expanded player share one upgradable
    // cover. Budget in physical pixels, including some room for motion.
    if(player){
        if(edge<=160)return 256;
        if(edge<=448)return 640;
        if(edge<=704)return 1024;
        return edge<=960?1280:2048;
    }
    // At most 54 physical pixels per cell. Even a 16:9 source keeps
    // a 54 px short edge. Large tiles and the player use the same sizes.
    if(edge<=54)return 96;
    if(edge<=100)return 128;
    if(edge<=288)return 384;
    if(edge<=436)return 512;
    return edge<=640?768:1024;
}
Str artworkVariant(View url,int size){
    // Only public cover thumbnails expose these resize parameters. Keep the
    // canonical entry intact so a missing rendition can use the original.
    if(size<128||size>2048||!yt::artworkUrl(url))return Str(url);
    auto path=url.substr(0,url.find(L'?'));
    auto host=path.substr(8,path.find(L'/',8)-8);
    auto tail=path.substr(host.size()+8);
    if(host.ends_with(L".ytimg.com")){
        if(size<=128)return Str(url);
        if(!tail.starts_with(L"/vi/")||tail.size()<16||tail[15]!=L'/')return Str(url);
        auto file=tail.substr(16);
        // Browse tiles are at most 288 physical pixels in the 384 bucket.
        // Keep the service's cropped thumbnail and its resize parameters.
        if(size<=384&&file!=L"default.jpg")return Str(url);
        if(file!=L"default.jpg"&&file!=L"mqdefault.jpg"&&file!=L"hqdefault.jpg"&&
           file!=L"sddefault.jpg"&&file!=L"hq720.jpg")return Str(url);
        return Str(path.substr(0,path.size()-file.size()))+L"maxresdefault.jpg";
    }
    if(host!=L"lh3.googleusercontent.com"&&host!=L"yt3.googleusercontent.com"&&host!=L"yt3.ggpht.com")
        return Str(url);
    auto pos=path.rfind(L'=');
    if(pos==View::npos||pos<path.rfind(L'/')||pos+2>=path.size())return Str(url);
    auto type=path[pos+1];
    if(type!=L'w'&&type!=L's')return Str(url);
    size_t end=pos+2;
    auto dimension=[&]{
        int value=0;
        while(end<path.size()&&path[end]>=L'0'&&path[end]<=L'9'){
            value=value*10+int(path[end++]-L'0');
            if(value>16384)return 0;
        }
        return value;
    };
    int w=dimension(),h=w;
    if(type==L'w'){
        if(!path.substr(end).starts_with(L"-h"))return Str(url);
        end+=2;h=dimension();
    }
    auto longest=std::max(w,h);
    if(!w||!h||longest>=size||(size==128&&longest>=100)||(end<path.size()&&path[end]!=L'-'))return Str(url);
    auto scaled=[&](int v){return std::to_wstring(std::max(1,(size*v+longest/2)/longest));};
    Str result=Str(path.substr(0,pos+2))+scaled(w);
    if(type==L'w')result+=L"-h"+scaled(h);
    result+=url.substr(end);
    return result.size()<=2048?result:Str(url);
}
template<class Read>
static Pixels fetchPixels(View url,int size,std::stop_token stop,const Read& read){
    if(stop.stop_requested()||size<=0||size>2048||!yt::artworkUrl(url))return {};
    auto fetch=[&](View source)->Pixels{
        if(stop.stop_requested())return {};
        try{
            auto bytes=read(source);
            if(stop.stop_requested())return {};
            if constexpr(std::is_same_v<decltype(bytes),std::string>)return decodeArtwork(bytes,size);
            else if(bytes)return decodeArtwork(*bytes,size);
        }catch(...){}
        return {};
    };
    // Keep the same server rendition for small cells. Resizing is
    // local, so a slightly larger cell reuses the compressed response.
    auto variant=artworkVariant(url,std::max(size,128));
    auto result=fetch(variant);
    if(!result.width&&variant!=url)return fetch(url);
    return result;
}
Pixels fetchArtwork(View url,int size,std::stop_token stop,const std::function<std::string(View)>& read){
    return fetchPixels(url,size,stop,read);
}
Pixels fetchSharedArtwork(View url,int size,std::stop_token stop,const std::function<std::shared_ptr<const std::string>(View)>& read){
    return fetchPixels(url,size,stop,read);
}
uint32_t dominant(std::span<const uint32_t> data){
    // A small RGB histogram followed by HCT saturation and lightness scoring.
    struct Bin {unsigned r,g,b,count;};
    std::array<Bin,512> bins{};
    for(size_t i=0;i<data.size();i+=1+data.size()/12000){
        auto v=data[i];if((v>>24)<200)continue;
        unsigned r=(v>>16)&255,g=(v>>8)&255,b=v&255;
        auto& bin=bins[(r>>5)*64+(g>>5)*8+(b>>5)];
        bin.r+=r;bin.g+=g;bin.b+=b;++bin.count;
    }
    std::partial_sort(bins.begin(),bins.begin()+18,bins.end(),[](auto a,auto b){return a.count>b.count;});
    double max=-1;unsigned best=0x5566af;
    for(size_t i=0;i<18;i++){
        auto [r,g,b,n]=bins[i];if(!n)break;
        auto rgb=(r/n<<16)|(g/n<<8)|(b/n);
        material_color_utilities::Hct c(rgb|0xff000000u);
        double score=std::sqrt(n)*(c.get_chroma()+4)*(1-std::abs(c.get_tone()-53)/58);
        if(score>max){max=score;best=rgb;}
    }
    return best;
}
static Pixels convert(IWICImagingFactory* wic,IWICBitmapSource* raw,int maxSize){
    UINT w=0,h=0;check(raw->GetSize(&w,&h));
    if(w==0||h==0||w>16384||h>16384||uint64_t(w)*h>80000000)return {};
    ComPtr<IWICBitmapSource> source=raw;
    if(std::max(w,h)>unsigned(maxSize)){
        float r=maxSize/float(std::max(w,h));
        w=std::max(1u,UINT(std::round(w*r)));h=std::max(1u,UINT(std::round(h*r)));
        ComPtr<IWICBitmapScaler> scaled;check(wic->CreateBitmapScaler(&scaled));
        auto mode=r<.5f?WICBitmapInterpolationModeFant:WICBitmapInterpolationModeHighQualityCubic;
        check(scaled->Initialize(source.Get(),w,h,mode));source=scaled;
    }
    ComPtr<IWICFormatConverter> converter;check(wic->CreateFormatConverter(&converter));
    check(converter->Initialize(source.Get(),GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
    Pixels result{w,h,std::vector<uint32_t>(size_t(w)*h)};
    check(converter->CopyPixels(nullptr,w*4,w*h*4,reinterpret_cast<BYTE*>(result.data.data())));
    result.seed=dominant(result.data);return result;
}
// Re-encode only the decoded pixels. No original container, EXIF, path or
// stream URL crosses the room boundary. Run on an artwork worker.
std::string roomJpeg(const Pixels& image,bool full)try{
    auto w=image.width,h=image.height;
    if(!w||!h||w>2048||h>2048||image.data.size()!=size_t(w)*h)return {};
    ComPtr<IWICImagingFactory> wic;
    check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    ComPtr<IStream> stream;
    check(CreateStreamOnHGlobal(nullptr,TRUE,&stream));
    ComPtr<IWICBitmapEncoder> encoder;
    check(wic->CreateEncoder(GUID_ContainerFormatJpeg,nullptr,&encoder));
    check(encoder->Initialize(stream.Get(),WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> options;
    check(encoder->CreateNewFrame(&frame,&options));
    PROPBAG2 property{};property.pstrName=const_cast<wchar_t*>(L"ImageQuality");
    VARIANT quality{};quality.vt=VT_R4;quality.fltVal=full?.93f:.88f;
    check(options->Write(1,&property,&quality));
    check(frame->Initialize(options.Get()));
    check(frame->SetSize(w,h));
    auto format=GUID_WICPixelFormat24bppBGR;
    check(frame->SetPixelFormat(&format));
    if(format!=GUID_WICPixelFormat24bppBGR)return {};
    std::vector<BYTE> rgb(size_t(w)*h*3);
    for(size_t i=0;i<image.data.size();++i){
        auto p=image.data[i];
        rgb[3*i]=BYTE(p);rgb[3*i+1]=BYTE(p>>8);rgb[3*i+2]=BYTE(p>>16);
    }
    check(frame->WritePixels(h,w*3,ULONG(rgb.size()),rgb.data()));
    check(frame->Commit());check(encoder->Commit());
    STATSTG stat{};check(stream->Stat(&stat,STATFLAG_NONAME));
    if(!stat.cbSize.QuadPart||stat.cbSize.QuadPart>3*1024*1024)return {};
    std::string bytes(size_t(stat.cbSize.QuadPart),'\0');
    check(stream->Seek({},STREAM_SEEK_SET,nullptr));
    ULONG copied{};
    check(stream->Read(bytes.data(),ULONG(bytes.size()),&copied));
    return copied==bytes.size()?std::move(bytes):std::string{};
}catch(...){return {};}
Pixels decodeArtwork(std::string_view encoded,int size)try{
    if(encoded.empty()||encoded.size()>3*1024*1024||size<=0||size>2048)return {};
    ComPtr<IWICImagingFactory> wic;check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    ComPtr<IWICStream> stream;check(wic->CreateStream(&stream));
    check(stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<char*>(encoded.data())),DWORD(encoded.size())));
    ComPtr<IWICBitmapDecoder> decoder;
    check(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder));
    ComPtr<IWICBitmapFrameDecode> frame;check(decoder->GetFrame(0,&frame));
    UINT w=0,h=0;check(frame->GetSize(&w,&h));
    if(uint64_t(w)*h>16000000)return {};
    return convert(wic.Get(),frame.Get(),size);
}catch(...){return {};}
static ComPtr<IWICBitmapFrameDecode> open(IWICImagingFactory* wic,const fs::path& file){
    ComPtr<IWICBitmapDecoder> decoder;
    if(FAILED(wic->CreateDecoderFromFilename(file.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnDemand,&decoder)))return {};
    ComPtr<IWICBitmapFrameDecode> frame;check(decoder->GetFrame(0,&frame));return frame;
}
Pixels artworkFile(const fs::path& file,int size)try{
    ComPtr<IWICImagingFactory> wic;check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    auto image=open(wic.Get(),file);
    return image?convert(wic.Get(),image.Get(),size):Pixels{};
}catch(...){return {};}
static Pixels embeddedCover(IWICImagingFactory* wic,const Str& path,int size)try{
    // Ask the media property handler for the stored image before using the
    // Shell's thumbnail cache, which often contains only a small preview.
    ComPtr<IPropertyStore> props;
    if(FAILED(SHGetPropertyStoreFromParsingName(path.c_str(),nullptr,GPS_HANDLERPROPERTIESONLY,
        IID_PPV_ARGS(&props))))return {};
    PROPVARIANT v{};
    ComPtr<IStream> stream;
    if(SUCCEEDED(props->GetValue(PKEY_ThumbnailStream,&v))&&v.vt==VT_STREAM)stream=v.pStream;
    PropVariantClear(&v);
    if(!stream)return {};
    ComPtr<IWICBitmapDecoder> decoder;
    check(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder));
    ComPtr<IWICBitmapFrameDecode> frame;check(decoder->GetFrame(0,&frame));
    return convert(wic,frame.Get(),size);
}catch(...){return {};}
Pixels artwork(const Track& track,int size) try {
    if(size<=0||size>2048||track.online()||track.path.empty())return {};
    ComPtr<IWICImagingFactory> wic;check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    auto dir=fs::path(track.path).parent_path();
    auto fromFile=[&](const fs::path& path) -> Pixels {
        try{if(auto file=open(wic.Get(),path))return convert(wic.Get(),file.Get(),size);}
        catch(...){}
        return {};
    };
    for(auto ext:{L".jpg",L".png",L".jpeg",L".webp"}){
        auto path=fs::path(track.path);path.replace_extension(ext);
        if(auto file=fromFile(path);file.width)return file;
    }
    if(auto embedded=embeddedCover(wic.Get(),track.path,size);embedded.width)return embedded;
    for(auto name:{L"cover.jpg",L"cover.png",L"folder.jpg",L"folder.png",L"front.jpg",L"album.jpg",
                   L"cover.jpeg",L"front.png",L"folder.jpeg",L"cover.webp"}){
        if(auto file=fromFile(dir/name);file.width)return file;
    }
    ComPtr<IShellItemImageFactory> thumb;
    if(SUCCEEDED(SHCreateItemFromParsingName(track.path.c_str(),nullptr,IID_PPV_ARGS(&thumb)))){
        HBITMAP bmp{};
        if(SUCCEEDED(thumb->GetImage({size,size},SIIGBF_THUMBNAILONLY|SIIGBF_BIGGERSIZEOK,&bmp))){
            ComPtr<IWICBitmap> image;
            auto hr=wic->CreateBitmapFromHBITMAP(bmp,nullptr,WICBitmapIgnoreAlpha,&image);DeleteObject(bmp);
            if(SUCCEEDED(hr))return convert(wic.Get(),image.Get(),size);
        }
    }
    return {};
}catch(...){return {};}
}
