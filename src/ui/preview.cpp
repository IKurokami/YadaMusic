#include "ui/app.h"
#include "ui/sur.h"
#include "ui/cover_frame.h"
#include "ui/preview_art.h"
#include "ui/folder_motion.h"

namespace pm {
namespace {
constexpr UINT_PTR previewTimerId=15;
constexpr UINT holdDelay=475;
bool eligible(const Control* n,bool deliberate){
    if(!n||n->disabled||n->range||n->edit||n->bounds.h<18||n->bounds.w<28)return false;
    auto a=n->action;
    switch(a.type){
#if YADA_NEW_YEAR
    case A::YearSong:return true;
    case A::YearList:return deliberate;
#endif
    case A::Expand:return n->artwork.w>0;
    case A::MusicRow:case A::Select:case A::Quick:case A::SpeedDial:case A::Jump:case A::Collection:
    case A::TunerArtist:case A::Bookmarks:case A::Mix:case A::Daily:return true;
    // Frequently crossed commands and text stay quiet on passive hover.
    case A::Nav:
        switch(Page(a.arg)){
        case Page::Library:case Page::Liked:case Page::Playlists:case Page::History:
        case Page::Queue:case Page::Stats:case Page::Bookmarks:case Page::Home:
        case Page::Music:case Page::Lyrics:case Page::Tuner:case Page::Duplicates:return deliberate;
        default:return false;
        }
    case A::MusicCopyLink:return deliberate&&a.slot==-1&&n->bounds.h>80;
    case A::Tab:case A::Suggestion:case A::SearchSource:case A::LibrarySource:case A::MusicFilter:case A::SearchExpand:
    case A::More:case A::Like:case A::MusicMore:case A::Bookmark:
    case A::QueueSheet:case A::ShowUpcoming:case A::Previous:case A::Next:case A::Play:
    case A::IslandPrevious:case A::IslandNext:case A::IslandPlay:case A::IslandLyrics:
    case A::Lyrics:case A::SeekLyric:case A::CoverTap:case A::PlainLine:
    case A::AllPicks:case A::PlayAll:case A::ShuffleAll:case A::QueueArtist:
    case A::OpenArtist:case A::OpenAlbum:case A::MusicShelf:case A::MusicPlay:
    case A::MusicShuffle:case A::Catalog:return deliberate;
    default:return false;
    }
}
}
App::LiftOrigin::LiftOrigin(App& a,Control& item){
    if(a.peek.removed||item.action.type==A::CoverTap)return;
    // Queue controls are keyed by position. Follow the moved occurrence
    // on its own surface, even if the same track is also in the other list.
    if(a.peek.retarget&&a.peek.root().action==item.action&&a.peek.tray==(a.scope==29)){
        // Child players and their menu commands share the live anchor.
        // Rebind the full chain when a queue occurrence changes slot.
        for(auto p=&a.peek;p;p=p->parent.get()){
            p->key=item.key;
            for(int i=0;i<p->count;++i)
                p->choices[i].action=p->command(A(p->choices[i].action.slot));
        }
        a.peek.retarget=false;
    }
    if(a.peek.retarget||item.key!=a.peek.key)return;
    // A folder transfers its individual sleeves and lip to the overlay.
    // The generic whole-card lift would hide their anchor twice.
    if(item.action.type==A::Collection&&a.dest.page==Page::Library&&a.dest.tab==Tab::Folders&&
       !a.peek.parent&&a.peek.stack.size()==1&&a.peek.stack.back().kind==PreviewKind::Folder)return;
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
void App::replacePreview(Preview next){
    previewSlide={};
    for(auto p=&peek;p;p=p->parent.get())for(auto& page:p->stack){
        retireGroups(page.groups);
        retireMusic(std::move(page.result));
    }
    peek=std::move(next);
}
void App::previewMotion(){
    bool listDrag=drag.vertical==Drag::Type::PreviewList;
    if(pages.recent||(searchFocus&&peek.root().action.type!=A::Suggestion)||(drag.active&&!modal&&!listDrag)||
       (peek.root().action.type==A::Expand&&peek.root().id!=current)||
       (peek.browsing()&&peek.stack.back().kind==PreviewKind::Lyrics&&peek.id!=current)){
        closePreview(true);return;
    }
    if(peek.browsing()&&peek.shown()&&!modal){
        auto& page=peek.stack.back();
        if(page.kind==PreviewKind::Lyrics&&peek.lyricVersion!=lyricRevision){
            Preview fresh;fresh.action=A::Lyrics;
            if(!previewContent(fresh)){closePreview(true);return;}
            page=std::move(fresh.stack.back());peek.lyricVersion=lyricRevision;
        }
        previewSync(page);
        moving|=page.list.advanceTo(clock);
    }
    if(peek.parent&&peek.shown())previewSync(peek.parent->stack.back());
    if(reduce)previewSlide={};
    if(previewSlide.active()){
        previewSlide.time=lift::turnStep(previewSlide.time,dt,previewSlide.back,reduce);
        if(!previewSlide.active())previewSlide.previous={};
        else moving=true;
    }
    if(!peek.parent&&peek.stack.size()==1&&peek.stack.back().kind==PreviewKind::Folder&&
       peek.action.type==A::Collection)
        peek.open.step(std::min(dt,.033),peek.shown()?Token{156,1}:Token{205,1},reduce,.00035);
    else lift::advance(peek.open,dt,reduce);
    if(!peek.shown()){
        if(hot==peek.key)hoverStart=clock;
        if(peek.open.v<=0&&peek.open.unit()<=lift::docked)replacePreview({});
    }
}
bool App::previewHold(UINT message,float x,float y){
    if(!peek.held)return false;
    mx=x;my=y;
    bool away=std::hypot(x-peek.x,y-peek.y)>14;
    // Stationary holds on a cover may preview it. A vertical pull from
    // that same contact still owns the original queue occurrence.
    if(peek.tray&&drag.hold.cover&&away&&std::abs(y-drag.y)>std::abs(x-drag.x)){
        peek.held=false;
        closePreview(true);
        beginQueueHold();
        return false;
    }
    auto n=away?at(x,y):nullptr;
    bool choice=n&&!n->disabled&&!n->range&&n->key!=peek.key&&peek.owns(n->action)&&
        (peek.menu.has(x,y)||Preview::rowOf(n->action)>=0);
    hot=choice?n->key:peek.hero.has(x,y)?peek.key:0;
    if(message==WM_LBUTTONUP){
        if(drag.hold.cover)drag={};
        Action selected=choice?n->action:Action{};
        peek.held=false;
        if(GetCapture()==hwnd)ReleaseCapture();
        // Releasing over a button that grew under a stationary finger must
        // leave the card open. Only an intentional slide commits a command.
        if(selected)previewAction(selected);
        else if(away&&!peek.contains(x,y,10)&&!peek.source.inset(-8).has(x,y))closePreview();
    }
    request();return true;
}
void App::cancelPreviewDwell(){
    KillTimer(hwnd,previewTimerId);
    dwell={};
}
void App::closePreview(bool immediate){
    if(!peek.key&&!dwell.key)return;
    if(peek.shown()&&!immediate&&!modal&&peek.root().action.type==A::Suggestion){
        searchFocus=true;
        if(onlineSuggestions&&query.size()>=2&&remoteSuggestions.matches.empty()&&remoteSuggestions.terms.empty())
            SetTimer(hwnd,14,260,nullptr);
    }
    cancelPreviewDwell();
    previewRequest.request_stop();
    previewArtRequest.request_stop();
    if(drag.vertical==Drag::Type::PreviewList)cancelGesture();
    // Escape and capture loss must also end the held contact. A later
    // button-up must never choose a closing preview action.
    if(peek.held&&drag.hold.cover)drag={};
    if(std::exchange(peek.held,false)&&GetCapture()==hwnd)ReleaseCapture();
    if(peek.shown()&&peek.browsing()&&peek.stack.back().kind==PreviewKind::Folder){
        auto& page=peek.stack.back();
        auto& list=page.list;
        if(!peek.parent&&peek.stack.size()==1&&peek.action.type==A::Collection&&
           !page.ids.empty()&&dest.page==Page::Library&&dest.tab==Tab::Folders){
            const int count=int(page.ids.size());
            const folder::Grid grid({0,0,canvas.w(),canvas.h()},count);
            const float offset=std::clamp(list.get(),0.f,grid.overflow);
            const int first=grid.pocketStart(count,offset);
            if(offset>0)folderPositions[page.subtitle]={first,page.ids[first],offset-(first/grid.columns)*grid.stride};
            else folderPositions.erase(page.subtitle);
        }
        // Discard pending impulses on reversal without snapping overscroll.
        if(list.get()>=0&&list.get()<=list.maximum())list.stop();
    }
    peek.open.to(0);
    if(immediate||reduce)replacePreview({});
    request();
}
void App::previewPointer(float x,float y){
    // Only a physical press may start this timer. Keyboard previews have
    // their own explicit command and do not depend on pointer motion.
    if(pullRefresh.active()||islandPull.shown()||(drag.hold.from>=0&&!drag.hold.cover))return;
    if(!loaded||modal||pages.recent||drag.active||textDragging)return;
    auto n=at(x,y);
    if(!n||n->disabled||(searchFocus&&n->action.type!=A::Suggestion))return;
    bool inside=peek.shown();
    if(inside){
        if(!peek.browsing()||!peek.owns(n->action)||Preview::rowOf(n->action)<0||peek.depth()>=8)return;
        if(n->action.slot!=int(A::None)&&!(n->action.slot==int(A::Play)&&peek.stack.back().tracks))return;
    }else if(!eligible(n,true))return;
    dwell={n->key,x,y,now()+holdDelay*.001,true,inside};
    SetTimer(hwnd,previewTimerId,holdDelay,nullptr);
}
void App::previewTimer(){
    if(pullRefresh.active()){cancelPreviewDwell();return;}
    auto time=now();
    if(!dwell.key)return;
    if(time<dwell.due){SetTimer(hwnd,previewTimerId,UINT((dwell.due-time)*1000)+1,nullptr);return;}
    auto candidate=std::exchange(dwell,{});
    auto key=candidate.key;
    auto n=at(mx,my);
    if(candidate.inside){
        if(!peek.shown()||!peek.browsing()||drag.active||modal||!n||n->key!=key||pressed!=key||
           !peek.owns(n->action)||n->disabled||peek.depth()>=8)return;
        auto row=Preview::rowOf(n->action);
        if(size_t(row)>=peek.stack.back().size())return;
        if(n->action.slot==int(A::Play))previewSong(row,true);
        else if(n->action.slot==int(A::None)){
            // Transfer the original contact to the new page. Releasing at
            // the same point must not play a song that just appeared there.
            releaseCandidates(Drag::Type::None);drag={};pressed=focus=0;
            peek.held=true;peek.x=mx;peek.y=my;
            previewAction(n->action);
        }
        return;
    }
    if(!candidate.hold||!eligible(n,true)||n->key!=key||modal||pages.recent||drag.active||
       textDragging||pressed!=key||IsIconic(hwnd))return;
    openPreview(*n,true,true);
}
bool App::openPreview(Control& n,bool deliberate,bool held){
    if(pullRefresh.active()||islandPull.shown()||pages.landing()||!loaded||modal||pages.recent||drag.active||textDragging||
       (searchFocus&&n.action.type!=A::Suggestion)||editor.composing()||
       !eligible(&n,deliberate)||(!deliberate&&(pages.menu||shade.active||(coverLyrics&&!upNext.open))))return false;
    Preview value;
    auto a=n.action;
    if(!deliberate&&a.type==A::Collection&&dest.page==Page::Library&&dest.tab==Tab::Folders)return false;
    value.key=n.key;value.action=a;value.x=mx;value.y=my;
    value.source=n.bounds;value.held=held;value.pinned=deliberate;
    value.playlistRow=dest.playlist&&(a.type==A::Select||
        ((a.type==A::Like||a.type==A::More)&&scroller.has(n.bounds.cx(),n.bounds.cy())))&&
        size_t(a.slot)<items.size()&&items[a.slot]==a.arg;
    value.coverStage=deliberate&&a.type==A::Expand;
    value.tray=a.type==A::Jump&&upNext.open&&upNext.rows.has(n.bounds.cx(),n.bounds.cy());
    if(!previewContent(value))return false;
    if(a.type==A::Collection&&value.browsing()&&a.arg<groups.size()&&
       groups[a.arg].title.empty()&&!n.label.empty())
        value.name=value.stack.front().title=n.label;
    if(a.type==A::Suggestion){
        // Keep the suggestion list frozen but let the preview own input.
        // Returning to search restores the query and the editing surface.
        KillTimer(hwnd,14);suggestionRequest.request_stop();
        lostFocus();
        if(IsWindowVisible(hwnd))SetFocus(hwnd);
    }
    if(!value.browsing()){
        value.player=deliberate&&!value.coverStage;
        previewChoices(value);
    }
    cancelPreviewDwell();previewRequest.request_stop();
    previewArtRequest.request_stop();previewArtRequest=std::stop_source{};
    if(held){
        releaseCandidates(Drag::Type::None);
        if(!value.tray||!drag.hold.cover)drag={};
        pressed=focus=0;
    }
    if(a.type==A::Collection&&dest.page==Page::Library&&dest.tab==Tab::Folders&&
       value.browsing()&&value.stack.back().kind==PreviewKind::Folder){
        auto& page=value.stack.back();
        if(peek.key==n.key&&!peek.shown()&&peek.browsing()&&peek.stack.back().subtitle==page.subtitle){
            // A second right click reverses the same spring, even mid-flight.
            value.open=peek.open;
            page.list=peek.stack.back().list;
        }else if(auto it=folderPositions.find(page.subtitle);it!=folderPositions.end()){
            auto& saved=it->second;
            if(size_t(saved.first)>=page.ids.size()||page.ids[saved.first]!=saved.song){
                // Only search on a changed sort order or library edit.
                auto anchor=std::ranges::find(page.ids,saved.song);
                saved.first=anchor==page.ids.end()?0:int(anchor-page.ids.begin());
                if(anchor==page.ids.end())saved.offset=0;
            }
            const folder::Grid grid({0,0,canvas.w(),canvas.h()},int(page.ids.size()));
            page.list.bounds(grid.overflow,grid.rows.h,reduce);
            page.list.jump((saved.first/grid.columns)*grid.stride+saved.offset);
        }
    }
    value.open.to(1);
    replacePreview(std::move(value));
    if(peek.browsing()&&peek.stack.back().online&&peek.stack.back().result->rows.empty())previewLoad();
    request();return true;
}
void App::previewChoices(Preview& p){
    // Freeze commands for the lifetime of a contact. A change of playback
    // state must not replace an action under a finger on the way to it.
    auto add=[&](A command,wchar_t icon,View name){
        p.choices[p.count++]={p.command(command),icon,name,false,Tone::Glass,true};
    };
    auto type=p.action.type;
    auto next=[&]{add(A::AddNext,ic::queue_play_next,L"Play next");};
    auto save=[&]{add(A::AddTo,ic::playlist_add,L"Add to playlist");};
    auto favorite=[&]{
        auto track=song(p.id);
        add(A::Like,ic::favorite,track&&track->liked?L"Unlike":L"Like");
    };
    if(!p.parent&&type==A::Select&&dest.page==Page::Library&&lists.contains(filter)&&!filter.empty()){
        const auto& list=lists.at(filter);
        bool inList=std::ranges::find(list,p.id)!=list.end();
        p.primary=inList?L"Remove from playlist":L"Add to playlist";
        add(A::None,inList?ic::playlist_remove:ic::playlist_add,p.primary);
        next();
    }else if(type==A::Expand||type==A::Play||type==A::IslandPlay||(type==A::Jump&&size_t(p.action.slot)==playback.cursor)){
        add(A::Lyrics,ic::lyrics,L"Lyrics");save();
    }else if(type==A::Jump){
        auto slot=size_t(p.action.slot);
        if(slot!=playback.cursor+1)next();
        else if(slot+1<playback.queue.size())add(A::Append,ic::queue_music,L"Move to end");
        else save();
        add(A::More,ic::more_vert,L"More options");
        add(A::RemoveQueue,ic::playlist_remove,L"Remove from queue");
        p.choices[p.count-1].tone=Tone::Danger;
        return;
    }else if(p.parent){
        next();save();
    }else if(type==A::Quick||type==A::SpeedDial){
        favorite();
        if(type==A::Quick)next();else save();
    }else{
        next();
        if(p.onlineSong())add(A::MusicRadio,ic::radio,L"Song radio");
        else if(p.playlistRow)add(A::Append,ic::queue_music,L"Add to queue");
        else if(dest.page==Page::Liked||dest.page==Page::History||dest.page==Page::Daily)favorite();
        else save();
    }
    add(A::More,ic::more_vert,L"More options");
}
void App::previewMenu(Id id,Action trigger,Action subject){
    if(!song(id))return;
    bool save=A(trigger.slot)==A::AddTo;
    if(save&&together.temporary.contains(id)){
        closePreview();findRoomRecording(id);return;
    }
    auto item=std::ranges::find(accessible,trigger,&Control::action);
    auto n=item!=accessible.end()?*item:byKey(peek.key);
    if(!n)return;
    cancelPreviewDwell();
    if(peek.browsing())peek.stack.back().list.stop();
    chosen=id;
    show(save?Dialog::AddTo:Dialog::More,n);
    if(save)return;
    auto& layer=dialogs[dialogDepth-1];
    layer.subject=subject;
    auto page=peek.browsing()?&peek.stack.back():peek.parent?&peek.parent->stack.back():nullptr;
    if(page?!page->localPlaylist:!peek.playlistRow)return;
    auto& rows=page?page->ids:items;
    auto& name=page?page->title:dest.title;
    auto it=lists.find(name);
    if(it==lists.end()||size_t(subject.slot)>=rows.size()||rows[subject.slot]!=id)return;
    // The browser can omit missing files. Count only matching occurrences
    // to map a visible row to its actual slot, including duplicate songs.
    auto occurrence=std::count(rows.begin(),rows.begin()+subject.slot,id);
    for(int i=0;i<int(it->second.size());++i)if(it->second[i]==id&&!occurrence--){
        layer.sourcePlaylist=name;layer.sourceIndex=i;break;
    }
}
bool App::previewCurrent(const Preview& p)const{
    if(!current||p.id!=current)return false;
    if(p.action.type==A::Jump)return size_t(p.action.slot)==playback.cursor;
    if(p.parent)return p.parent->stack.back().currentRow==p.action.slot;
    if(p.playlistRow&&items==playback.queue)
        return size_t(p.action.slot)==playback.cursor;
    return true;
}
void App::previewPlayTrack(){
    auto target=peek.action;
    auto id=peek.id;
    if(previewCurrent(peek)&&(!peek.parent||playing)){play();return;}
    auto cue=std::exchange(peek.cue,-1.);
    if(peek.parent)previewPlay(peek.parent->stack.back(),target.slot);
    else if(target.type==A::Jump)action(target);
    else if(peek.playlistRow&&id==current&&items==playback.queue)
        moveTo(target.slot);
    else if(peek.catalogRow())playMusic(size_t(target.slot));
    else if(target.type==A::Suggestion&&peek.onlineSong())startRadio(id);
    // In the playlist editor a normal row click toggles membership. The
    // explicit Play control, including on a row's heart or menu, never does.
    else if(dest.page==Page::Library&&!filter.empty()&&
            (target.type==A::Select||target.type==A::Like||target.type==A::More))start({id});
    else if((target.type==A::Like||target.type==A::More)&&size_t(target.slot)<items.size()&&items[target.slot]==id)
        action({dest.page==Page::Queue?A::Jump:A::Select,id,target.slot});
#if YADA_NEW_YEAR
    else if(target.type==A::YearSong)action(target);
#endif
    else if(target.type==A::Select||target.type==A::Quick||target.type==A::SpeedDial){
        const auto& list=target.type==A::Quick?quick:target.type==A::SpeedDial?speedDial:items;
        if(size_t(target.slot)>=list.size()||list[target.slot]!=id)start({id});
        else action(target);
    }else if(available(id))start({id});
    if(cue>0&&current==id&&!together.guest())seek(cue);
}
void App::previewAction(Action a){
    if(modal||!peek.shown()||!peek.owns(a))return;
    auto target=peek.action;
    auto n=byKey(peek.key);
    if(!n||n->action!=peek.command(A::None)){closePreview(true);return;}
    auto command=A(a.slot);
    if(command==A::Cancel){closePreview();return;}
    if(command==A::Back){if(!previewBack())closePreview();return;}
    if(!peek.parent&&peek.catalogRow()&&(!dest.music||size_t(target.slot)>=dest.music->result->rows.size()||
       !peek.entry.same(dest.music->result->rows[target.slot]))){closePreview(true);return;}
    if(peek.browsing()){
        peek.pinned=true;cancelPreviewDwell();
        previewListAction(command,Preview::rowOf(a));return;
    }
    auto id=peek.id;
    if(target.type==A::Jump&&(size_t(target.slot)>=playback.queue.size()||playback.queue[target.slot]!=id)){
        closePreview();return;
    }
    if(peek.onlineSong()&&(command!=A::None||peek.player)){
        id=rememberMusic(peek.entry);
        if(!id){closePreview();return;}
    }
    if(command==A::AddTo||command==A::More){
        previewMenu(id,a,target);return;
    }
    if(peek.parent&&command==A::AddNext){
        chosen=id;
        if(target.type==A::Jump){previewBack();action({A::AddNext,id,target.slot});}
        else action(A::AddNext);
        return;
    }
    if(command==A::Play||(command==A::None&&(peek.coverStage||(peek.player&&peek.primary.empty())))){
        previewPlayTrack();return;
    }
    if(command==A::Like&&peek.player&&song(id)&&!together.temporary.contains(id)){
        action({A::Like,id});
        peek.count=0;previewChoices(peek);
        return;
    }
    if(command==A::OpenAlbum||command==A::OpenArtist||command==A::QueueSheet||
       command==A::Bookmarks||command==A::IslandLyrics){
        if(peek.depth()>=8){showToast(L"Go back to browse another collection");return;}
        Preview sub;sub.action={command,id};
        if(previewContent(sub)&&sub.browsing()){
            peek.lyricVersion=sub.lyricVersion;previewPush(std::move(sub.stack.back()));
        }
        return;
    }
    bool onStage=peek.coverStage;
    n->action=target;closePreview();
    if(command==A::None){
        focus=n->key;
        if(target.type==A::Expand)play();
        else action(target);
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
        if(onStage&&coverLyrics){stage.reveal.jump(1);expand.jump(1);}
    }
    else if(command==A::Like||command==A::MusicRadio)action({command,id});
}
void App::previewArtwork(Rect photo,float round){
    auto& p=peek;
    if(p.onlineSong())musicCover(p.id,p.entry.image,photo,round,false,true);
    else cover(p.id,photo,round,true);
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
    canvas.previewGlass(dock,31,theme,mx,my,progress);
    canvas.box(dock,canvas.bigSur?13:31,theme.surface.alpha(.88f*progress));
    Canvas::GlassItems lit(canvas,progress);
    if(progress<1)canvas.mask(dock.inset(-1),0,progress);
    auto ink=theme.onTint;
    auto strip=dock.inset(14);
    Rect menu=compact?Rect{strip.x,dock.b()-60,strip.w,48}:Rect{strip.r()-486,strip.cy()-27,486,54};
    float y=compact?dock.y+34:strip.cy();
    Rect collapse{strip.x,y-21,42,42};
    Rect playButton{(compact?strip.r():menu.x-12)-48,y-24,48,48};
    button(peek.command(A::Cancel),collapse,ic::keyboard_arrow_down,L"Close preview",{},ink,23);
    float start=collapse.r()+14,width=playButton.x-start-10;
    canvas.text(peek.name,{start,y-26,width,29},20,ink,720);
    canvas.text(peek.by,{start,y+2,width,23},15,ink.alpha(.78f),540);
    button({A::Peek,key},playButton,playing?ic::pause:ic::play_arrow,playing?L"Pause":L"Play",
           {},theme.accent,28,24,true);
    previewActions(menu,false,progress);
    if(progress<1)canvas.unmask();
}
void App::drawPreview(){
    PreviewControls foreground(*this);
    auto& p=peek;
    auto& root=p.root();
    auto found=std::ranges::find(visible,p.key,&Control::key);
    bool collection=root.action.type==A::Collection;
    bool remote=root.catalogRow();
    bool video=remote&&p.entry.kind==yt::Kind::Video;
    bool detached=p.removed||found==visible.end()||(*found)->action!=root.action||
       (collection&&(root.action.arg>=groups.size()||
        (root.origin.key&&root.origin.label!=(*found)->label)))||
       (remote&&(!dest.music||size_t(root.action.slot)>=dest.music->result->rows.size()||
        !root.entry.same(dest.music->result->rows[root.action.slot])));
    if(detached&&(p.shown()||!p.origin.key)){closePreview(true);return;}
    // A removed row still finishes its exit, even though its original
    // control and the slot under the pointer have already changed.
    auto& card=detached?p.origin:**found;
    if(!p.origin.key)p.origin=card;
    p.source=card.bounds;
    auto original=card.artwork.w>1&&card.artwork.h>1?card.artwork:p.source;
    Rect window{0,0,canvas.w(),canvas.h()};
    if(p.browsing()||p.player){
        if(p.shown()){
            if(p.pinned)visible.clear();
            else visible.erase(found);
        }
        auto old=visible.size();
        auto clip=hitClip;
        auto prior=scope;
        scope=Preview::viewScope;hitClip=window;
        if(p.shown()){
            card.zoom=1;card.hideTooltip=true;
            card.action=p.command(A::None);
            card.disabled=!previewSlide.interactive();
            card.label=L"Preview, "+(p.browsing()?p.stack.back().title:p.name);
            visible.push_back(&card);
        }
        const bool folderGrid=collection&&dest.page==Page::Library&&dest.tab==Tab::Folders&&
            p.browsing()&&!p.parent&&p.stack.size()==1&&p.stack.back().kind==PreviewKind::Folder;
        if(folderGrid)folderPreview(card,window,original);
        else{
            if(p.browsing())previewPageView(card,window,original);
            else previewPlayerView(card,window,original);
            // Finish the incoming fade, then the single outer glass clip.
            if(previewSlide.active())canvas.unmask();
            canvas.unmask();
        }
        if(previewSlide.recording){
            canvas.endPage();
            canvas.drawPreviewPane(previewSlide.face,previewSlide.face.source);
            previewSlide.recording=false;
        }
        // The outgoing bitmap is never a second interactive page. Retain
        // Escape and the anchor while the incoming controls are transparent.
        if(!p.shown()||p.open.unit()<.83f||!previewSlide.interactive())
            visible.resize(old+size_t(p.shown()));
        scope=prior;hitClip=clip;
        return;
    }
    lift::Layout target;
    if(p.coverStage)target.hero=target.art=stagePlacement(window);
    else target=lift::layout(window,p.source,original,p.count,video);
    lift::Motion motion(p.source,p.open.unit());
    float u=motion.reflow,alpha=motion.alpha,show=lift::menuReveal(u);
    float visibility=detached?flow::smooth(u):1.f;
    auto front=p.coverStage&&u>.998f?target.hero:motion.move(p.source,target.hero);
    auto shell=p.coverStage?window:lift::envelope(target,front,u);
    lift::Backdrop backdrop{target.art};
    if(!p.coverStage){
        if(target.landscape){
            auto area=target.hero;
            area.h=target.menu.b()+14-area.y;
            backdrop=lift::sideArt(area,target.art.w+18,target.art.cx()>area.cx());
        }else backdrop={{target.hero.x,target.hero.y,target.hero.w,target.art.h+64},0,.52f};
    }
    auto slot=motion.move(original,target.art);
    auto photo=p.coverStage&&u>.998f?target.art:motion.move(original,backdrop.bounds);
    float radius=std::min({canvas.bigSur?sur::previewRadius(u):std::lerp(17.f,34.f,u),shell.h*.5f,shell.w*.5f});
    auto menu=target.menu.move(front.cx()-target.hero.cx(),front.b()-target.hero.b()+11*(1-show));
    p.hero=shell;p.menu=show>.73f?menu.intersect(shell):Rect{};
    // Promote the actual source control above the page and update its hit
    // shape. UI Automation, keyboard and pointer all keep the same identity.
    // The return animation is visual only. A new tap or scroll can already
    // target the compact control at its home position during that motion.
    if(p.shown()){
        if(p.pinned)visible.clear();
        else visible.erase(found);
    }
    auto old=visible.size();
    auto previousClip=hitClip;
    auto previousScope=scope;
    scope=Preview::viewScope;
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
        canvas.previewGlass(window,0,theme,mx,my,alpha);
        // Reuse the stage's decoded pixels for the surrounding fade.
        // The full cover and its glass rim stay sharp above this layer.
        lift::Backdrop ambient{window,0,.12f};
        lift::paintBackdrop(canvas,ambient,window,0,.29f*show,1,theme.surface,[&]{
            if(!drawArt(p.id|0x8000000000000000ull,window,0))drawArt(p.id,window,0);
        });
    }else{
        canvas.previewGlass(shell,radius,theme,mx,my,alpha*visibility);
        canvas.mask(shell,radius,visibility);
        lift::wash(canvas,shell,theme.surface,seeds,p.id,u);
    }
    // The crop can contain a zoomed, pointer-offset image. Interpolate
    // both rectangles so the same pixels meet at the edge of the mask.
    auto image=motion.move(p.image.w>0?p.image:original,backdrop.bounds);
    float endRadius=p.coverStage?(canvas.bigSur?sur::artworkRadius(target.art.w):CoverFrame::radius(target.art)):0.f;
    float round=std::lerp(p.imageRadius>0?p.imageRadius:12.f,endRadius,u);
    float down=p.coverStage?2*card.press.unit()*u:0.f;
    photo=photo.inset(down);image=image.inset(down);
    if(photo.w>0&&photo.h>0&&(p.shown()||!flying||flying!=p.id)){
        // Request the final resolution once, even when the lift crosses
        // several thumbnail sizes. Keep the moving crop's aspect ratio.
        float factor=std::max(image.w,image.h)/std::max(backdrop.bounds.w,backdrop.bounds.h);
        lift::paintBackdrop(canvas,backdrop,photo,round,motion.artwork,u,theme.surface,[&]{
            ItemScope art(*this,{image.x,image.y,factor});
            previewArtwork({0,0,image.w/factor,image.h/factor},0);
        });
    }
    if(p.coverStage){
        // Sample the photo after leaving the D2D mask, just as in Lyrics.
        // Keep the glass rim, without an interactive volume slider on a hold.
        Lens edge{round+CoverFrame::pad};
        edge.material=Lens::Material::Cover;edge.opacity=alpha;
        auto rim=CoverFrame::rim(photo,edge,u);
        canvas.glass(rim,theme.player,edge);
        if(keyboard&&focus==card.key)focusLayer(photo,round,theme.accent,2,3);
        hitClip=window;
        previewDock(window,show);
        scope=previousScope;hitClip=previousClip;
        if(!p.shown()||show<=.73f)visible.resize(old+size_t(p.shown()));
        return;
    }

    Canvas::GlassItems lit(canvas,alpha*visibility);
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
        float shift=std::max(0.f,slot.b()+6-label.y)*flow::smooth(u*3);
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
            canvas.box(button,canvas.bigSur?9:23,previewFill(theme.accent).alpha(appear));
            canvas.icon(glyph,{button.x+12,button.y,26,46},24,theme.onAccent.alpha(appear),true);
            canvas.text(caption,{button.x+43,button.y,button.w-49,46},15,theme.onAccent.alpha(appear),695);
        }else if(p.id){
            Rect button{slot.r()-61,slot.b()-61+9*(1-fade),50,50};
            canvas.box(button,canvas.bigSur?9:25,previewFill(theme.accent).alpha(fade));
            canvas.icon(glyph,button,28,theme.onAccent.alpha(fade),true);
        }
    }
    if(keyboard&&focus==card.key)focusLayer(front,radius+1,theme.accent.alpha(alpha),2,4);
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
