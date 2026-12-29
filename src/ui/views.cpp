#include "ui/app.h"
namespace pm {
float App::librarySources(float x,float y,float w){
    if(!dest.music||!accountSection(dest.page))return y;
    bool local=dest.music->local;
    connected({x,y,std::min(w,354.f),41},{
        {{A::LibrarySource,0},ic::play_circle,L"YouTube Music",!local,Tone::Surface,true,1.08f},
        {{A::LibrarySource,1},ic::library_music,L"On this device",local,Tone::Surface,true}
    },false,w<355?13.f:14.f);
    return y+55;
}
float App::collectionIntro(float x,float y,float w){
    bool liked=dest.page==Page::Liked,history=dest.page==Page::History;
    auto glyph=liked?ic::favorite:history?ic::history:dest.page==Page::Daily?ic::wb_sunny:ic::queue_music;
    Color tint=liked?theme.alt:theme.tint,ink=liked?theme.onAlt:theme.onTint;
    Rect box{x,y,w,119};
    canvas.box(box,canvas.bigSur?10:29,tint);
    auto text=std::format(L"{} {}",items.size(),items.size()==1?L"song":L"songs");
    if(collectionSeconds>0)text+=L"  ·  "+timeText(collectionSeconds);
    float u=reduce||canvas.bigSur?1.f:nav.unit();
    Rect stamp{x+15,y+13,36,36};
    canvas.form(stamp,ink.alpha(.12f),liked?shape::Form::Cookie:shape::Form::SoftSquare,u,-84+66*u);
    canvas.rotatingIcon(glyph,stamp,19,ink,24*(1-u),true);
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
    canvas.form(sun,ink.alpha(.081f),shape::Form::Sunny,.85f+.15f*h,-15+65*(1-u)+26*h);
    for(int i=count-1;i>=0;--i){
        float depth=1.f-i*.19f;
        float angle=13.f-i*13+dx*8*depth-52*(1-u)+12*h-19*p;
        auto photo=art.inset(2.f*i+3*p).move(-i*(spread*u+4*h)+5*depth*dx,4*dy*depth-5*h*depth+9*(1-u));
        auto form=(i==0&&liked)?shape::Form::Cookie:shape::Form::SoftSquare;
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
    float x=mainRect.x+24,y=pageContent().y+24,w=mainRect.w-48;
    if(canvas.bigSur){
        barTools=Tools::Library;
        y=pageContent().y+10;
    }else{
        if(!filter.empty()&&page==Page::Library){
            pill(A::ClearFilter,{x+w-115,y,115,41},ic::check,L"Done",theme.accent,theme.onAccent);
        }else if(page==Page::Playlists){
            pill(A::CreateList,{x+w-107,y,107,41},ic::add,L"New",theme.accent,theme.onAccent);
        }else if(page==Page::Queue){
            connected({x+w-94,y,94,42},{
                {A::SaveQueue,ic::playlist_add,L"Save as playlist",false,Tone::Soft},
                {A::ClearQueue,ic::playlist_remove,L"Clear upcoming songs",false,Tone::Soft}
            });
        }else if(dest.playlist){
            connected({x+w-146,y,94,42},{
                {A::AddList,ic::add,L"Add songs",false,Tone::Soft},
                {A::Export,ic::download,L"Export playlist",false,Tone::Soft}
            });
            button(A::DeleteList,{x+w-43,y,42,42},ic::delete_,L"Delete playlist",theme.low,theme.red);
        }else if(page==Page::History){
            button(A::ClearHistory,{x+w-42,y,42,42},ic::delete_,L"Clear history",theme.low,theme.ink);
        }else if(page==Page::Library||page==Page::Liked){
            button(A::Sort,{x+w-42,y,42,42},ic::sort,L"Sort",theme.low,theme.ink);
        }
        if(account.signedIn()&&page==Page::Library){
            float right=x+w-51;
            if(w>460)pill({A::Catalog,Id(yt::Page::Library)},{right-156,y,156,41},ic::cloud,L"From account",theme.tint,theme.onTint);
            else button({A::Catalog,Id(yt::Page::Library)},{right-42,y,42,41},ic::cloud,L"From account",theme.tint,theme.onTint);
        }else if(accountSection(page)&&!dest.music){
            float right=x+w-(page==Page::Playlists?114:51);
            if(w>460)pill({A::Nav,Id(Page::Accounts)},{right-126,y,126,41},ic::cloud,L"Sign in",theme.tint,theme.onTint);
            else button({A::Nav,Id(Page::Accounts)},{right-42,y,42,41},ic::cloud,L"Music accounts",theme.tint,theme.onTint);
        }
        y+=59;
    }
    y=librarySources(x,y,w);
    if(page==Page::Library&&!librarySidebar){
        constexpr View names[]={L"Songs",L"Albums",L"Artists",L"Folders",L"Genres"};
        constexpr wchar_t icons[]={ic::music_note,ic::album,ic::artist,ic::folder,ic::piano};
        std::array<Part,5> buttons{};
        for(int i=0;i<5;i++)buttons[i]={{A::Tab,Id(i)},w>=555?icons[i]:wchar_t{},names[i],int(dest.tab)==i,Tone::Surface,true};
        connected({x,y,w,42},buttons,false,w<410?12.5f:14.f);
        y+=55;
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
        y+=56;
    }else{
        auto info=together.guest()?std::format(L"{} of {}",playback.cursor+1,playback.queue.size()):
            std::format(L"Up next · {} queued",playback.pending());
        if(radio)info+=L"   ·   "+radio->source.title+L" radio";
        if(together.status.live){
            roomBadge({x,y,std::min(178.f,w*.46f),36},RoomEntry::Queue);
            canvas.text(info,{x+w*.49f,y,w*.51f,36},15,theme.sub,520,Right);y+=46;
        }else{canvas.text(info,{x,y,w,24},15,theme.sub);y+=34;}
        if(!upNext.open&&upNext.lift.unit()<.001f)y=queueFilters(x,y,w);
    }
    list(y,items,page==Page::Queue,page==Page::History);
}
void App::lyricView(){
    heading(L"Lyrics",ic::arrow_back);
    if(canvas.bigSur)barTools=Tools::Lyrics;
    else button(A::LyricSettings,{mainRect.r()-(current?217.f:68.f),pageContent().y+23,42,42},ic::settings,L"Lyrics list settings",theme.low,theme.ink,21);
    auto t=active();
    if(!t){empty(ic::lyrics,L"Choose a song",L"Lyrics follow the current track.");return;}
    float x=mainRect.x+26,w=mainRect.w-52,top=pageContent().y+23;
    if(!canvas.bigSur)connected({x+w-141,top,141,42},{
        {A::ImportLyrics,ic::upload_file,L"Import LRC, TTML, SRT, VTT, QRC or text"},
        {A::FindLyrics,ic::search,L"Find lyrics for this song"},
        {{A::LyricSources,1},ic::manage_search,L"Lyrics sources"}
    });
    if(lyrics.lines.empty()){
        if(textWaiting||lookup){
            auto center=mainRect.center(65,65);
            float phase=reduce?0:float(std::fmod(clock,3.)*120);
            canvas.form(center,theme.tint,shape::Form::Cookie,.72f+.28f*std::sin(phase*.04f),phase);
            canvas.icon(ic::lyrics,center,27,theme.onTint,true);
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
    float center=std::max(0.f,((canvas.bigSur?pageContent().b()-offset:scroller.h)-step)*.43f);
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
            DWRITE_TEXT_METRICS bounds{};
            canvas.typeset(line.text,box.w,box.h,font,weight,Left,face,true)->GetMetrics(&bounds);
            if(bounds.height<=box.h+2)break;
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
    endScroll(offset+lyrics.lines.size()*step+(lyrics.timed?(canvas.bigSur?pageContent().b()-offset:scroller.h)-step:0));
}
}
