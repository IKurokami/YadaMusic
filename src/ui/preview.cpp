#include "ui/app.h"
#include "ui/cover_frame.h"
#include "ui/lift.h"
#include "ui/popover.h"

namespace pm {
namespace {
constexpr UINT_PTR previewTimerId=15;
constexpr UINT hoverDelay=780,switchDelay=420,holdDelay=550,leaveDelay=165;
bool eligible(const Control* n){
    if(!n||n->disabled||n->bounds.h<24||n->bounds.w<36)return false;
    switch(n->action.type){
    case A::Expand:return n->artwork.w>0;
    case A::MusicRow:case A::Select:case A::Quick:case A::SpeedDial:case A::Jump:case A::Collection:return true;
    default:return false;
    }
}
}
App::LiftOrigin::LiftOrigin(App& a,Control& item){
    if(a.peek.removed)return;
    // Queue controls are keyed by position. Follow the moved occurrence
    // on its own surface, even if the same track is also in the other list.
    if(a.peek.retarget&&a.peek.action==item.action&&a.peek.tray==(a.scope==29)){
        a.peek.key=item.key;a.peek.retarget=false;
    }
    if(a.peek.retarget||item.key!=a.peek.key)return;
    app=&a;count=a.visible.size();
    a.peek.image={};a.peek.imageRadius=0;
    lift::Motion motion(item.bounds,a.peek.open.unit());
    clipped=motion.alpha==1;
    if(clipped)a.canvas.clip({});
    else{
        // Leave screen() and the hit targets in the home coordinate system.
        // drawPreview applies this same displacement to each live anchor.
        a.canvas.translate(a.pose.dx,a.pose.dy+motion.dy,a.pose.scale);
        masked=motion.alpha>0;
        if(masked)a.canvas.mask(a.pose.inverse(item.bounds),0,motion.compact());
    }
}
App::LiftOrigin::~LiftOrigin(){
    if(!app)return;
    if(clipped)app->canvas.unclip();
    else{
        if(masked)app->canvas.unmask();
        app->place(app->pose);
    }
    app->visible.resize(count);
}
void App::previewMotion(){
    if(shade.active||pages.active()||searchFocus||(drag.active&&!modal)||
       (coverLyrics&&!upNext.open)||(peek.action.type==A::Expand&&peek.id!=current)){
        closePreview(true);return;
    }
    // The foreground keeps its own clock. The page underneath can still be
    // reused while this spring is the only motion.
    lift::advance(peek.open,dt,reduce);
    if(!peek.shown()){
        // Marquees and tooltips resume only after the landing.
        if(hot==peek.key)hoverStart=clock;
        if(peek.open.v<=0&&peek.open.unit()<=lift::docked)peek={};
    }
}
bool App::previewHold(UINT message,float x,float y){
    if(!peek.held)return false;
    mx=x;my=y;
    peek.moved|=std::hypot(x-peek.x,y-peek.y)>13;
    auto n=peek.moved?at(x,y):nullptr;
    bool choice=n&&n->key!=peek.key&&n->action.type==A::Peek&&peek.menu.has(x,y);
    bool over=message==WM_LBUTTONUP?peek.source.has(x,y):peek.hero.has(x,y);
    hot=choice?n->key:over?peek.key:0;
    if(message==WM_LBUTTONUP){
        peek.held=false;
        if(GetCapture()==hwnd)ReleaseCapture();
        // Holding and releasing in place is a preview, never Play. Sliding
        // deliberately to an action selects it in the same contact.
        if(choice)previewAction(n->action);else closePreview();
    }
    request();return true;
}
void App::closePreview(bool immediate){
    if(!peek.key&&!dwell.key)return;
    KillTimer(hwnd,previewTimerId);
    dwell={};peek.leave=0;
    // Escape and capture loss must also end the held contact. A later
    // button-up must never choose a closing preview action.
    if(std::exchange(peek.held,false)&&GetCapture()==hwnd)ReleaseCapture();
    peek.open.to(0);
    if(immediate||reduce)peek={};
    request();
}
void App::previewPointer(float x,float y,bool contact){
    if(!loaded||modal||pages.active()||shade.active||searchFocus||drag.active||textDragging||
       (coverLyrics&&!upNext.open)||(!contact&&pressed))return;
    auto n=at(x,y);
    bool switching=false;
    if(peek.shown()){
        if(peek.held)return;
        if(peek.contains(x,y,9)||peek.source.inset(-5).has(x,y)){
            if(peek.leave){KillTimer(hwnd,previewTimerId);peek.leave=0;}
            return;
        }
        if(!contact&&eligible(n)&&n->key!=peek.key){
            // Start the next dwell during the previous card's return.
            closePreview();switching=true;
        }else{
            if(!peek.leave){
                peek.leave=now()+leaveDelay*.001;
                SetTimer(hwnd,previewTimerId,leaveDelay,nullptr);
            }
            return;
        }
    }
    if(!eligible(n)){
        if(dwell.key)closePreview();
        return;
    }
    if(dwell.key==n->key&&std::hypot(dwell.x-x,dwell.y-y)<7.f)return;
    auto delay=contact?holdDelay:switching?switchDelay:hoverDelay;
    dwell={n->key,x,y,now()+delay*.001,contact};
    SetTimer(hwnd,previewTimerId,delay,nullptr);
}
void App::previewTimer(){
    auto time=now();
    if(peek.leave){
        if(time<peek.leave){SetTimer(hwnd,previewTimerId,UINT((peek.leave-time)*1000)+1,nullptr);return;}
        closePreview();
        previewPointer(mx,my);
        return;
    }
    if(!dwell.key)return;
    if(time<dwell.due){SetTimer(hwnd,previewTimerId,UINT((dwell.due-time)*1000)+1,nullptr);return;}
    auto candidate=std::exchange(dwell,{});
    auto key=candidate.key;
    auto n=at(mx,my);
    if(!eligible(n)||n->key!=key||modal||pages.active()||shade.active||searchFocus||drag.active||
       textDragging||(candidate.hold?pressed!=key:pressed!=0)||IsIconic(hwnd))return;
    auto a=n->action;
    if(a.type!=A::Jump&&a.type!=A::Expand&&std::abs(scroll.velocity())>35)return;
    bool tray=a.type==A::Jump&&upNext.open&&upNext.rows.has(mx,my);
    if(a.type==A::Jump&&std::abs((tray?upNext.list:scroll).velocity())>35)return;
    Preview value;
    value.key=key;value.action=a;value.x=candidate.x;value.y=candidate.y;
    value.source=n->bounds;value.held=candidate.hold;
    // A deliberate hold can occupy the window. Passive hover stays local.
    // Keep the layout after release while a child menu is open.
    value.coverStage=candidate.hold&&a.type==A::Expand;
    value.tray=tray;
    if(a.type==A::Collection){
        if(a.arg>=groups.size())return;
        const auto& group=groups[a.arg];
        value.name=dest.tab==Tab::Folders?fs::path(group.title).filename().wstring():group.title;
        value.mosaic=dest.page==Page::Playlists&&group.ids.size()>=4;
        value.round=dest.tab==Tab::Artists;
        value.by=std::format(L"{} {}",group.ids.size(),group.ids.size()==1?L"song":L"songs");
        for(auto id:group.ids)if(available(id)){
            value.covers.push_back(id);
            if(value.covers.size()==4)break;
        }
    }else if(a.type==A::MusicRow){
        if(!dest.music||a.slot<0||size_t(a.slot)>=dest.music->result.rows.size())return;
        const auto& row=dest.music->result.rows[a.slot];
        if(!row.valid())return;
        value.entry=row;value.name=row.title;
        value.round=row.kind==yt::Kind::Channel;
        value.detail=catalogKind(row.kind);
        if(row.seconds>0)value.detail+=L"  ·  "+timeText(row.seconds);
        value.by=row.artist.empty()||row.artist==row.title?row.subtitle:row.artist;
        if(value.by.empty())value.by=catalogKind(row.kind);
        if(row.track())value.id=a.arg;
    }else{
        auto t=a.type==A::Expand?active():song(a.arg);
        if(!t)return;
        value.id=t->id;value.name=t->title;value.by=t->artist;
        value.detail=t->album.empty()?t->format:t->album;
        if(t->duration>0)value.detail+=(value.detail.empty()?L"":L"  ·  ")+timeText(t->duration);
    }
    if(value.name.empty())return;
    previewChoices(value);
    if(candidate.hold){
        releaseCandidates(Drag::Type::None);drag={};pressed=focus=0;
    }
    value.open.to(1);
    peek=std::move(value);request();
}
void App::previewChoices(Preview& p){
    // Freeze commands for the lifetime of a contact. A change of playback
    // state must not replace an action under a finger on the way to it.
    auto add=[&](A command,wchar_t icon,View name){
        p.choices[p.count++]={p.command(command),icon,name,false,Tone::Glass,true};
    };
    auto type=p.action.type;
    if(!p.id){
        p.primary=L"Open";
        if(type==A::Collection){
            if(dest.page==Page::Playlists)p.primary=L"Open playlist";
            else if(dest.tab==Tab::Artists)p.primary=L"View artist";
            else if(dest.tab==Tab::Albums)p.primary=L"Open album";
            else if(dest.tab==Tab::Folders)p.primary=L"Open folder";
            else if(dest.tab==Tab::Genres)p.primary=L"Open genre";
            add(A::None,ic::open_in_full,p.primary);
            if(!p.covers.empty())add(A::PlayAll,ic::play_arrow,L"Play all");
            if(groups[p.action.arg].ids.size()>1)add(A::ShuffleAll,ic::shuffle,L"Shuffle");
        }else{
            switch(p.entry.kind){
            case yt::Kind::Channel:p.primary=L"View artist";break;
            case yt::Kind::Album:p.primary=L"Open album";break;
            case yt::Kind::Playlist:p.primary=L"Open playlist";break;
            case yt::Kind::Radio:p.primary=L"Open radio";break;
            case yt::Kind::Category:p.primary=L"Explore";break;
            default:break;
            }
            add(A::None,ic::arrow_forward,p.primary);
            if(!p.entry.link().empty())add(A::MusicOfficial,ic::open_in_new,L"Open in YouTube Music");
        }
        return;
    }
    auto next=[&]{add(A::AddNext,ic::queue_play_next,L"Play next");};
    auto save=[&]{add(A::AddTo,ic::playlist_add,L"Add to playlist");};
    auto favorite=[&]{
        auto track=song(p.id);
        add(A::Like,ic::favorite,track&&track->liked?L"Unlike":L"Like");
    };
    if(type==A::Select&&dest.page==Page::Library&&lists.contains(filter)&&!filter.empty()){
        const auto& list=lists.at(filter);
        bool inList=std::ranges::find(list,p.id)!=list.end();
        p.primary=inList?L"Remove from playlist":L"Add to playlist";
        add(A::None,inList?ic::playlist_remove:ic::playlist_add,p.primary);
        next();
    }else if(type==A::Expand||(type==A::Jump&&size_t(p.action.slot)==playback.cursor)){
        add(A::Lyrics,ic::lyrics,L"Lyrics");save();
    }else if(type==A::Jump){
        auto slot=size_t(p.action.slot);
        if(slot!=playback.cursor+1)next();
        else if(slot+1<playback.queue.size())add(A::Append,ic::queue_music,L"Move to end");
        else save();
        add(A::RemoveQueue,ic::playlist_remove,L"Remove from queue");
    }else if(type==A::Quick||type==A::SpeedDial){
        favorite();
        if(type==A::Quick)next();else save();
    }else{
        next();
        if(type==A::MusicRow)add(A::MusicRadio,ic::radio,L"Song radio");
        else if(dest.playlist)add(A::Append,ic::queue_music,L"Add to queue");
        else if(dest.page==Page::Liked||dest.page==Page::History||dest.page==Page::Daily)favorite();
        else save();
    }
    add(A::More,ic::more_vert,L"More options");
}
void App::previewAction(Action a){
    if(modal||!peek.shown()||a.arg!=Id(peek.key))return;
    auto target=peek.action;
    auto n=byKey(peek.key);
    if(!n||n->action!=Action{A::Peek,a.arg}){closePreview(true);return;}
    auto command=A(a.slot);
    if(command==A::Cancel&&peek.coverStage){closePreview();return;}
    auto id=peek.id;
    if(target.type==A::Jump&&(size_t(target.slot)>=playback.queue.size()||playback.queue[target.slot]!=id)){
        closePreview();return;
    }
    if(target.type==A::MusicRow){
        if(!dest.music||target.slot<0||size_t(target.slot)>=dest.music->result.rows.size()||
           !peek.entry.same(dest.music->result.rows[target.slot])){closePreview(true);return;}
        // Hovering alone never adds a track to the library or queue.
        if(id&&a.slot){
            id=rememberMusic(peek.entry);
            if(!id){closePreview();return;}
        }
    }
    if(id&&(command==A::AddTo||command==A::More)){
        if(!song(id)){closePreview();return;}
        if(command==A::AddTo&&together.temporary.contains(id)){
            closePreview();findRoomRecording(id);return;
        }
        auto trigger=std::ranges::find(accessible,a,&Control::action);
        KillTimer(hwnd,previewTimerId);peek.leave=0;dwell={};
        chosen=id;
        show(command==A::AddTo?Dialog::AddTo:Dialog::More,trigger!=accessible.end()?*trigger:n);
        return;
    }
    auto entry=peek.entry;
    bool onStage=peek.coverStage;
    n->action=target;closePreview();
    if(target.type==A::Collection&&target.arg>=groups.size())return;
    if(!a.slot){
        focus=n->key;
        if(target.type==A::Expand)play();
        else action(target);
        return;
    }
    if(!id){
        if(target.type==A::Collection){
            auto& group=groups[target.arg];
            if(!group.ids.empty()&&(!together.guest()||!suggestCollection(group.ids,command==A::ShuffleAll)))
                start(group.ids,0,command==A::ShuffleAll);
        }else if(command==A::MusicOfficial&&entry.valid())openOfficial(entry);
        return;
    }
    if(!song(id))return;
    chosen=id;
    if(command==A::AddNext||command==A::Append){
        if(target.type==A::Jump)action({command,id,target.slot});
        else action(command);
    }else if(command==A::RemoveQueue&&target.type==A::Jump)action({command,id,target.slot});
    else if(command==A::Lyrics&&id==current){
        action(command);
        // Both modes already use the very same fitted photo.
        if(onStage&&coverLyrics){stage.reveal.jump(1);expand.jump(1);}
    }
    else if(command==A::Like||command==A::MusicRadio)action({command,id});
}
void App::previewArtwork(Control& card,Rect photo,float round){
    auto& p=peek;
    bool collection=p.action.type==A::Collection;
    bool remote=p.action.type==A::MusicRow;
    canvas.box(photo,round,theme.tint);
    if(collection){
        canvas.mask(photo,round);
        if(p.covers.empty())canvas.icon(ic::queue_music,photo,46,theme.onTint);
        else if(!p.mosaic)cover(p.covers.front(),photo,0);
        else{
            float side=(photo.w-3)*.5f;
            if(side>0)for(int k=0;k<4;++k){
                Rect tile{photo.x+(k%2)*(side+3),photo.y+(k/2)*(side+3),side,side};
                cover(p.covers[k%p.covers.size()],tile,6);
            }
        }
        canvas.unmask();
    }else if(remote&&p.entry.kind==yt::Kind::Playlist&&p.entry.id==L"LM"){
        likedArtwork(photo,round,1);
    }else if(remote&&p.entry.kind==yt::Kind::Category){
        canvas.mask(photo,round);moodArt(card,photo,{},p.action.slot,false);canvas.unmask();
    }else if(remote&&p.entry.image.empty()&&!p.id){
        canvas.icon(p.round?ic::artist:ic::album,photo,54,theme.onTint);
    }else if(remote)musicCover(p.action.arg,p.entry.image,photo,round,false,true);
    else cover(p.id,photo,round,p.action.type==A::Expand);
}
void App::previewActions(Rect menu,bool vertical,float progress){
    connected(menu,std::span(peek.choices).first(peek.count),vertical,peek.coverStage?16.f:15.f,progress);
}
void App::previewDock(Rect window,float progress){
    bool compact=window.w<840;
    auto dock=CoverFrame::dock(window,progress,compact?126.f:96.f);
    auto key=Id(peek.key);
    peek.menu=dock;
    if(progress<=.01f)return;
    if(progress<1)canvas.mask(dock.inset(-1),0,progress);
    stageDock(dock);
    auto ink=theme.onTint;
    auto strip=dock.inset(14);
    Rect menu=compact?Rect{strip.x,dock.b()-60,strip.w,48}:Rect{strip.r()-486,strip.cy()-27,486,54};
    float y=compact?dock.y+34:strip.cy();
    Rect collapse{strip.x,y-21,42,42};
    Rect playButton{(compact?strip.r():menu.x-12)-48,y-24,48,48};
    button(peek.command(A::Cancel),collapse,ic::keyboard_arrow_down,L"Close preview",theme.surface.alpha(.66f),ink,23);
    float start=collapse.r()+14,width=playButton.x-start-10;
    canvas.text(peek.name,{start,y-26,width,29},20,ink,720);
    canvas.text(peek.by,{start,y+2,width,23},15,ink.alpha(.78f),540);
    button({A::Peek,key},playButton,playing?ic::pause:ic::play_arrow,playing?L"Pause":L"Play",
           theme.accent,theme.onAccent,28,24,true);
    previewActions(menu,false,progress);
    if(progress<1)canvas.unmask();
}
void App::drawPreview(){
    auto& p=peek;
    auto found=std::ranges::find(visible,p.key,&Control::key);
    bool collection=p.action.type==A::Collection;
    bool remote=p.action.type==A::MusicRow;
    bool video=remote&&p.entry.kind==yt::Kind::Video;
    bool detached=p.removed||found==visible.end()||(*found)->action!=p.action||
       (collection&&(p.action.arg>=groups.size()||groups[p.action.arg].title!=(*found)->label))||
       (remote&&(!dest.music||p.action.slot<0||size_t(p.action.slot)>=dest.music->result.rows.size()||
        !p.entry.same(dest.music->result.rows[p.action.slot])));
    if(detached&&(p.shown()||!p.origin.key)){peek={};return;}
    // A removed row still finishes its exit, even though its original
    // control and the slot under the pointer have already changed.
    auto& card=detached?p.origin:**found;
    if(!p.origin.key)p.origin=card;
    p.source=card.bounds;
    auto original=card.artwork.w>1&&card.artwork.h>1?card.artwork:p.source;
    Rect window{0,0,canvas.w(),canvas.h()};
    lift::Layout target;
    if(p.coverStage)target.hero=target.art=stagePlacement(window);
    else target=lift::layout(window,p.source,original,p.count,video);
    lift::Motion motion(p.source,p.open.unit());
    float u=motion.reflow,alpha=motion.alpha,show=lift::menuReveal(u);
    float visibility=detached?flow::smooth(u):1.f;
    auto front=motion.move(p.source,target.hero);
    auto shell=p.coverStage?window:lift::envelope(target,front,u);
    auto photo=motion.move(original,target.art);
    float radius=std::min({std::lerp(17.f,34.f,u),shell.h*.5f,shell.w*.5f});
    auto menu=target.menu.move(front.cx()-target.hero.cx(),front.b()-target.hero.b()+11*(1-show));
    p.hero=shell;p.menu=show>.73f?menu.intersect(shell):Rect{};
    // Promote the actual source control above the page and update its hit
    // shape. UI Automation, keyboard and pointer all keep the same identity.
    // The return animation is visual only. A new tap or scroll can already
    // target the compact control at its home position during that motion.
    if(p.shown()){
        if(p.coverStage)visible.clear();
        else visible.erase(found);
    }
    auto old=visible.size();
    auto previousClip=hitClip;
    auto previousScope=scope;
    scope=37;
    auto key=Id(p.key);
    card.hideTooltip=true;
    if(p.shown()){
        card.zoom=1;
        card.action={A::Peek,key};card.artwork=photo;
        card.bounds=card.unclipped=front;
        card.label=L"Preview, "+p.name;
        visible.push_back(&card);
    }
    if(p.coverStage){
        canvas.box(window,0,Color::rgb(0x000000).alpha(flow::smooth(u)));
    }else{
        popover::shadow(canvas,shell,radius,u*visibility);
        canvas.panelGlass(shell,radius,theme,mx,my,alpha*visibility);
        canvas.mask(shell,radius,visibility);
        // The lens keeps edges sharp, including text from the shelf behind
        // this card. Give the new title and controls a quiet interior.
        canvas.box(shell.inset(1),radius-1,theme.surface.alpha(.91f*alpha));
    }
    // The crop can contain a zoomed, pointer-offset image. Interpolate
    // both rectangles so the same pixels meet at the edge of the mask.
    auto image=motion.move(p.image.w>0?p.image:original,target.art);
    float endRadius=p.coverStage?CoverFrame::radius(target.art):22.f;
    float round=p.round?std::min(photo.w,photo.h)*.5f:std::lerp(p.imageRadius>0?p.imageRadius:12.f,endRadius,u);
    float down=2*card.press.unit()*u;
    photo=photo.inset(down);image=image.inset(down);
    if(photo.w>0&&photo.h>0&&(p.shown()||!flying||flying!=p.id)){
        // Request the final resolution once, even when the lift crosses
        // several thumbnail sizes. Keep the moving crop's aspect ratio.
        float factor=std::max(image.w,image.h)/std::max(target.art.w,target.art.h);
        canvas.mask(photo,round,motion.artwork);
        ItemScope art(*this,{image.x,image.y,factor});
        previewArtwork(card,{0,0,image.w/factor,image.h/factor},0);
        canvas.unmask();
    }
    if(p.coverStage){
        // Sample the photo after leaving the D2D mask, just as in Lyrics.
        // Keep the glass rim, without an interactive volume slider on a hold.
        Lens edge{round+CoverFrame::pad};
        edge.material=Lens::Material::Cover;edge.opacity=alpha;
        auto rim=CoverFrame::rim(photo,edge,u);
        canvas.glass(rim,theme.player,edge);
        if(keyboard&&focus==card.key)canvas.box(photo.inset(3),round-3,theme.accent,2);
        hitClip=window;
        previewDock(window,show);
        scope=previousScope;hitClip=previousClip;
        if(!p.shown()||show<=.73f)visible.resize(old+size_t(p.shown()));
        return;
    }

    // Reflow the title and credit from their compact line boxes. Reserve a
    // second line with DirectWrite before placing the artist and play action.
    auto text=target.text;
    bool row=target.landscape;
    bool detail=row&&text.h>=188&&!p.detail.empty()&&p.detail!=p.by;
    bool pause=p.id&&current==p.id&&playing&&(p.action.type!=A::Jump||size_t(p.action.slot)==playback.cursor);
    float extra=detail?26.f:0.f;
    // Open and playlist membership already have a labelled action in
    // the strip. Reserve a separate play button only for playable cards.
    bool playable=p.primary.empty();
    float bottom=row&&playable?54.f:0.f;
    float room=text.h-extra-bottom;
    float byHeight=row?29.f:24.f;
    // Shape the destination once, including its line break. Changing the
    // variable font axes every frame creates new layouts and jumps between
    // rounded font sizes. Keep the same lines through arrival and return.
    auto& heading=p.heading;
    if(p.headingWidth!=text.w||p.headingRoom!=room-byHeight){
        p.headingWidth=text.w;p.headingRoom=room-byHeight;
        heading=SearchTitle::fit(canvas,p.name,text.w,p.headingRoom,
            row?std::clamp(text.w*.085f,24.f,35.f):20.f);
        if(heading.wrap){
            DWRITE_LINE_METRICS lines[2]{};UINT32 count{};
            auto layout=canvas.typeset(p.name,text.w,p.headingRoom,heading.size,SearchTitle::weight,
                                       Left,0,true,SearchTitle::spacing(heading.size));
            if(SUCCEEDED(layout->GetLineMetrics(lines,2,&count))&&count==2){
                heading.second=lines[0].length;heading.wrap=false;
            }
        }
        // Optical sizing and tracking change the advance of each glyph.
        // Match the width of the same run in the source font as well as
        // its baseline, so the end of a title does not slide on release.
        p.headingStretch=1;
        if(card.captionWeight&&card.captionSize>0){
            auto first=View(p.name).substr(0,heading.second);
            Rect measure{0,0,32000,heading.height};
            auto sourceWidth=canvas.text(first,measure,card.captionSize,{},card.captionWeight);
            auto targetWidth=canvas.text(first,measure,heading.size,{},SearchTitle::weight,
                                         Left,0,false,SearchTitle::spacing(heading.size));
            if(targetWidth>0)p.headingStretch=sourceWidth*heading.size/(targetWidth*card.captionSize);
        }
    }
    auto top=text.y+extra+(room-heading.height-byHeight)*.5f;
    Rect headingBox{text.x,top,text.w,heading.height};
    auto origin=card.caption.w>0?card.caption:headingBox.move(0,12);
    auto label=motion.move(origin,headingBox);
    auto sub=motion.move({origin.x,origin.b(),origin.w,21},{headingBox.x,headingBox.b()+1,headingBox.w,byHeight});
    auto fade=show;
    bool stacks=!row&&card.caption.w>0&&origin.x>=original.r()-4&&origin.y<original.b();
    // When a short row turns into a vertical sleeve, tuck the label under
    // the growing photo instead of sliding text across the picture.
    if(stacks){
        float shift=std::max(0.f,photo.b()+6-label.y)*flow::smooth(u*3);
        label.y+=shift;sub.y+=shift;
    }
    auto inherit=card.caption.w<=0?fade:stacks?flow::smooth((u-.26f)*4):motion.artwork;
    auto ink=theme.ink.alpha(inherit);
    float zoom=std::lerp((card.caption.w>0?card.captionSize:16.f)/heading.size,1.f,u);
    bool two=heading.second<p.name.size();
    float lineHeight=two?heading.height*.5f:heading.height;
    auto line=[&](View name,Rect box,Color color){
        if(color.a<=0||box.h<=0)return;
        auto pos=lift::linePose(box,lineHeight,zoom);
        auto dc=canvas.context();
        D2D1::Matrix3x2F prior;dc->GetTransform(&prior);
        auto width=zoom*std::lerp(p.headingStretch,1.f,u);
        dc->SetTransform(D2D1::Matrix3x2F(width,0,0,zoom,pos.dx,pos.dy)*prior);
        canvas.text(name,{0,0,text.w,lineHeight},heading.size,color,SearchTitle::weight,
                    Left,0,heading.wrap,SearchTitle::spacing(heading.size));
        dc->SetTransform(prior);
    };
    // Leave room for the actual ellipsis as the compact line appears.
    // DirectWrite knows where the last complete cluster ends, including
    // for names containing combining marks and fallback fonts.
    float limit=label.w+2;
    if(u<.12f&&card.captionWeight){
        auto home=canvas.typeset(p.name,origin.w,origin.h,card.captionSize,card.captionWeight,Left);
        DWRITE_HIT_TEST_METRICS tail{};float x{},y{};
        if(SUCCEEDED(home->HitTestTextPosition(UINT32(p.name.size()-1),false,&x,&y,&tail))&&
           tail.isTrimmed&&tail.left>0)
            limit=std::lerp(tail.left,limit,flow::smooth(u/.12f));
    }
    canvas.clip({label.x-2,shell.y,limit+2,shell.h});
    if(two){
        bool single=origin.h<1.68f*card.captionSize;
        float h=single?std::lerp(origin.h,lineHeight,u):label.h*.5f;
        auto name=View(p.name);
        line(name.substr(0,heading.second),{label.x,label.y,label.w,h},ink);
        float second=single?flow::smooth((u-.39f)/.57f):1.f;
        line(name.substr(heading.second),{label.x,label.y+h,label.w,label.h-h},ink.alpha(second));
    }else line(p.name,label,ink);
    canvas.unclip();
    {
        canvas.clip({sub.x-2,shell.y,sub.w+4,shell.h});
        float size=row?17.f:15.f;
        ItemScope transform(*this,lift::linePose(sub,byHeight,std::lerp(13.5f/size,1.f,u)));
        titleLine(card,p.by,{0,0,text.w,byHeight},size,theme.sub.alpha(inherit),555);
        canvas.unclip();
    }
    if(detail){
        Rect info{label.x,front.y+18+4*(1-fade),text.w,24};
        auto infoAlpha=fade*flow::smooth((label.y-info.b()+6)/8);
        canvas.text(p.detail,info,14,theme.accent.alpha(infoAlpha),665);
    }
    if(fade>.001f&&playable){
        auto glyph=pause?ic::pause:ic::play_arrow;
        if(row){
            View caption=pause?L"Pause":L"Play";
            float width=std::min(text.w,canvas.text(caption,{0,0,174,46},15,{},695)+64);
            Rect button{label.x,front.b()-64+8*(1-fade),width,46};
            auto appear=fade*flow::smooth((button.y-sub.b()+2)/9);
            canvas.box(button,23-5*card.press.unit(),theme.accent.alpha(appear));
            canvas.icon(glyph,{button.x+12,button.y,26,46},24,theme.onAccent.alpha(appear),true);
            canvas.text(caption,{button.x+43,button.y,button.w-49,46},15,theme.onAccent.alpha(appear),695);
        }else if(p.id){
            Rect button{photo.r()-61,photo.b()-61+9*(1-fade),50,50};
            canvas.box(button,25,theme.accent.alpha(fade));
            canvas.icon(glyph,button,28,theme.onAccent.alpha(fade),true);
        }
    }
    if(keyboard&&focus==card.key)canvas.box(front.inset(4),radius-3,theme.accent.alpha(alpha),2);
    if(show>.10f){
        hitClip=menu.intersect(shell);
        canvas.mask(menu,0,show);
        previewActions(menu,!row,show);
        canvas.unmask();
    }
    canvas.unmask();
    scope=previousScope;hitClip=previousClip;
    if(!p.shown()||show<.73f)visible.resize(old+size_t(p.shown()));
}
}
