// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "plugins/market.h"
#include "ui/osu_motion.h"
#include "osu/aria.h"
#include <cmath>

namespace pm {
struct App::OsuMotion : osu::CarouselMotion {};
namespace {
// osu.Game/Graphics/OsuColour.cs, STAR_DIFFICULTY_SPECTRUM. The index
// leaves ratings at zero when the local database has no difficulty data.
Color difficultyTint(double rating){
    static constexpr struct Stop {float value;uint32_t rgb;} stops[]={
        {.1f,0x4290fb},{1.25f,0x4fc0ff},{2.f,0x4fffd5},{2.5f,0x7cff4f},
        {3.3f,0xf6f05c},{4.2f,0xff8068},{4.9f,0xff4e6f},{5.8f,0xc645b8},
        {6.7f,0x6563de},{7.7f,0x18158e},{9.f,0x000000}};
    float stars=float(std::round(rating*100)*.01);
    if(stars<.1f)return Color::rgb(0xaaaaaa);
    auto lo=stops[0];
    for(auto hi:stops){
        if(hi.value==lo.value)continue;
        if(stars<=hi.value)return mix(Color::rgb(lo.rgb),Color::rgb(hi.rgb),(stars-lo.value)/(hi.value-lo.value));
        lo=hi;
    }
    return Color::rgb(0);
}
}

// Both sets and difficulties travel along the same arc. Distances are
// evaluated in viewport space while rows stay in scrolling coordinates.
static float carouselCurve(float center,Rect viewport,float offset){
    float half=std::max(1.f,viewport.h*.5f);
    float distance=(center-offset-viewport.cy())/half;
    return (3-std::sqrt(std::max(0.f,9-distance*distance)))*half;
}

void App::pulsePull(float open){
    if(open<.001f||(!islandPull.pulling()&&!islandPull.pinned&&!islandPull.held))return;
    auto header=island.bar;
    auto& f=islandPull;
    float progress=f.pulling()?IslandMotion::pulseProgress(f.y+f.dy,canvas.h()):0;
    Rect area{header.x+20,header.b(),header.w-40,42};
    bool loadingChart=pulse.warming&&!pulse.aria&&pulse.chart.notes.empty();
    Str label=progress>=1?L"Release to open Pulse":loadingChart?L"Loading Pulse…":L"Pull down for Pulse";
    if(pulse.shown==current&&pulse.expandedIndex>=0){
        auto& matches=pulse.matches.at(current);
        if(size_t(pulse.choice)<matches.size())label+=L"  ·  "+pulse.maps.at(current)[matches[pulse.choice]].name;
    }
    auto& grip=pulse.flight;
    float spring=reduce?0:grip.bend.get()*7+grip.edge*3;
    float snap=reduce?float(progress>=1):grip.catchPoint.get();
    float size=19+std::max(0.f,spring)*.6f+snap*3;
    Rect hint{area.x,area.y+spring,27,25};
    canvas.icon(progress>=1?ic::check:ic::keyboard_arrow_down,hint,size,
                mix(theme.ink,Color::rgb(0xff76ac),grip.catchPoint.unit()).alpha(open),true);
    Rect caption{area.x+32,area.y+spring*.4f,area.w-32,25};
    if(!nativeUI||!nativeIslandLabel("pulse-pull",label,caption,open,640))
        canvas.text(label,caption,13,theme.ink.alpha(open),640,Left,0,true);
    if(f.pinned)node(A::IslandFull,area,L"Open Pulse");
}

// The glass shader samples the composited window, never a clipped
// off-screen page. During a page gesture the controls travel in the pane.
bool App::osuGlassReady()const{
    return dest.page==Page::Osu&&!backPreview&&!previewScope&&!sidebar.active&&!pages.visible()&&
           !pullRefresh.active()&&!pagePull.x&&!shade.entering&&!shade.returning&&
           nav.unit()>=.999f&&pages.quick.unit()>=.999f&&!pages.swapping;
}
void App::osuGlassFilters(){
    if(!pulse.motion||pulse.filters.w<=0)return;
    auto priorClip=hitClip;
    scope=2;hitClip=mainRect;
    osuFilters(pulse.filters,false);
    if(pulse.motion->menu.value>0)osuFilters(pulse.filters,true);
    hitClip=priorClip;
}
void App::osuFilters(Rect r,bool popupOnly){
    auto& p=pulse;
    auto& motion=*p.motion;
    bool snap=reduce||cfg.preview;
    static const std::vector<Str> sorts{L"Title",L"Artist",L"Difficulty",L"Length",L"Mapper"};
    static const std::vector<Str> groupLabels{L"None",L"Title",L"Artist",L"Difficulty",L"Length"};
    static const std::vector<Str> modes{L"All modes",L"osu!",L"taiko",L"catch",L"mania"};
    const std::vector<Str>* options[]={&sorts,&groupLabels,&p.collections,&modes};
    int selected[]={p.sort,p.group,p.collection,p.mode};
    auto white=Color::rgb(0xffffff),pink=Color::rgb(0xff79ad);
    auto base=Color::rgb(0x24252d);
    auto sheared=[&](Rect face,float radius,Color colour){
        auto dc=canvas.context();
        if(canvas.framebuffer()||!dc){canvas.box(face,radius,colour);return;}
        D2D1::Matrix3x2F saved;
        dc->GetTransform(&saved);
        dc->SetTransform(D2D1::Matrix3x2F::Skew(-10,0,{face.cx(),face.cy()})*saved);
        canvas.box(face,radius,colour);
        dc->SetTransform(saved);
    };
    auto& escape=p.flight;
    float travel=previewScope?0:escape.at(3);
    float shift=(r.w+52)*travel;
    r.x+=shift;
    float x=r.x+12,y=r.y+6,w=r.w-26;
    float third=(w-10)/3;
    Rect cells[]={{x,y+76,third,30},{x+third+5,y+76,third,30},
                  {x+third*2+10,y+76,third,30},{x+w-113,y+43,113,29}};
    if(popupOnly){
        bool interactive=p.menu!=0;
        int menu=motion.menuId-1;
        float open=motion.menu.value;
        const auto& choices=*options[menu];
        Rect anchor=cells[menu];
        float width=std::max(170.f,anchor.w);
        int first=std::clamp(motion.menuStart,0,std::max(0,int(choices.size())-5));
        int rows=std::min(5,int(choices.size())-first);
        Rect body{std::min(anchor.x,r.r()-width-12),anchor.b()+3,width,rows*32.f+8};
        if(interactive)node({A::OsuFilter,0,-1},mainRect,L"Close filter menu").hideTooltip=true;
        body.y-=6*(1-open);
        Rect revealed{body.x,body.y,body.w,body.h*open};
        if(revealed.h<1)return;
        if(osuGlassReady())canvas.panelGlass(revealed,9,theme,mx,my,open);
        canvas.mask(revealed,std::min(9.f,revealed.h*.5f),open);
        canvas.box(body,9,base.alpha(.76f));
        if(!canvas.bigSur&&!season::festive())canvas.box(body.inset(.5f),9,white.alpha(.2f),1);
        for(int j=0;j<rows;++j){
            int i=first+j;
            Rect item{body.x+4,body.y+4+j*32,body.w-8,32};
            bool currentOption=i==selected[menu];
            if(currentOption)canvas.box(item,6,pink.alpha(.19f));
            if(interactive&&item.y<revealed.b()){
                auto& n=node({A::OsuFilter,Id(p.menu),i},item.intersect(revealed),choices[i],currentOption);
                state(n,item,6,white);
            }
            canvas.text(choices[i],{item.x+11+5*(1-open),item.y,item.w-19,32},14,currentOption?pink:white,630);
        }
        canvas.unmask();
        return;
    }
    if(p.menu){
        if(motion.menuId!=p.menu)motion.menu={};
        motion.menuId=p.menu;motion.menuStart=p.menuStart;
    }
    motion.menu.step(p.menu!=0,clock,.30f,.18f,snap,moving);
    float focusAmount=motion.search.step(typing&&!modal&&!searchFocus,clock,.22f,.24f,snap,moving);
    if(osuGlassReady())canvas.panelGlass(r,21,theme,mx,my);
    canvas.box(r,21,Color::rgb(0x12131e).alpha(.42f));
    if(!canvas.bigSur&&!season::festive())canvas.box(r.inset(.5f),20.5f,white.alpha(.16f),1);
    auto fieldBg=Color::rgb(0x15161d);
    if(!previewScope)for(int k=0;k<4;++k)cells[k].x+=90*(escape.at(4+k)-travel);
    float searchMove=previewScope?0:110*(escape.at(1)-travel);
    const bool retry=!p.status.empty();
    Rect search{x+5+searchMove,y,w-(retry?43:10),39};
    sheared(search,10,mix(fieldBg,base,focusAmount*.45f).alpha(.58f));
    if(focusAmount>0)canvas.line(search.x,search.b()-1,search.x+(search.w-4)*focusAmount,search.b()-1,2,pink.alpha(focusAmount));
    auto& edit=node(A::Field,search,L"Search osu! Library");edit.edit=true;
    animatedIcon(edit,ic::search,{x+8+searchMove,y,32,39},19+2*focusAmount,mix(white.alpha(.81f),pink,focusAmount));
    Rect inputRect{x+40+searchMove,y+4,search.w-130,30};
    if(typing&&!modal&&!searchFocus){focus=edit.key;editText(inputRect,p.query,white,pink);}
    else canvas.text(p.query.empty()?L"Search":p.query,inputRect,15,p.query.empty()?white.alpha(.71f):white,560);
    canvas.text(std::to_wstring(p.filtered.size())+(p.filtered.size()==1?L" song":L" songs"),{search.r()-113,y,81,39},12,white.alpha(.71f),590,Right);
    if(!p.query.empty())button(A::PulseClear,{search.r()-31,y+5,29,29},ic::close,L"Clear search",{},white,16);
    if(retry)button(A::OsuRefresh,{r.r()-46,y+2,33,34},ic::refresh,L"Refresh osu! Library",{},white,19).disabled=p.refreshing||p.busy;
    Rect railArea{x+24+(previewScope?0:80*(escape.at(2)-travel)),y+43,w-171,29};
    float a=railArea.x+railArea.w*p.low/100,b=railArea.x+railArea.w*p.high/100;
    for(int i=0;i<20;i++){
        float each=railArea.w/20;
        canvas.gradient({railArea.x+i*each,railArea.cy()-8,each+.6f,16},0,
                        difficultyTint(std::max(.1,i*.5)),difficultyTint((i+1)*.5));
    }
    canvas.box({railArea.x,railArea.cy()-8,a-railArea.x,16},0,base.alpha(.8f));
    canvas.box({b,railArea.cy()-8,railArea.r()-b,16},0,base.alpha(.8f));
    float mid=(a+b)*.5f;
    for(int k=0;k<2;++k){
        Rect hit{k?mid:railArea.x-23,railArea.y,k?railArea.r()+23-mid:mid-railArea.x+23,railArea.h};
        auto& n=node({A::OsuRange,0,k},hit,k?L"Maximum stars":L"Minimum stars");
        n.range=true;n.lo=0;n.hi=100;n.value=k?p.high:p.low;
        n.track=screen({railArea.x-4,railArea.y,railArea.w+8,railArea.h});
        float center=k?std::max(b,mid+18):std::min(a,mid-18);
        int value=k?p.high:p.low;
        auto dye=value>=80?Color::rgb(0x545365):difficultyTint(std::max(.1,value*.1));
        float emphasis=n.hover.unit()+n.press.unit();
        Rect grip=Rect{center-17,railArea.cy()-12,34,24}.inset(-1.2f*emphasis);
        sheared(grip,6,mix(dye,white,.10f*emphasis));
        auto text=value==100?Str(L"∞"):std::format(L"{:.1f}",value*.1);
        canvas.text(text,grip,value==100?20:12,value>=65?white:fieldBg,760,Mid);
    }
    for(int i=0;i<4;++i){
        auto cell=cells[i];
        auto& value=(*options[i])[selected[i]];
        Str prefix=i==0?L"Sort":i==1?L"Group":L"";
        auto& n=node({A::OsuFilter,Id(i+1),-1},cell,prefix.empty()?value:prefix+L" by "+value);
        sheared(cell,7,fieldBg.alpha(.56f));
        float inset=9;
        if(i<2&&cell.w>132){
            inset+=canvas.text(prefix,{cell.x+8,cell.y,49,cell.h},12,pink,700)+6;
        }
        canvas.text(value,{cell.x+inset,cell.y,cell.w-inset-23,cell.h},13,white,640);
        float fold=motion.menuId==i+1?motion.menu.value:0;
        canvas.rotatingIcon(ic::expand_more,{cell.r()-23,cell.y,20,cell.h},16,pink,180*fold);
        state(n,cell,6,white);
    }
}

// The crop, off-screen render target and final rounded mask must agree
// on every frame. Keep controls in the resting pane to avoid reflow.
void App::advanceOsuFrame(){
    auto& p=pulse;
    if(!p.motion)p.motion=std::make_shared<OsuMotion>();
    float phase=(p.launching||p.returning)?islandPull.stage.unit():0;
    auto& crop=p.motion->backdrop;
    if(p.flight.grabbed){
        // The rim follows the same spring as the Island. Store the pose so
        // releasing partway can reverse it without a jump to the rest crop.
        crop.progress=std::clamp(p.flight.edge,0.f,1.f);
        p.frame=osu::BackdropMotion::smooth(crop.progress);
    }else{
        p.frame=crop.advance(p.busy||p.launching,phase,dt,reduce||cfg.preview,moving);
        if(p.returning)p.frame=std::max(p.frame,IslandMotion::ease(phase*3.f));
    }
}

void App::osuView(){
    auto& p=pulse;
    if(previewScope&&!p.indexed&&p.order.empty()){
        canvas.box(mainRect,0,theme.surface);
        canvas.icon(ic::album,mainRect.center(64,64),48,theme.accent);
        canvas.text(L"osu! Library",mainRect.center(240,32).move(0,47),18,theme.ink,700,Mid);
        return;
    }
    if(!p.motion)p.motion=std::make_shared<OsuMotion>();
    auto& motion=*p.motion;
    bool snap=reduce||cfg.preview||previewScope;
    auto held=byKey(pressed);
    bool draggingRange=held&&held->action.type==A::OsuRange;
    // A click lands between frames. Sample the new selection one display
    // interval into its motion so the first painted frame already responds.
    double lead=std::clamp(dt,1./120.,1./40.);
    if(p.revealSong&&!previewScope&&!snap&&motion.selected!=p.expandedIndex)
        motion.update(p.revision,p.expandedIndex,p.detailsHeight(),clock-lead,false,moving);
    motion.update(p.revision,p.expandedIndex,p.detailsHeight(),clock,snap||draggingRange,moving);
    Rect r=mainRect;
    auto ink=Color::rgb(0xffffff),scrim=Color::rgb(0x171720);
    // Hand the live crop to the viewer without chasing the mouse during a pull.
    bool entering=p.busy||p.launching;
    float align=previewScope?0.f:p.frame;
    Rect surface=mix(r,Rect{0,0,canvas.w(),canvas.h()},align);
    bool pointer=!reduce&&!modal&&!expanded&&mx>=0&&my>=0&&mx<canvas.w()&&my<canvas.h();
    bool holdCrop=!reduce&&(entering||scroll.held());
    float px=osu::BackdropMotion::followPointer(p.parallaxX,pointer?(mx-r.cx())*2/std::max(1.f,r.w):0,
                                               holdCrop,dt,snap,moving);
    float py=osu::BackdropMotion::followPointer(p.parallaxY,pointer?(my-r.cy())*2/std::max(1.f,r.h):0,
                                               holdCrop,dt,snap,moving);
    canvas.box(surface,0,scrim);
    if(p.shown){
        float travel=reduce?0.f:std::clamp(r.w*.033f,20.f,38.f);
        // Only the individual sleeves use scroll depth. Keep the selected
        // song anchored when the list accelerates or reverses direction.
        Rect background=r.inset(-travel-2).move(-travel*px,-(travel-13)*py);
        background=mix(background,Rect{0,0,canvas.w(),canvas.h()},align);
        // Keep the previous sleeve until the incoming texture is available.
        if(motion.background!=p.shown&&(canvas.imageSize(p.shown)>0||noArt.contains(p.shown))){
            if(clock-motion.coverStart>.12||!motion.outgoing)motion.outgoing=motion.background;
            motion.background=p.shown;motion.coverStart=clock;
        }
        float fade=snap?1.f:osu::quint(float(clock-motion.coverStart+lead)/.32f);
        if(fade<1&&motion.outgoing){
            canvas.image(motion.outgoing,background);
            moving=true;
        }else motion.outgoing=0;
        if(motion.background!=p.shown){
            osuCover(p.shown,background,0);
            if(motion.background)canvas.image(motion.background,background);
        }else{
            if(fade<1&&motion.outgoing)canvas.mask(surface,0,fade);
            cover(p.shown,background.inset(-14*(1-fade)*(1-align)),0,true);
            if(fade<1&&motion.outgoing)canvas.unmask();
        }
        auto dim=Color::rgb(0).alpha(.30f);
        canvas.gradient(surface,0,mix(scrim.alpha(.25f),dim,align),mix(scrim.alpha(.68f),dim,align));
    }
    // Wallpaper fills the window behind both floating bars. Keep controls
    // and the selected difficulty in the unobstructed part of the column.
    r=pageContent();
    float width=std::min(r.w-18,std::clamp(r.w*.70f,556.f,780.f));
    Rect column{r.r()-width,r.y,width,r.h};
    barTitle=L"osu! Library";
    barBack=true;
    Rect filters{column.x,r.y+6,column.w-7,119};
    if(osuGlassReady())p.filters=filters;
    float top=filters.b()+5;
    if(!p.status.empty()||p.scanning||p.filtered.empty()){
        Str message=p.scanning?L"Finding local beatmaps…":!p.status.empty()?p.status:L"No matching beatmaps";
        Rect textArea{column.x+12,top,column.w-18,38};
        canvas.box(textArea,9,scrim.alpha(.82f));
        canvas.text(message,textArea.inset(5),13,ink,600,Left,0,true);
        node({A::Text,0,212},textArea,message);
        top+=42;
    }
    float extra=motion.height;
    if(!previewScope&&p.revealSong&&p.expandedIndex>=0){
        float viewport=std::max(1.f,r.b()-top);
        scroll.bounds(std::max(0.f,p.songHeight+p.detailsHeight()-viewport+22),viewport,reduce);
        float destination=p.tops[p.expandedIndex]+std::max(0.f,(p.choice+1)*Pulse::mapStride+Pulse::songStride-viewport+8);
        if(cfg.preview||reduce)scroll.jump(destination);else scroll.to(destination);
        p.revealSong=false;
    }
    beginScroll(top);scope=51;
    float offset=scroll.get();
    auto start=std::lower_bound(p.tops.begin(),p.tops.end(),offset+scroller.y-top-extra-Pulse::songStride);
    int first=std::max(0,int(start-p.tops.begin()));
    for(int i=first;i<int(p.filtered.size());++i){
        float y=top+p.tops[i]+motion.before(i);
        if(y-offset>scroller.b()+33)break;
        bool selected=i==p.expandedIndex;
        Id id=p.filtered[i];
        auto group=motion.groups.find(i);
        float highlight=0;
        if(group!=motion.groups.end()){
            auto& g=group->second;
            highlight=g.highlight.value;
            float h=g.extent*g.amount;
            float detailsY=y+Pulse::songStride;
            if(h>1&&detailsY+h>scroller.y+offset&&detailsY<scroller.b()+offset)
                osuDifficulties({column.x,detailsY,width,h},id,g.amount,!selected);
        }
        if(y+Pulse::songStride<scroller.y+offset)continue;
        const auto& maps=p.maps.at(id);
        auto& indices=p.matches.at(id);
        const auto* track=song(id);
        float curve=carouselCurve(y+39,scroller,offset);
        float delay=std::clamp((y-offset-top)/Pulse::songStride,0.f,6.f)*.021f;
        float enter=snap||draggingRange?1.f:osu::quint((float(clock-motion.filtered)-delay)/.4f);
        moving|=enter<1;
        float indent=curve+57-52*highlight+88*(1-enter);
        int phase=std::clamp(int((y-offset-top+38)/68),0,7);
        float slide=previewScope?0:(width+36)*p.flight.at(4+phase);
        Rect row{column.x+indent+slide,y,width-indent+12,77};
        if(!p.headings[i].empty()){
            Rect groupHeader{column.x+32+slide,y-30,width-32,27};
            canvas.box(groupHeader,8,scrim.alpha(.78f));
            canvas.text(p.headings[i],groupHeader.move(12,0),14,ink,700);
        }
        auto& n=node({A::OsuSong,id},row,track->title,selected);
        n.disabled=p.scanning||p.preparing()||together.guest();
        auto& poseRow=motion.row(n.key,clock);
        float hover=poseRow.hover.step(n.key==hot,clock,.1f,1.f,snap,moving);
        if(enter<1)canvas.mask(row.inset(-3),12,enter);
        float elastic=highlight;
        if(selected&&!snap&&!draggingRange){
            float age=float(clock-group->second.changed)/.60f;
            elastic+=osu::elastic(age,.30f)-osu::quint(age);
            moving|=age<1;
        }
        float border=19*std::clamp(elastic,0.f,1.3f);
        if(highlight>0){
            canvas.box(season::festive()?row:row.inset(-1),11,ink.alpha(highlight));
            if(border>6)canvas.rotatingIcon(ic::keyboard_arrow_down,{row.x,row.y,border,row.h},
                16,scrim.alpha(highlight),-90*(1-highlight));
        }
        Rect body=row;
        body.x+=border;body.w-=border;
        canvas.mask(body,10);
        float depth=2*(body.cy()-offset-scroller.cy())/std::max(1.f,scroller.h);
        bool over=pointer&&n.key==hot&&!p.menu;
        auto& art=poseRow.art;
        art.update(px,py,depth,over?2*(mx-body.cx())/std::max(1.f,body.w):0,
                   over?2*(my+offset-body.cy())/body.h:0,dt,snap,reduce,moving);
        // The row slides sideways on the carousel. Keep the texture at
        // a constant width behind its mask to avoid zooming on every tick.
        float zoom=reduce?0:7*hover;
        float padX=reduce?0:28+zoom,padY=reduce?0:51+zoom;
        Rect sleeve{column.x+slide-padX,body.y-padY,width+12+2*padX,body.h+2*padY};
        cover(id,sleeve.move(art.x,art.y),0);
        canvas.gradient(body,0,Color::rgb(0x080915).alpha(.71f),Color::rgb(0x080915).alpha(.23f));
        canvas.unmask();
        float x=body.x+15;
        canvas.text(track->title,{x,y+4,body.w-75,28},20,ink,720);
        canvas.text(track->artist,{x,y+31,body.w-75,20},14,ink.alpha(.92f),620);
        for(int k=0;k<int(indices.size())&&x+9<body.r()-42;++k){
            canvas.box({x,y+56,7,13},3.5f,difficultyTint(maps[indices[k]].stars));
            x+=10;
        }
        if(hover>0)canvas.box(row,10,Color::rgb(0x80cbff).alpha(.14f*hover));
        state(n,row,10,ink,false);
        if(current&&id!=current&&!together.guest()){
            Rect next{body.r()-53,body.cy()-18,36,36};
            button({A::OsuNext,id},next,ic::queue_play_next,L"Play next · "+track->title,
                   scrim.alpha(.68f),ink,20).disabled=p.scanning||p.preparing();
        }
        if(enter<1)canvas.unmask();
    }
    // The scroll target uses the final expansion. Preserve the tail of
    // collapsing panels until the last row actually leaves the viewport.
    endScroll(top+p.songHeight+std::max(extra,p.detailsHeight()));
    if(!osuGlassReady()){
        osuFilters(filters,false);
        if(motion.menu.value>0)osuFilters(filters,true);
    }
    // Ambient particles need no full-rate loop while the library is idle.
    if(motion.ambient&&!snap&&!modal&&!expanded&&!p.preparing()&&GetForegroundWindow()==hwnd)
        SetTimer(hwnd,osuAmbientTimer,33,nullptr);
}

// Adapted from osu!lazer PanelBeatmap, Panel and Carousel.offsetX.
// At the reference scale a 45-unit panel and 3-unit gap occupy 52 DIPs.
void App::osuDifficulties(Rect r,Id id,float reveal,bool closingGroup){
    auto& p=pulse;
    auto& maps=p.maps.at(id);
    const auto& indices=p.matches.at(id);
    constexpr float stride=Pulse::mapStride,rowH=48.75f;
    auto white=Color::rgb(0xffffff),panelShade=Color::rgb(0x151421);
    float px=p.parallaxX.get(),py=p.parallaxY.get();
    float start=r.y;
    float offset=scroll.get();
    int first=std::max(0,int((scroller.y+offset-start)/stride));
    auto& motion=*p.motion;
    bool snap=reduce||cfg.preview;
    const float end=std::min(scroller.b()+offset,r.b());
    auto clipBefore=hitClip;
    hitClip=hitClip.intersect(screen(r));
    canvas.clip(r);
    float groupOpacity=closingGroup?reveal*reveal:std::min(1.f,reveal*2);
    for(int i=first;i<int(indices.size())&&start+i*stride<end;++i){
        auto& map=maps[indices[i]];
        float top=start+i*stride;
        bool selected=!closingGroup&&i==p.choice;
        float curve=carouselCurve(top+rowH*.5f,scroller,offset);
        // The same control owns its motion and hit bounds across a reversal.
        Rect row{r.x+curve+80,top,r.w-curve-68,rowH};
        auto& n=node({A::PulseStart,id,i},row,map.name,selected);
        n.disabled=closingGroup||p.scanning||p.preparing()||together.guest();
        auto& poseRow=motion.row(n.key,clock);
        float age=snap?3.f:float(clock-poseRow.appeared)+.026f;
        float lift=poseRow.highlight.step(selected,clock,.4f,.4f,snap,moving);
        float hover=poseRow.hover.step(n.key==hot&&!closingGroup,clock,.1f,1.f,snap,moving);
        float entrance=osu::quint(age/.225f);
        float slide=closingGroup?100*(1-reveal):68*(1-entrance);
        float indent=curve+12+68*(1-lift)+slide;
        int order=std::clamp(int((top-offset-scroller.y+24)/52),0,7);
        float depart=previewScope?0:(r.w+42)*p.flight.at(4+order);
        row={r.x+indent+depart,top,r.w-indent+12,rowH};
        n.unclipped=screen(row);
        n.bounds=n.unclipped.intersect(hitClip);
        n.status=map.stars>0?std::format(L"{:.2f} stars",map.stars):map.mode;
        if(!map.mapper.empty())n.status+=L", mapped by "+map.mapper;
        float opacity=groupOpacity*entrance;
        if(opacity<1)canvas.mask(row.inset(-3),12,opacity);
        moving|=age<.4f;
        auto tint=difficultyTint(map.stars);
        auto light=map.stars>=6.5?Color::rgb(0xffdd77):tint;
        auto on=map.stars>=6.5?light:panelShade;
        float bright=hover;
        if(!season::festive())if(lift>0)canvas.box(row.inset(-2),12,light.alpha(.37f*lift));
        canvas.box(row,11,tint);
        canvas.circle(row.x+7,row.cy(),4.6f,on);
        canvas.circle(row.x+7,row.cy(),3.6f,tint);
        canvas.circle(row.x+7,row.cy(),2.8f,on);
        Rect body{row.x+14,row.y+.4f,row.w-14,row.h-.8f};
        canvas.mask(body,10);
        auto base=Color::rgb(0x34373e);
        auto a=mix(base,tint,.23f+.08f*lift),b=mix(Color::rgb(0x303339),tint,.05f+.18f*lift);
        canvas.gradient(body,0,mix(a,white,.10f*bright),mix(b,white,.08f*bright));
        // Draw thin equilateral outlines with a stable seed per difficulty.
        // The layer moves opposite to the cover; the text never drifts.
        uint32_t seedValue=uint32_t(id)^uint32_t(i*257);
        auto sample=[&]{seedValue=1664525u*seedValue+1013904223u;return float(seedValue>>8)/16777216.f;};
        for(int k=0;k<int(body.w*.02f);k++){
            float x=body.x+body.w*(.24f+.81f*sample())+px*10;
            float size=52+sample()*49;
            float phase=sample(),velocity=15*(.18f+.64f*sample());
            float travel=body.h+.8660254f*size+16;
            float drift=snap?0.f:float(std::fmod(motion.particleTime*velocity,double(travel)));
            float y=body.b()+8-std::fmod(phase*travel+drift,travel)+py*6;
            motion.ambient=true;
            float bottom=y+.8660254f*size;
            auto line=tint.alpha(.10f+.13f*sample());
            canvas.line(x,y,x-size*.5f,bottom,1.1f,line);
            canvas.line(x,y,x+size*.5f,bottom,1.1f,line);
            canvas.line(x-size*.5f,bottom,x+size*.5f,bottom,1.1f,line);
        }
        canvas.unmask();
        float tx=body.x+7;
        if(!map.grade.empty()){
            bool silver=map.grade.back()==L'H';
            auto grade=silver?map.grade.substr(0,map.grade.size()-1):map.grade;
            auto colour=Color::rgb(silver?0xdde7f7:grade==L"SS"?0xff42b8:grade==L"S"?0xffd150:
                grade==L"A"?0x9bee51:grade==L"B"?0x61c6ff:grade==L"C"?0xffab65:0xff5363);
            Rect rank{tx,row.cy()-8.5f,34,17};
            canvas.box(rank,9,colour);
            canvas.text(grade,rank,14,panelShade,850,Mid);
            tx+=39;
        }
        float span=r.r()-tx-17;
        float name=canvas.text(map.name,{tx,top+3,span,20},14,white,660);
        if(!map.mapper.empty()&&span-name>47){
            auto author=span-name<124?map.mapper:L"mapped by "+map.mapper;
            canvas.text(author,{tx+name+4,top+5,span-name-4,18},12,white.alpha(.85f),540);
        }
        if(map.stars>0){
            Rect badge{tx,top+26,47,15};
            canvas.box(badge,8,tint);
            canvas.icon(ic::star,{tx+3,badge.y,13,15},11,on,true);
            canvas.text(std::format(L"{:.2f}",std::floor(map.stars*100)/100),{tx+15,badge.y,30,15},10.5f,on,820,Mid);
            for(int k=0;k<10&&61+k*10<span;++k){
                float weight=std::clamp(float(map.stars)-k,0.f,1.f);
                float elapsed=age-.08f*k;
                if(elapsed<1)moving=true;
                if(elapsed<=0)continue;
                float size=(3.5f+5.5f*weight)*osu::elastic(elapsed,.60f);
                float alpha=(.53f+.47f*weight)*std::min(1.f,elapsed/.1f);
                if(size>.1f)canvas.icon(ic::star,{tx+50+10*k,badge.y,10,15},size,light.alpha(alpha),true);
            }
        }else canvas.text(map.mode,{tx,top+24,span,18},12,white.alpha(.8f),600);
        if(!closingGroup&&n.rippleAge<.46f&&!snap)
            canvas.box(row,11,white.alpha(.28f*(1-osu::quint(n.rippleAge/.46f))));
        state(n,row,11,white,false);
        if(opacity<1)canvas.unmask();
    }
    canvas.unclip();hitClip=clipBefore;
}

void App::ariaFrame(Rect r,double ms){
    auto renderer=pulse.aria;
    if(r.w>0&&r.h>0)renderer->present(canvas,r);
    // One outstanding GPU readback. The next request takes the latest audio
    // timestamp instead of queuing stale frames while the window is resizing.
    if(pulse.returning||renderer->pending)return;
    auto w=UINT(std::lround(canvas.w()*scale)),h=UINT(std::lround(canvas.h()*scale));
    bool resize=w!=renderer->width||h!=renderer->height;
    if(resize){
        if(!renderer->resizeTime)renderer->resizeTime=clock+.16;
        if(clock<renderer->resizeTime){moving=true;return;}
    }else renderer->resizeTime=0;
    if(!resize&&std::abs(ms-renderer->presented)<.01)return;
    renderer->pending=true;
    Pixels next;
    if(!renderer->fresh)next=std::move(renderer->pixels);
    pulse.worker.enqueue([this,renderer,token=pulse.request.get_token(),ms,w,h,resize,next=std::move(next)]()mutable{
        if(token.stop_requested())return;
        auto target=resize?std::make_shared<osu::Aria>():renderer;
        bool ok=false;
        try{
            if(resize)target->lease=renderer->lease;
            ok=(!resize||target->init(renderer->map,w,h,std::static_pointer_cast<plugins::Module>(renderer->lease)->surface,token))&&!token.stop_requested()&&target->frame(ms,next,token);
        }catch(...){}
        if(token.stop_requested())return;
        post([this,token,renderer,target,next=std::move(next),ms,ok]()mutable{
            if(token.stop_requested()||pulse.aria!=renderer)return;
            if(!ok){leavePulse(false);showToast(L"Pulse renderer stopped");return;}
            target->pixels=std::move(next);target->fresh=true;
            target->pending=false;target->presented=ms;
            if(renderer!=target){
                renderer->bitmap.Reset();renderer->context.Reset();
                pulse.aria=target;
                pulse.worker.enqueue([old=std::move(renderer)]{});
            }
            request();
        });
    });
}

void App::drawNotes(Rect r){
    auto& p=pulse;auto& chart=p.chart;
    double at=position;
    if(playing){
        auto sample=audio->presentation();
        if(sample.wall>0&&std::abs(sample.sourceEnd-position)<.75)
            at=std::max(0.,sample.sourceEnd+std::clamp(clock-sample.wall,-.3,0.)*audio->playbackRate.load());
        moving=true;
    }
    if(p.aria){
        ariaFrame(r,(cfg.preview?cfg.startPosition:at)*1000);
        return;
    }
    // Aria's replay renderer supports standard mode. The other modes keep
    // their native lane displays and never use the standard-mode renderer.
    canvas.box(r,0,Color::rgb(0x11121c));
    if(!canvas.image(p.background,r))canvas.image(current,r);
    canvas.box(r,0,Color::rgb(0x080812).alpha(.55f));
    float ms=float(at*1000);
    auto& notes=chart.notes;
    auto first=std::ranges::lower_bound(notes,ms-chart.longest-180,{},&osu::Note::time);
    auto last=std::ranges::upper_bound(notes,ms+chart.lead,{},&osu::Note::time);
    float unit=std::min(r.w/640,r.h/480);
    const Color colors[]={Color::rgb(0x89dcff),Color::rgb(0xf5a6d3),Color::rgb(0xc1adff),Color::rgb(0x83f0cf)};
    for(auto it=last;it!=first;){
        auto& note=*--it;
        if(ms>note.end+180)continue;
        float until=note.time-ms;
        float age=std::clamp(until/chart.lead,0.f,1.f);
        float alpha=ms>note.end?1+(note.end-ms)/180:std::min(1.f,(1-age)*5);
        auto pos=osu::location(note,ms);
        float x=r.cx()+(pos.x-256)*unit,y=r.cy()+(pos.y-192)*unit;
        auto color=colors[(it-notes.begin())/4%4].alpha(alpha);
        if(chart.mode==L"mania"||chart.mode==L"fruits"){
            int lane=std::min(chart.keys-1,note.x*chart.keys/512);
            if(chart.mode==L"mania")x=r.cx()+((lane+.5f)/chart.keys-.5f)*410*unit;
            y=r.y+r.h*(.9f-.82f*age);
            float half=chart.mode==L"mania"?std::min(29.f,184.f/chart.keys):13.f;
            float tail=r.y+r.h*(.9f-.82f*std::clamp((note.end-ms)/chart.lead,0.f,1.f));
            if(tail<y)canvas.box({x-half*unit,tail,2*half*unit,y-tail},5*unit,color.alpha(.52f));
            canvas.box({x-half*unit,y-6*unit,2*half*unit,12*unit},6*unit,color);
        }else{
            if(chart.mode==L"taiko"){x=r.x+r.w*(.15f+.77f*age);y=r.cy();}
            float d=unit*(17+4*(1-age));
            canvas.circle(x,y,d,color);
            canvas.circle(x,y,d*.39f,Color::rgb(0xffffff).alpha(alpha));
            float ring=d+unit*(4+age*28);
            canvas.box({x-ring,y-ring,2*ring,2*ring},ring,color,2*unit);
        }
    }
}
void App::drawPulse(){
    canvas.begin(Color::rgb(0));
    Rect area{0,0,canvas.w(),canvas.h()};
    drawNotes(area);
    node(A::PulseClose,area,L"Return to player").hideTooltip=true;
}
}
