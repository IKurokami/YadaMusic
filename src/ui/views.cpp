#include "ui/app.h"
#include "plugins/views.h"

namespace pm::spotifyui {
bool historySpotify();
void setInlineDispatch(int mode);
}
namespace pm {
float App::librarySources(float x,float y,float w){
    if(dest.page==Page::Library){
        if(!spotifyActive())return y;
        connected({x,y,std::min(w,312.f),41},{
            {{A::Spotify,Id(spotifyui::Op::LibrarySource),0},ic::library_music,L"On this device",!spotify.libraryMode,Tone::Surface,true},
            {{A::Spotify,Id(spotifyui::Op::LibrarySource),1},plugins::views::spotifySymbol,L"Spotify",spotify.libraryMode,Tone::Surface,true}
        },false,w<340?12.5f:13.5f);
        return y+55;
    }
    if(dest.page==Page::History){
        if(!spotifyActive())return y;
        connected({x,y,std::min(w,312.f),41},{
            {{A::Spotify,Id(107),0},ic::history,L"On this device",!spotifyui::historySpotify(),Tone::Surface,true},
            {{A::Spotify,Id(107),1},plugins::views::spotifySymbol,L"Spotify",spotifyui::historySpotify(),Tone::Surface,true}
        },false,w<340?12.5f:13.5f);
        return y+55;
    }
    if(!dest.music&&!spotifyActive())return y;
    if(!accountSection(dest.page))return y;
    bool spOn=(dest.page==Page::Liked?spotify.likedMode:spotify.playlistsMode)&&spotifyActive();
    bool local=!spOn&&(!dest.music||dest.music->local);
    if(spotifyActive()){
        connected({x,y,std::min(w,460.f),41},{
            {{A::LibrarySource,0},ic::play_circle,L"YouTube Music",!local&&!spOn,Tone::Surface,true,1.15f},
            {{A::Spotify,Id(dest.page==Page::Liked?spotifyui::Op::LikedSource:spotifyui::Op::PlaylistsSource),1},plugins::views::spotifySymbol,L"Spotify",spOn,Tone::Surface,true,0.95f},
            {{A::LibrarySource,1},ic::library_music,L"On this device",local,Tone::Surface,true,1.05f}
        },false,w<420?12.f:13.f);
    }else if(dest.music){
        connected({x,y,std::min(w,354.f),41},{
            {{A::LibrarySource,0},ic::play_circle,L"YouTube Music",!local,Tone::Surface,true,1.08f},
            {{A::LibrarySource,1},ic::library_music,L"On this device",local,Tone::Surface,true}
        },false,w<355?13.f:14.f);
    }
    return y+55;
}
float App::collectionIntro(float x,float y,float w){
    bool liked=dest.page==Page::Liked,history=dest.page==Page::History;
    auto glyph=liked?ic::favorite:history?ic::history:dest.page==Page::Daily?ic::wb_sunny:ic::queue_music;
    Color tint=liked?theme.alt:theme.tint,ink=liked?theme.onAlt:theme.onTint;
    if(canvas.bigSur){tint=theme.low;ink=theme.ink;}
    Rect box{x,y,w,119};
    canvas.box(box,canvas.bigSur?10:29,tint);
    auto text=std::format(L"{} {}",items.size(),items.size()==1?L"song":L"songs");
    if(collectionSeconds>0)text+=L"  ·  "+timeText(collectionSeconds);
    float u=reduce||canvas.bigSur?1.f:nav.unit();
    Rect stamp{x+15,y+13,36,36};
    if(!canvas.bigSur)canvas.form(stamp,ink.alpha(.12f),liked?shape::Form::Cookie:shape::Form::SoftSquare,u,-84+66*u);
    canvas.rotatingIcon(glyph,stamp,canvas.bigSur?23:19,canvas.bigSur?theme.accent:ink,24*(1-u),true);
    canvas.text(text,{x+59,y+12,w-227,36},17,ink,690);
    connected({x+18,y+57,238,45},{
        {A::PlayAll,ic::play_arrow,L"Play all",false,Tone::Filled,true,1,false,true},
        {A::ShuffleAll,ic::shuffle,L"Shuffle",false,liked?Tone::Row:Tone::Accent,true}
    });
    // Fan out a small set of covers. Each mask rotates around its own
    // centre while the photographs stay upright and move at different rates.
    int count=std::min({int(items.size()),w<454?2:w<585?3:4});
    float d=94,spread=std::min(57.f,(w-401)/std::max(1,count-1));
    Rect art{box.r()-d-35,box.cy()-d*.5f,d,d};
    Rect sleeves{art.x-spread*(count-1)-12,y,d+spread*(count-1)+35,box.h};
    auto& stack=node({A::PlayAll,1},sleeves,L"Play collection");
    LiftOrigin origin(*this,stack);
    stack.artwork=screen(sleeves).intersect(hitClip);followPointer(stack,sleeves);
    float h=stack.hover.unit(),p=stack.press.unit();
    float dx=stack.tiltX.get(),dy=stack.tiltY.get();
    canvas.mask(box,canvas.bigSur?10:29);
    auto sun=art.move(22,12).inset(-39);
    if(!canvas.bigSur)canvas.form(sun,ink.alpha(.081f),shape::Form::Sunny,.85f+.15f*h,-15+65*(1-u)+26*h);
    for(int i=count-1;i>=0;--i){
        float depth=1.f-i*.19f;
        float angle=13.f-i*13+dx*8*depth-52*(1-u)+12*h-19*p;
        auto photo=art.inset(2.f*i+3*p).move(-i*(spread*u+4*h)+5*depth*dx,4*dy*depth-5*h*depth+9*(1-u));
        auto form=(i==0&&liked)?shape::Form::Cookie:shape::Form::SoftSquare;
        if(canvas.bigSur){cover(items[i],photo,7);continue;}
        if(!season::festive())canvas.form(photo.inset(-3),tint,form,1-p*.24f,angle);
        canvas.maskForm(photo,form,1-p*.24f,angle);
        cover(items[i],photo.inset(-12).move(-3*dx,-3*dy),0);
        canvas.unmask();
    }
    if(keyboard&&focus==stack.key)focusLayer(sleeves,31,ink,2,5);
    canvas.unmask();
    return box.b()+15;
}
void App::library(){
    auto page=dest.page;
    if(page==Page::Collection&&dest.tab==Tab::Artists&&!dest.playlist){
        list(mainRect.y,items);
        return;
    }
    View caption=L"Library";
    switch(page){
    case Page::Search:searchLibrary();return;
    case Page::Liked:caption=L"Liked songs";break;
    case Page::Playlists:caption=L"Playlists";break;
    case Page::History:caption=L"Recently played";break;
    case Page::Daily:caption=L"Daily mix";break;
    case Page::Queue:caption=L"Play queue";break;
    case Page::Collection:caption=dest.title;break;
    case Page::Duplicates:caption=L"Duplicates";break;
    default:break;
    }
    bool detail=page==Page::Collection||page==Page::Daily||page==Page::Queue||page==Page::Duplicates;
    const bool librarySidebar=canvas.bigSur&&canvas.w()>=820&&page==Page::Library;
    if(librarySidebar){
        constexpr View names[]={L"Songs",L"Albums",L"Artists",L"Folders",L"Genres"};
        caption=names[size_t(dest.tab)];
    }
    heading(caption,detail?ic::arrow_back:0);
    float x=mainRect.x+24,y=pageContent().y+14,w=mainRect.w-48;
    barTools=Tools::Library;
    y=pageContent().y+(canvas.bigSur?10.f:60.f);
    y=librarySources(x,y,w);
    if(page==Page::Library&&spotify.libraryMode&&spotifyActive()){
        beginScroll(y);
        spotifyInlineLibrary(x,y,w);
        endScroll(y+10);
        return;
    }
    if(page==Page::History&&spotifyui::historySpotify()&&spotifyActive()){
        beginScroll(y);
        spotifyui::setInlineDispatch(1);
        spotifyInlineLibrary(x,y,w);
        endScroll(y+10);
        return;
    }
    if(page==Page::Library&&!librarySidebar){
        constexpr View names[]={L"Songs",L"Albums",L"Artists",L"Folders",L"Genres"};
        constexpr wchar_t icons[]={ic::music_note,ic::album,ic::artist,ic::folder,ic::piano};
        std::array<Part,5> buttons{};
        for(int i=0;i<5;i++)buttons[i]={{A::Tab,Id(i)},w>=555?icons[i]:wchar_t{},names[i],int(dest.tab)==i,Tone::Surface,true};
        connected({x,y,w,canvas.bigSur?42.f:36.f},buttons,false,w<410?12.5f:14.f);
        y+=canvas.bigSur?55:45;
    }
    if(grouping){empty(ic::library_music,L"Organizing library…",{});return;}
    bool grid=page==Page::Playlists||(page==Page::Library&&dest.tab!=Tab::Songs);
    if(grid){
        if(groups.empty())empty(ic::queue_music,page==Page::Playlists?L"Your playlists":L"Your collection",
            page==Page::Playlists?L"Create a playlist or import an M3U file.":L"Import a folder to see your collection.",
            A::Import,L"Import music");
        else collections(y);
        return;
    }
    if(items.empty()){
        if(page==Page::Liked)empty(ic::favorite,L"Save your favourites",L"Select the heart on a song to keep it here.");
        else if(page==Page::Queue)empty(ic::queue_music,L"Your queue is empty",L"Play a song or add one from your library.",{A::Nav,Id(Page::Library)},L"Open library");
        else if(page==Page::History)empty(ic::history,L"No listening history",L"Songs you play will appear here.");
        else if(page==Page::Duplicates)empty(ic::check_circle,L"No duplicates",L"No songs share a title and artist.");
        else if(dest.smartId&&smart)empty(ic::tune,L"No matching songs",L"Change your rules or add music to your library.",{A::Plugin,plugins::Smart,2},L"Edit Smart Mix");
        else if(dest.playlist)empty(ic::queue_music,L"Start your playlist",L"Pick songs from your library.",A::AddList,L"Add songs");
        else empty(ic::library_music,L"Add your music",L"Drop a folder here or choose files from your PC.",A::Import,L"Add music");
        return;
    }
    if((page==Page::Collection||page==Page::Daily||page==Page::Liked||page==Page::History)
       &&pageContent().h>=536&&w>=428){
        y=collectionIntro(x,y,w);
    }else if(page!=Page::Queue){
        connected({x,y,232,42},{
            {A::PlayAll,ic::play_arrow,L"Play all",false,Tone::Filled,true,1,false,true},
            {A::ShuffleAll,ic::shuffle,L"Shuffle",false,Tone::Accent,true}
        });
        canvas.text(std::format(L"{} {}",items.size(),items.size()==1?L"song":L"songs"),{x+241,y,w-244,40},13.5f,theme.sub,550,Right);
        y+=canvas.bigSur?56:49;
    }else{
        auto info=together.guest()?std::format(L"{} of {}",playback.cursor+1,playback.queue.size()):
            std::format(L"Up next · {} queued",playback.pending());
        if(radio)info+=L"   ·   "+radio->source.title+L" radio";
        if(together.status.live){
            roomBadge({x,y,std::min(178.f,w*.46f),36},RoomEntry::Queue);
            canvas.text(info,{x+w*.49f,y,w*.51f,36},15,theme.sub,520,Right);y+=46;
        }else{
            const bool label=w>510;
            const float width=label?133.f:38.f;
            const float historyWidth=label?108.f:38.f;
            const auto historyBox=Rect{x+w-width-7-historyWidth,y,historyWidth,37};
            canvas.text(info,{x,y,w-width-historyWidth-17,37},15,theme.sub,540);
            if(label)pill({A::Nav,Id(Page::History)},historyBox,ic::history,L"History",theme.high,theme.ink,false,13.5f);
            else button({A::Nav,Id(Page::History)},historyBox,ic::history,L"History",theme.high,theme.ink,19);
            if(label)pill(A::MiniPlayer,{x+w-width,y,width,37},ic::open_in_new,L"Mini Player",theme.high,theme.ink,false,13.5f);
            else button(A::MiniPlayer,{x+w-width,y,width,37},ic::open_in_new,L"Mini Player",theme.high,theme.ink,19);
            y+=45;
        }
        if(!upNext.open&&upNext.lift.unit()<.001f)y=queueFilters(x,y,w);
    }
    list(y,items,page==Page::Queue,page==Page::History);
    if(page==Page::Queue&&current&&!previewScope){
        auto viewport=scroller.intersect(pageContent());
        auto stride=songStride();
        auto top=y+queueSections(false).top(int(playback.cursor),stride)-scroll.get();
        bool above=top+stride<=viewport.y;
        bool away=(above||top>=viewport.b())&&reorder.from<0;
        locateSong.to(away);tick(locateSong,{345,.91});
        float phase=locateSong.unit();
        if(phase>.02f){
            auto b=Rect{viewport.cx()-76,viewport.b()-57+(1-phase)*10,152,40};
            auto start=visible.size();
            canvas.mask(b,20,phase);
            pill(A::QueueLocate,b,above?ic::keyboard_arrow_up:ic::keyboard_arrow_down,L"Now playing",
                 theme.accent,theme.onAccent,false,14);
            canvas.unmask();
            if(!away||phase<.55f)visible.resize(start);
        }
    }
}
void App::lyricView(){
    heading(L"Lyrics",ic::arrow_back);
    barTools=Tools::Lyrics;
    auto t=active();
    if(!t){empty(ic::lyrics,L"Choose a song",L"Lyrics follow the current track.");return;}
    float x=mainRect.x+26,w=mainRect.w-52,top=pageContent().y+23;
    if(lyrics.lines.empty()){
        if(textWaiting||lookup){
            auto center=mainRect.center(65,65);
            float phase=reduce?0:float(std::fmod(clock,3.)*120);
            if(!canvas.bigSur)canvas.form(center,theme.tint,shape::Form::Cookie,.72f+.28f*std::sin(phase*.04f),phase);
            canvas.icon(ic::lyrics,center,27,canvas.bigSur?theme.accent:theme.onTint,true);
            canvas.text(t->title,mainRect.center(w,38).move(0,62),20,theme.ink,710,Mid);
            moving|=!reduce;
        }
        else empty(ic::lyrics,L"No lyrics yet",lyricStatus.empty()?View(L"Import a file or choose a lyrics source."):View(lyricStatus),A::FindLyrics,L"Find lyrics");
        return;
    }
    float offset=canvas.bigSur?pageContent().y+10:top+53;
    if(lyrics.timed){
        canvas.text(L"Sync",{x,offset,49,34},14,theme.sub,630);
        Rect delay{x+43,offset,96,34};
        auto& reset=node({A::Offset,2},delay,L"Reset lyric sync");
        state(reset,delay,12,theme.accent);
        reset.status=std::format(L"{:+} ms",t->offset);
        canvas.text(reset.status,delay,14,theme.ink,620,Mid);
        connected({x+144,offset-2,86,39},{
            {{A::Offset,0},ic::remove,L"Subtract 50 ms"},
            {{A::Offset,1},ic::add,L"Add 50 ms"}
        });
        if(freeScrollUntil>clock)pill(A::Continue,{x+w-125,offset,125,36},ic::lyrics,L"Follow",theme.tint,theme.onTint);
        else if(w>396)lyricCredit({x+243,offset,w-243,34},Right);
        offset+=48;
        if(w<=396&&!lyrics.unisonVideo.empty()){lyricCredit({x,offset,w,26},Left);offset+=31;}
    }else if(!lyrics.source.empty()){
        canvas.text(textWaiting?L"Finding synced lyrics…":lyrics.source+L" · Plain text",{x,offset,w,28},14,theme.sub,540);
        offset+=35;
    }
    beginScroll(offset);
    float step=lyrics.timed?(w>600?94.f:99.f):64.f;
    float center=std::max(0.f,((pageContent().b()-offset)-step)*.43f);
    auto pos=lyricPosition();
    auto cursor=lyrics.playhead(pos,t->offset);
    int index=cursor.displayed;
    if(cursor.anchor!=lyricIndex){
        if(lyricIndex<0||std::abs(cursor.anchor-lyricIndex)>3)lyricFocus.jump(std::max(0,cursor.anchor));
        lyricIndex=cursor.anchor;lyricFocus.to(std::max(0,cursor.anchor));
    }
    if(index<0)island.lyric.flying=false;
    tick(lyricFocus,spatial);
    if(lyrics.timed&&!scroll.held()&&freeScrollUntil<=clock){
        // As in ytm-rs only the scroll anticipates a new line by half a
        // second. The colour and voice remain on the real lyric clock.
        int target=reduce?cursor.anchor:lyrics.playhead(pos+.5,t->offset).anchor;
        double goal=std::max(0,target)*step;
        if(scroll.goal()!=goal){
            if(std::abs(scroll.get()-goal)>scroller.h*2)scroll.jump(goal);
            else scroll.to(goal);
            moving=true;
        }
    }
    int a=std::max(0,int((scroll.get()+scroller.y-offset-(lyrics.timed?center:0))/step)-1);
    int end=std::min(int(lyrics.lines.size()),a+int(scroller.h/step)+4);
    float padding=lyrics.timed?center:0;
    for(int i=a;i<end;i++){
        auto& line=lyrics.lines[i];
        float amount=lyrics.timed&&index>=0?std::clamp(1-std::abs(i-lyricFocus.get()),0.f,1.f):0.f;
        auto r=Rect{x,offset+padding+i*step,w,step-4};
        auto lineMotion=motion(r);
        if(lyrics.timed){
            auto& n=node({A::SeekLyric,Id(i)},r,line.text,i==index);
            state(n,r,18,theme.accent);
        }
        auto ink=lyrics.timed?mix(theme.sub.alpha(.74f),theme.ink,amount):theme.ink;
        float size=lyrics.timed?std::min(w/20,27.f):19.f;
        int weight=lyrics.timed?int(600+std::round(amount*14)*10):530;
        Rect box=r.inset(8).move(6*amount,0);box.w-=8;
        float font=size+amount*3;
        int face=lyrics.japanese(line.text)?FuriganaFace:0;
        // Reserve room for the focused line at its largest weight so a
        // long phrase can never run into either of its neighbours.
        while(font>14){
            if(canvas.wrappedHeight(line.text,box.w,box.h,font,weight,Left,face)<=box.h+2)break;
            font-=1.5f;
        }
        bool transfer=index==i&&island.lyric.flying;
        if(transfer)moving|=island.lyric.advance(screen(box),font,740,dt,reduce);
        if(transfer&&island.lyric.flying)continue;
        canvas.clip(r);
        if(index==i||cursor.overlapping==i){
            if(reduce)canvas.text(line.text,box,font,theme.accent,weight,Left,face,true);
            else canvas.sungText(line.text,box,font,weight,ink,theme.accent,line.karaoke(cursor.seconds),true,Left,face);
        }else canvas.text(line.text,box,font,ink,weight,Left,face,true);
        canvas.unclip();
    }
    endScroll(offset+lyrics.lines.size()*step+(lyrics.timed?(pageContent().b()-offset)-step:0));
}
}
