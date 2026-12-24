#include "ui/app.h"
#include "ui/popover.h"
namespace pm {
void App::overlay(DialogLayer& layer,size_t level){
    bool exit=level>=dialogDepth;
    bool active=level+1==dialogDepth;
    auto showing=layer.kind;
    auto& dialogSource=layer.source;
    auto& sheet=layer.reveal;
    auto& listScroll=layer.scroll;
    auto priorCount=visible.size();
    if(showing==Dialog::Together){
        // Rebind the same entry after a resize or a long stay in the
        // room. Other badges are ordinary pixels under the moving clip.
        for(auto n:visible)if(n->action==layer.subject&&n->bounds.w>0&&n->bounds.h>0){
            layer.anchor=n->key;dialogSource=n->bounds;break;
        }
    }else if(layer.anchor){
        for(auto n:visible)if(n->key==layer.anchor&&n->bounds.w>0&&n->bounds.h>0){
            dialogSource=n->bounds;break;
        }
    }
    // Resolve the parent button before replacing its hit targets. Each
    // level keeps its own control identities as children open and close.
    if(!exit)blockBelow();
    scope=40+int(level);
    if(showing==Dialog::Shortcuts||showing==Dialog::Together){
        if(showing==Dialog::Together)roomPanel(layer,active);
        else shortcutPanel(layer,active);
        if(exit&&showing==Dialog::Together&&sheet.unit()>.001f){
            // Keep just the moving window controls live on the way back.
            std::erase_if(visible,[](auto n){
                return n->action.type!=A::Minimize&&n->action.type!=A::Maximize&&n->action.type!=A::Close;
            });
        }else if(exit)visible.resize(priorCount);
        return;
    }
    float w=std::min(422.f,canvas.w()-32.f);
    auto t=song(chosen);
    int rows=0;Str headline;
    float height=0;
    switch(showing){
    case Dialog::VersionName:headline=editingOp==VersionOp::Rename?L"Rename version":L"Save as";height=327;break;
    case Dialog::VersionUpdate:headline=L"Update version?";height=226;break;
    case Dialog::VersionsMenu:headline=editingMix.name;rows=6;break;
    case Dialog::Add:headline=L"Add music";rows=3;break;
    case Dialog::More:
        headline=t?t->title:L"Song options";
        if(together.temporary.contains(chosen)){
            rows=3+(chosen==current)+(layer.subject.type==A::Jump);break;
        }
        rows=t&&t->music()?7+!t->album.empty()+!t->artist.empty():8;rows+=chosen==current;break;
    case Dialog::OnlineList:headline=pendingCommand.action==yt::Action::RenamePlaylist?L"Rename YouTube playlist":L"New private YouTube playlist";height=226;break;
    case Dialog::OnlineRemove:headline=L"Remove from YouTube playlist?";height=220;break;
    case Dialog::SignOut:headline=L"Sign out of YouTube Music?";height=232;break;
    case Dialog::NewList:headline=L"New playlist";height=226;break;
    case Dialog::AddTo:headline=L"Add to playlist";rows=1+std::min(6,int(lists.size()));break;
    case Dialog::Artists:headline=L"Choose artist";rows=std::min(6,int(artistChoices.size()));break;
    case Dialog::Remove:headline=L"Remove song?";height=221;break;
    case Dialog::DeleteList:headline=L"Delete playlist?";height=218;break;
    case Dialog::ConfirmClear:headline=L"Clear history?";height=218;break;
    case Dialog::Details:headline=L"Track details";height=330;break;
    case Dialog::Timer:headline=L"Sleep timer";rows=stopAt?6:5;break;
    case Dialog::Sort:headline=L"Sort songs";rows=5;break;
    case Dialog::Edit:headline=L"Edit library details";height=406;break;
    case Dialog::About:headline=L"About";height=362;w=std::min(canvas.w()-32,514.f);break;
    case Dialog::Source:headline=L"Add from a link";height=270;break;
    default:return;
    }
    if(rows){
        height=92+rows*49.f;
        w=std::min(w,showing==Dialog::More||showing==Dialog::AddTo||showing==Dialog::Add?352.f:320.f);
    }
    // Keep the cover actions visible. When the preferred menu would run
    // into the dock, tighten its margins first and keep 40-DIP buttons.
    bool fromCover=level==0&&peek.coverStage&&rows;
    bool tight=fromCover&&height>peek.menu.y-22;
    float pitch=tight?42.f:47.f;
    if(tight)height=70+rows*pitch;
    height=std::min(height,canvas.h()-24);
    Rect full{0,0,canvas.w(),canvas.h()};
    float u=sheet.unit();
    auto anchor=dialogSource;
    if(fromCover){
        float top=std::min(anchor.y,std::max(peek.menu.y,height+22));
        anchor.h=anchor.b()-top;
        anchor.y=top;
    }
    if(rows)w=popover::menuWidth(full,anchor,w,height);
    auto target=popover::place(full,anchor,w,height,level>0);
    auto origin=dialogSource.w>0?dialogSource.center(std::min(92.f,dialogSource.w),std::min(48.f,dialogSource.h)):
        target.box.center(88,48);
    auto shell=mix(origin,target.box,1-(1-u)*(1-u));
    auto r=shell.center(w,height).move(0,(1-sheet.get())*14);
    if(active){popup=shell;menuList={};}
    auto radius=std::min({18+10*u,shell.w*.5f,shell.h*.5f});
    popover::surface(canvas,theme,target,shell,radius,u,mx,my);
    hitClip=shell;
    canvas.mask(shell,radius,std::clamp((u-.19f)*1.68f,0.f,1.f));
    // A child can sit over bright cover art or another set of labels.
    // Tint only its interior to keep the glass edge and button link clear.
    if(peek.key||level||showing==Dialog::About)canvas.box(shell.inset(1),radius-1,theme.surface.alpha(showing==Dialog::About?.83f:.72f));
    Rect body=r.inset(tight?12.f:22.f);
    float x=body.x,y=body.y,wide=body.w;
    canvas.text(headline,{x+5,y,wide-49,38},w<380?20.f:23.f,theme.ink,710);
    button(A::Cancel,{body.r()-38,y-1,39,39},ic::close,L"Dismiss",theme.low,theme.sub,21);
    y+=tight?44:54;
    std::array<Part,9> choices{};
    std::array<Str,9> captions{};
    size_t count=0;
    auto flush=[&]{
        if(!count)return;
        float extent=float(count)*pitch-2;
        connected({x,y,wide,extent},std::span(choices).first(count),true,15,u);
        y+=extent+(tight?4:8);count=0;
    };
    auto option=[&](Action a,wchar_t glyph,View label,bool on=false,bool red=false){
        captions[count]=label;
        choices[count]={a,glyph,captions[count],on,red?Tone::Danger:Tone::Glass,true};
        ++count;
    };
    auto ok=[&](Action a,View text,bool destructive=false){
        pill(A::Cancel,{body.r()-225,body.b()-44,94,44},0,L"Cancel",theme.low,theme.sub);
        pill(a,{body.r()-121,body.b()-44,121,44},0,text,destructive?theme.red:theme.accent,destructive?theme.surface:theme.onAccent);
    };
    auto songOptions=[&]{
        auto item=layer.subject;
        auto like=[&]{option({A::Like,chosen},ic::favorite,t->liked?L"Unlike":L"Like");};
        if(item.type==A::Expand){
            like();
            option(A::Timer,stopAt?ic::bedtime:ic::timer,L"Sleep timer");
        }else if(item.type==A::Jump){
            auto slot=size_t(item.slot);
            if(slot!=playback.cursor&&slot!=playback.cursor+1)
                option({A::AddNext,item.arg,item.slot},ic::queue_play_next,L"Play next");
            else if(slot!=playback.cursor&&slot+1<playback.queue.size())
                option({A::Append,item.arg,item.slot},ic::queue_music,L"Move to end");
            else like();
            option({A::RemoveQueue,item.arg,item.slot},ic::playlist_remove,L"Remove from queue");
        }else{
            option(A::AddNext,ic::queue_play_next,L"Play next");
            option(A::Append,ic::queue_music,L"Add to queue");
        }
        option(A::AddTo,ic::playlist_add,t->music()?L"Add to local playlist":L"Add to playlist");
        flush();
    };
    switch(showing){
    case Dialog::Add:
        option(A::Files,ic::file_open,L"Choose songs or a playlist");
        option(A::Directory,ic::create_new_folder,L"Add a folder");
        option(A::Service,ic::link,L"Open a YouTube Music link");break;
    case Dialog::More:if(t){
        if(chosen==current)option({A::Nav,Id(Page::Remix)},ic::graphic_eq,L"Remix");
        if(together.temporary.contains(chosen)){
            const auto& item=layer.subject;
            option({A::FindRecording,chosen},ic::search,L"Find recording in YouTube Music");
            if(item.type==A::Jump){
                auto slot=size_t(item.slot);
                if(slot!=playback.cursor&&slot!=playback.cursor+1)
                    option({A::AddNext,item.arg,item.slot},ic::queue_play_next,L"Play next");
                else if(slot!=playback.cursor&&slot+1<playback.queue.size())
                    option({A::Append,item.arg,item.slot},ic::queue_music,L"Move to end");
                else option(A::Timer,ic::timer,L"Sleep timer");
                option({A::RemoveQueue,item.arg,item.slot},ic::playlist_remove,L"Remove from queue");
            }else option({A::Nav,Id(Page::Queue)},ic::queue_music,L"Play queue");
            option(A::Details,ic::info,L"Track details");
            break;
        }
        if(t->music()){
            option({A::MusicOfficial,chosen},ic::open_in_new,L"Open in YouTube Music");
            option({A::MusicRadio,chosen},ic::radio,L"Song radio");
            option({A::MusicRelated,chosen},ic::library_music,L"Related music");
            flush();
            songOptions();
            if(!t->album.empty())option({A::OpenAlbum,chosen},ic::album,L"View album");
            if(!t->artist.empty())option({A::OpenArtist,chosen},ic::person,L"View artist");
            option(A::Details,ic::info,L"Track details and library");
            break;
        }
        songOptions();
        option({A::OpenAlbum,chosen},ic::album,L"View album");
        option({A::OpenArtist,chosen},ic::person,L"View artist");
        flush();
        option(A::Edit,ic::edit,L"Edit library details");
        option(A::Details,ic::info,L"Track details");
        flush();
        if(dest.playlist&&layer.subject.type!=A::Expand&&layer.subject.type!=A::Jump)
            option(A::RemoveFromList,ic::playlist_remove,L"Remove from playlist",false,true);
        else option(A::Remove,ic::delete_,L"Remove from library",false,true);
    }break;
    case Dialog::VersionsMenu:
        option({A::VersionAction,0,1},ic::play_arrow,L"Play");
        option({A::VersionAction,0,2},ic::refresh,L"Update");
        option({A::VersionAction,0,3},ic::edit,L"Rename");
        option({A::VersionAction,0,4},ic::add,L"Duplicate");
        option({A::VersionAction,0,5},ic::favorite,editingMix.pinned?L"Clear default":L"Set as default",editingMix.pinned);
        option({A::VersionAction,0,6},ic::delete_,L"Delete",false,true);break;
    case Dialog::VersionUpdate:
        canvas.text(L"Replace “"+editingMix.name+L"” for "+editingSong+L"?",{x,y,wide,62},15,theme.ink,550,Left,0,true);
        ok({A::VersionAction,0,8},L"Update");break;
    case Dialog::VersionName:{
        canvas.text(editingSong,{x,y,wide,28},15,theme.sub);
        auto error=versionError(input,editingMix.track,editingMix.id,versions);
        auto before=visible.size();
        editField({x,y+32,wide,52},input,A::Field,typing);
        if(visible.size()>before){visible.back()->label=L"Version name";visible.back()->status=error;}
        canvas.text(error,{x,y+85,wide,26},13,theme.red);
        if(editingOp==VersionOp::Save)
            connected({x,y+114,wide,42},{{{A::VersionAction,0,9},0,L"Use by default for this song",editingMix.pinned,Tone::Soft,true}});
        ok({A::VersionAction,0,8},L"Save");break;
    }
    case Dialog::OnlineList:
        editField({x,y,wide,52},input,A::Field,typing);
        ok(A::MusicCommit,pendingCommand.action==yt::Action::RenamePlaylist?L"Rename":L"Create");break;
    case Dialog::OnlineRemove:
        canvas.text(pendingCommand.target.title,{x+3,y,wide,56},15,theme.sub,510,Left,0,true);
        ok(A::MusicConfirm,L"Remove",true);break;
    case Dialog::SignOut:
        canvas.text(pendingCommand.target.title,{x+3,y,wide-6,25},16,theme.ink,650);
        canvas.text(!pendingCommand.webProfile.empty()?
            L"Remove this account and its website data from YadaMusic. Other accounts stay saved.":
            L"Remove this account from YadaMusic and revoke its Google access.",
            {x+3,y+26,wide-6,57},14,theme.sub,510,Left,0,true);
        ok(A::MusicConfirm,L"Sign out",true);break;
    case Dialog::NewList:
        editField({x,y,wide,52},input,A::Field,typing);
        ok(A::Commit,L"Create");break;
    case Dialog::Source:
        canvas.text(L"Paste a YouTube Music song, playlist, album or artist link.",{x,y,wide,52},15,theme.sub,500,Left,0,true);
        editField({x,y+58,wide,50},input,A::Field,typing);
        ok(A::StreamPlay,L"Open");break;
    case Dialog::Artists:case Dialog::AddTo:{
        bool artists=showing==Dialog::Artists;
        if(!artists){option(A::NewList,ic::add,L"New playlist");flush();}
        int total=int(artists?artistChoices.size():lists.size());
        if(total==0)break;
        Rect area{x,y,wide,std::min(6,total)*pitch};
        if(active)menuList=area.intersect(popup);
        listScroll.bounds(std::max(0,total-6)*pitch,area.h,reduce);
        int start=std::max(0,int(listScroll.get()/pitch)-1);
        canvas.clip(area);hitClip=area.intersect(shell);translate(0,-listScroll.get());
        y+=start*pitch;
        if(artists){
            for(int i=start;i<std::min(total,start+9);i++)
                option({A::ChooseArtist,chosen,i},ic::artist,artistChoices[i].name);
        }else{
            auto it=std::next(lists.begin(),std::min(start,total));
            for(int i=start;i<std::min(total,start+9);i++,it++)option({A::SaveList,Id(i)},ic::queue_music,it->first);
        }
        flush();translate();canvas.unclip();hitClip=shell;
        if(auto guide=scrollThumb(listScroll,area.h,area.h,28.f,16.f);guide.max>0)
            canvas.box({body.r()+5,area.y+guide.offset,4,guide.size},2,theme.muted);
    }break;
    case Dialog::Sort:{
        View names[]={L"Title",L"Artist",L"Album",L"Duration",L"Most played"};
        wchar_t icons[]={ic::sort_by_alpha,ic::artist,ic::album,ic::schedule,ic::bar_chart};
        for(int i=0;i<5;i++)option({A::Order,Id(i)},sort==i?(descending?ic::arrow_downward:ic::arrow_upward):icons[i],names[i],sort==i);
    }break;
    case Dialog::Remove:case Dialog::DeleteList:case Dialog::ConfirmClear:{
        bool list=showing==Dialog::DeleteList,history=showing==Dialog::ConfirmClear;
        canvas.text(list?L"This deletes the playlist. Your songs will stay in the library.":history?
            L"This resets your play counts, history and listening statistics.":L"The audio file will stay on your PC. This also removes the song from playlists.",
            {x+4,y,wide-8,63},15,theme.sub,510,Left,0,true);
        ok(list?A::DeleteList:history?A::ClearHistory:A::ConfirmRemove,list?L"Delete":history?L"Clear":L"Remove",true);
    }break;
    case Dialog::Timer:
        for(int m:{10,15,30,45,60})option({A::Timer,Id(m)},ic::timer,std::format(L"{} minutes",m));
        flush();
        if(stopAt)option(A::ResetTimer,ic::timer_off,L"Cancel timer · "+timeText(stopAt-now()),false,true);break;
    case Dialog::Edit:{
        View names[]={L"Title",L"Artist",L"Album"};View fields[]={title,artist,album};
        for(int i=0;i<3;i++){
            canvas.text(names[i],{x+3,y,wide,24},14,theme.sub,620);
            editField({x,y+27,wide,47},fields[i],{A::Field,Id(i)},typing&&editIndex==i);
            y+=84;
        }ok(A::SaveEdit,L"Save");
    }break;
    case Dialog::Details:if(t){
        cover(t->id,{x,y,72,72},15);
        canvas.text(t->title,{x+88,y,wide-88,31},18,theme.ink,680);
        canvas.text(t->artist,{x+88,y+32,wide-88,28},15,theme.sub);
        y+=87;
        Str formatLabel=t->format+L"   ·   "+timeText(t->duration);
        if(t->hz)formatLabel+=std::format(L"   ·   {} Hz",t->hz);
        if(t->bits)formatLabel+=std::format(L"   ·   {} bit",t->bits);
        canvas.text(formatLabel,{x,y,wide,25},15,theme.ink,630);
        if(together.temporary.contains(t->id)){
            auto slot=layer.subject.type==A::Jump?size_t(layer.subject.slot):playback.cursor;
            if(slot>=playback.queue.size()||playback.queue[slot]!=t->id)
                slot=std::ranges::find(playback.queue,t->id)-playback.queue.begin();
            canvas.text(roomCredit(slot,L"Shared by the host"),{x,y+27,wide,50},13,theme.sub,450,Left,0,true);
            pill({A::FindRecording,t->id},{x,body.b()-43,wide,43},ic::search,L"Find recording in YouTube Music",theme.tint,theme.onTint);
            break;
        }
        canvas.text(t->music()?t->album:t->online()?L"Protected HTTPS link · "+t->artist:t->path,{x,y+27,wide,50},13,theme.sub,450,Left,0,true);
        if(t->music()){
            if(account.canEdit()){
                bool liked=dest.music&&!dest.music->local&&dest.music->query.page==yt::Page::Likes&&
                    std::ranges::any_of(dest.music->result.rows,[&](const auto& row){
                        return row.track()&&row.id==View(t->path).substr(4);
                    });
                pill({A::MusicRate,chosen,int(liked)},{x,body.b()-43,wide*.5f-5,43},ic::favorite,liked?L"Unlike online":L"Like online",theme.tint,theme.onTint);
                pill({A::MusicAdd,chosen},{x+wide*.5f+5,body.b()-43,wide*.5f-5,43},ic::playlist_add,L"Online playlist",theme.tint,theme.onTint);
            }else{
                pill({A::Like,chosen},{x,body.b()-43,wide*.5f-5,43},ic::favorite,t->liked?L"Unlike locally":L"Like locally",theme.tint,theme.onTint);
                pill(dest.playlist?A::RemoveFromList:A::Remove,{x+wide*.5f+5,body.b()-43,wide*.5f-5,43},ic::delete_,L"Remove locally",theme.low,theme.red);
            }
        }
        if(!t->online())pill(A::Reveal,{x,body.b()-43,209,43},ic::folder_open,L"Show in File Explorer",theme.tint,theme.onTint);
    }break;
    case Dialog::About:{
        Rect hero{x,y,wide,148};
        constexpr auto product=YADA_LYRIC_EFFECTS?L"YadaMusic Full":L"YadaMusic Lite";
        constexpr auto caption=YADA_LYRIC_EFFECTS?L"WINDOWS   /   FULL":L"WINDOWS   /   LITE";
        auto paper=Color::rgb(0xfff6fc);
        canvas.mask(hero,23);
        float d=std::min(178.f,wide*.42f);
        Rect disc{hero.r()-d*1.02f,hero.cy()-.48f*d,d,d};
        recordArea=active?hero.intersect(hitClip):Rect{};
        auto signal=playing?audio->rms.load(std::memory_order_relaxed):0.f;
        moving|=recordMotion.update(hero,mx,my,active&&!touching&&recordArea.has(mx,my),signal,dt,reduce);
        float phase=reduce?0.f:float(std::fmod(position*2,2*std::numbers::pi));
        yada::record(canvas,hero,disc,recordMotion,reduce?1.f:u,phase);
        canvas.text(caption,{x+18,y+23,wide-36,21},11,Color::rgb(0xffbc95),700,Left,0,false,1.5f);
        canvas.text(L"YadaMusic",{x+16,y+43,wide*.56f,53},39,paper,800,Left,0,false,-1.2f);
        canvas.text(L"Version " YADA_APP_VERSION L"  ·  GPLv3",{x+18,y+98,wide-36,26},14,paper,600);
        canvas.unmask();
        node({A::Text,1},hero,product).status=L"Version " YADA_APP_VERSION L"  ·  GPLv3";
        float half=(wide-8)*.5f;
        pill(A::Project,{x,body.b()-98,half,44},ic::public_,L"Project on GitHub",theme.low,theme.ink);
        pill(A::Notices,{x+half+8,body.b()-98,half,44},ic::library_books,L"Open-source licences",theme.low,theme.ink);
        pill(A::Shortcuts,{x,body.b()-44,wide,44},ic::keyboard,L"Keyboard shortcuts",theme.tint,theme.onTint);
    }break;
    default:break;
    }
    flush();canvas.unmask();
    hitClip=full;
    if(exit)visible.resize(priorCount);
    else if(u<.36f)visible.clear();
}
}
