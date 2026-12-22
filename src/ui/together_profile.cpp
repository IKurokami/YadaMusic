// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "models/profile_photo.h"
#include <shobjidl.h>
#include <fstream>

namespace pm {
namespace {
lan::Photo portrait(const Pixels& image){
    constexpr auto edge=lan::photoEdge;
    auto side=std::min(image.width,image.height);
    if(!side)return {};
    auto photo=std::make_shared<lan::Portrait>();
    // Box-filter the centre crop. Store only the displayed pixels.
    for(unsigned y=0;y<edge;++y)for(unsigned x=0;x<edge;++x){
        unsigned x0=x*side/edge,y0=y*side/edge;
        unsigned x1=std::max(x0+1,(x+1)*side/edge),y1=std::max(y0+1,(y+1)*side/edge);
        unsigned b=0,g=0,r=0,a=0,n=(x1-x0)*(y1-y0);
        for(auto j=y0;j<y1;++j)for(auto i=x0;i<x1;++i){
            auto p=image.data[((image.height-side)/2+j)*image.width+(image.width-side)/2+i];
            b+=p&255;g+=(p>>8)&255;r+=(p>>16)&255;a+=p>>24;
        }
        (*photo)[y*edge+x]=(a/n<<24)|(r/n<<16)|(g/n<<8)|(b/n);
    }
    return photo;
}
}
void App::roomProfile(bool restore){
    auto& t=together;
    auto profile=account.signedIn()?&account.channels[account.active]:nullptr;
    Str channel=profile?profile->id:Str{};
    auto key=L"room."+std::to_wstring(stableId(L"profile:"+channel))+L".";
    auto picture=profile?yt::profilePhoto(profile->picture):Str{};
    auto display=profile&&!profile->name.contains(L'@')?profile->name.substr(0,24):Str{};
    if(!restore&&t.profileKey==key){
        // Account metadata can arrive after the channel ID. Prefer an
        // explicit local choice even if a later refresh replaces the URL.
        if(!t.editedName)t.name=display;
        if(t.photoMode||t.choosingPhoto||(t.profilePicture==picture&&(t.photo||picture.empty())))return;
    }
    t.profilePicture=picture;
    ++t.photoEpoch;t.choosingPhoto=false;
    if(!restore){
        t.profileKey=key;
        t.name=settings[key+L"name"];
        t.editedName=!t.name.empty();
        t.shape=t.priorShape=std::clamp(_wtoi(settings[key+L"shape"].c_str()),0,int(lan::shapeCount)-1);
        t.photoMode=std::clamp(_wtoi(settings[key+L"photo"].c_str()),0,2);
        t.discoverable=settings[L"roomVisible"]!=L"0";
    }else{
        t.photoMode=0;t.editedName=false;t.name.clear();
    }
    if(!t.editedName)t.name=display;
    t.photo.reset();
    if(restore)saveRoomProfile(true);
    auto url=t.photoMode==0?picture:Str{};
    if(t.photoMode==2||(t.photoMode==0&&url.empty()))return;
    auto epoch=t.photoEpoch;
    auto token=operations.get_token();
    bool custom=t.photoMode==1;
    auto path=cfg.root/(key+L"bgra");
    t.choosingPhoto=true;
    artworkWorkers[0].enqueue([this,url,custom,epoch,token,path]{
        lan::Photo photo;
        if(custom){
            auto data=std::make_shared<lan::Portrait>();
            std::ifstream file(path,std::ios::binary);
            if(file.read(reinterpret_cast<char*>(data->data()),sizeof(*data)))photo=std::move(data);
        }else photo=portrait(profileArtwork(url,192,token));
        post([this,epoch,photo=std::move(photo)]{
            auto& t=together;
            if(epoch!=t.photoEpoch)return;
            t.choosingPhoto=false;
            if(!photo)return;
            t.photo=photo;t.shapeMotion.jump(0);t.shapeMotion.to(1);
            if(t.room&&t.status.live)t.room->profile(t.photo,t.shape);
            request();
        });
    },true);
}
void App::saveRoomProfile(bool writePhoto){
    auto& t=together;
    if(t.profileKey.empty())return;
    if(t.room&&t.status.live)t.room->profile(t.photo,t.shape);
    if(cfg.preview)return;
    auto& key=t.profileKey;
    Settings values{{key+L"name",t.editedName?trim(t.name).substr(0,24):L""},
                    {key+L"shape",std::to_wstring(t.shape)},{key+L"photo",std::to_wstring(t.photoMode)},
                    {L"roomVisible",t.discoverable?L"1":L"0"}};
    for(auto& [k,v]:values)settings[k]=v;
    files.enqueue([this,values=std::move(values),path=cfg.root/(key+L"bgra"),writePhoto,custom=t.photoMode==1,photo=t.photo]{
        if(writePhoto){
            if(custom&&photo){
                auto temp=path;temp+=L".tmp";
                std::ofstream out(temp,std::ios::binary|std::ios::trunc);
                out.write(reinterpret_cast<const char*>(photo->data()),sizeof(*photo));out.close();
                if(!out||!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING)){
                    post([this]{roomNotice(L"Couldn’t save the photo on this device");});return;
                }
            }else{
                std::error_code ec;fs::remove(path,ec);
            }
        }
        store.save(values);
    });
}

void App::pickRoomPhoto(){
    if(together.choosingPhoto)return;
    lostFocus();
    ComPtr<IFileOpenDialog> chooser;
    if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&chooser)))){
        together.error=L"File picker unavailable.";return;
    }
    const COMDLG_FILTERSPEC photos[]{ {L"Photos",L"*.jpg;*.jpeg;*.png;*.webp;*.bmp"} };
    chooser->SetFileTypes(1,photos);
    chooser->SetTitle(L"Choose a photo to share with the room");
    chooser->SetOptions(FOS_FORCEFILESYSTEM|FOS_FILEMUSTEXIST|FOS_NOCHANGEDIR|FOS_DONTADDTORECENT);
    if(FAILED(chooser->Show(hwnd)))return;
    ComPtr<IShellItem> item;
    PWSTR file{};
    if(FAILED(chooser->GetResult(&item))||FAILED(item->GetDisplayName(SIGDN_FILESYSPATH,&file)))return;
    fs::path path(file);CoTaskMemFree(file);
    together.choosingPhoto=true;
    auto epoch=++together.photoEpoch;
    pictures.enqueue([this,path=std::move(path),epoch]{
        auto image=artworkFile(path,512);
        auto photo=portrait(image);
        post([this,epoch,photo=std::move(photo)]{
            if(epoch!=together.photoEpoch)return;
            together.choosingPhoto=false;
            if(photo){
                together.photo=photo;together.photoMode=1;
                together.shapeMotion.jump(0);together.shapeMotion.to(1);
                saveRoomProfile(true);
            }
            else together.error=L"Couldn’t load this photo.";
        });
    });
}

void App::drawRoomPhoto(const lan::Photo& photo,Rect box,unsigned shape,View name,float progress){
    // All paths share a circular starting shape. Keep the portrait upright
    // as the outline changes, with a distinct entrance for each silhouette.
    using F=shape::Form;
    constexpr F forms[]{F::SoftSquare,F::SoftSquare,F::Sunny,F::Clover,F::Diamond,F::Cookie,F::Fan};
    constexpr float turns[]{0,16,-54,39,-25,66,-46};
    constexpr float pops[]{.14f,.08f,.13f,.17f,.11f,.16f,.09f};
    shape%=lan::shapeCount;
    float u=reduce?1:std::clamp(progress,0.f,1.f);
    auto tilt=turns[shape]*(1-u);
    box=box.inset(box.w*pops[shape]*(1-u));
    float amount=shape?u:0;
    canvas.form(box,theme.tint,forms[shape],amount,tilt,shape::Start::Circle);
    if(photo){
        auto bytes=std::string_view(reinterpret_cast<const char*>(photo->data()),sizeof(lan::Portrait));
        auto key=std::hash<std::string_view>{}(bytes)|0xf000000000000000ull;
        if(!canvas.imageSize(key)){
            Pixels img{lan::photoEdge,lan::photoEdge,{photo->begin(),photo->end()}};
            canvas.upload(key,img,lan::photoEdge);
        }
        canvas.maskForm(box,forms[shape],amount,tilt,shape::Start::Circle);
        canvas.image(key,box.inset(-box.w*.04f*(1-u)),0);
        canvas.unmask();
    }else if(!name.empty()&&name.front()<0xd800){
        canvas.text(name.substr(0,1),box,box.w*.44f,theme.onTint,730,Mid);
    }else canvas.icon(ic::account_circle,box,box.w*.59f,theme.onTint,true);
}
}
