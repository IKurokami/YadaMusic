// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/lift.h"
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Media.FaceAnalysis.h>
#include <winrt/Windows.Storage.Streams.h>

namespace pm {
namespace {
const auto white=Color::rgb(0xffffff);
// Deterministic colours when neither a portrait nor a sleeve is available.
uint32_t artistSeed(View name){
    constexpr uint32_t hues[]={0xcb294d,0x386bde,0x0a9b97,0x974cd2,0xd26028,0x258360,0xbc377e};
    return hues[stableId(name)%std::size(hues)];
}
Id portraitKey(View name,std::span<const Id> members){
    return stableId(std::format(L"portrait:{}:{}:{}:{}",members.front(),members.back(),members.size(),name));
}
Theme portraitPalette(uint32_t seed,bool dark){
    auto palette=Theme::make(seed,dark);
    // The app's default accent has a minimum chroma. Do not amplify a
    // slight colour cast in a black-and-white portrait into a saturated page.
    auto sample=Color::rgb(seed);
    auto [lo,hi]=std::minmax({sample.r,sample.g,sample.b});
    float chroma=std::clamp((hi-lo-.01f)*5.f,0.f,1.f);
    if(chroma<1)for(auto color:{&palette.bg,&palette.surface,&palette.low,&palette.high,&palette.muted,
            &palette.ink,&palette.sub,&palette.accent,&palette.onAccent,&palette.tint,&palette.onTint,
            &palette.alt,&palette.onAlt}){
        auto y=.2126f*color->r+.7152f*color->g+.0722f*color->b;
        *color=mix({y,y,y,1},*color,chroma);
    }
    palette.surface=mix(dark?palette.bg:palette.surface,palette.tint,dark?.22f:.38f);
    palette.low=mix(palette.surface,palette.high,.36f);
    palette.high=mix(palette.high,palette.tint,.27f);
    return palette;
}
// Only look in known album folders and their named artist parent. A tag
// is compared with a directory name, never interpreted as a path to open.
struct PortraitFolder {
    fs::path path;
    bool primary;
};
Pixels localPortrait(std::span<const PortraitFolder> folders,View name,int size){
    std::vector<fs::path> tried;
    auto read=[&](const fs::path& dir)->Pixels{
        if(dir.empty()||std::ranges::find(tried,dir)!=tried.end())return {};
        tried.push_back(dir);
        for(auto leaf:{L"artist.jpg",L"artist.png",L"artist.jpeg",L"artist.webp"})
            if(auto pixels=artworkFile(dir/leaf,size);pixels.width)return pixels;
        return {};
    };
    auto artist=lower(name);
    // A directory named for the artist is more specific than an album
    // containing a collaboration. A guest never borrows the lead's photo.
    for(const auto& folder:folders){
        for(const auto& dir:{folder.path,folder.path.parent_path()}){
            if(!artist.empty()&&lower(dir.filename().wstring())==artist)
                if(auto pixels=read(dir);pixels.width)return pixels;
        }
    }
    for(const auto& folder:folders)if(folder.primary)
        if(auto pixels=read(folder.path);pixels.width)return pixels;
    return {};
}
}

// Artwork workers only. Keep just one normalized crop coordinate with the
// cached bitmap. The optional Windows detector never runs on the UI thread.
void App::framePortrait(Pixels& image)try{
    using namespace winrt::Windows::Graphics::Imaging;
    using winrt::Windows::Media::FaceAnalysis::FaceDetector;
    if(image.width<80||image.height<80)return;
    struct Apartment {
        Apartment(){winrt::init_apartment();}
        ~Apartment(){winrt::uninit_apartment();}
    } apartment;
    if(!FaceDetector::IsSupported()||!FaceDetector::IsBitmapPixelFormatSupported(BitmapPixelFormat::Gray8))return;
    float ratio=std::min(1.f,320.f/std::max(image.width,image.height));
    unsigned w=unsigned(image.width*ratio)&~3u,h=unsigned(image.height*ratio)&~3u;
    if(w<64||h<64)return;
    winrt::Windows::Storage::Streams::Buffer gray(w*h);
    gray.Length(w*h);
    auto dst=gray.data();
    for(unsigned y=0;y<h;++y){
        auto row=image.data.data()+((2*y+1)*image.height/(2*h))*image.width;
        for(unsigned x=0;x<w;++x){
            auto pixel=row[(2*x+1)*image.width/(2*w)];
            *dst++=uint8_t((77*((pixel>>16)&255)+150*((pixel>>8)&255)+29*(pixel&255))>>8);
        }
    }
    auto bitmap=SoftwareBitmap::CreateCopyFromBuffer(gray,BitmapPixelFormat::Gray8,w,h);
    auto detector=FaceDetector::CreateAsync().get();
    auto faces=detector.DetectFacesAsync(bitmap).get();
    float total=0,weight=0;
    for(auto face:faces){
        auto b=face.FaceBox();
        float area=float(b.Width*b.Height);
        total+=area*(b.Y+.43f*b.Height);weight+=area;
    }
    if(weight>0)image.subjectY=total/(weight*h);
}catch(const winrt::hresult_error&){
    // Optional components can be missing on Windows N. Keep the artwork.
}

App::ArtistPhoto App::artistPhoto(const yt::Entry& source,View image)const{
    return {source.id.empty()?0:stableId(L"ytart:"+source.id),image.empty()?View(source.image):image};
}
// A chooser owns only the addresses of the portraits it has asked for.
// Returned images share the normal artwork cache with the artist page.
struct App::CreditPhotos {
    std::map<Str,Ids> local;
    std::unordered_map<Id,Str> urls;
    std::stop_source request;
    unsigned active{};
    ~CreditPhotos(){request.request_stop();}
};
App::ArtistPhoto App::creditPhoto(const ArtistCredit& credit,const Track* track,
                                  std::shared_ptr<CreditPhotos>& photos,bool onScreen){
    if(!track||credit.name.empty())return {};
    if(track->music())return channelPhoto(credit.channel,credit.name,photos,onScreen);
    if(track->online())return {};
    if(!photos){
        if(!onScreen||previewScope)return {};
        photos=std::make_shared<CreditPhotos>();
        // A guest's own release can supply a portrait in a different folder.
        for(auto& c:track->credits)photos->local.try_emplace(c.name);
        for(auto id:std::span{all}.first(std::min<size_t>(all.size(),1024))){
            auto t=song(id);
            if(!t||t->online()||id==track->id||t->credits.size()>1)continue;
            auto match=photos->local.find(t->artist);
            if(match!=photos->local.end()&&match->second.size()<8)match->second.push_back(id);
        }
        for(auto& entry:photos->local)entry.second.push_back(track->id);
    }
    auto match=photos->local.find(credit.name);
    if(match==photos->local.end())return {};
    return artistPhoto(match->second);
}
App::ArtistPhoto App::channelPhoto(const Str& channelId,View name,std::shared_ptr<CreditPhotos>& photos,bool onScreen){
    if(channelId.empty())return {};
    Id id=stableId(L"ytart:"+channelId);
    if(!photos){
        if(!onScreen||previewScope||canvas.imageSize(id))return {id};
        photos=std::make_shared<CreditPhotos>();
    }
    if(auto it=photos->urls.find(id);it!=photos->urls.end())return {id,it->second,{},false};
    if(!onScreen||previewScope||photos->active>=2||canvas.imageSize(id)||pending.contains(id)||pending.size()>=32)return {id};
    // Only resolve visible, linked YouTube Music credits. Never guess a
    // channel from a name or submit local file metadata to the service.
    yt::Entry channel{yt::Kind::Channel,channelId,Str(name)};
    if(!channel.valid())return {};
    auto key=stableId(L"credit:"+channelId);
    if(!pending.insert(key).second)return {id};
    ++photos->active;
    photos->urls.emplace(id,Str{});
    // A visible credit is the target of a deliberate interaction. Keep it
    // ahead of the thumbnails still loading for the page underneath.
    artworkWorkers[id%artworkWorkers.size()].enqueueInteractive([this,id,key,channel=std::move(channel),
            owner=std::weak_ptr(photos),stop=photos->request,exit=operations.get_token()]()mutable{
        std::stop_callback cancel(exit,[&]{stop.request_stop();});
        Str image;
        try{
            if(!stop.stop_requested())image=provider->get({yt::Page::Details,{},channel},stop.get_token()).image;
        }catch(const std::exception&){/* Keep the initial and allow opening the artist. */}
        post([this,id,key,owner,image=std::move(image)]()mutable{
            pending.erase(key);
            if(auto view=owner.lock()){
                --view->active;
                view->urls[id]=std::move(image);
            }
        });
    },true);
    return {id};
}
App::ArtistPhoto App::artistPhoto(const Ids& ids)const{
    ArtistPhoto photo;
    // Keep the portrait independent from the fallback sleeve. A missing
    // album cover must not stop the artist photo loading on the next frame.
    photo.members=ids;
    for(size_t i=0;i<std::min<size_t>(ids.size(),8);++i){
        auto it=tracks.find(ids[i]);if(it==tracks.end())continue;
        auto& track=it->second;
        if(noArt.contains(ids[i])||(track.online()&&track.links().image.empty()))continue;
        // A shared sleeve is not a portrait of each credited artist. Keep
        // those folders in members for artist.jpg, even without a solo track.
        if(track.credits.size()<=1){photo.id=ids[i];break;}
    }
    return photo;
}

// A page and the artist currently being peeked at can be different.
// Keep each palette warm while the list scrolls or the player changes.
Theme App::artistTheme(View name,ArtistPhoto photo){
    if(canvas.bigSur)return theme;
    auto& cached=artistPalettes[previewControls?1:0];
    auto artistKey=stableId(name);
    bool same=cached.artist==artistKey&&cached.dark==dark&&cached.target.surface.a>0;
    auto it=seeds.end();
    if(!photo.members.empty())it=seeds.find(portraitKey(name,photo.members));
    if(it==seeds.end())it=seeds.find(photo.id);
    auto color=it!=seeds.end()?it->second:same?cached.seed:artistSeed(name);
    auto progress=[&]{return std::clamp(float((clock-cached.changed)/.24),0.f,1.f);};
    if(!same||cached.seed!=color){
        auto next=portraitPalette(color,dark);
        auto prior=same?cached.previous.blend(cached.target,progress()):next;
        cached={artistKey,color,dark,prior,next,same&&!reduce?clock:clock-1};
    }
    float u=progress();
    if(u>=1||reduce)return cached.target;
    moving=true;
    return cached.previous.blend(cached.target,u*u*(3-2*u));
}

void App::applyArtistPageTheme(){
    if(dest.music&&dest.music->query.page==yt::Page::Details&&dest.music->query.source.kind==yt::Kind::Channel){
        auto& page=*dest.music;
        auto& source=page.query.source;
        theme=artistTheme(page.result->title.empty()?source.title:page.result->title,artistPhoto(source,page.result->image));
    }else if(dest.page==Page::Collection&&dest.tab==Tab::Artists&&!dest.playlist){
        theme=artistTheme(dest.title,artistPhoto(items));
    }
}

App::ArtistColors App::artistImage(Rect r,View name,ArtistPhoto photo,ArtistLayout layout){
    bool hero=layout==ArtistLayout::Hero;
    auto edge=std::max(r.w,r.h)*scale;
    int size=artworkSize(edge,hero&&edge>1024);
    if(!photo.members.empty()){
        auto portrait=portraitKey(name,photo.members);
        auto cached=canvas.imageSize(portrait);
        if(!previewScope&&cached<size&&!pending.contains(portrait)&&!noArt.contains(portrait)&&pending.size()<32){
            // Collect distinct folders just once per load. A first album
            // without a portrait should not hide a later album's artist.jpg.
            std::vector<PortraitFolder> folders;
            auto collect=[&](const Track& track){
                if(track.online()||track.path.empty())return;
                auto folder=fs::path(track.path).parent_path();
                if(folder.empty())return;
                bool primary=track.credits.empty()||track.credits.front().name==name;
                auto found=std::ranges::find(folders,folder,&PortraitFolder::path);
                if(found!=folders.end())found->primary|=primary;
                else folders.push_back({std::move(folder),primary});
            };
            for(auto id:photo.members.first(std::min<size_t>(photo.members.size(),128))){
                if(auto t=song(id))collect(*t);
                if(folders.size()==8)break;
            }
            // A song opened directly has no artist collection yet. Include
            // other albums by the same lead, with bounded in-memory work.
            // The worker still reads only explicitly named artist files.
            if(layout==ArtistLayout::Row&&photo.members.size()==1&&!photo.id){
                int matches=0;
                for(auto id:std::span{all}.first(std::min<size_t>(all.size(),1024))){
                    if(id==photo.members.front())continue;
                    auto t=song(id);
                    if(!t||t->online())continue;
                    if((t->credits.empty()?t->artist:t->credits.front().name)!=name)continue;
                    collect(*t);
                    if(folders.size()==8||++matches==127)break;
                }
            }
            if(folders.empty())noArt.insert(portrait);
            else{
                pending.insert(portrait);
                auto readPortrait=[this,portrait,folders=std::move(folders),artist=Str(name),size]{
                    auto pixels=localPortrait(folders,artist,size);
                    if(size>=512)framePortrait(pixels);
                    post([this,portrait,size,pixels=std::move(pixels)]()mutable{
                        pending.erase(portrait);
                        if(!pixels.width){noArt.insert(portrait);return;}
                        uploadArt(portrait,pixels,size);
                        seeds[portrait]=pixels.seed;
                    });
                };
                // A focused portrait should not queue behind an entire
                // scrolling shelf of thumbnails on the artwork worker.
                if(hero||(previewControls&&layout==ArtistLayout::Row))
                    pictures.enqueueInteractive(std::move(readPortrait),true);
                else pictures.enqueue(std::move(readPortrait));
            }
        }
        if(cached)photo.id=portrait;
    }
    auto pigment=Color::rgb(artistSeed(name));
    if(auto it=seeds.find(photo.id);it!=seeds.end())pigment=Color::rgb(it->second);
    auto baseColor=hero?theme.surface:mix(Color::rgb(0x07060c),pigment,.20f);
    auto accent=hero?theme.accent:mix(pigment,white,.34f);
    bool row=layout==ArtistLayout::Row;
    if(hero){
        // The last pixel is the same live background as the song list.
        // Anchor the ramp to the caption on short and wide windows alike.
        float start=previewControls?r.h*.105f:std::clamp(r.h*.5f-100.f,r.h*.10f,r.h*.31f);
        // In a preview, clear busy artwork behind the name and controls
        // with one continuous opacity ramp into the tinted sheet.
        float end=previewControls?std::clamp(r.h-112.f,r.h*.50f,r.h*.66f):r.h;
        canvas.fadeMask({r.x,r.y+start,r.w,end-start});
    }else if(row&&previewControls){
        canvas.fadeMask({r.x+r.w*.54f,r.y,r.w*.46f,r.h},true);
    }
    auto id=photo.id;
    bool hasImage=false;
    if(id){
        auto big=id|0x8000000000000000ull;
        if(canvas.imageSize(id)<size&&!canvas.imageSize(big)){
            if(!photo.url.empty())queueMusicCover(id,photo.url,size,false,photo.browse,size>=512);
            else if(tracks.contains(id))queueCover(id,size,false);
        }
        auto key=canvas.imageSize(big)?big:id;
        float focusY=lift::portraitCrop(canvas.subjectY(key),canvas.imageAspect(key),r,hero);
        if(layout==ArtistLayout::Row&&canvas.subjectY(key)<0)focusY=.18f;
        if(canvas.imageSize(key))hasImage=drawArt(key,r,0,focusY);
    }
    if(!hasImage){
        canvas.gradient(r,0,mix(pigment,baseColor,.19f),baseColor);
        float d=std::min(r.w,r.h);
        canvas.glow({r.cx()-d*.76f,r.y-d*.36f,d*1.52f,d*1.12f},accent.alpha(.58f));
        if(!name.empty()&&(layout!=ArtistLayout::Tile||r.h>=102)){
            auto len=1u+unsigned(name.size()>1&&name[0]>=0xd800&&name[0]<=0xdbff);
            auto space=hero?r.h-107-1.35f*std::clamp(r.h*.138f,28.f,52.f):layout==ArtistLayout::Row?r.h:r.h*.59f;
            if(space>18)canvas.text(name.substr(0,len),{r.x,r.y,r.w,space},
                std::min(d*.41f,space*.69f),white.alpha(.59f),790,Mid);
        }
    }
    if(hero||(row&&previewControls)){
        canvas.unmask();
        return {baseColor,accent};
    }
    if(row){
        auto fade=Rect{r.x+.55f*r.w,r.y,.45f*r.w,r.h};
        canvas.gradient(fade,0,baseColor.alpha(0),baseColor,fade.r(),fade.y);
        return {baseColor,accent};
    }
    auto from=r.y+r.h*.31f;
    canvas.gradient({r.x,from,r.w,r.b()-from},0,baseColor.alpha(0),baseColor,true);
    return {baseColor,accent};
}

void App::artistTile(Control& n,Rect bounds,View name,View info,ArtistPhoto photo,bool topResult,
                     std::optional<groups::Corners> outline){
    float h=n.hover.unit(),p=n.press.unit(),on=n.select.unit();
    // A grouped portrait keeps its edges in place. Press feedback and the
    // selected checkmark stay inside the same mask as the photograph.
    if(outline)n.connected=true;
    auto b=outline?bounds:bounds.inset(1.7f*p);
    if(b.w<4||b.h<4)return;
    float radius=std::min({b.w*.5f,b.h*.5f,topResult?26.f:20.f+3*h-5*p});
    if(canvas.bigSur)canvas.mask(b,sur::tileRadius(b));
    else if(outline)canvas.mask(b,*outline);
    else canvas.mask(b,radius);
    bool shortTile=b.h<102;
    if(shortTile&&b.w>=164){
        // A shallow result cannot crop a landscape-wide slice out of a
        // face. Let the portrait fill the left edge and blend into the row.
        Rect image{b.x,b.y,std::min(b.w*.38f,b.h*1.57f),b.h};
        n.artwork=screen(image).intersect(hitClip);
        if(previewControls)canvas.box(b,0,previewFill(theme.high));
        canvas.clip(image);
        auto colors=artistImage(image,name,photo,ArtistLayout::Row);
        canvas.unclip();
        if(!previewControls)canvas.box({image.r()-.5f,b.y,b.r()-image.r()+.5f,b.h},0,colors.shade);
        auto ink=previewControls?theme.ink:white;
        bool meta=!info.empty()&&info!=name&&b.h>=49;
        float x=image.r()+4;
        Rect line{x,b.cy()-(meta?22.f:12.f),b.r()-x-44,24};
        titleLine(n,name,line,16,ink,710);
        if(meta)canvas.text(info,line.move(0,21),13,ink.alpha(.8f),520);
        canvas.icon(ic::chevron_right,{b.r()-42+2*h,b.y,38,b.h},21,previewControls?theme.sub:colors.accent);
        canvas.unmask();
        if(on>0&&!previewControls&&!outline)focusLayer(b,radius,colors.accent.alpha(on),3,1.5f);
        if(outline)groupTile(b,*outline,{},n,ink);
        else state(n,b,radius,ink);
        return;
    }
    n.artwork=screen(b).intersect(hitClip);
    auto colors=artistImage(b.inset(-3*h),name,photo,ArtistLayout::Tile);
    float fontSize=topResult?std::clamp(b.h*.134f,21.f,32.f):b.w<170?15.f:17.f;
    float line=fontSize*1.38f;
    bool meta=!info.empty()&&info!=name;
    float bottom=shortTile?4.f:topResult?16.f:11.f;
    float lift=meta?21.f:0.f;
    Rect caption{b.x+9,b.b()-line-bottom-lift,b.w-18,line};
    if(b.w>52){
        float textWidth=canvas.text(name,caption,fontSize,white,740,Mid,0,false,-.25f);
        n.caption=screen(caption.center(std::min(caption.w,textWidth),caption.h));
        n.captionSize=fontSize*pose.scale;n.captionWeight=740;
        if(meta)canvas.text(info,{caption.x,caption.b(),caption.w,21},13,white.alpha(.81f),535,Mid);
    }
    if(topResult){
        canvas.text(L"Top result",{b.x+20,b.y+12,b.w-84,32},14,white,660);
    }
    float shown=topResult?1.f:std::max(on,h);
    if(shown>.01f&&!shortTile&&b.w>80){
        auto check=Rect{b.r()-45,b.y+11,34,34}.move(0,5*(1-shown));
        canvas.box(check,17,mix(colors.shade,colors.accent,on).alpha(.90f*shown));
        canvas.icon(n.selected?ic::check:ic::arrow_forward,check,19,mix(white,colors.shade,on).alpha(shown),true);
    }
    canvas.unmask();
    if(on>0&&!previewControls&&!outline)focusLayer(b,radius,colors.accent.alpha(on),3,1.5f);
    if(outline)groupTile(b,*outline,{},n,white);
    else state(n,b,radius,white,false);
}

void App::artistCaption(Rect photo,View name,View info,ArtistColors colors){
    float size=std::clamp(photo.h*.138f,28.f,52.f);
    float room=photo.w-48;
    float width=canvas.text(name,{0,0,4096,84},size,{},820,Mid,0,false,-.95f);
    if(width>room)size=std::max(21.f,size*room/width);
    auto height=size*1.35f;
    auto base=photo.b()-107;
    canvas.text(name,{photo.x+24,base-height,room,height},size,mix(theme.ink,colors.accent,.32f),820,Mid,0,false,-.95f);
    canvas.text(info,{photo.x+24,base,room,23},photo.w>600?15.f:13.5f,theme.ink.alpha(.87f),560,Mid);
}

void App::artistButtons(Rect strip,std::span<const Part> parts,ArtistColors colors){
    if(parts.empty()||parts.size()>groups::capacity)return;
    float gap=strip.w>440?13.f:9.f;
    // Keep the primary action on the portrait axis even when the queue
    // is empty or a listening-room guest has fewer secondary actions.
    auto primary=std::ranges::find(parts,Tone::Filled,&Part::tone);
    auto width=[](size_t n){return n?46.f*n+groups::gap*(n-1):0.f;};
    auto secondary=[&](float x,std::span<const Part> row){
        if(row.empty())return;
        Rect group{x,strip.cy()-23,width(row.size()),46};
        if(row.size()==1){
            auto& a=row.front();
            auto fill=mix(theme.high,theme.ink,.065f).alpha(.73f);
            button(a.action,group,a.icon,a.name,fill,colors.accent,21,23,true,a.checked);
        }else{
            std::array<Part,groups::capacity> icons{};
            for(size_t i=0;i<row.size();++i){
                icons[i]=row[i];icons[i].caption=false;icons[i].weight=1;icons[i].filled=true;
            }
            connected(group,std::span(icons).first(row.size()));
        }
    };
    if(primary==parts.end()){
        secondary(strip.cx()-width(parts.size())*.5f,parts);
        return;
    }
    auto left=parts.first(primary-parts.begin()),right=parts.subspan(left.size()+1);
    auto main=strip.center(60,60);
    secondary(main.x-gap-width(left.size()),left);
    button(primary->action,main,primary->icon,primary->name,colors.accent,theme.onAccent,27,30,true,primary->checked);
    secondary(main.r()+gap,right);
}

float App::artistPage(View name){
    auto online=bool(dest.music);
    auto catalog=dest.music.get();
    bool hasSongs=online?catalog->hasTracks:!items.empty();
    bool limited=online&&(!catalog->result->more.empty()||catalog->result->limited);
    float height=lift::artistHeight(mainRect)+pageContent().y-mainRect.y;
    Rect hero{mainRect.x,mainRect.y,mainRect.w,height};
    bool section=!online||(!catalog->result->rows.empty()&&
                 (catalog->lines.empty()||!catalog->lines.front().header));
    float bottom=hero.b()+12+(section?42.f:0.f);
    if(canvas.bigSur){
        barBack=true;
        if(online)barTools=Tools::Catalog;
    }
    if(screen({hero.x,hero.y,hero.w,bottom-hero.y}).b()<=scroller.y)return bottom;
    auto photo=online?artistPhoto(catalog->query.source,catalog->result->image):artistPhoto(items);
    Str info;
    if(online){
        info=catalog->result->subtitle;
        if(info.empty()||info==name)info=catalog->query.source.subtitle;
        if(info.empty()||info==name)info=L"YouTube Music";
    }else{
        info=grouping?L"Gathering songs…":std::format(L"{} {}",items.size(),items.size()==1?L"song":L"songs");
        if(collectionSeconds>0)info+=L"  ·  "+timeText(collectionSeconds);
    }
    auto hit=hero;
    if(hasSongs)hit.h-=74;
    auto& n=node(online?Action{A::MusicCopyLink,0,-1}:Action{A::PlayAll,1},hit,
                 online?L"Copy link":L"Play collection");
    n.disabled=online?!catalog->query.source.valid():!hasSongs;
    n.status=name;n.artwork=screen(hero).intersect(hitClip);
    ArtistColors colors;
    {
        LiftOrigin origin(*this,n);
        canvas.clip(hero);
        colors=artistImage(hero,name,photo,ArtistLayout::Hero);
        artistCaption(hero,name,info,colors);
        if(online)canvas.icon(ic::content_copy,{hero.r()-62,hit.b()-46,42,42},21,theme.ink.alpha(.83f));
        if(keyboard&&focus==n.key)focusLayer(hit,25,theme.ink,2,4);
        canvas.unclip();
    }
    if(!canvas.bigSur)button(A::Back,{hero.x+18,pageContent().y+16,44,44},ic::arrow_back,L"Back",colors.shade.alpha(.73f),theme.ink,22);
    if(online&&!canvas.bigSur)musicTools({hero.r()-158,pageContent().y+17,136,42},Tone::Soft,catalog->busy);
    if(hasSongs){
        Part parts[]={
            {online?A::MusicPlay:A::PlayAll,ic::play_arrow,online?L"Play":L"Play all"},
            {online?A::MusicShuffle:A::ShuffleAll,ic::shuffle,L"Shuffle",false,Tone::Filled},
            {A::QueueArtist,ic::queue_music,limited?L"Add loaded songs to queue":L"Add all to queue"}
        };
        artistButtons({hero.x,hero.b()-74,hero.w,62},std::span(parts).first(together.guest()?2:3),colors);
    }
    if(section)canvas.text(online?L"Music":L"Songs",{hero.x+26,hero.b()+7,hero.w-52,40},21,theme.ink,730);
    return bottom;
}
}
