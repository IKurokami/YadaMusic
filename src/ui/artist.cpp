// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/lift.h"
#include "ui/folder_motion.h"
#include "ui/record_motion.h"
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
    if(canvas.bigSur){radius=sur::tileRadius(b);canvas.mask(b,radius);}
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
        animatedIcon(n,ic::chevron_right,{b.r()-42+2*h,b.y,38,b.h},21,previewControls?theme.sub:colors.accent);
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
        animatedIcon(n,n.selected?ic::check:ic::arrow_forward,check,19,mix(white,colors.shade,on).alpha(shown),true);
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

// Album and channel shelves share the carousel physics with Home. Their
// height stays fixed so a resize cannot invalidate the catalog line index.
float App::artistReleases(float y,int section){
    const auto group=section>=0?&dest.music->result->shelves[section]:nullptr;
    auto& strip=*carousel(section);
    const int count=int(group?group->count:artistAlbums.size());
    const float x=mainRect.x+24,w=mainRect.w-48;
    const float gap=canvas.bigSur?16.f:13.f;
    const float capacity=(w+gap)/(156+gap);
    const int cols=std::max(2,int(group?std::ceil(capacity):std::round(capacity)));
    const float pitch=(w+gap)/cols,side=pitch-gap;
    const float height=group?CatalogPage::cardBand:side+95;
    const float bottom=y+height;
    strip.bounds={};
    if(screen({x,y,w,height}).intersect(scroller).h<1)return bottom;
    strip.columns=cols;strip.count=count;strip.maxStep=std::max(0,count-cols);
    strip.stride=pitch;strip.viewWidth=w;strip.cardWidth=side;strip.expressive=false;
    strip.offset.bounds(strip.maxStep*pitch,w,reduce);
    const View label=group&&!group->title.empty()?View(group->title):group?catalogKind(dest.music->result->rows[group->first].kind):View(L"Albums");
    float right=x+w;
    if(strip.maxStep){
        right-=82;
        auto prev=group?Action{A::MusicScroll,Id(section),1-cols}:Action{A::Rotate,0};
        auto next=group?Action{A::MusicScroll,Id(section),cols-1}:Action{A::Rotate,1};
        connected({right,y,82,36},{
            {prev,ic::chevron_left,L"Previous in "+Str(label),false,Tone::Surface,false,1,strip.offset.goal()<=.1},
            {next,ic::chevron_right,L"Next in "+Str(label),false,Tone::Surface,false,1,strip.offset.goal()>=strip.offset.maximum()-.1}
        });
    }
    if(group&&group->more.valid()){
        right-=96;
        pill({A::MusicShelf,Id(section)},{right,y,86,36},0,L"View all",theme.high,theme.ink,false,13);
    }
    canvas.text(label,{x+2,y,right-x-8,36},21,theme.ink,730);
    Rect band{x,y+44,w,side+39};
    strip.bounds=screen(band).intersect(scroller);
    if(strip.bounds.h<=0)return bottom;
    auto prior=hitClip;hitClip=prior.intersect(strip.bounds);
    canvas.clip(band);
    const float offset=strip.offset.get();
    int first=std::max(0,int(offset/pitch));
    for(int i=first;i<std::min(count,first+cols+2);++i){
        const int slot=group?int(group->first)+i:i;
        const auto e=group?&dest.music->result->rows[slot]:nullptr;
        auto id=e?stableId(L"ytart:"+e->id):artistAlbums[i];
        auto t=e?nullptr:song(id);
        if(!e&&!t)continue;
        const auto& name=e?e->title:t->album;
        Rect card{x+i*pitch-offset,band.y,side,side+34};
        if(card.x>=band.r()||card.r()<=x)continue;
        auto& n=node({e?A::MusicRow:A::OpenAlbum,id,slot},card,name+L" · "+Str(e?catalogKind(e->kind):View(L"Album")));
        LiftOrigin origin(*this,n);
        auto over=reduce?0.f:n.hover.unit(),press=reduce?0.f:n.press.unit();
        Rect photo{card.x,card.y+3,side,side};
        photo=photo.move(0,-3*over).inset(2*press);
        float radius=canvas.bigSur?8:16;
        if(e&&e->kind==yt::Kind::Channel){
            canvas.mask(photo,side*.5f);
            artistImage(photo,name,{id,e->image},ArtistLayout::Row);
            canvas.unmask();
            n.artwork=screen(photo).intersect(hitClip);
        }else albumCard(n,id,e?View(e->image):View{},photo,radius,0,e!=nullptr);
        if(keyboard&&focus==n.key)focusLayer(photo,radius,theme.accent,2,-2);
        titleLine(n,name,{card.x+1,card.y+side+6,side-2,23},14,mix(theme.ink,theme.accent,over),650);
    }
    canvas.unclip();hitClip=prior;
    return bottom;
}

namespace {
constexpr Id looseDisc=0x59414441565000ddull;
// Cut the disc from the plinth once, on the artwork worker. The original
// bitmap also contains wood and hardware that should never move with it.
Pixels isolateRecord(const Pixels& source){
    if(!source.width||!source.height)return {};
    const float unit=source.width/1494.f;
    const int n=int(936*unit),x0=int(104*unit),y0=int(45*unit);
    Pixels out{UINT(n),UINT(n),std::vector<uint32_t>(n*n)};
    if(x0+n>int(source.width)||y0+n>int(source.height))return {};
    for(int y=0;y<n;++y)for(int x=0;x<n;++x){
        const float a=x+.5f-n*.5f,b=y+.5f-n*.5f;
        const float alpha=std::clamp(n*.5f-std::sqrt(a*a+b*b),0.f,1.f);
        if(alpha<=0)continue;
        const uint32_t pixel=source.data[(y+y0)*source.width+x+x0];
        auto channel=[&](int shift){return uint32_t(((pixel>>shift)&255)*alpha)<<shift;};
        out.data[y*n+x]=alpha>=1?pixel:channel(24)|channel(16)|channel(8)|channel(0);
    }
    return out;
}
}

bool App::validRecord(Action a)const{
    if(!artistDetailPage()||mainRect.w<400||a.slot<0||!a.arg||modal||together.guest()||roomSearch())return false;
    if(a.type==A::Select&&!dest.music)
        return size_t(a.slot)<items.size()&&items[a.slot]==a.arg&&tracks.contains(a.arg);
    if(a.type!=A::MusicRow||!dest.music||!dest.music->result)return false;
    const auto& rows=dest.music->result->rows;
    return size_t(a.slot)<rows.size()&&rows[a.slot].track()&&stableId(L"ytm:"+rows[a.slot].id)==a.arg;
}

// Album photograph, coloured edge and track-specific print. Keep the metal
// spindle stationary even though the paper label rotates with the record.
void App::recordLabel(Rect label,Id id,View caption,float degrees){
    const float x=label.cx(),y=label.cy(),r=label.w*.5f;
    const auto printKey=uint32_t((id^stableId(caption))*0x9e3779b97f4a7c15ull>>32);
    constexpr uint32_t paper[]={0xffb867,0xff777a,0x68e3cc,0xffda6a,0x94caff,0xd5a1ff,0xff91bb,0xa9e575};
    const auto dye=Color::rgb(paper[printKey%8]);
    const auto ink=Color::rgb(0x151217);
    canvas.circle(x,y,r+1,ink);
    {
        folder::Turn rotate(canvas,label,degrees);
        canvas.circle(x,y,r,dye);
        const auto full=id|(Id(1)<<63);
        const auto coverKey=canvas.imageSize(id)?id:full;
        const auto photo=label.inset(.055f*r);
        canvas.mask(photo,photo.w*.5f);
        if(!canvas.image(coverKey,photo)){
            canvas.gradient(photo,0,dye,Color::rgb(paper[(printKey/8+3)%8]));
            for(int i=0;i<6;++i)
                canvas.arc(x+r*.49f,y-r*.37f,r*(.36f+i*.21f),0,float(vinyl::tau),.084f*r,ink.alpha(.51f));
        }
        canvas.gradient(photo,0,ink.alpha(.02f),ink.alpha(.64f),true);
        canvas.box({x-r,y+r*.18f,2*r,.48f*r},0,dye.alpha(.92f));
        if(r>17)canvas.text(caption,{x-.84f*r,y+.18f*r,1.68f*r,.48f*r},r*.25f,ink,780,Mid);
        for(int i=0;i<2+int(printKey%5);++i)
            canvas.line(x-r*.73f+i*r*.087f,y-r*.83f,x-r*.73f+i*r*.087f,y-r*.32f,.048f*r,dye);
        canvas.unmask();
        canvas.arc(x,y,r*.97f,0,float(vinyl::tau),.8f,white.alpha(.55f));
    }
    canvas.circle(x,y,r*.133f,ink);
    canvas.circle(x,y,r*.085f,Color::rgb(0xb7aea2));
    canvas.circle(x-r*.022f,y-r*.032f,r*.046f,white);
}

void App::movingRecord(){
    auto& deck=turntable;
    auto& hand=deck.hand;
    const bool held=drag.type==Drag::Type::Record;
    if(!held&&!hand.dropped&&!hand.returning){hand={};return;}
    auto tray=deck.platter;
    if(hand.dropped&&(!deck.visible||clock-hand.released>3||reduce||
       (hand.landed&&(!deck.exchange.active()||deck.exchange.phase>=.90f||current!=hand.song.arg)))){
        hand={};return;
    }
    if(!hand.photo.empty()&&!canvas.imageSize(hand.song.arg)&&!pending.contains(hand.song.arg))
        queueMusicCover(hand.song.arg,hand.photo,192,false,false);
    const bool target=held&&deck.accepts(drag.lastX,drag.lastY);
    const float landing=hand.landed?vinyl::ease((deck.exchange.phase-.47f)/.42f):0;
    const float size=tray.w>0?tray.w:std::min(240.f,mainRect.w*.24f);
    hand.lift.to(hand.returning?0:1);
    hand.magnet.to(target||hand.dropped?1:0);
    const float lock=hand.dropped?1:hand.magnet.unit()*.36f;
    const float clearance=hand.dropped?size*.25f*(1-landing):0.f;
    const float tx=hand.returning?hand.origin.cx():std::lerp(drag.lastX,tray.cx()+clearance,lock);
    const float ty=hand.returning?hand.origin.cy():std::lerp(drag.lastY,tray.cy()-size*.13f*(1-landing),lock);
    hand.x.to(tx);hand.y.to(ty);
    const Token follow=held?Token{4900,.94}:Token{320,.93};
    tick(hand.x,follow,.05);tick(hand.y,follow,.05);
    tick(hand.lift,{225,.80});tick(hand.magnet,{200,.94});
    if(hand.returning&&!hand.lift.active()){hand={};return;}
    moving=true;
    const float lift=hand.lift.unit();
    const float d=std::lerp(hand.origin.w,size*(.56f+(.39f+.05f*landing)*hand.magnet.unit()),lift);
    const float x=std::lerp(hand.x.get(),tray.cx(),landing),y=std::lerp(hand.y.get(),tray.cy(),landing);
    const auto disc=Rect{x-d*.5f,y-d*.5f,d,d};
    const auto shadow=Color::rgb(0x08090e);
    const auto prior=pose;
    place({});
    if(held&&deck.visible){
        auto accent=target?white:theme.accent;
        canvas.arc(tray.cx(),tray.cy(),size*.51f,0,float(vinyl::tau),target?3.f:2.f,accent.alpha(.86f));
        Rect note{tray.cx()-74,tray.cy()-size*.5f-34,148,28};
        note.y=std::max(note.y,pageContent().y);
        canvas.box(note,14,shadow.alpha(.86f));
        canvas.text(target?L"Release to play":L"Drop on turntable",note,13,white,670,Mid);
    }
    for(int i=0;i<4;++i)canvas.circle(x,y+(7+i*2)*lift*(1-landing),d*.5f+i*lift,shadow.alpha(.135f));
    canvas.circle(x,y,d*.5f,shadow);
    if(!canvas.image(looseDisc,disc))
        for(int i=0;i<7;++i)canvas.arc(x,y,d*(.24f+i*.036f),0,float(vinyl::tau),1,white.alpha(.17f));
    recordLabel(disc.center(d*.351f,d*.351f),hand.song.arg,hand.title,std::lerp(-12+18*lift,deck.needle.tilt,landing));
    // The sleeve holds the trailing edge during the first few centimetres
    // of extraction. Let the row keep its normal crop after separation.
    const float overlap=std::hypot(x-hand.origin.cx(),y-hand.origin.cy());
    if(overlap<(d+hand.origin.w)*.52f&&hand.origin.w>0){
        const auto key=canvas.imageSize(hand.song.arg)?hand.song.arg:hand.song.arg|(Id(1)<<63);
        canvas.image(key,hand.origin,canvas.bigSur?6:11);
    }
    place(prior);
}

// The sleeve, pickup, motor and the neighbouring controls have their own
// spring responses. Never rotate the window reflection with the grooves.
void App::artistRecord(Rect area,View name,ArtistColors colors,Control& control,Id coverId,View url,bool live){
    auto& deck=turntable;
    const bool engaged=hot==control.key||(keyboard&&focus==control.key);
    const bool grabbing=drag.type==Drag::Type::Tonearm&&drag.cueTrack==coverId;
    if(deck.hand.dropped&&deck.hand.landed&&deck.hand.song.arg!=coverId)deck.hand={};
    const bool activeDisc=live&&playing;
    auto& change=deck.exchange;
    if(!deck.stamp||reduce||previewScope){
        change={};
    }else if(deck.incoming!=coverId){
        // Playback stays responsive. Only the physical exchange is staged.
        change.select();
        deck.cued=false;
    }
    auto& hand=deck.hand;
    if(hand.dropped&&live&&coverId==hand.song.arg&&!hand.landed){
        hand.landed=true;
        if(!reduce)change.phase=0;
    }
    deck.incoming=coverId;
    if(change.active()){
        const auto previousPhase=change.phase;
        change.advance(std::clamp(dt,0.,1./30.)*(hand.landed?1.35:1.15));
        if(previousPhase<.5f&&change.phase>=.5f)deck.angle=0;
        moving=true;
    }
    if(!deck.mounted||(change.phase>=.60f&&deck.mounted!=coverId)){
        deck.mounted=coverId;deck.mountedImage=url;deck.mountedTitle=control.status;
        if(!change.active())deck.angle=0;
    }
    if(!live||playing)deck.cued=false;
    const bool placing=hand.landed&&change.phase>=.5f&&change.phase<.90f;
    const float away=change.away(),opening=change.open(),elevation=change.lift();
    const bool seated=change.phase>=.90f;
    const bool spinning=activeDisc&&seated;
    const bool pointed=live&&length>0&&engaged&&deck.needle.hit(mx,my,false)&&!change.active();
    deck.touch.to(grabbing||pointed);
    tick(deck.touch,{320,.84});
    const float hover=reduce?0.f:control.hover.unit();
    const auto bounds=screen(area);
    const auto follow=[&](float delta,float extent){
        return !reduce&&engaged&&!keyboard?std::clamp(2*delta/extent,-1.f,1.f):0.f;
    };
    deck.lightX.to(follow(mx-bounds.cx(),bounds.w));
    deck.lightY.to(follow(my-bounds.cy(),bounds.h));
    deck.sleeve.to(!reduce&&engaged);
    // A seek or a song change lifts the stylus before it crosses grooves.
    // Ordinary playback advances continuously without triggering the cue.
    const float progress=live&&length>0?std::clamp(float(position/length),0.f,1.f):0.f;
    const float error=std::abs(progress-deck.glide.get());
    if(!deck.stamp||!deck.arm.x)deck.glide.jump(progress);
    else deck.glide.to(progress);
    deck.motor.to(spinning&&!reduce);
    deck.arm.to((activeDisc||deck.cued)&&seated);
    deck.caption.to(engaged&&!reduce);
    deck.impact.to(0);
    tick(deck.lightX,{180,.9});tick(deck.lightY,{165,.9});
    tick(deck.sleeve,{210,.74});
    tick(deck.glide,{78,1});
    tick(deck.motor,{change.active()?180.:spinning?43.:14.,1});
    tick(deck.arm,{change.active()?480.:68.,1});
    tick(deck.caption,{145,.86});tick(deck.impact,{310,.68});
    const auto travelAngle=vinyl::tracking(deck.glide.unit())*flow::smooth((deck.arm.unit()-.08f)/.85f);
    if(!grabbing)deck.placement.to(travelAngle);
    tick(deck.placement,{grabbing?2400.:change.active()?1400.:720.,1});
    const float travel=deck.arm.unit();
    const float cue=activeDisc?flow::smooth((error-.016f)/.09f):0.f;
    deck.lift.to(grabbing?1.f:std::max(cue,4*travel*(1-travel)));
    tick(deck.lift,{cue>.2f?900.:240.,.92});
    if(!reduce&&!previewScope&&deck.motor.unit()>0){
        if(deck.stamp>0)deck.angle=vinyl::spin(deck.angle,std::clamp(clock-deck.stamp,0.,.1),deck.motor.unit());
        moving=true;
    }
    deck.stamp=clock;
    const float bump=reduce?0.f:deck.impact.get()-.45f*control.press.unit();
    const auto black=Color::rgb(0x090606);
    const float dx=deck.lightX.get(),dy=deck.lightY.get();
    const float h=area.h;
    const float paper=h*(.782f+.13f*opening);
    const float reveal=deck.sleeve.get();
    const float flip=change.flip();
    // Ease back through the same angle when the replacement sleeve opens.
    const float shift=-flip;
    auto jacket=Rect{area.x+h*(.046f-.087f*reveal-.20f*opening),area.cy()-paper*.5f-h*(.022f+.037f*reveal),paper,paper};
    auto drawSleeve=[&]{
        folder::Turn turn(canvas,jacket,-8.f-3*reveal+.9f*bump+opening*5+shift*9);
        for(int i=1;i<=5;i++)
            canvas.box(jacket.move(2,5+4*reveal).inset(-i*1.4f),3,black.alpha(.09f));
        canvas.box(jacket.move(1,2),1,black.alpha(.78f));
        canvas.box(jacket.inset(-.7f),1,white.alpha(.66f));
        if(!deck.mountedImage.empty())musicCover(deck.mounted,deck.mountedImage,jacket,0,false,true);
        else if(deck.mounted)cover(deck.mounted,jacket,0);
        else canvas.box(jacket,0,colors.accent);
        if(deck.mounted!=coverId&&change.phase>.40f){
            const float mixIn=vinyl::ease((change.phase-.4f)/.2f);
            canvas.mask(jacket,0,mixIn);
            if(!url.empty())musicCover(coverId,url,jacket,0,false,true);
            else cover(coverId,jacket,0);
            canvas.unmask();
        }
        canvas.gradient(jacket,0,white.alpha(.15f+.05f*hover),black.alpha(.07f),true);
        canvas.line(jacket.x+3,jacket.y,jacket.x+3,jacket.b(),1,white.alpha(.21f));
        canvas.line(jacket.x+5,jacket.y,jacket.x+5,jacket.b(),1,black.alpha(.14f));
        if(opening>.01f){
            canvas.gradient({jacket.r()-paper*.054f,jacket.y,paper*.054f,paper},0,
                black.alpha(0),black.alpha(.36f*opening));
            canvas.line(jacket.r(),jacket.y+1,jacket.r(),jacket.b()-1,1.25f,white.alpha(.55f*opening));
        }
        if(hover>.01f&&!grabbing&&!pointed&&!change.active()){
            const float side=std::min(paper*.32f,50.f);
            auto icon=jacket.center(side,side).move(-paper*.15f,0);
            canvas.circle(icon.cx(),icon.cy(),side*.5f,black.alpha(.63f*hover));
            canvas.play(icon.inset(side*.24f),control.select.unit(),white.alpha(hover));
        }
    };
    // Move the jacket above the platter as the record clears the spindle.
    const float front=vinyl::ease(elevation*2+away*3);
    if(front<1)drawSleeve();
    control.artwork=screen(jacket).intersect(hitClip);
    // Decode on the artwork pool once per cache residency. Keep both parts
    // available offline and use the same pixel coordinates at every scale.
    auto prepare=[&](int resourceId,int edge){
        const Id key=0x5941444156500000ull+resourceId;
        if((!canvas.imageSize(key)||(resourceId==219&&!canvas.imageSize(looseDisc)))&&
           !noArt.contains(key)&&pending.insert(key).second){
            artworkWorkers[key%artworkWorkers.size()].enqueueInteractive([this,key,resourceId,edge]{
                auto res=FindResourceW(nullptr,MAKEINTRESOURCEW(resourceId),RT_RCDATA);
                auto data=res?LoadResource(nullptr,res):nullptr;
                auto bytes=data?static_cast<const char*>(LockResource(data)):nullptr;
                auto bitmap=bytes?decodeArtwork({bytes,SizeofResource(nullptr,res)},edge):Pixels{};
                auto disc=resourceId==219?isolateRecord(bitmap):Pixels{};
                post([this,key,edge,bitmap=std::move(bitmap),disc=std::move(disc)]()mutable{
                    if(!disc.data.empty())canvas.upload(looseDisc,std::move(disc),edge);
                    pending.erase(key);
                    if(bitmap.data.empty())noArt.insert(key);
                    else canvas.upload(key,std::move(bitmap),edge);
                    request();
                });
            },true);
        }
        return key;
    };
    deck.needle={};deck.platter={};
    const auto plinth=prepare(219,956),pickup=prepare(220,708);
    if(!canvas.imageSize(plinth)||!canvas.imageSize(pickup))return;
    const float u=h/1052.f;
    Rect base{area.r()-1494*u+1.6f*dx,area.y+1.3f*dy-2*hover+1.6f*bump,1494*u,h};
    const auto part=[&](float x,float y,float w,float height){
        return Rect{base.x+x*u,base.y+y*u,w*u,height*u};
    };
    const float lean=5.6f+.65f*dx-.75f*travel;
    const float rad=lean*float(vinyl::tau/360);
    const float c=std::cos(rad),s=std::sin(rad);
    auto project=[&](Rect point){
        const auto px=point.x-base.cx(),py=point.y-base.cy();
        return Rect{base.cx()+px*c-py*s,base.cy()+px*s+py*c,0,0};
    };
    const auto pivot=part(1222,279,0,0);
    const auto hinge=screen(project(pivot));
    const float sweep=deck.placement.get();
    deck.needle={hinge.x,hinge.y,u,lean,sweep};
    deck.platter=screen(project(part(579,503,0,0)).center(u*940,u*940));
    {
        folder::Turn tilt(canvas,base,lean);
        auto wood=part(40,16,1415,1017);
        for(int i=1;i<=7;++i)
            canvas.box(wood.move(3,6+i*1.25f).inset(-1.85f*i),i*2.f,black.alpha(.085f));
        canvas.gradient(wood.move(0,18*u),3,Color::rgb(0x6b432d),Color::rgb(0x2a1710));
        canvas.line(wood.x+3,wood.b()+14*u,wood.r()-3,wood.b()+14*u,.7f,black.alpha(.48f));
        canvas.image(plinth,base);
        const auto spindle=part(579,503,0,0);
        // Move only the vinyl. A rubber mat, bearing and spindle stay fixed
        // to the chassis as the previous record slips into the open jacket.
        const float px=jacket.cx()-base.cx(),py=jacket.cy()-base.cy();
        const float cx=std::lerp(spindle.x,base.cx()+px*c+py*s,away);
        const float cy=std::lerp(spindle.y,base.cy()-px*s+py*c,away)-h*.073f*elevation;
        const float scaleDisc=1+.041f*elevation-.054f*away;
        const float du=u*scaleDisc;
        auto discPart=[&](float x,float y,float w,float height){
            return Rect{cx+(x-579)*du,cy+(y-503)*du,w*du,height*du};
        };
        if(away>0||elevation>0||placing){
            const auto mat=part(572,513,0,0);
            const auto nickel=Color::rgb(0xa6a29b);
            canvas.circle(mat.x,mat.y,486*u,black);
            canvas.circle(mat.x,mat.y,479*u,Color::rgb(0x35363a));
            canvas.circle(mat.x,mat.y,469*u,Color::rgb(0x151517));
            for(int i=0;i<13;++i)
                canvas.arc(mat.x,mat.y,u*(115+26*i),0,float(vinyl::tau),u*5,white.alpha(.058f));
            canvas.circle(spindle.x,spindle.y,76*u,Color::rgb(0x242326));
            canvas.circle(spindle.x+3*u,spindle.y+6*u,18*u,black);
            canvas.circle(spindle.x,spindle.y,15*u,nickel);
            canvas.circle(spindle.x-4*u,spindle.y-5*u,7*u,white.alpha(.78f));
            if(!placing){
                const auto face=discPart(102,41,942,942);
                for(int i=1;i<=3;++i)
                    canvas.circle(face.cx()+4*elevation,face.cy()+h*.047f*elevation,face.w*.5f+i*elevation*2,black.alpha(.21f));
                canvas.circle(face.cx(),face.cy(),face.w*.5f+1,black);
                canvas.image(looseDisc,face);
            }
        }
        if(!placing){
            const auto record=change.phase<.5f?deck.mounted:coverId;
            const View caption=change.phase<.5f?View(deck.mountedTitle):View(control.status);
            const float angle=float(deck.angle);
            for(int i=0;i<3;++i)
                canvas.arc(cx,cy,du*(187+19*i),angle+i*2.0944f,.86f,.54f,white.alpha(.062f));
            recordLabel({cx-165*du,cy-165*du,330*du,330*du},record,
                        caption.empty()?name:caption,angle*float(360/vinyl::tau)+shift*15);
        }
        // A small enamel power lamp integrated in the walnut below the switch.
        const auto lamp=part(239,924,0,0);
        canvas.circle(lamp.x,lamp.y,10*u,black);
        if(spinning)canvas.glow(part(205,890,68,68),Color::rgb(0xff8a32).alpha(.81f));
        canvas.circle(lamp.x,lamp.y,6*u,Color::rgb(spinning?0xffce8a:0x67372a));

        const float lift=deck.lift.unit();
        const float ratio=vinyl::tubeScale*(1+lift*.013f);
        auto tube=part(1222-443*ratio,279-318*ratio,887*ratio,1774*ratio);
        {
            folder::Turn armShadow(canvas,pivot.move(3,4+lift*5),sweep);
            auto offset=pivot.move(3,4+lift*5);
            for(int i=0;i<4;++i){
                canvas.line(offset.x,offset.y-106*u,offset.x,offset.y+608*u,
                            (34+13*i)*u,black.alpha(.15f));
                canvas.box(tube.move(3,4+lift*5).center(53*u,92*u).move(-4*u,310*u).inset(-i),3,black.alpha(.12f));
            }
        }
        {
            folder::Turn swing(canvas,pivot,sweep);
            canvas.image(pickup,tube);
        }
        if(keyboard&&focus==control.key)focusLayer(wood,5,colors.accent,2,3);
    }
    if(front>0){
        if(front<1)canvas.mask(jacket.inset(-paper*.25f),0,front);
        drawSleeve();
        if(front<1)canvas.unmask();
    }
    if(deck.touch.unit()>.01f&&!change.active()){
        const auto a=(sweep+lean)*float(vinyl::tau/360);
        const auto tip=project(pivot);
        const float tx=tip.x-u*(646*std::sin(a)+10*std::cos(a));
        const float ty=tip.y+u*(646*std::cos(a)-10*std::sin(a));
        const float alpha=deck.touch.unit();
        canvas.circle(tx,ty,3,white.alpha(.9f*alpha));
        canvas.arc(tx,ty,9+3*alpha,0,float(vinyl::tau),1.4f,white.alpha(.86f*alpha));
        const auto time=grabbing&&scrub>=0?timeText(scrub)+L" / "+timeText(length):Str(L"Drag to seek");
        const float w=std::min(140.f,area.w-6);
        Rect bubble{std::clamp(tx-w*.5f,area.x,area.r()-w),ty-51-6*alpha,w,29};
        canvas.box(bubble,15,black.alpha(.86f*alpha));
        canvas.text(time,bubble,13,white.alpha(alpha),640,Mid);
    }
}

float App::artistPage(View name){
    const auto catalog=dest.music.get();
    const bool online=catalog!=nullptr;
    const bool songs=online?catalog->hasTracks:!items.empty();
    const bool limited=online&&(!catalog->result->more.empty()||catalog->result->limited);
    const float pad=std::clamp(mainRect.w*.047f,24.f,65.f);
    const float inset=pageContent().y-mainRect.y;
    const float bodyH=lift::artistHeight(mainRect);
    const float height=inset+bodyH;
    Rect hero{mainRect.x,mainRect.y,mainRect.w,height};
    const bool section=!online||(!catalog->result->rows.empty()&&
        (catalog->lines.empty()||!catalog->lines.front().header));
    const bool deck=songs&&hero.w>=400;
    barBack=true;
    const auto artistId=stableId(name);
    auto& state=turntable;
    if(state.artist!=artistId){state={};state.artist=artistId;}
    state.visible=deck&&screen(hero).b()>scroller.y;
    if(scroll.get()>height-inset-48)barTitle=name;
    // Elastic scrolling translates the page. Extend the portrait into
    // the exposed pixels while keeping the text and shelf at their anchors.
    if(screen(hero).b()>scroller.y){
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
        if(songs)hit.h-=74;
        auto& n=node(online?Action{A::MusicCopyLink,0,-1}:Action{A::PlayAll,1},hit,
                     online?L"Copy link":L"Play collection");
        n.disabled=online?!catalog->query.source.valid():!songs;
        n.status=name;n.artwork=screen(hero).intersect(hitClip);
        ArtistColors colors;
        {
            LiftOrigin origin(*this,n);
            auto backdrop=hero;
            float stretch=std::max(0.f,screen(hero).y-scroller.y);
            backdrop.y-=stretch;backdrop.h+=stretch;
            canvas.clip(backdrop);
            colors=artistImage(backdrop,name,photo,ArtistLayout::Hero);
            if(deck){
                canvas.gradient(backdrop,0,theme.surface.alpha(.9f),theme.surface.alpha(.18f),false);
            }else artistCaption(hero,name,info,colors);
            if(online&&!deck)animatedIcon(n,ic::content_copy,{hero.r()-62,hit.b()-46,42,42},21,theme.ink.alpha(.83f));
            if(keyboard&&focus==n.key)focusLayer(hit,25,theme.ink,2,4);
            canvas.unclip();
        }
        float controlsX=hero.x,controlsY=hero.b()-74,controlsW=hero.w;
        if(deck){
            // Refresh the association on playback or catalog changes, not
            // every animation frame. The collection itself remains in order.
            const auto count=online?catalog->result->rows.size():items.size();
            if(state.checked!=current||state.count!=count){
                const bool firstPlay=!state.ownsTrack&&state.record==current&&state.checked!=current;
                if(firstPlay&&state.stamp&&!state.exchange.active())state.exchange.select();
                state.checked=current;state.count=count;state.ownsTrack=false;
                if(online){
                    state.record=0;
                    for(size_t i=0;i<count;++i){
                        const auto& row=catalog->result->rows[i];
                        if(!row.track())continue;
                        Id id=stableId(L"ytm:"+row.id);
                        if(!state.record||id==current){state.record=id;state.trackSlot=i;}
                        if(id==current){state.ownsTrack=true;break;}
                    }
                }else{
                    state.ownsTrack=current&&std::ranges::find(items,current)!=items.end();
                    state.record=state.ownsTrack?current:items.front();
                }
            }
            const auto track=song(state.record);
            View image,caption;
            if(track)caption=track->title;
            if(online&&state.trackSlot<count){
                const auto& row=catalog->result->rows[state.trackSlot];
                if(!track||!state.ownsTrack)image=row.image;
                caption=row.title;
            }
            float span=hero.w-2*pad;
            float d=std::min({bodyH*.84f,span*.292f,(span-188.f)/2.04f});
            auto recordBox=Rect{hero.r()-pad-2.04f*d,hero.y+inset+(bodyH-d)*.42f,2.04f*d,d};
            const float left=hero.x+pad;
            float width=recordBox.x-left-21;
            auto& disc=node({A::ArtistRecord,artistId},recordBox,
                state.ownsTrack&&playing?L"Pause record":L"Play record",state.ownsTrack&&playing);
            disc.status=caption;disc.hideTooltip=true;
            artistRecord(recordBox,name,colors,disc,state.record,image,state.ownsTrack);
            auto shift=reduce?0.f:state.caption.get();
            float bounce=reduce?0.f:state.impact.get();
            const float mid=hero.y+inset+bodyH*.46f;
            float font=std::clamp(width*.115f,30.f,62.f);
            auto len=canvas.text(name,{0,0,6000,100},font,{},820,Left,0,false,-1.f);
            if(len>width)font=std::max(24.f,font*width/len);
            float lineHeight=font*1.28f;
            auto labelY=mid-lineHeight*.73f-3*shift;
            canvas.text(name,{left,labelY,width,lineHeight},font,theme.ink,820,Left,0,false,-1.f);
            canvas.text(info,{left+2,labelY+lineHeight,width,23},14,theme.ink.alpha(.8f),550);
            if(!caption.empty()){
                auto top=labelY-27-2*shift;
                canvas.icon(state.ownsTrack&&playing?ic::graphic_eq:ic::album,{left,top,19,22},17,colors.accent);
                canvas.text(caption,{left+25,top,width-25,22},13,colors.accent,660);
            }
            controlsX=left;controlsW=std::min(width,184.f);
            controlsY=std::min(hero.b()-69,mid+lineHeight*.27f+34)+2*shift+3*bounce;
            if(online&&width>=245)button({A::MusicCopyLink,0,-1},{left+193,controlsY+8,46,46},ic::content_copy,L"Copy link",theme.high,theme.ink,20);
        }else state.stamp=0;
        if(songs){
            Part parts[]={
                {online?A::MusicPlay:A::PlayAll,ic::play_arrow,online?L"Play":L"Play all"},
                {online?A::MusicShuffle:A::ShuffleAll,ic::shuffle,L"Shuffle",false,Tone::Filled},
                {A::QueueArtist,ic::queue_music,limited?L"Add loaded songs to queue":L"Add all to queue"}
            };
            artistButtons({controlsX,controlsY,controlsW,62},std::span(parts).first(together.guest()?2:3),colors);
        }
    }else state.stamp=0;
    float y=hero.b()+8;
    if(!online&&!artistAlbums.empty())y=artistReleases(y);
    if(section){
        canvas.text(online?L"Music":L"Songs",{hero.x+26,y,hero.w-52,40},21,theme.ink,730);
        y+=46;
    }
    return y;
}
}
