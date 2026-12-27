// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/cover_frame.h"
#include "lyric_regions.h"

namespace pm {
namespace {
constexpr float toolsWidth=316,optionHeight=39;
constexpr uint64_t fullImage=0x8000000000000000ull;
Color vocalInk(const Theme& theme){
    // The keyline lets us keep the original image fully visible.
    auto light=[](Color c){return .2126f*c.r+.7152f*c.g+.0722f*c.b;};
    auto color=light(theme.accent)>.55f?theme.accent:theme.tint;
    auto saturate=[](float c){return std::clamp(1.95f*c-.95f,0.f,1.f);};
    color={saturate(color.r),saturate(color.g),saturate(color.b),1};
    if(light(color)<.68f)color=mix(color,Color::rgb(0xffffff),(.68f-light(color))/(1-light(color)));
    if(light(color)>.84f)color=mix(color,Color::rgb(0xffbc52),.52f);
    return color;
}
// A portrait window has enough vertical space to put the effects under
// a wide cover. In either layout keep the glass fader clear of the panel.
bool stackTools(Rect r,float aspect){
    return r.w<805&&r.h>=std::max(718.f,508.f+(r.w-74)/aspect*.76f);
}
Rect toolsBox(Rect r,float aspect){
#if YADA_LYRIC_EFFECTS
    constexpr float height=400;
    float sideHeight=r.h-131;
#else
    constexpr float height=208;
    float sideHeight=std::min(height,r.h-131);
#endif
    if(stackTools(r,aspect)){
        auto width=std::min(522.f,r.w-32);
        return {r.cx()-width/2,r.b()-118-height,width,height};
    }
    auto width=std::clamp(r.w*.39f,286.f,toolsWidth);
    return {r.r()-width-12,r.y+12,width,sideHeight};
}
View captionLocale(const Lyrics& lyrics,View preference){
    auto& langs=lyrics.captionLanguages;
    if(langs.empty()||preference.empty())return {};
    if(preference==L"auto"){
        auto it=std::ranges::find_if(langs,[](View code){return code==L"vi"||code.starts_with(L"vi-");});
        return it==langs.end()?View(langs.front()):View(*it);
    }
    auto it=std::ranges::find(langs,preference);
    return it==langs.end()?View{}:View(*it);
}
}
void App::showStageControls(){
    if(appleLyrics()){
        // The list sleeps even on pause, when there is no playback redraw.
        stage.awakeUntil=now()+2;
        SetTimer(hwnd,lyricControlsTimer,2010,nullptr);
    }else if(coverLyrics)stage.awakeUntil=now()+2.8;
    else return;
    if(stage.controls.unit()<1)request();
}
void App::toggleCoverLyrics(bool returnToWindow){
    island.lyric.flying=false;
    island.title.flying=false;
    stage.tools=false;
    if(!coverLyrics){
        if(!active())return;
        if(searchFocus)dismissSearch();
        stage.wasExpanded=expanded;
        stage.wasImmersive=immersive;
        // Lyrics fill only the existing client area. Only the explicit
        // full-screen command changes the Win32 frame or monitor placement.
        expanded=coverLyrics=true;
        stage.controls.jump(1);showStageControls();
        stage.index=-1;
    }else{
        coverLyrics=false;
        if(immersive&&(returnToWindow||!stage.wasImmersive))fullscreen(false);
        expanded=stage.wasExpanded;
    }
    if(coverLyrics&&active()&&active()->music()&&lyrics.needsLookup()&&!textWaiting)
        lookupMusicLyrics(*active());
    request();
}
void App::stageAction(Action a){
    switch(a.type){
    case A::MotionTools:stage.tools=!stage.tools;break;
#if YADA_LYRIC_EFFECTS
    case A::MotionStyle:
        if(a.arg<kinetic::styles){
            stage.style=kinetic::Style(a.arg);stage.index=-1;persist();
        }
        break;
    case A::MotionFont:
        stage.font=(stage.font+a.slot+lyricFontCount)%lyricFontCount;
        stage.index=-1;persist();break;
#endif
    case A::CaptionLanguage:{
        auto& codes=lyrics.captionLanguages;
        int count=int(codes.size())+2;
        auto found=std::ranges::find(codes,stage.caption);
        int selected=stage.caption==L"auto"?count-1:int(found-codes.begin());
        int index=(selected+a.slot+count)%count;
        stage.caption=index<count-2?codes[index]:index==count-1?L"auto":L"";
        persist();break;
    }
#if YADA_LYRIC_EFFECTS
    case A::MotionGroup:
        stage.group=kinetic::adjacentTextGroup(stage.group,a.slot);
        stage.scroll.reset();stage.refocus=true;break;
    case A::MotionPage:stage.scroll.to(stage.scroll.goal()+a.slot*stage.scroll.page()*.9);break;
    case A::MotionPart:
        if(kinetic::textGroup(stage.group)&&a.arg<=kinetic::lyricParts(stage.group).size()){
            stage.pins[stage.group]=unsigned(a.arg);stage.index=-1;
            if(stage.style==kinetic::Plain)stage.style=kinetic::Auto;
            persist();
        }
        break;
    case A::MotionReset:stage.pins={};stage.index=-1;stage.scroll.reset();persist();break;
#endif
    case A::PlainLine:plainLine=std::clamp(plainLine+a.slot,0,std::max(0,int(lyrics.lines.size())-1));break;
    default:break;
    }
    request();
}
Rect App::stagePlacement(Rect r){
    auto ratio=canvas.imageAspect(current|fullImage);
#if YADA_FULL
    if(videoShowing())ratio=videoStatus.aspect;
#endif
    if(!ratio)ratio=canvas.imageAspect(current);
    if(ratio<=0)ratio=1;
    stage.ratio.to(ratio);tick(stage.ratio,{330,.97});
    // Keep the footprint stable when the volume control grows or sleeps.
    // The six DIP rim reaches the window edge on the limiting axis. Only
    // shift an image off centre if the right shoulder needs the space.
    auto aspect=std::max(.1f,stage.ratio.get());
    auto box=toolsBox(r,aspect);
    auto q=stage.panel.unit();
    auto room=r;
    if(stackTools(r,aspect))room.h-=q*(r.b()-box.y+12);
    else room.w-=q*(box.w+16);
    return CoverFrame::fit(room,aspect);
}
void App::stagePlayer(Rect r,Rect photo,float radius,size_t firstControl,Control& artwork){
    auto track=active();
    if(!track)return;
    scope=32;
    canvas.mask(photo,radius);
    stageText(photo,artwork);
    canvas.unmask();
    float u=stage.controls.unit();
    auto count=visible.size();
    if(u>.001f){
        canvas.mask(r,0,u);
        auto dock=CoverFrame::dock(r,u).move(0,.28f*playerPull.get());
        stageDock(dock);
        stageTransport(dock);
        canvas.unmask();
        if(u<.45f)visible.resize(count);
    }
    if(stage.panel.unit()>.001f){
        float q=stage.panel.unit();
        float ratio=std::max(.1f,stage.ratio.get());
        auto options=toolsBox(r,ratio);
        if(stackTools(r,ratio))options.y+=(1-q)*55;
        else options.x+=(1-q)*72;
        stage.options=options;
        auto old=visible.size();
        canvas.mask(options,27,q);
        stageOptions(options);
        canvas.unmask();
        if(!stage.tools)visible.resize(old);
    }
    if(upNext.lift.unit()>.0001f||upNext.open){
        auto tray=r.move(0,(1-upNext.lift.unit())*68);
        queueSheet(tray,firstControl);
    }else upNext.travel=std::max(1.f,r.h-61);
}
void App::stageDock(Rect dock){
    canvas.box(dock,31,mix(theme.panel,theme.player,.64f).alpha(.954f));
}
void App::stageTransport(Rect dock){
    auto track=active();
    Rect controlStrip{dock.x+16,dock.b()-67,dock.w-32,58};
    auto ink=theme.onTint;
    auto secondary=ink.alpha(.74f);
    float breadth=std::clamp(controlStrip.w*.24f,165.f,246.f);
    Rect playbackBar=controlStrip.center(breadth,52);
    float side=(controlStrip.w-breadth)*.5f-14;
    bool compact=side<196;
    Rect photoExit{controlStrip.x,controlStrip.cy()-20,40,40};
    button({A::Expand,1},photoExit,ic::keyboard_arrow_down,L"Collapse player",theme.surface.alpha(.66f),ink,21);
    float start=photoExit.r()+12;
    if(together.status.live&&playbackBar.x-start>136){
        roomBadge({start,controlStrip.cy()-18,38,36},RoomEntry::Lyrics);
        start+=48;
    }
    if(together.room&&together.status.music.karaoke.interactive&&playbackBar.x-start>=42){
        bool live=together.sharingMic;
        button({A::Listen,Together::ShareMic},{start,controlStrip.cy()-18,36,36},live?ic::mic:ic::mic_off,
               together.startingMic?L"Cancel mic":live?L"Mute my mic":L"Share mic",
               live?theme.red:theme.surface,live?theme.surface:ink,19,18,live);
        start+=42;
        if(live&&playbackBar.x-start>=42){
            bool hear=together.room->monitoring();
            button({A::Listen,Together::Monitor},{start,controlStrip.cy()-18,36,36},ic::headphones,
                   hear?L"Stop hearing myself":L"Hear myself",hear?theme.accent:theme.surface,ink,19,18,hear);
            start+=42;
        }
    }
    float titleWidth=playbackBar.x-start-10;
    if(titleWidth>55){
        canvas.text(track->title,{start,controlStrip.cy()-23,titleWidth,25},16,ink,700);
        canvas.text(roomCredit(playback.cursor,track->artist,false),{start,controlStrip.cy()+1,titleWidth,21},13,secondary,520);
    }
    transport(playbackBar);
    auto right=controlStrip.r();
    auto color=theme.surface.alpha(.72f);
    if(side>247){
        button(A::Fullscreen,{right-40,controlStrip.cy()-20,40,40},immersive?ic::close_fullscreen:ic::open_in_full,
            immersive?L"Exit full screen":L"Full screen",color,ink,19);
        right-=47;
    }
    if(!compact){
        button({A::Like,current},{right-40,controlStrip.cy()-20,40,40},ic::favorite,
            track->liked?L"Unlike":L"Like",color,track->liked?theme.accent:ink,22,20,track->liked);
        right-=47;
    }
    const float groupW=std::min(145.f,side);
    connected({right-groupW,controlStrip.cy()-22,groupW,44},{
#if YADA_LYRIC_EFFECTS
        {A::MotionTools,ic::auto_awesome,L"Lyric effects and sync",stage.tools,Tone::Track},
#else
        {A::MotionTools,ic::settings,L"Lyric sync and captions",stage.tools,Tone::Track},
#endif
        {A::Lyrics,ic::lyrics,L"Hide cover lyrics",true,Tone::Track},
        {A::QueueSheet,ic::queue_music,L"Expand Up next",upNext.open,Tone::Track}
    });
    right-=groupW+8;
#if YADA_FULL
    const bool canVideo=track->music()&&videoStatus.trackId==current&&videoStatus.available&&!videoStatus.failed;
    if(canVideo){
        float avail=right-(playbackBar.r()+8);
        if(avail>=50.f){
            float w=std::min(82.f,avail),h=std::min(40.f,w*.5f);
            videoToggleControls({right-w,controlStrip.cy()-h*.5f,w,h},ink,secondary);
        }
        else if(avail>=40.f)videoToggleControls({right-40.f,controlStrip.cy()-20,40.f,40},ink,secondary);
    }
#endif
    auto rail=Rect{controlStrip.x+45,controlStrip.y-24,controlStrip.w-90,26};
    auto pos=scrub>=0?scrub:position;
    canvas.text(timeText(pos),{controlStrip.x,rail.y,43,26},12,secondary,610);
    canvas.text(timeText(length),{rail.r()+2,rail.y,43,26},12,secondary,610,Right);
    seekBar(rail);
}
void App::stageText(Rect photo,Control& artwork){
    if(!active())return;
    auto cursor=lyrics.playhead(lyricPosition(),active()->offset);
    int i=lyrics.timed?cursor.displayed:plainLine;
    Color white=Color::rgb(0xffffff),black=Color::rgb(0x050509);
    auto accent=vocalInk(theme);
    if(lyrics.lines.empty()){
        bool waiting=textWaiting||lookup;
        auto area=photo.center(std::min(278.f,photo.w-18),90);
        canvas.box(area.inset(-10),22,black.alpha(.68f));
        View label=waiting?L"Finding lyrics…":lyricStatus.empty()?View(L"No lyrics yet"):View(lyricStatus);
        canvas.text(label,area.move(0,-23),label.size()>18?15.f:22.f,white,730,Mid);
        if(!waiting){
            float width=area.w*.5f-3;
            pill(A::ImportLyrics,{area.x,area.cy()+4,width,42},ic::upload_file,L"Import",theme.accent,theme.onAccent);
            pill(A::FindLyrics,{area.cx()+3,area.cy()+4,width,42},ic::search,L"Find lyrics",theme.surface,theme.ink);
        }
        return;
    }
    if(i<0||i>=int(lyrics.lines.size())){
        // The cover breathes in the intro and in instrumental gaps. The
        // three dots are a cue only for the last seconds before the voice.
        if(cursor.nextVocal>=0){
            double before=cursor.nextVocal-cursor.seconds;
            if(before>0&&before<=3){
                auto y=std::min(photo.b()-41,canvas.h()-143);
                for(int j=0;j<3;++j){
                    auto x=photo.cx()+(j-1)*13;
                    canvas.circle(x,y,4.4f,black.alpha(.62f));
                    canvas.circle(x,y,3.4f,white.alpha(before<=3-j?1.f:.33f));
                }
            }
        }
        return;
    }
    auto& line=lyrics.lines[i];
    const bool japanese=lyrics.japanese(line.text);
#if YADA_LYRIC_EFFECTS
    const bool wide=photo.w>photo.h*1.28f;
    const double duration=lyrics.timed?line.end-line.time:4.;
    if(stage.version!=lyricRevision||stage.index!=i||stage.wide!=wide){
        stage.version=lyricRevision;stage.index=i;stage.wide=wide;
        stage.selected=kinetic::arrangeLyrics({line.text,duration,current,japanese,!line.words.empty(),wide,
            false,stage.style,stage.pins},i);
    }
#endif
    float alpha=std::clamp(1-std::abs(artSwipe.get())*2,0.f,1.f)*nowArt.unit();
    if(alpha<=.001f)return;
    canvas.mask(photo,0,alpha);
    if(season::festive())canvas.box(photo,0,black.alpha(.35f));
    auto textShadow=[&](View text,Rect bounds,float size,int weight,int face){
        if(season::festive())return;
        float d=std::clamp(size*.027f,1.f,2.6f);
        for(float x:{-d,d})for(float y:{-d,d})
            canvas.text(text,bounds.move(x,y+d*.45f),size,black.alpha(.76f),weight,Mid,face,true);
    };
    auto timing=line.karaoke(cursor.seconds);
    auto locale=captionLocale(lyrics,stage.caption);
    auto caption=line.caption(locale);
    // Give a screen reader the lyric that was actually drawn. Keep the
    // button name stable and leave its status empty during rests.
    artwork.status=line.text;
    if(!caption.empty()){artwork.status+=L'\n';artwork.status+=caption;}
    // Keep the lyric position independent of the control fade. Reserve
    // enough clearance for the caption and transport even on 16:9 video.
    auto scene=lyricScene(photo,canvas.h());
    Rect captionArea{photo.x+photo.w*.08f,0,photo.w*.84f,std::min(94.f,scene.h*.17f)};
    // Reserve a stable row for any trailing vocal from the previous line.
    // A lead and a backing voice can legitimately be lit at the same time.
    if(lyrics.timed&&i>0&&lyrics.lines[i-1].end>line.time+.001){
        Rect row{captionArea.x,scene.y,captionArea.w,captionArea.h};
        scene.y+=row.h;scene.h-=row.h;
        if(cursor.overlapping==i-1){
            auto& tail=lyrics.lines[i-1];
            float size=std::clamp(row.h*.36f,11.f,27.f);
            auto face=canvas.lyricFace(tail.text,lyrics.language,0,lyrics.japanese(tail.text));
            while(size>11){
                DWRITE_TEXT_METRICS m{};
                canvas.typeset(tail.text,row.w,row.h,size,620,Mid,face,true)->GetMetrics(&m);
                if(m.height<=row.h-4)break;
                --size;
            }
            textShadow(tail.text,row,size,620,face);
            canvas.sungText(tail.text,row,size,620,white.alpha(.72f),accent,tail.karaoke(cursor.seconds),true,Mid,face);
        }
    }
    if(!caption.empty()){
        scene.h-=captionArea.h;
        captionArea.y=scene.b();
    }
#if YADA_LYRIC_EFFECTS
    bool animated=false;
    if(!reduce&&!stage.selected.still){
        kinetic::Frame lyricFrame{line.text,lyrics.language,active()->title,active()->artist,stage.selected,
            lyrics.timed?cursor.seconds-line.time:duration*.5,lyrics.timed?line.visibleUntil-line.time:duration,
            0,i,japanese,!line.words.empty(),accent};
        lyricFrame.karaoke=timing;
        lyricFrame.font=stage.font;
        animated=stage.renderer.drawLyrics(canvas,scene,lyricFrame).drawn;
    }
    if(!animated)
#endif
    {
        Rect textArea=scene.center(scene.w*.85f,scene.h*.67f);
        int face=canvas.lyricFace(line.text,lyrics.language,stage.font,japanese);
        auto size=std::min(scene.w*.12f,scene.h*.15f);
        for(;size>13;size-=1.5f){
            DWRITE_TEXT_METRICS textBounds{};
            canvas.typeset(line.text,textArea.w,textArea.h,size,740,Mid,face,true)->GetMetrics(&textBounds);
            if(textBounds.height<textArea.h*.75f&&textBounds.width<=textArea.w)break;
        }
        textShadow(line.text,textArea,size,740,face);
        canvas.sungText(line.text,textArea,size,740,white.alpha(.81f),accent,timing,true,Mid,face);
    }
    if(!caption.empty()){
        auto area=captionArea;
        auto face=canvas.lyricFace(caption,locale,0,false);
        auto size=std::clamp(photo.h*.044f,12.f,30.f);
        DWRITE_TEXT_METRICS m{};
        while(size>11){
            canvas.typeset(caption,area.w-22,area.h,size,600,Mid,face,true)->GetMetrics(&m);
            if(m.height<=area.h-10)break;
            size-=1;
        }
        textShadow(caption,area.inset(4),size,600,face);
        canvas.text(caption,area.inset(4),size,white,600,Mid,face,true);
    }
    if(!lyrics.timed){
        auto y=std::min(photo.b()-62,canvas.h()-169);
        button({A::PlainLine,0,-1},{photo.cx()-87,y,40,40},ic::chevron_left,L"Previous lyric",black.alpha(.54f),white,20);
        button({A::PlainLine,0,1},{photo.cx()+47,y,40,40},ic::chevron_right,L"Next lyric",black.alpha(.54f),white,20);
        canvas.text(std::format(L"{} / {}",i+1,lyrics.lines.size()),{photo.cx()-46,y,92,40},14,white,620,Mid);
    }
    canvas.unmask();
}
void App::lyricCredit(Rect bounds,Align align){
    auto details=lyrics.wordTimed()?Str(L"Word sync"):Str{};
    if(!lyrics.language.empty())details+=(details.empty()?L"":L" · ")+lyrics.language;
    if(lyrics.unisonVideo.empty()){
        auto by=lyrics.source.empty()?Str(L"Local lyrics"):lyrics.source;
        if(!details.empty())by+=L"  ·  "+details;
        canvas.text(by,bounds,12.5f,theme.sub,550,align);
        return;
    }
    constexpr float size=12.5f;
    auto measure=[&](View text){return canvas.text(text,{0,0,1200,30},size,{},620)+5;};
    float siteWidth=measure(L"Unison"),name=lyrics.curator.empty()?0.f:measure(lyrics.curator)+11;
    auto extra=details.empty()?0.f:measure(details)+11;
    if(siteWidth+name+extra>bounds.w)extra=0;
    name=std::clamp(name,0.f,std::max(0.f,bounds.w-siteWidth-extra));
    float x=align==Right?bounds.r()-siteWidth-name-extra:bounds.x;
    auto link=[&](Id id,float width,View text,View hint){
        Rect r{x,bounds.y,width,bounds.h};
        if(!lyrics.creditUrl(id==1).empty()){
            auto& n=node({A::LyricCredit,id},r,hint);
            state(n,r,9,theme.accent);
        }
        canvas.text(text,r,size,theme.accent,620,Mid);
        x+=width;
    };
    link(0,siteWidth,L"Unison",L"Open song on Unison");
    auto divider=[&]{
        canvas.text(L"·",{x,bounds.y,11,bounds.h},size,theme.sub,620,Mid);
        x+=11;
    };
    if(name>12){
        divider();
        link(1,name-11,lyrics.curator,L"Unison · "+lyrics.curator);
    }
    if(extra>11){
        divider();
        canvas.text(details,{x,bounds.y,extra-11,bounds.h},size,theme.sub,550);
    }
}
void App::stageOptions(Rect box){
    auto track=active();
    if(!track)return;
    scope=33;
    canvas.box(box,27,theme.surface.alpha(.985f));
    float x=box.x+14,y=box.y+12,w=box.w-28;
    auto ink=theme.ink;
    const bool compact=box.h<430&&lyrics.timed;
    auto syncLabel=[&](Rect area){
        auto& n=node({A::Offset,2},area,L"Reset lyric sync");
        state(n,area,12,theme.accent);
        auto value=std::format(L"{:+} ms",track->offset);
        canvas.text(compact?value:L"Sync   "+value,area,compact?12.f:14.f,ink,610,compact?Mid:Left);
        n.status=value;
    };
    {
        auto titleMotion=motion({x,y,w,36},stage.panel.unit(),0,flow::Axis::None);
        if(compact){
            syncLabel({x,y,w-218,36});
            connected({x+w-218,y,72,36}, {
                {{A::Offset,0},ic::remove,L"Subtract 50 ms"},
                {{A::Offset,1},ic::add,L"Add 50 ms"}
            });
        }else canvas.text(L"Lyrics",{x+4,y,w-156,36},20,ink,720);
        connected({x+w-144,y,144,36},{
            {{A::LyricSources,1},ic::manage_search,L"Lyrics sources"},
            {A::ImportLyrics,ic::upload_file,L"Import lyrics"},
            {A::FindLyrics,ic::search,L"Find lyrics"},
            {A::MotionTools,ic::close,L"Close lyric tools"}
        });
    }
    y+=43;
    if(lyrics.timed&&!compact){
        auto offsetMotion=motion({x,y,w,34},stage.panel.unit(),1,flow::Axis::None);
        syncLabel({x+4,y,w-91,34});
        connected({x+w-84,y,84,34},{
            {{A::Offset,0},ic::remove,L"Subtract 50 ms"},
            {{A::Offset,1},ic::add,L"Add 50 ms"}
        });
        y+=40;
    }
    if(box.h>=460||!lyrics.unisonVideo.empty()){
        lyricCredit({x+3,y-2,w-6,24},Left);y+=28;
    }
#if YADA_LYRIC_EFFECTS
    for(int j=0;j<kinetic::styles;++j){
        float width=(w-8)/3;
        Rect cell{x+(j%3)*(width+4),y+(j/3)*(compact?34:38),width,compact?30.f:34.f};
        auto styleMotion=motion(cell,stage.panel.unit(),float(j),flow::Axis::None);
        auto label=kinetic::labels[j];
        auto& n=node({A::MotionStyle,Id(j)},cell,label,j==stage.style);
        float u=n.select.unit();
        auto c=mix(ink,theme.onAccent,u);
        canvas.box(cell,10+7*u,mix(theme.high,theme.accent,u));
        state(n,cell,10+7*u,c);
        canvas.text(label,cell,13,c,630,Mid);
    }
    y+=compact?71:82;
    {
        auto fontMotion=motion({x,y,w,32},stage.panel.unit(),3,flow::Axis::None);
        button({A::MotionFont,0,-1},{x,y,32,32},ic::chevron_left,L"Previous lyric font",theme.high,ink,18);
        button({A::MotionFont,0,1},{x+w-32,y,32,32},ic::chevron_right,L"Next lyric font",theme.high,ink,18);
        auto face=stage.font>=2?FirstLyricFace+stage.font-2:stage.font==1?FuriganaFace:0;
        canvas.text(stage.font?Str(lyricFontName(stage.font)):L"Font · Automatic",{x+34,y,w-68,32},14,ink,620,Mid,face);
    }
    y+=38;
#endif
    if(!lyrics.captionLanguages.empty()){
        auto captionMotion=motion({x,y,w,32},stage.panel.unit(),4,flow::Axis::None);
        button({A::CaptionLanguage,0,-1},{x,y,32,32},ic::chevron_left,L"Previous caption language",theme.high,ink,18);
        button({A::CaptionLanguage,0,1},{x+w-32,y,32,32},ic::chevron_right,L"Next caption language",theme.high,ink,18);
        auto locale=captionLocale(lyrics,stage.caption);
        auto name=locale.empty()?Str(L"Captions off"):std::format(L"{} · {}",stage.caption==L"auto"?L"Auto":L"Caption",locale);
        canvas.text(name,{x+34,y,w-68,32},14,ink,610,Mid);
        y+=38;
    }
#if YADA_LYRIC_EFFECTS
    auto catalog=kinetic::lyricParts(stage.group);
    {
        auto groupMotion=motion({x,y,w,32},stage.panel.unit(),5,flow::Axis::None);
        button({A::MotionGroup,0,-1},{x,y,32,32},ic::chevron_left,L"Previous effect group",theme.high,ink,18);
        button({A::MotionGroup,0,1},{x+w-32,y,32,32},ic::chevron_right,L"Next effect group",theme.high,ink,18);
        canvas.text(std::format(L"{}  ·  {}",kinetic::names[stage.group],catalog.size()),{x+32,y,w-64,32},14,ink,640,Mid);
    }
    y+=37;
    Rect list{x,y,w,std::max(1.f,box.b()-y-49)};
    auto prev=hitClip;
    stage.list=hitClip=prev.intersect(list);
    auto& options=stage.scroll;
    options.bounds((catalog.size()+1)*optionHeight-list.h,list.h,reduce);
    auto selected=stage.pins[stage.group];
    View liveLabel;
    if(!selected&&!reduce&&!stage.selected.still&&stage.version==lyricRevision&&stage.index>=0&&
        (!lyrics.timed||lyrics.playhead(lyricPosition(),track->offset).displayed==stage.index)){
        auto key=stage.selected.keys[stage.group];
        auto live=std::ranges::find(catalog,key,&kinetic::Part::key);
        if(live!=catalog.end())liveLabel=live->label;
    }
    if(stage.refocus){
        options.jump(std::clamp((selected+.5f)*optionHeight-list.h*.5f,0.f,float(options.maximum())));
        stage.refocus=false;
    }
    moving|=options.advanceTo(clock);
    canvas.clip(list);
    unsigned first=unsigned(std::max(0.f,options.get())/optionHeight);
    for(auto j=first;j<=catalog.size();++j){
        Rect entry{x,y+j*optionHeight-options.get(),w,optionHeight-2};
        if(entry.y>list.b())break;
        auto optionMotion=motion(entry,stage.panel.unit(),float(j-first));
        auto label=j?catalog[j-1].label:View(L"Automatic");
        auto& n=node({A::MotionPart,j,stage.group},entry,label,j==selected);
        float u=n.color.unit();
        auto c=mix(ink,theme.onTint,u);
        canvas.box(entry,11,theme.tint.alpha(u));
        state(n,entry,11,c);
        if(selected==j)canvas.icon(ic::check,{entry.x+4,entry.y,28,entry.h},18,c);
        if(!j&&!liveLabel.empty()){
            canvas.text(label,{entry.x+34,entry.y,81,entry.h},13.5f,c,550);
            canvas.text(liveLabel,{entry.x+116,entry.y,w-128,entry.h},12.5f,c.alpha(.78f),560,Right);
        }else canvas.text(label,{entry.x+34,entry.y,w-42,entry.h},13.5f,c,550);
    }
    canvas.unclip();hitClip=prev;
    y=box.b()-42;
    auto footerMotion=motion({x,y,w,32},stage.panel.unit(),6,flow::Axis::None);
    pill(A::MotionReset,{x,y,119,32},0,L"Reset effects",theme.high,ink,false,13);
    button({A::Nav,Id(Page::Lyrics)},{x+125,y,34,32},ic::lyrics,L"Lyrics list",theme.high,ink,18);
    connected({x+w-81,y,81,32},{
        {{A::MotionPage,0,-1},ic::keyboard_arrow_up,L"Previous effects"},
        {{A::MotionPage,0,1},ic::keyboard_arrow_down,L"More effects"}
    });
#else
    pill({A::Nav,Id(Page::Lyrics)},{x,y,w,36},ic::lyrics,L"Lyrics list",theme.high,ink);
#endif
}
}
