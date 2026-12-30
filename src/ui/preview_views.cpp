// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/sur.h"
#include "ui/preview_art.h"
#include "ui/folder_motion.h"

namespace pm {
namespace {
Str countText(size_t count,View singular,View plural,bool more=false){
    return std::format(L"{}{} {}",count,more?L"+":L"",count==1?singular:plural);
}
void join(Str& line,View part){
    if(part.empty())return;
    if(!line.empty())line+=L"  ·  ";
    line+=part;
}
wchar_t sectionIcon(Tab tab){
    switch(tab){
    case Tab::Albums:return ic::album;
    case Tab::Artists:return ic::artist;
    case Tab::Folders:return ic::folder;
    case Tab::Genres:return ic::radio;
    default:return ic::filter_none;
    }
}
constexpr wchar_t categoryGlyphs[]={ic::auto_awesome,ic::bar_chart,ic::radio,ic::wb_sunny,
                                    ic::graphic_eq,ic::play_circle,ic::favorite,ic::album};
}
flow::Pose App::previewSurface(Rect target,Rect destination,float progress,float opacity){
    auto& slide=previewSlide;
    auto turn=lift::pageTurn(slide.from,target,slide.time,slide.back);
    auto shell=slide.frame=peek.hero=turn.frame;
    auto radius=std::min({canvas.bigSur?sur::previewRadius(progress):std::lerp(16.f,34.f,progress),shell.w*.5f,shell.h*.5f});
    // Refract the live scene only once. Neither the background nor the
    // glass rim belongs in a page bitmap, even when a turn is interrupted.
    canvas.previewGlass(shell,radius,theme,mx,my,opacity);
    slide.recording=!reduce&&peek.shown()&&progress>=.79f&&
                    canvas.beginPreviewPane(slide.face,shell,destination);
    canvas.mask(shell,radius,opacity);
    if(slide.active()){
        canvas.drawPreviewPane(slide.previous,turn.leaving.map(slide.previous.source),turn.outgoing);
        canvas.mask(shell,0,turn.incoming);
    }
    return turn.entering;
}

void App::previewPageArt(PreviewPage& page,Rect photo){
    using K=PreviewKind;
    auto kind=page.kind;
    auto& source=page.query.source;
    auto& image=page.result->image.empty()?source.image:page.result->image;
    if(page.online){
        if(!image.empty()){
            musicCover(stableId(L"ytart:"+(source.id.empty()?image:source.id)),image,photo,0,false,true);
            return;
        }
        for(size_t i=0;i<page.result->rows.size()&&i<page.ids.size();++i){
            auto& row=page.result->rows[i];
            if(row.image.empty())continue;
            musicCover(page.ids[i],row.image,photo,0,false,true);
            return;
        }
    }else{
        Id id=page.ids.empty()?0:page.ids.front();
        if(kind==K::Lyrics)id=peek.id;
        if(kind==K::Queue&&current)id=current;
        if(kind==K::Bookmarks&&!page.moments.empty())id=page.moments.front().id;
        if(!id)for(auto& group:page.groups)if(!group.ids.empty()){id=group.ids.front();break;}
        if(!id)for(auto& name:page.playlists){
            auto list=lists.find(name);
            if(list!=lists.end()&&!list->second.empty()){id=list->second.front();break;}
        }
        if(id){cover(id,photo,0,true);return;}
    }
    auto symbol=kind==K::Groups?sectionIcon(page.tab):kind==K::Search?ic::search:
        kind==K::Liked?ic::favorite:kind==K::History?ic::history:kind==K::Album?ic::album:
        kind==K::Folder?ic::folder:kind==K::Ranking?ic::bar_chart:ic::queue_music;
    canvas.gradient(photo,0,theme.accent.alpha(.46f),theme.high,false);
    canvas.icon(symbol,photo.move(-photo.w*.13f,-photo.h*.12f),std::min(photo.h,photo.w)*.39f,theme.onTint,true);
}

void App::folderPreview(Control& card,Rect window,Rect original){
    auto& p=peek;
    auto& page=p.stack.back();
    int count=int(page.ids.size());
    folder::Grid grid(window,count);
    const float t=p.open.unit();
    const float reveal=flow::smooth((t-.42f)/.53f);
    const float blur=flow::smooth(t/.62f);
    const auto ink=Color::rgb(0xffffff);
    auto shadeColor=Color::rgb(0x0c111f);
    auto& list=page.list;
    list.bounds(grid.overflow,grid.rows.h,reduce);
    const float offset=list.get();
    const int lead=grid.pocketStart(count,offset);
    const int seats=std::min(count,3);
    const auto seated=[&](int i){return i>=lead&&i<lead+seats;};
    // Only the backdrop is cached. The live grid reverses from the exact
    // position drawn on the last frame, including partial rows.
    auto& backdrop=previewSlide.folderBackdrop;
    if(backdrop.bitmap)canvas.drawPreviewPane(backdrop,window,blur);
    else{
        if(blur>0){
            Lens lens{};
            lens.material=Lens::Material::FolderBackdrop;
            lens.opacity=blur;
            if(canvas.solidMaterials)canvas.box(window,0,shadeColor.alpha(.91f*blur));
            else canvas.glass(window,shadeColor.alpha(dark?.46f:.59f),lens);
        }
        if(count&&reveal>0){
            lift::Backdrop wash{{window.x,window.y,window.w,window.h*.68f},0,.08f};
            lift::paintBackdrop(canvas,wash,wash.bounds,0,.18f*reveal,1,shadeColor,[&]{
                cover(page.ids[lead],wash.bounds,0,false,true);
            });
        }
        if(previewSlide.cacheFolder&&!backdrop.source.w){
            // A failed allocation should not be retried on every frame.
            backdrop.source=window;
            auto dc=canvas.context();
            auto size=dc->GetPixelSize();
            // Bound the transient GPU copy to 16 MiB and fall back to live
            // rendering when the device cannot snapshot this target.
            if(size.width&&size.height&&uint64_t(size.width)*size.height<=4194304){
                auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,dc->GetPixelFormat(),canvas.dpi,canvas.dpi);
                ComPtr<ID2D1Bitmap1> snapshot;
                if(SUCCEEDED(dc->CreateBitmap(size,nullptr,0,&props,&snapshot))&&
                   SUCCEEDED(snapshot->CopyFromRenderTarget(nullptr,dc,nullptr))){
                    backdrop.bitmap=std::move(snapshot);
                    p.origin.tiltY=card.tiltY;
                }
            }
        }
    }
    p.hero=grid.frame;p.stride=grid.stride;
    p.viewport=t>.83f?grid.rows:Rect{};
    auto head=grid.header;
    auto menu=Rect{head.r()-(count>1?146.f:count?96.f:46.f),head.y+6,
                   count>1?146.f:count?96.f:46.f,46};
    p.menu=t>.83f?menu:Rect{};
    auto headingBox=Rect{head.x+6,head.y,menu.x-head.x-14,head.h};
    if(p.shown()){
        card.bounds=card.unclipped=headingBox;
        card.artwork=original;
    }
    const float opening=flow::smooth(t/.44f);
    const auto pocket=folder::Pocket(original,card.tiltY.unit(),opening);
    auto [first,end]=grid.visible(count,offset,window);
    const auto freeSpace=mix(scroller,window,flow::smooth(t/.21f));
    canvas.clip(freeSpace);
    // The top band remains visible under the title, but cannot intercept
    // clicks intended for the fixed controls.
    hitClip=freeSpace.intersect({window.x,head.b(),window.w,window.b()-head.b()});
    // Only three visible sleeves land in the fan. Keep absolute indices
    // for the projected grid and relative indices for the pocket.
    auto project=[&](int i,float amount){
        auto start=pocket.coverAt(seated(i)?i-lead:0,count);
        if(!seated(i))start=start.center(start.w*.56f,start.h*.56f);
        // Release the stagger of the three stacked sleeves as the grid
        // forms. Opposite corners then share the same vanishing point.
        auto centre=pocket.coverAt(0,count);
        centre=centre.center(centre.w*.74f,centre.h*.74f);
        start=mix(start,centre,flow::smooth(amount/.45f));
        return folder::project(grid,start,i,count,offset,amount);
    };
    ComPtr<ID2D1BitmapBrush> scrollBrush;
    auto paintCover=[&](Id id,Rect bounds,float radius,float alpha){
        // Keep the same brush and crop on both sides of the first closing
        // frame. Avoid allocating a layer and resampling each moving cover.
        if(canvas.scrollImage(id,bounds,radius,scrollBrush,alpha)||
           canvas.scrollImage(id|0x8000000000000000ull,bounds,radius,scrollBrush,alpha))return;
        if(alpha<1)canvas.mask(bounds,0,alpha);
        cover(id,bounds,radius,false,true);
        if(alpha<1)canvas.unmask();
    };
    auto drawTile=[&](const folder::Flight& tilePose){
        int i=tilePose.index;
        auto songInfo=song(page.ids[i]);
        if(!songInfo)return;
        float u=tilePose.opening;
        float opacity=seated(i)?1.f:flow::smooth((u-.025f)/.32f);
        if(opacity<=0)return;
        auto image=tilePose.image;
        bool selected=page.ids[i]==current;
        float over=0;
        if(p.shown()&&t>=.83f){
            Rect hit{image.x,image.y,image.w,image.h+27};
            auto& item=node(p.command(A::Play,i),hit,songInfo->title,selected);
            if(p.focusRow==i&&item.bounds.h>0){focus=item.key;p.focusRow=-1;}
            over=std::max(item.hover.unit(),float(keyboard&&focus==item.key));
            image=image.inset((3*item.press.unit()-2*over)*u);
            item.artwork=image;
        }
        float angle=seated(i)&&u<.45f?pocket.sleeve(i-lead,count).degrees*(1-flow::smooth(u/.45f)):0;
        folder::Turn turn(canvas,image,angle);
        float round=canvas.bigSur?sur::artworkRadius(image.w):std::min(std::lerp(pocket.radius,grid.side*.216f,u),
                             std::min(image.w,image.h)*.24f);
        // Request one resolution for the flight. Project the artwork and
        // its rounded mask together, retaining the source crop at both ends.
        if(tilePose.bend>0&&!canvas.framebuffer()){
            auto dc=canvas.context();
            D2D1_MATRIX_3X2_F previous;
            dc->GetTransform(&previous);
            float shear=std::sin(tilePose.tiltX)*std::sin(tilePose.tiltY);
            auto basis=D2D1::Matrix3x2F(image.w/grid.side,shear*image.w/grid.side,0,
                image.h/grid.side,image.x,image.y-shear*image.w*.5f);
            dc->SetTransform(basis*previous);
            Rect face{0,0,grid.side,grid.side};
            float corner=round*grid.side/std::min(image.w,image.h);
            paintCover(page.ids[i],face,corner,opacity);
            auto shadow=Color::rgb(0x07091a);
            float dim=std::max(0.f,-tilePose.depth)*.43f;
            canvas.gradient(face,corner,shadow.alpha(dim*opacity),
                            shadow.alpha((dim+.085f*tilePose.bend)*opacity),true);
            dc->SetTransform(previous);
        }else paintCover(page.ids[i],image,round,opacity);
        float labels=flow::smooth((u-.62f)/.32f);
        if(labels>0){
            float controls=flow::smooth((u-.78f)/.2f);
            if(controls>0&&(selected||over>.01f)){
                canvas.box(image,round,Color::rgb(0).alpha(controls*(selected?.30f:.18f*over)));
                canvas.icon(selected&&playing?ic::graphic_eq:ic::play_arrow,image,32,
                            ink.alpha(controls*(selected?1.f:over)),true);
            }
            float zoom=std::min(1.f,image.w/grid.side);
            Rect label{-grid.pitch*.46f,0,grid.pitch*.92f,23};
            if(zoom==1)canvas.text(songInfo->title,label.move(image.cx(),image.b()+3),13,ink.alpha(labels),590,Mid);
            else{
                ItemScope captionPose(*this,{image.cx(),image.b()+3,zoom});
                canvas.text(songInfo->title,label,13,ink.alpha(labels),590,Mid);
            }
        }
    };

    // A normal window fits on the stack. Larger viewports allocate by
    // visible tile count only, independently of the library size.
    std::array<folder::Flight,64> localTiles;
    std::vector<folder::Flight> largeTiles;
    auto tiles=localTiles.data();
    if(t<1&&size_t(end-first)>localTiles.size()){
        largeTiles.resize(end-first);
        tiles=largeTiles.data();
    }
    size_t flights=0;
    for(int i=end-1;i>=first;--i){
        if(grid.tile(i,offset).b()+30<=window.y||(!seated(i)&&t<=.025f))continue;
        if(t>=1)drawTile({i,grid.tile(i,offset),0,1,0,0,0});
        else tiles[flights++]=project(i,t);
    }
    std::span flyingTiles(tiles,flights);
    std::ranges::sort(flyingTiles,[&](const auto& a,const auto& b){
        if(t<.35f){
            if(seated(a.index)!=seated(b.index))return seated(b.index);
            if(seated(a.index))return a.index>b.index;
        }
        return a.depth==b.depth?a.index>b.index:a.depth<b.depth;
    });
    for(auto& tilePose:flyingTiles)drawTile(tilePose);
    canvas.unclip();hitClip=window;
    if(opening<1){
        Rect front=pocket.front;
        canvas.clip(freeSpace);
        folder::lip(canvas,pocket,dark,1-opening);
        canvas.unclip();
        if(!canvas.solidMaterials&&front.y>=scroller.y&&front.b()<=scroller.b()){
            folder::glass(canvas,pocket,dark,mx,my,1-opening);
        }
    }
    if(offset>0&&reveal>0){
        float scrim=reveal*flow::smooth(offset/38.f);
        canvas.box({window.x,window.y,window.w,head.cy()},0,shadeColor.alpha(.8f*scrim));
        canvas.gradient({window.x,head.cy(),window.w,grid.rows.y+36-head.cy()},0,
                        shadeColor.alpha(.8f*scrim),shadeColor.alpha(0),true);
    }
    if(reveal>0){
        if(reveal<1)canvas.mask(window,0,reveal);
        std::array<Part,3> parts{};
        int used=0;
        if(count)parts[used++]={p.command(A::PlayAll),ic::play_arrow,L"Play all",false,Tone::Glass};
        if(count>1)parts[used++]={p.command(A::ShuffleAll),ic::shuffle,L"Shuffle",false,Tone::Glass};
        parts[used++]={p.command(A::Cancel),ic::close,L"Close preview",false,Tone::Glass};
        ThemeScope restore(theme);
        theme.ink=ink;
        connected(menu,std::span(parts).first(used));
        if(!count)canvas.text(L"No songs in this folder",grid.rows,16,ink,540,Mid);
        if(reveal<1)canvas.unmask();
    }
    // A single title and the individual covers grow out of the compact
    // folder. There is no second window or rounded sheet around the grid.
    const Rect caption=card.caption.w?card.caption:original;
    // The label crosses the flight path. Let it pass behind the covers
    // and regain contrast above the first row, also on an interrupted close.
    auto headingTravel=flow::smooth(t/.64f);
    auto movingTitle=mix(caption,headingBox,headingTravel);
    float headingAlpha=1-flow::smooth(t/.27f)+flow::smooth((t-.43f)/.39f);
    auto titleScale=std::lerp(15.5f*p.origin.zoom,29.f,t)/15.5f;
    canvas.clip(freeSpace);
    canvas.translate(movingTitle.x,movingTitle.cy()-11*titleScale,titleScale);
    canvas.text(page.title,{0,0,movingTitle.w/titleScale,22},15.5f,mix(theme.ink,ink,blur).alpha(headingAlpha),670);
    canvas.translate(0,0);
    canvas.unclip();
    if(grid.overflow>0){
        float h=grid.rows.h*grid.rows.h/(grid.rows.h+grid.overflow);
        float pos=std::clamp(list.get()/grid.overflow,0.f,1.f);
        canvas.box({grid.rows.r()+3,grid.rows.y+pos*(grid.rows.h-h),3,h},1.5f,ink.alpha(.48f*reveal));
    }
}

void App::previewPageView(Control& card,Rect window,Rect original){
    using K=PreviewKind;
    auto& p=peek;
    auto& page=p.stack.back();
    auto kind=page.kind;
    bool albumView=kind==K::Album,isArtist=kind==K::Artist;
    bool queue=kind==K::Queue,lines=kind==K::Lyrics,bookmarks=kind==K::Bookmarks;
    bool nested=p.stack.size()>1||p.player;
    bool more=page.online&&(!page.result->more.empty()||page.result->limited);
    auto columns=page.columns();
    p.stride=page.portraits()?180.f:columns==2?82.f:albumView?51.f:lines?66.f:
             kind==K::Playlists||kind==K::Groups?72.f:60.f;
    int capacity=page.online?8:int((page.size()+columns-1)/columns);
    if(!page.online&&capacity>0&&capacity<=2)p.stride=std::max(p.stride,88.f);
    auto layout=isArtist?lift::artistSheet(window,p.source,capacity,p.stride):
        lift::sheet(window,p.source,albumView&&capacity>3,capacity,p.stride);
    if(page.artistGrid&&!page.online)p.stride=lift::portraitStride(layout.rows.h,capacity);
    lift::Motion motion(p.source,p.open.unit());
    auto u=motion.reflow,show=lift::menuReveal(u);
    ThemeScope restore(theme);
    ArtistPhoto sourcePhoto;
    if(isArtist){
        sourcePhoto=page.online?artistPhoto(page.query.source,page.result->image):artistPhoto(page.ids);
        // When there is no solo portrait, use a sleeve as the background
        // of this collection only. A real local portrait still wins.
        if(!page.online&&!sourcePhoto.id&&!page.ids.empty())sourcePhoto.id=page.ids.front();
        theme=artistTheme(page.title,sourcePhoto);
    }
    auto target=motion.move(p.source,layout.frame);
    auto shift=previewSurface(target,layout.frame,u,motion.alpha);
    Canvas::GlassItems lit(canvas,motion.alpha);
    auto shell=p.hero;
    auto pigment=page.ids.empty()?peek.id:page.ids.front();
    if(page.online&&!page.query.source.id.empty())pigment=stableId(L"ytart:"+page.query.source.id);
    lift::wash(canvas,shell,theme.surface,seeds,pigment,u);
    auto backdrop=lift::pageArt(layout,isArtist);
    auto photo=shift.map(motion.move(original,backdrop.bounds));
    float dx=target.cx()-layout.frame.cx()+shift.dx,dy=target.cy()-layout.frame.cy()+shift.dy;
    auto head=layout.header.move(dx,dy);
    auto menu=layout.menu.move(dx,dy);
    auto rows=layout.rows.move(dx,dy);
    p.menu=show>.73f?menu.intersect(shell):Rect{};
    p.viewport=show>.73f?rows.intersect(shell):Rect{};
    if(p.shown()){
        auto hit=head;
        if(isArtist)hit.h=menu.y-head.y;
        card.bounds=card.unclipped=hit.intersect(shell);
        if(card.bounds.w<=0||card.bounds.h<=0)card.bounds=card.unclipped=shell;
        card.artwork=photo;
    }
    ArtistColors colors{};
    if(photo.w>0&&photo.h>0){
        auto image=shift.map(motion.move(p.image.w>0?p.image:original,backdrop.bounds));
        float factor=std::max(image.w,image.h)/std::max(backdrop.bounds.w,backdrop.bounds.h);
        float radius=std::lerp(p.imageRadius>0?p.imageRadius:12.f,0.f,u);
        lift::paintBackdrop(canvas,backdrop,photo,radius,motion.artwork,u,theme.surface,[&]{
            if(isArtist)colors=artistImage(image,page.title,sourcePhoto,ArtistLayout::Hero);
            else{
                ItemScope fit(*this,{image.x,image.y,factor});
                Rect bounds{0,0,image.w/factor,image.h/factor};
                previewPageArt(page,bounds);
                if(!layout.split){
                    float opacity=flow::smooth(u);
                    canvas.gradient(bounds,0,theme.surface.alpha(.03f*opacity),
                        theme.surface.alpha(.91f*opacity),bounds.w*.34f,0);
                }
            }
        });
    }
    if(show<.001f)return;
    hitClip=shell;
    if(show<1)canvas.mask(shell,0,show);
    auto ink=theme.ink;
    View category,openName=L"Open";
    switch(kind){
    case K::Album:category=L"Album";openName=L"Open album";break;
    case K::Artist:category=L"Artist";openName=L"View artist";break;
    case K::Folder:category=L"Folder";openName=L"Open folder";break;
    case K::Genre:category=L"Genre";openName=L"Open genre";break;
    case K::Playlist:category=L"Playlist";openName=L"Open playlist";break;
    case K::Playlists:category=L"Playlists";openName=L"Open playlists";break;
    case K::Groups:category=L"Library";openName=L"Open section";break;
    case K::Search:category=L"Search";openName=L"View results";break;
    case K::Queue:category=L"Queue";openName=L"Open queue";break;
    case K::Lyrics:category=lyrics.timed?L"Synced lyrics":L"Lyrics";openName=L"Open lyrics";break;
    case K::Bookmarks:category=L"Bookmarks";openName=L"Open bookmarks";break;
    case K::Library:category=L"Library";openName=L"Open library";break;
    case K::Ranking:category=L"Listening stats";openName=L"View stats";break;
    case K::History:category=L"History";openName=L"Open history";break;
    case K::Liked:category=L"Favorites";openName=L"Open liked songs";break;
    case K::Mix:category=L"Made for you";openName=L"Open mix";break;
    case K::Radio:category=L"Radio";openName=L"Open radio";break;
    default:category=L"YouTube Music";openName=L"Explore";break;
    }
    Str tag(category),summary;
    if(page.creditTrack)tag=L"Song credits";
    if(page.online&&kind==K::Search){
        constexpr View filters[]={L"Top results",L"Songs",L"Videos",L"Albums",L"Artists",L"Playlists",
                                  L"Community playlists",L"Featured playlists"};
        auto which=size_t(page.result->appliedFilter.value_or(page.query.filter));
        if(which<std::size(filters))tag=filters[which];
    }
    if(page.online&&tag!=L"YouTube Music")join(tag,L"YouTube Music");
    if(!page.online&&tag==page.title)tag=L"On this device";
    if(page.busy&&page.size()==0)summary=L"Loading…";
    else if(page.failed&&page.size()==0)summary=L"Preview unavailable";
    else if(queue&&current&&active()){
        tag=together.guest()?std::format(L"Queue  ·  {} of {}",playback.cursor+1,page.size()):
            std::format(L"Up next  ·  {} queued",playback.pending());
        summary=active()->title;
    }else if(lines)summary=page.subtitle;
    else if(bookmarks)summary=countText(page.size(),L"bookmark",L"bookmarks");
    else if(kind==K::Playlists)summary=countText(page.size(),L"playlist",L"playlists",more);
    else if(kind==K::Groups){
        auto tab=page.tab;
        if(tab==Tab::Artists)summary=countText(page.size(),L"artist",L"artists");
        else if(tab==Tab::Albums)summary=countText(page.size(),L"album",L"albums");
        else if(tab==Tab::Genres)summary=countText(page.size(),L"genre",L"genres");
        else if(tab==Tab::Folders)summary=countText(page.size(),L"folder",L"folders");
        else summary=countText(page.size(),L"set",L"sets");
    }
    else{
        if(page.tracks==page.size())summary=countText(page.tracks,L"song",L"songs",more);
        else summary=countText(page.size(),L"item",L"items",more);
        if(page.duration>0&&!more)join(summary,timeText(page.duration));
        if(page.missing)join(summary,std::format(L"{} unavailable",page.missing));
        if(!layout.split&&albumView&&!page.subtitle.empty())summary=page.subtitle+L"  ·  "+summary;
    }
    auto close=Rect{head.r()-42,head.y,42,42};
    if(layout.split)close={head.r()-42,head.y+2,42,42};
    if(isArtist){
        close={head.r()-56,head.y+14,42,42};
        auto info=page.subtitle.empty()||page.subtitle==page.title?View(summary):View(page.subtitle);
        artistCaption(head,page.title,info,colors);
    }else if(layout.split){
        float y=layout.art.b()+dy+12;
        auto align=Left;
        float pad=14.f;
        auto line=[&](float top,float height){return Rect{head.x+pad,top,head.w-2*pad,height};};
        canvas.text(tag,line(y,20),13,theme.accent,710,align);
        canvas.text(page.title,line(y+21,34),24,ink,775,align,0,false,-.5f);
        if(!page.subtitle.empty()&&page.subtitle!=page.title){
            canvas.text(page.subtitle,line(y+56,22),14,theme.sub,580,align);
            y+=23;
        }
        canvas.text(summary,line(y+56,22),13.5f,theme.sub,540,align);
    }else{
        float start=head.x+head.w*.325f;
        float width=close.x-start-(nested?56.f:9.f);
        canvas.text(tag,{start,head.cy()-39,width,21},13,theme.accent,700);
        canvas.text(page.title,{start,head.cy()-18,width,36},width>290?26.f:23.f,ink,765,Left,0,false,-.55f);
        canvas.text(summary,{start,head.cy()+18,head.r()-start-8,23},14,theme.sub,540);
    }
    if(keyboard&&focus==card.key)focusLayer(head,isArtist?25.f:19.f,theme.accent,2,isArtist?4.f:-2.f);
    bool official=isArtist&&page.online&&!page.query.source.link().empty();
    bool pair=nested&&!layout.split&&!isArtist;
    if(nested&&!pair)button(p.command(A::Back),{head.x+(isArtist?14.f:0.f),close.y,42,42},
                            ic::arrow_back,L"Back in preview",theme.high,ink,21);
    if(official||pair){
        Part link=official?Part{p.command(A::MusicCopyLink),ic::content_copy,L"Copy link"}:
                           Part{p.command(A::Back),ic::arrow_back,L"Back in preview"};
        connected({close.r()-86,close.y,86,42},{link,{p.command(A::Cancel),ic::close,L"Close preview"}});
    }else button(p.command(A::Cancel),close,ic::close,L"Close preview",theme.high,ink,20);
    previewRows(page,rows);
    hitClip=menu.intersect(shell);
    std::array<Part,6> options{};
    int count=0;
    auto add=[&](A a,wchar_t icon,View label,Tone tone=Tone::Glass,bool caption=true){
        options[count++]={p.command(a),icon,label,false,tone,caption,caption?1.f:.38f};
    };
    auto source=p.action.type;
    bool here=!nested&&(source==A::PlayAll||source==A::ShuffleAll||source==A::QueueArtist||source==A::MusicPlay||
                       source==A::MusicShuffle||source==A::MusicCopyLink||source==A::SeekLyric||source==A::Bookmarks||source==A::Bookmark);
    if(isArtist){
        // The photograph is itself a link. Keep shuffle in the centre,
        // with the artist-specific action and whole-list commands nearby.
        bool edit=page.tracks&&!together.guest();
        bool next=edit&&!playback.queue.empty();
        if(next)add(A::AddNext,ic::queue_play_next,more?L"Play loaded next":L"Play all next");
        if(page.tracks)add(A::PlayAll,ic::play_arrow,more?L"Play loaded":L"Play all",
                            page.tracks>1?Tone::Glass:Tone::Filled);
        if(page.tracks>1)add(A::ShuffleAll,ic::shuffle,L"Shuffle",Tone::Filled);
        if(source==A::TunerArtist&&!nested){
            bool selected=std::ranges::find(tunerArtists,page.title)!=tunerArtists.end();
            add(A::TunerArtist,selected?ic::check:ic::add,selected?L"Remove artist":L"Choose artist");
        }else if(!here)add(A::None,ic::open_in_full,openName);
        if(edit)add(A::Append,ic::queue_music,more?L"Add loaded songs to queue":L"Add all to queue");
        artistButtons(menu,std::span(options).first(count),colors);
        if(show<1)canvas.unmask();
        return;
    }else if(page.creditTrack){
        add(A::Back,ic::arrow_back,L"Back to song");
    }else if(!here)add(A::None,ic::open_in_full,openName);
    if(queue||lines){
        if(current)add(A::Play,playing?ic::pause:ic::play_arrow,playing?L"Pause":L"Play",Tone::Filled);
        if(queue&&current)add(A::QueueSheet,ic::graphic_eq,L"Now playing");
        else if(lines&&lyrics.timed)add(A::Continue,ic::lyrics,L"Follow");
    }else if(bookmarks){
        // The global bookmark list can save the current position. A
        // single-song list must never add a marker to a different song.
        if(current&&(!p.id||p.id==current))
            add(A::Bookmark,ic::bookmark_add,L"Save position",Tone::Filled);
    }else if(page.tracks){
        add(A::PlayAll,ic::play_arrow,more?L"Play loaded":L"Play all",Tone::Filled);
        if(page.tracks>1)add(A::ShuffleAll,ic::shuffle,L"Shuffle",Tone::Accent);
        if(!together.guest()&&(kind==K::Playlist||kind==K::Album||kind==K::Mix)){
            if(!playback.queue.empty())
                add(A::AddNext,ic::queue_play_next,more?L"Play loaded next":L"Play all next",Tone::Glass,menu.w>=560&&!more);
            add(A::Append,ic::queue_music,more?L"Add loaded songs to queue":L"Add all to queue",Tone::Glass,false);
        }
    }
    if(page.online&&!page.query.source.link().empty())
        add(A::MusicCopyLink,ic::content_copy,L"Copy link",Tone::Glass,false);
    if(count)connected(menu,std::span(options).first(count),false,menu.w<535?13.5f:15.f,show);
    if(show<1)canvas.unmask();
}

void App::previewRows(PreviewPage& page,Rect area){
    using K=PreviewKind;
    auto& p=peek;
    auto kind=page.kind;
    bool queue=kind==K::Queue,albumView=kind==K::Album,lines=kind==K::Lyrics,bookmarks=kind==K::Bookmarks;
    bool playlists=kind==K::Playlists&&!page.online,groupsPage=kind==K::Groups;
    auto columns=page.columns();
    auto& list=page.list;
    auto step=p.stride;
    int count=int(page.size());
    bool tail=page.online&&(page.failed||!page.result->more.empty());
    PreviewGrid grid{count,columns,page.artistGrid&&!page.online};
    int rowCount=grid.rows();
    auto& sections=page.sections;
    sections.queue=queue?queueSections(false):QueueSections{};
    auto content=sections.top(rowCount,step);
    float overflow=content+int(tail)*step-area.h;
    list.bounds(overflow>.01f?overflow:0.f,area.h,reduce);
    if(page.anchor>=0){
        list.jump((page.anchor-1)*step);
        page.anchor=-1;
    }
    if(!count){
        if(page.busy){
            canvas.rotatingIcon(ic::refresh,area.center(44,44),29,theme.accent,
                                reduce?0.f:float(std::fmod(clock,1.2)*300));
            moving|=!reduce;return;
        }
        View empty=page.failed?L"Couldn’t load this preview":lines?L"No lyrics available":
            bookmarks?L"No bookmarks yet":playlists?L"No playlists yet":queue?L"Your queue is empty":
            groupsPage?L"No collections yet":page.missing?L"No available songs":page.online?L"Nothing to preview":L"No songs yet";
        auto label=area.center(area.w-24,30).move(0,page.failed?-26.f:0.f);
        canvas.text(empty,label,17,theme.sub,660,Mid);
        if(page.failed)pill(p.command(A::MusicRefresh),area.center(123,44).move(0,24),ic::refresh,L"Try again",
                           theme.tint,theme.onTint);
        return;
    }
    auto clip=hitClip;
    hitClip=clip.intersect(area);
    // The scroll thumb sits beside the group. It must not shift the two
    // right-hand corners of the mask away from the photos as they scroll.
    Rect bodyArea=area;
    if(list.maximum()>0)bodyArea.w-=8;
    canvas.mask(bodyArea,canvas.bigSur?10:22);
    int firstRow=sections.rowAt(list.get(),step);
    int start=grid.first(firstRow);
    int end=std::min(count,grid.first(std::min(rowCount,firstRow+int(area.h/step)+3)));
    int liveLine=lines&&active()?lyrics.playhead(lyricPosition(),active()->offset).displayed:-1;
    if(lines&&page.follow&&liveLine>=0&&page.followed!=liveLine&&!list.held()){
        page.followed=liveLine;
        list.to((liveLine+.5)*step-area.h*.5);
        moving|=list.active();
    }
    for(int i=start;i<end;++i){
        int row=grid.rowOf(i),col=i-grid.first(row),across=grid.width(row);
        float pitch=(bodyArea.w+groups::gap)/across;
        Rect r{area.x+col*pitch,area.y+sections.top(row,step)-list.get(),pitch-groups::gap,step-groups::gap};
        if(i==sections.queue.split)queueDivider({r.x,r.y-QueueSections::gap,r.w,QueueSections::gap});
        if(auto index=sections.shelf(i);index>=0&&r.y>area.y&&r.y-PreviewSections::height<area.b()){
            auto& group=page.result->shelves[index];
            Rect caption{r.x+10,r.y-PreviewSections::height,r.w-22,PreviewSections::height};
            if(group.more.valid()){
                button(p.command(A::MusicShelf,i),{caption.r()-40,caption.y,40,40},ic::arrow_forward,
                       L"Explore "+group.title,{},theme.ink,20);
                caption.w-=48;
            }
            canvas.text(group.title,caption,18,theme.ink,720);
        }
        if(r.b()<=area.y||r.y>=area.b())continue;
        auto entry=page.online?&page.result->rows[i]:nullptr;
        bool child=page.rowCommand(i)==A::None;
        auto id=lines||bookmarks?page.moments[i].id:playlists||groupsPage?Id{}:page.ids[i];
        auto t=song(id);
        bool activeRow=lines?i==liveLine:i==page.currentRow;
        Str rowTitle,by,duration;
        if(lines){
            if(size_t(i)>=lyrics.lines.size())continue;
            rowTitle=lyrics.lines[i].text;
            if(lyrics.timed)duration=timeText(page.moments[i].time);
        }else if(groupsPage){
            auto& group=page.groups[i];
            rowTitle=group.title;
            if(page.tab==Tab::Folders){
                auto name=fs::path(rowTitle).filename().wstring();
                if(!name.empty())rowTitle=std::move(name);
            }
            by=countText(group.ids.size(),L"song",L"songs");
            if(page.creditTrack)by=L"View artist";
            if(page.tab==Tab::Albums&&!group.ids.empty())if(auto first=song(group.ids.front()))
                by=first->artist+L"  ·  "+by;
        }else if(playlists){
            rowTitle=page.playlists[i];auto it=lists.find(rowTitle);if(it==lists.end())continue;
            by=countText(it->second.size(),L"song",L"songs");
        }else if(entry){
            rowTitle=entry->title;
            by=entry->artist.empty()||entry->artist==entry->title?entry->subtitle:entry->artist;
            if(child||by.empty())by=Str(catalogKind(entry->kind))+(by.empty()?L"":L"  ·  "+by);
            if(entry->seconds)duration=timeText(entry->seconds);
        }else if(t){
            rowTitle=t->title;
            by=t->artist;
            if(queue)by=roomCredit(i,by);
            if(kind==K::Artist&&!t->album.empty())by=t->album;
            if(kind==K::Folder&&!t->online())by=fs::path(t->path).filename().wstring();
            if(kind==K::History||kind==K::Ranking)join(by,std::format(L"{} plays",t->plays));
            if(bookmarks)duration=timeText(page.moments[i].time);
            else if(t->duration>0)duration=timeText(t->duration);
        }else continue;
        Str label=lines?L"Preview lyric, ":bookmarks?L"Preview bookmark, ":child?L"Browse, ":L"Preview track, ";
        label+=rowTitle;
        if(bookmarks)join(label,duration);
        else if(!lines&&!child&&!by.empty())label+=L" · "+by;
        auto& item=node(p.command(child?A::None:A::Play,i),r,label,activeRow);
        if(queue&&!together.guest()&&size_t(i)>playback.cursor&&size_t(i)<playback.sourceStart())
            by=by.empty()?L"Queued":L"Queued · "+by;
        item.disabled=lines&&!lyrics.timed;
        item.status=child?L"Browse":lines?duration:activeRow&&playing?L"Pause":L"Play";
        if(p.focusRow==i&&previewSlide.interactive()&&item.bounds.w>0&&item.bounds.h>0){
            focus=item.key;p.focusRow=-1;
        }
        // Sections and the viewport both expose outside corners. Selection
        // changes the colour, never the silhouette of a middle song.
        constexpr float outer=22;
        float seam=6+2*item.hover.unit()-2*item.press.unit();
        groups::Corners corners;
        if(columns==1){
            auto ends=groups::clipEnds(sections.outline(i,count,outer,seam),r.y,r.b(),area.y,area.b(),outer);
            corners={{ends.leading,ends.leading},{ends.trailing,ends.trailing}};
        }else{
            auto cell=grid.balance?groups::grid(row,col,rowCount,across,outer,seam):
                                   groups::gridCell(row,col,count,columns,outer,seam);
            corners=groups::clipCorners(cell,r.y,r.b(),area.y,area.b(),outer,col==0,col+1==across||i+1==count);
        }
        if(page.artistGrid||(entry&&entry->kind==yt::Kind::Channel)){
            ArtistPhoto photo{};
            if(entry){
                photo={id,entry->image};
                by=entry->subtitle.empty()?Str(catalogKind(entry->kind)):entry->subtitle;
            }else if(page.creditTrack)photo=creditPhoto(page.credits[i],song(page.creditTrack),page.creditPhotos,p.shown());
            else photo=artistPhoto(page.groups[i].ids);
            artistTile(item,r,rowTitle,by,photo,false,corners);
            continue;
        }
        if(!lines){
            auto fill=previewFill(mix(theme.high,theme.tint,item.color.unit()));
            auto body=r.inset(1.2f*item.press.unit());
            groupTile(body,corners,fill,item,theme.ink);
        }else if(!item.disabled)state(item,r,14,theme.accent);
        if(activeRow)canvas.box({r.x+3,r.cy()-12,3,24},1.5f,theme.accent);
        auto ink=activeRow?theme.accent:theme.ink;
        if(page.portraits()){
            float side=std::min(r.w-24,r.h-66);
            Rect art{r.cx()-side*.5f,r.y+10,side,side};
            item.artwork=art;
            auto& ids=page.groups[i].ids;
            if(!ids.empty())cover(ids.front(),art,canvas.bigSur?sur::artworkRadius(art.w):16);
            canvas.text(rowTitle,{r.x+8,art.b()+6,r.w-16,24},16,ink,705,Mid);
            canvas.text(by,{r.x+8,art.b()+30,r.w-16,19},13,theme.sub,545,Mid);
            continue;
        }
        if(lines){
            if(lyrics.timed)canvas.text(duration,{r.x+12,r.y,50,r.h},13,theme.accent,630);
            float pad=lyrics.timed?72.f:16.f;
            canvas.text(rowTitle,{r.x+pad,r.y+4,r.w-pad-12,r.h-8},activeRow?18.f:16.f,
                        activeRow?theme.onTint:theme.sub,activeRow?745:580,Left,0,true);
            continue;
        }
        float left=r.x+10;
        if(queue||kind==K::Ranking){
            Rect rank{left,r.y,26,r.h};
            if(activeRow)canvas.icon(playing?ic::graphic_eq:ic::pause,rank,20,theme.accent,true);
            else canvas.text(std::to_wstring(i+1),rank,13,theme.sub,680,Mid);
            left+=33;
        }
        float d=columns==2?58.f:playlists||groupsPage?49.f:albumView?32.f:step>80?62.f:42.f;
        Rect art{left,r.cy()-d*.5f,d,d};
        item.artwork=art;
        if(albumView){
            if(activeRow||item.hover.unit()>.1f)
                canvas.icon(activeRow&&playing?ic::pause:ic::play_arrow,art,21,theme.accent,true);
            else canvas.text(std::to_wstring(i+1),art,14,theme.sub,620,Mid);
        }else if(groupsPage){
            auto& ids=page.groups[i].ids;
            if(page.tab==Tab::Folders||ids.empty()){
                canvas.icon(sectionIcon(page.tab),art,25,theme.accent,true);
            }else if(canvas.bigSur)cover(ids.front(),art,6);
            else if(page.tab==Tab::Genres){
                canvas.maskForm(art,shape::Form::Cookie,1,-12);cover(ids.front(),art,0);canvas.unmask();
            }else cover(ids.front(),art,12);
        }else if(playlists){
            auto& ids=lists.at(rowTitle);
            canvas.mask(art,canvas.bigSur?6:12);
            if(ids.empty()){
                canvas.icon(ic::queue_music,art,24,theme.accent);
            }else if(ids.size()<4)cover(ids.front(),art,0);
            else for(int k=0;k<4;++k){
                float side=(art.w-1)*.5f;
                cover(ids[k],{art.x+(k%2)*(side+1),art.y+(k/2)*(side+1),side,side},0);
            }
            canvas.unmask();
        }else if(entry&&entry->kind==yt::Kind::Category&&entry->image.empty()){
            auto glyph=categoryGlyphs[i%std::size(categoryGlyphs)];
            canvas.icon(glyph,art,d*.53f,theme.accent,true);
        }else{
            const float corner=canvas.bigSur?std::min(7.f,art.w*.12f):11.f;
            if(entry)musicCover(id,entry->image,art,corner,false,true);
            else cover(id,art,corner);
            if(!child&&(activeRow||item.hover.unit()>.01f)){
                float alpha=activeRow?1.f:item.hover.unit();
                canvas.box(art,corner,Color::rgb(0x090912).alpha(.50f*alpha));
                canvas.icon(activeRow&&playing?ic::pause:ic::play_arrow,art,23,Color::rgb(0xffffff).alpha(alpha),true);
            }
        }
        left=art.r()+11;
        float right=r.r()-6;
        if(child){
            canvas.icon(ic::chevron_right,{right-40,r.y,40,r.h},22,theme.sub);right-=40;
        }else{
            std::array<Part,3> actions{};
            std::array<Str,3> labels{};
            size_t n=0;
            auto action=[&](A a,wchar_t icon,View name){
                labels[n]=Str(name)+L", "+rowTitle;
                actions[n]={p.command(a,i),icon,labels[n],false,a==A::AddNext?Tone::Track:Tone::Row};
                ++n;
            };
            if(!bookmarks&&p.depth()<8)action(A::Details,ic::open_in_full,L"Preview song");
            if(!bookmarks&&(!queue||(size_t(i)!=playback.cursor&&size_t(i)!=playback.cursor+1)))
                action(A::AddNext,ic::queue_play_next,L"Play next");
            action(A::More,ic::more_vert,L"More");
            float width=42.f*n+(n-1)*groups::gap;
            right-=width;
            connected({right,r.cy()-21,width,42},std::span(actions).first(n));
        }
        if(!duration.empty()&&(right-left>202||bookmarks)){
            right-=64;
            canvas.text(duration,{right,r.y,56,r.h},13,bookmarks?theme.accent:theme.sub,580,Right);
        }
        float w=std::max(1.f,right-left-5);
        bool single=by.empty()||(albumView&&by==page.subtitle);
        titleLine(item,rowTitle,{left,r.cy()-(single?12:22),w,24},15.5f,ink,activeRow?720:655);
        if(!single)canvas.text(by,{left,r.cy(),w,21},13.5f,theme.sub,500);
    }
    if(tail){
        Rect next{area.x,area.y+content-list.get()+3,area.w-8,step-8};
        if(next.y<area.b()&&next.b()>area.y){
            if(page.busy)canvas.text(L"Loading…",next,14,theme.sub,580,Mid);
            else pill(p.command(page.failed?A::MusicRefresh:A::MusicContinue),next,
                page.failed?ic::refresh:ic::keyboard_arrow_down,page.failed?L"Try again":L"Load more",theme.tint,theme.onTint);
        }
    }
    canvas.unmask();
    if(list.maximum()>0){
        auto thumb=scrollThumb(list,area.h-24,area.h);
        canvas.box({area.r()-4,area.y+12+thumb.offset,4,thumb.size},2,theme.sub.alpha(.42f));
    }
    hitClip=clip;
}

void App::previewTimeline(Rect line,double duration){
    auto& p=peek;
    bool here=previewCurrent(p);
    if(here&&length>0)duration=length;
    if(duration<=0){
        canvas.text(here&&playing?L"Playing":L"Duration unavailable",line,13,theme.sub,540);
        return;
    }
    double time=p.cue>=0?p.cue:here?position:0;
    slider(p.command(A::Seek),{line.x,line.y,line.w,30},here?L"Seek in preview":L"Start playback at",
           float(time),0,float(duration),theme.accent,theme.muted);
    Rect labels{line.x,line.y+28,line.w,18};
    canvas.text(timeText(time),labels,12.5f,theme.sub,590);
    canvas.text(timeText(duration),labels,12.5f,theme.sub,590,Right);
}

void App::previewPlayerView(Control& card,Rect window,Rect original){
    auto& p=peek;
    bool video=p.onlineSong()&&p.entry.kind==yt::Kind::Video;
    auto layout=lift::playerSheet(window,p.source,video);
    lift::Motion motion(p.source,p.open.unit());
    auto u=motion.reflow,show=lift::menuReveal(u);
    auto target=motion.move(p.source,layout.frame);
    auto shift=previewSurface(target,layout.frame,u,motion.alpha);
    Canvas::GlassItems lit(canvas,motion.alpha);
    auto shell=p.hero;
    float dx=target.cx()-layout.frame.cx()+shift.dx,dy=target.cy()-layout.frame.cy()+shift.dy;
    auto head=layout.header.move(dx,dy),menu=layout.menu.move(dx,dy);
    lift::wash(canvas,shell,theme.surface,seeds,p.id,u);
    auto backdrop=lift::sideArt(layout.frame,layout.art.w+32);
    auto photo=shift.map(motion.move(original,backdrop.bounds));
    p.menu=show>.73f?menu.intersect(shell):Rect{};
    if(p.shown()){
        card.bounds=card.unclipped=shift.map(motion.move(p.source,layout.header)).intersect(shell);
        card.artwork=photo;
    }
    if(photo.w>0&&photo.h>0){
        auto image=shift.map(motion.move(p.image.w>0?p.image:original,backdrop.bounds));
        float factor=std::max(image.w,image.h)/std::max(backdrop.bounds.w,backdrop.bounds.h);
        float radius=std::lerp(p.imageRadius>0?p.imageRadius:12.f,0.f,u);
        lift::paintBackdrop(canvas,backdrop,photo,radius,motion.artwork,u,theme.surface,[&]{
            ItemScope fit(*this,{image.x,image.y,factor});
            previewArtwork({0,0,image.w/factor,image.h/factor},0);
        });
    }
    if(show<.001f)return;
    hitClip=shell;
    if(show<1)canvas.mask(shell,0,show);
    auto t=song(p.id);
    bool queue=p.action.type==A::Jump;
    bool here=previewCurrent(p);
    bool pause=here&&playing;
    bool remote=p.onlineSong();
    auto start=head.x+layout.art.w+26,width=head.r()-start-12;
    auto line=[&](float y,float h){return Rect{start,head.y+y,width,h};};
    Str tag=here?L"Now playing":video?L"Video":queue?std::format(L"Queue  ·  {}",p.action.slot+1):
        p.action.type==A::SpeedDial?L"Speed dial":p.action.type==A::Quick?L"Quick picks":
        remote?L"YouTube Music":t?t->format:Str{};
    if(tag.empty())tag=L"Song";
    if(t&&t->plays&&(dest.page==Page::History||dest.page==Page::Stats))
        join(tag,std::format(L"{} plays",t->plays));
    canvas.text(tag,{start,head.y,width-(p.parent?92.f:46.f),34},13.5f,theme.accent,675);
    if(p.parent)connected({head.r()-86,head.y,86,42},{
        {p.command(A::Back),ic::arrow_back,L"Back in preview"},
        {p.command(A::Cancel),ic::close,L"Close preview"}});
    else button(p.command(A::Cancel),{head.r()-42,head.y,42,42},ic::close,L"Close preview",theme.high,theme.ink,21);
    auto rowTitle=line(40,37);
    canvas.text(p.name,rowTitle,width>380?28.f:23.f,theme.ink,770,Left,0,false,-.5f);
    bool temporary=together.temporary.contains(p.id);
    auto albumView=t?t->album:p.entry.album;
    // A collaboration keeps its chooser. An intentional long press can
    // load a linked solo portrait. Hover alone only uses the image cache.
    auto portrait=[&](View name)->ArtistPhoto{
        if(!remote&&!t)return {};
        const auto& credits=remote?p.entry.credits:t->credits;
        if(credits.size()>1||(t&&t->credits.size()>1))return {};
        if(remote||t->music()){
            const auto& channel=!credits.empty()&&!credits.front().channel.empty()?credits.front().channel:
                                remote?p.entry.channel:t->links().artistId;
            return channelPhoto(channel,name,p.creditPhotos,p.pinned&&p.shown());
        }
        auto source=p.parent&&p.parent->browsing()?&p.parent->stack.back():nullptr;
        if(source&&source->kind==PreviewKind::Artist&&!source->online&&source->title==name)
            return artistPhoto(source->ids);
        if(dest.page==Page::Collection&&dest.tab==Tab::Artists&&dest.title==name)return artistPhoto(items);
        // The song's sleeve is already on the left. Use its folder only
        // for the artist portrait, even before visiting the artist page.
        if(t->online()||t->path.empty())return {};
        return {0,{},std::span<const Id>(&t->id,1)};
    };
    bool artistLink=remote?(!p.entry.credits.empty()||(!p.entry.artist.empty()&&p.entry.artist!=p.entry.title)):
                           t&&(!t->credits.empty()||!t->artist.empty());
    bool both=artistLink&&!p.by.empty()&&!albumView.empty();
    auto metadata=[&](A a,View value,Rect bounds,View name,wchar_t icon){
        if(value.empty()||temporary)return;
        auto& link=node(p.command(a),bounds,name);
        auto ends=groups::ends(both&&a==A::OpenAlbum?1:0,both?2:1,19,6);
        if(a==A::OpenArtist){
            auto picture=portrait(value);
            if(picture.id||!picture.members.empty()){
                groups::Corners corners{{ends.leading,ends.leading},{ends.trailing,ends.trailing}};
                artistTile(link,bounds,value,{},picture,false,corners);
                return;
            }
        }
        auto b=bounds.inset(1.25f*link.press.unit());
        groupCell(b,ends,previewFill(theme.high),&link,theme.ink);
        canvas.icon(icon,{bounds.x+9,bounds.y,24,bounds.h},19,theme.accent);
        titleLine(link,value,{bounds.x+41,bounds.y,bounds.w-76,bounds.h},15,
                  mix(theme.ink,theme.accent,link.hover.unit()),610);
        canvas.icon(ic::chevron_right,{bounds.r()-33+2*link.hover.unit(),bounds.y,26,bounds.h},18,theme.sub);
    };
    float bottom=head.b()-53;
    if(temporary||!artistLink)canvas.text(p.by,line(78,28),15,theme.sub,530);
    else{
        metadata(A::OpenArtist,p.by,line(78,42),L"Preview artist",ic::artist);
    }
    metadata(A::OpenAlbum,albumView,line(p.by.empty()?78.f:122.f,42),L"Preview album",ic::album);
    previewTimeline({start,bottom-54,width,46},t?t->duration:p.entry.seconds);
    bool queueLink=!playback.queue.empty()&&(!p.parent||p.parent->stack.back().kind!=PreviewKind::Queue);
    bool lyricLink=here&&!lyrics.lines.empty();
    bool bookmarkLink=!marks.times(p.id).empty();
    bool favoriteLink=!temporary&&std::ranges::none_of(std::span(p.choices).first(p.count),
        [](const Part& a){return a.action.slot==int(A::Like);});
    int extras=int(queueLink)+int(lyricLink)+int(bookmarkLink)+int(favoriteLink);
    auto [pitch,playWidth]=lift::playerControls(width,extras);
    auto playIcon=pause?ic::pause:ic::play_arrow;
    auto playLabel=pause?L"Pause":p.cue>0?L"Play from here":L"Play";
    // One transport group. Keep the play target wide as optional actions
    // (lyrics, bookmarks, favourite and queue) appear or disappear.
    std::array<Part,5> transport{};
    transport[0]={p.command(A::Play),playIcon,playLabel,false,Tone::Filled,
                  playWidth>=(p.cue>0?157.f:96.f),playWidth/(pitch-groups::gap),false,true};
    size_t used=1;
    auto extra=[&](A a,wchar_t icon,View name,bool on=false){
        transport[used++]={p.command(a),icon,name,on,Tone::Glass,false,1,false,on};
    };
    if(favoriteLink)extra(A::Like,ic::favorite,t&&t->liked?L"Unlike":L"Like",t&&t->liked);
    if(bookmarkLink)extra(A::Bookmarks,ic::bookmark,L"Preview bookmarks");
    if(lyricLink)extra(A::IslandLyrics,ic::lyrics,L"Preview lyrics");
    if(queueLink)extra(A::QueueSheet,ic::queue_music,L"Preview queue");
    connected({start,bottom,extras?width:playWidth,50},std::span(transport).first(used),false,15);
    if(keyboard&&focus==card.key)focusLayer(head,21,theme.accent,2,-2);
    hitClip=menu.intersect(shell);
    previewActions(menu,false,show);
    if(show<1)canvas.unmask();
}
}
