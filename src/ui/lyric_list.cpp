// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/apple_frame.h"
#include "lyric_regions.h"

namespace pm {
bool App::appleLyrics()const{
    return dest.page==Page::Lyrics&&(islandLyricsSession||lyricTheme==LyricTheme::AppleMusic)&&current&&!expanded&&
        !searchFocus&&!pages.visible()&&!shade.visible()&&!shade.entering&&!shade.returning;
}
bool App::showPanelLyrics()const{
    return panelLyrics.enabled&&!expanded&&sidePlayer(dest.page)&&dest.page!=Page::Lyrics;
}

// A scroll step represents a lyric, not a visual line. Measure outwards
// from the two rows straddling the playhead so even a long import only
// needs DirectWrite layouts for the visible text. Interpolate their actual
// centres to keep a wrapped phrase continuous as it crosses the anchor.
void App::lyricColumn(Rect area,float center,float font,bool side){
    auto track=active();
    if(!track||area.h<1||area.w<1)return;
    auto ink=side?theme.onTint:Color::rgb(0xffffff);
    if(lyrics.lines.empty()){
        bool waiting=textWaiting||lookup;
        View label=waiting?L"Finding lyrics…":lyricStatus.empty()?View(L"No lyrics yet"):View(lyricStatus);
        auto box=area.center(area.w,36).move(0,waiting?0.f:-23.f);
        canvas.text(label,box,std::min(font,label.size()>18?15.f:26.f),ink.alpha(.8f),690,Mid);
        node(A::Text,box,label);
        if(!waiting){
            float width=std::min(area.w,290.f);
            auto buttons=area.center(width,40).move(0,24);
            auto part=buttons;part.w=(width-6)/2;
            pill(A::ImportLyrics,part,ic::upload_file,L"Import lyrics",ink.alpha(.12f),ink,false,13);
            pill(A::FindLyrics,part.move(part.w+6,0),ic::search,L"Find lyrics",ink.alpha(.12f),ink,false,13);
        }
        return;
    }
    auto& list=side?panelLyrics.scroll:scroll;
    bool manual=(side?panelLyrics.manualUntil:freeScrollUntil)>clock;
    auto head=lyrics.playhead(lyricPosition(),track->offset);
    int count=int(lyrics.lines.size());
    float gap=font*(side?.61f:.68f),step=font*1.2f+gap;
    float limit=(count-1)*step;
    bool first=list.maximum()==0;
    list.bounds(limit,area.h,reduce);
    if(!side){
        canScroll=true;scroller=area;maxScroll=limit;
        lyricIndex=head.anchor;
    }
    if(lyrics.timed&&!manual&&!list.held()){
        float goal=std::max(0,head.anchor)*step;
        if(first||scrub>=0||std::abs(goal-list.get())>area.h*1.5f)list.jump(goal);
        else if(list.goal()!=goal){
            list.to(goal);
            // advanceTo() in render handles ongoing springs. A newly
            // targeted line needs display cadence starting this frame.
            moving|=list.active();
        }
    }
    float offset=list.get()/step;
    int anchor=std::clamp(int(std::floor(offset)),0,count-1);
    const int weight=side?710:690;
    const float inset=side?6.f:3.f;
    float width=area.w-2*inset;
    struct Row {float height,font;int face;};
    auto measure=[&](int i){
        auto& text=lyrics.lines[i].text;
        int face=canvas.lyricFace(text,lyrics.language,0,lyrics.japanese(text));
        float size=font;
        float lineHeight{};
        for(;;){
            lineHeight=canvas.wrappedHeight(text,width,area.h,size,weight,Left,face,-size*.018f);
            if(lineHeight<area.h*.78f||size<=14)break;
            size=std::max(14.f,std::floor(size*.85f));
        }
        return Row{std::max(size,std::ceil(lineHeight)),size,face};
    };
    // Reuse rows measured while walking up to the top of the viewport.
    // No references into the lyrics or DirectWrite cache survive a frame.
    std::array<Row,24> around{};
    const auto at=[&](int i){
        int slot=anchor+1-i;
        if(slot<0||slot>=int(around.size()))return measure(i);
        if(around[slot].height==0)around[slot]=measure(i);
        return around[slot];
    };
    auto row=at(anchor);
    auto next=anchor+1<count?at(anchor+1):row;
    float stride=(row.height+next.height)*.5f+gap;
    if(!lyrics.timed)center=area.y+std::min(area.h*.45f,font*2.35f);
    float y=center-(offset-anchor)*stride-row.height*.5f;
    int firstRow=anchor;
    while(firstRow>0&&y>area.y){
        row=at(--firstRow);
        y-=row.height+gap;
    }
    auto prior=hitClip;hitClip=area.intersect(prior);
    canvas.clip(area);
    float fade=area.h*(side?.12f:.22f);
    if(!lyrics.timed)fade=std::min(fade,font*1.35f);
    for(int i=firstRow;i<count&&y<area.b();++i){
        if(i!=firstRow)row=at(i);
        Rect box{area.x+inset,y,width,row.height};
        Rect target{area.x,y-gap*.38f,area.w,row.height+gap*.76f};
        float opacity=.87f;
        if(lyrics.timed){
            bool currentLine=i==head.displayed||i==head.overlapping;
            auto& n=node({A::SeekLyric,Id(i),int(side)},target,lyrics.lines[i].text,currentLine);
            n.hideTooltip=true;
            bool focused=keyboard&&focus==n.key;
            if(focused)focusLayer(target,11,ink.alpha(.8f),1.5f,1);
            float hint=n.hover.unit()*(side?1.f:stage.controls.unit());
            float dim=side?(i<head.anchor?.42f:.62f):(i<head.anchor?.26f:.32f);
            if(manual)dim=std::max(dim,.64f);
            opacity=std::lerp(dim,.97f,std::max({n.color.unit(),hint*.76f,focused?1.f:0.f}));
        }else node({A::Text,Id(i),int(side)},target,lyrics.lines[i].text);
        // Canvas reuses the same gradient brush for fades. Finish one
        // edge before changing its direction for the opposite edge.
        bool top=box.y<area.y+fade,bottom=box.b()>area.b()-fade;
        if(top)canvas.fadeMask({area.x,area.y+fade,area.w,-fade});
        else if(bottom)canvas.fadeMask({area.x,area.b()-fade,area.w,fade});
        const auto& line=lyrics.lines[i];
        const float spacing=-row.font*.018f;
        // Use the exact layout measured above, including variable font
        // spacing, wrapped lines, ligatures and combining accents.
        bool sweep=!reduce&&lyrics.timed&&(i==head.displayed||i==head.overlapping)&&
                   !line.tokens.empty()&&canvas.context();
        canvas.text(line.text,box,row.font,ink.alpha(sweep?opacity*.42f:opacity),weight,Left,row.face,true,spacing);
        if(sweep){
            auto layout=canvas.typeset(line.text,width,box.h,row.font,weight,Left,row.face,true,spacing);
            // The playback clock in render() already advances the sweep.
            paintKaraoke(canvas.context(),layout,box,ink.alpha(opacity),line.karaoke(head.seconds));
        }
        if(top||bottom)canvas.unmask();
        y+=row.height+gap;
    }
    canvas.unclip();
    hitClip=prior;
}

void App::panelLyricView(Rect area){
    if(area.h<50)return;
    panelLyrics.bounds=area;
    auto size=std::clamp(std::min(area.w*.071f,area.h*.113f),17.f,25.f);
    lyricColumn(area,area.y+area.h*.42f,size,true);
    if(lyrics.timed&&clock<panelLyrics.manualUntil)
        pill({A::Continue,1},{area.r()-94,area.b()-36,94,34},ic::lyrics,L"Follow",theme.accent,theme.onAccent,false,13);
}

void App::appleLyricView(float reveal){
    auto t=active();
    if(!t)return;
    float w=mainRect.w,h=mainRect.h;
    float easeR=flow::smooth(reveal);
    auto white=Color::rgb(0xffffff);
    // Bound the brightness independently of the light/dark UI preference.
    // The existing palette follows artwork changes and Album colours.
    auto dye=Color::rgb(seed);
    auto tone=mix(Color::rgb(0x05091d),dye,.22f);
#if YADA_FULL
    const bool canVideo=t->music()&&videoStatus.trackId==current&&videoStatus.available&&!videoStatus.failed;
#else
    constexpr bool canVideo=false;
#endif
    auto [stacked,span,gap,d,meta,space,art,rail]=appleFrame(w,h,videoAspect.get(),canVideo,islandLyricsSession);
    appleSurface(canvas,mainRect,0,dye,1,1,
        islandLyricsSession?art:Rect{},[&]{
            if(videoShowing())drawVideoCover(art,0,1);
            else cover(current,art,0,true);
        });
    float artW=art.w,artH=art.h;
    artRect=art;
    float radius=std::min(artW,artH)*.024f;
    auto& coverButton=node(A::CoverTap,art,playing?L"Pause on cover":L"Play on cover");
    coverButton.artwork=art;coverButton.hideTooltip=true;
    if(!islandLyricsSession&&(!flying||flying!=current)){
        if(videoShowing())drawVideoCover(art,radius,1);
        else cover(current,art,radius,true);
    }
    advanceFlight();
    if(keyboard&&focus==coverButton.key)focusLayer(art,radius,white,2,-4);
    float hint=coverButton.hover.unit()*stage.controls.unit();
    if(hint>.01f){
        float size=std::clamp(std::min(artW,artH)*.15f,44.f,76.f);
        auto badge=art.center(size,size);
        canvas.circle(badge.cx(),badge.cy(),size*.5f,Color::rgb(0x000000).alpha(.34f*hint));
        canvas.icon(playing?ic::pause:ic::play_arrow,badge,size*.57f,white.alpha(hint),true);
    }

    float railY=rail.cy();
    double pos=scrub>=0?scrub:position;
    auto& timeline=node(A::Seek,rail,L"Seek");
    timeline.range=true;timeline.value=pos;timeline.lo=0;timeline.hi=std::max(1.,length);
    timeline.disabled=length<=0;
    auto timeBox=Rect{rail.x,railY-1.53f*meta,rail.w,meta};
    auto timeSize=std::max(11.f,meta*.65f);
    canvas.text(timeText(pos),timeBox,timeSize,white.alpha(.64f),620);
    if(length>0)canvas.text(L"−"+timeText(std::max(0.,length-pos)),timeBox,timeSize,white.alpha(.64f),620,Right);
    float ratio=float(std::clamp(pos/timeline.hi,0.,1.));
    if(liquidSliders())glassTrack(timeline,rail,ratio);
    else{
        float emphasis=std::max(timeline.hover.unit()*stage.controls.unit(),timeline.press.unit());
        float height=std::clamp(d*.0075f,3.f,5.f)+emphasis*2;
        auto progress=rail.center(rail.w-8,height);
        canvas.box(progress,height*.5f,white.alpha(.22f));
        progress.w*=ratio;
        canvas.box(progress,height*.5f,white.alpha(.85f));
        if(emphasis>0)canvas.circle(progress.r(),railY,5*emphasis,white);
    }
    if(keyboard&&focus==timeline.key)focusLayer(rail,10,white,1.5f);
    Rect titleBox{rail.x,railY+meta*.38f,rail.w,meta*1.16f};
    auto byline=t->artist;
    if(!t->album.empty()&&t->artist!=t->album){
        if(!byline.empty())byline+=L" — ";
        byline+=t->album;
    }
    auto credit=titleBox.move(0,titleBox.h);
    node({A::Text,current,1},titleBox,t->title);
    canvas.text(t->title,titleBox,meta,white.alpha(.94f),730,Mid,0,false,-.32f);
    if(!byline.empty()){
        node({A::Text,current,2},credit,byline);
        canvas.text(byline,credit,meta*.97f,white.alpha(.65f),510,Mid,0,false,-.24f);
    }
    float belowArt=credit.b();
#if YADA_FULL
    if(canVideo){
        float tw=std::min(rail.w,84.f);
        Rect toggle{art.cx()-tw*.5f,belowArt+10,tw,34};
        belowArt=toggle.b();
        ThemeScope scoped(theme);
        theme.surface=Color::rgb(0x121629);
        theme.onTint=white;
        theme.accent=Color::rgb(0xffffff);
        theme.onAccent=Color::rgb(0x101322);
        videoToggleControls(toggle,white,white.alpha(.76f));
    }
#endif

    float columnX=art.r()+gap;
    Rect column{columnX,0,art.x+span-columnX,h};
    if(stacked){
        float start=belowArt+h*.023f;
        column={w*.10f,start,w*.8f,h-start};
    }
    float font=std::clamp(column.w/12.8f,22.f,std::max(22.f,h*.063f));
    float colSlide=(1.f-easeR)*28.f;
    if(easeR<.999f)canvas.mask(column,0,easeR);
    lyricColumn(column.move(0,colSlide),(stacked?column.y+column.h*.35f:art.cy())+colSlide,font,false);
    if(easeR<.999f)canvas.unmask();
    // No permanent toolbar, player dock, or hit targets from the library.
    float opacity=stage.controls.unit();
    if(opacity>.01f){
        auto first=visible.size();
        auto ink=white.alpha(opacity*.86f);
        button(A::Back,{16,14,42,42},ic::arrow_back,L"Back",{},ink,24);
        button({A::LyricSources,1},{w-104,14,42,42},ic::manage_search,L"Lyrics sources",{},ink,23);
        button(A::LyricSettings,{w-58,14,42,42},ic::settings,L"Lyrics list settings",{},ink,23);
        if(opacity<.4f)visible.resize(first);
    }
    if(lyrics.timed&&freeScrollUntil>clock)
        pill(A::Continue,{column.cx()-54,column.b()-59,108,39},ic::lyrics,L"Follow",white,tone);
    if(island.problem&&clock<toastUntil)
        canvas.text(toast,{w*.14f,12,w*.72f,40},15,white,620,Mid);
}
}
