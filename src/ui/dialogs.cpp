#include "ui/app.h"
#include "ui/lift.h"
#include "ui/popover.h"
namespace pm {
void App::lyricSourcePicker(DialogLayer& layer,Rect body){
    auto target=layer.subject.arg;
    auto track=target?song(target):nullptr;
    const bool follow=target&&!lyricOverrides.contains(target);
    auto selected=lyricChoice(target);
    float x=body.x,y=body.y,w=body.w;
    if(current){
        connected({x,y,w,39},{
            {{A::LyricScope,0},ic::settings,L"Default",!target,Tone::Soft,true},
            {{A::LyricScope,1},ic::lyrics,L"This song",target!=0,Tone::Soft,true}
        });
        y+=44;
    }
    Str status;
    if(target){
        if(target!=current)status=L"Song changed. Select This song to update.";
        else{
            if(textWaiting||lookup)status=L"Finding lyrics…";
            else if(!lyrics.lines.empty()){
                status=lyrics.source;
                status+=lyrics.wordTimed()?L"  ·  Word sync":lyrics.timed?L"  ·  Line sync":L"  ·  Plain text";
            }else status=lyricStatus;
            if(track)status+=(status.empty()?L"":L"  ·  ")+track->title;
        }
    }else status=selected==LyricSource::Auto?L"Local lyrics first. Online sync for YouTube Music.":
        L"Use "+Str(lyricSourceName(selected))+L" for all compatible songs.";
    Rect info{x+5,y,w-10,28};
    canvas.text(status,info,13.5f,theme.sub,570);
    node({A::Text,41},info,status);
    y+=33;
    constexpr View descriptions[]={
        L"Prefer timed lyrics",L"Import or beside the song",L"Inside the audio file",
        L"Match song and duration",L"Community lyrics",L"Word timing when available",
        L"Artist and title",L"Your own server",L"Original lyrics",
        L"YouTube Music songs",L"YouTube Music songs",L"YouTube Music songs"
    };
    static_assert(std::size(descriptions)==std::size(lyricSources));
    const bool compact=body.b()-y<328;
    const float footer=compact?48.f:73.f;
    const float pitch=(body.b()-y-footer)/6;
    const bool details=pitch>=44&&w>=350;
    const float width=(w-6)*.5f;
    for(size_t i=0;i<std::size(lyricSources);++i){
        auto src=LyricSource(i);
        auto label=lyricSourceName(src);
        Rect tile{x+float(i%2)*(width+6),y+float(i/2)*pitch,width,pitch-4};
        auto& n=node({A::PickLyrics,Id(i)},tile,label,src==selected);
        bool supported=lyricSourceAvailable(src,track,true);
        n.disabled=(target&&target!=current)||!lyricSourceAvailable(src,track,syncSources);
        View detail=descriptions[i];
        if(!supported)detail=src==LyricSource::Embedded?L"Local audio only":L"YouTube Music only";
        else if(n.disabled&&!syncSources)detail=L"Sync lyrics is off";
        else if(src==LyricSource::Custom&&!lyricApi.empty())
            detail=lyricApi.contains(L"{title}")?L"Use saved server":L"YouTube Music only";
        n.status=detail;
        float q=n.select.unit();
        auto ink=mix(theme.ink,theme.onTint,q);
        auto sub=mix(theme.sub,theme.onTint.alpha(.82f),q);
        const float radius=canvas.bigSur?8.f:13.f;
        auto base=appleLyrics()?theme.ink.alpha(n.disabled?.035f:.09f):theme.low;
        canvas.box(tile,radius,mix(base,theme.tint,q));
        if(!n.disabled)state(n,tile,radius,ink);
        else{ink=ink.alpha(.56f);sub=sub.alpha(.65f);}
        if(src==selected)canvas.icon(ic::check,{tile.r()-30,tile.y,26,tile.h},18,ink);
        canvas.text(label,{tile.x+11,tile.cy()-(details?20.f:11.5f),width-(src==selected?40:18),23},14.5f,ink,660);
        if(details)canvas.text(detail,{tile.x+11,tile.cy()+1,width-19,18},12.f,sub,510);
    }
    y=body.b()-39;
    if(!compact){
        Rect note{x+5,y-28,w-10,22};
        if(target==current&&current&&!lyrics.unisonVideo.empty())lyricCredit(note,Left);
        else canvas.text(!syncSources?L"Enable Sync lyrics in Library settings for more services.":
            target?L"Choose a source to save it for this song.":L"Online services receive song details when selected.",
            note,13,theme.sub,520);
    }
    if(target){
        const bool labels=w>=353;
        connected({x,y,w,39},{
            {A::FindLyrics,ic::search,L"Find lyrics",false,Tone::Glass,labels,1,false,false,L"Find"},
            {A::ImportLyrics,ic::upload_file,L"Import lyrics",false,Tone::Glass,labels,1.1f,false,false,L"Import"},
            {{A::PickLyrics,Id(LyricSource::Count)},ic::settings,L"Use default",follow,Tone::Glass,labels,1.22f,false,false,L"Default"},
            {A::LyricApi,ic::public_,L"Edit API",false,Tone::Glass,labels,.91f,false,false,L"API"}
        });
    }else pill(A::LyricApi,{x,y,w,39},ic::public_,L"Edit API",theme.high,theme.ink);
}
void App::overlay(DialogLayer& layer,size_t level){
    PreviewControls foreground(*this,layer.fromPreview);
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
    if(showing==Dialog::FontPicker||showing==Dialog::MixChoice){
        if(showing==Dialog::MixChoice)smartMenu(layer,active);
        else fontMenu(layer,active);
        if(exit)visible.resize(priorCount);
        else if(sheet.unit()<.36f)visible.clear();
        return;
    }
    if(showing==Dialog::Endpoint&&guide.active){
        devicePanel(layer,dialogSource);
        if(exit)visible.resize(priorCount);
        else if(sheet.unit()<.36f)visible.clear();
        return;
    }
    if(showing==Dialog::Shortcuts||showing==Dialog::Together){
        if(showing==Dialog::Together)roomPanel(layer,active);
        else shortcutPanel(layer,active);
        if(exit&&layer.roomVisible()){
            // Keep just the moving window controls live on the way back.
            std::erase_if(visible,[](auto n){
                return n->action.type!=A::Minimize&&n->action.type!=A::Maximize&&n->action.type!=A::Close;
            });
        }else if(exit)visible.resize(priorCount);
        return;
    }
    const bool apple=appleLyrics();
    const bool lyricGlass=apple&&(showing==Dialog::LyricSources||showing==Dialog::LyricSettings);
    const bool setupAlert=showing==Dialog::RemoveFolder&&guide.active&&!guide.folderOnly;
    float w=std::min(setupAlert?332.f:422.f,canvas.w()-32.f);
    auto t=song(chosen);
    bool playlistSource=layer.fromPreview?layer.sourceIndex>=0:
        dest.playlist&&layer.subject.type!=A::Expand&&layer.subject.type!=A::Jump;
    const bool playerMenu=showing==Dialog::More&&expanded&&!coverLyrics&&chosen==current&&current;
    const bool remotePlayer=playerMenu&&together.temporary.contains(chosen);
#if YADA_FULL
    const bool showVideo=playerMenu&&t&&t->music()&&videoStatus.trackId==current&&videoStatus.available&&!videoStatus.failed;
#endif
    int rows=0;Str headline;
    float height=0;
    switch(showing){
    case Dialog::DeckLibrary:headline=L"DJ library";height=514;w=std::min(620.f,canvas.w()-32.f);break;
#if YADA_FULL
    case Dialog::VocalSettings:
        headline=vocal.forRoom?L"Karaoke vocals":L"Auto Remix vocals";
        height=410;w=std::min(456.f,canvas.w()-24);break;
#endif
    case Dialog::VoiceLevels:headline=L"Voice levels";height=510;break;
    case Dialog::AudioDevices:case Dialog::Endpoint:
        headline=deviceTitle(layer);height=showing==Dialog::AudioDevices?(fullEdition?510.f:306.f):448.f;
        w=std::min(476.f,canvas.w()-32.f);break;
    case Dialog::VersionName:headline=editingOp==VersionOp::Rename?L"Rename version":L"Save as";height=327;break;
    case Dialog::VersionUpdate:headline=L"Update version?";height=226;break;
    case Dialog::VersionsMenu:headline=editingMix.name;rows=9;break;
    case Dialog::Add:headline=L"Add music";rows=4;break;
    case Dialog::RemoveFolder:headline=L"Remove folder?";height=setupAlert?286.f:300.f;break;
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
    case Dialog::AddTo:headline=L"Add to playlist";rows=1+std::min(DialogLayer::listRows,int(lists.size()));break;
    case Dialog::Artists:headline=L"Choose artist";rows=std::min(DialogLayer::listRows,int(artistChoices.size()));break;
    case Dialog::Remove:headline=L"Remove song?";height=221;break;
    case Dialog::DeleteList:headline=L"Delete playlist?";height=218;break;
    case Dialog::ConfirmClear:headline=L"Clear history?";height=218;break;
    case Dialog::UpdateReady:headline=L"Update ready";height=226;break;
    case Dialog::ResetProfile:
        headline=L"Delete all app data?";height=354;w=std::min(480.f,canvas.w()-32);break;
    case Dialog::Details:headline=L"Track details";height=330;break;
    case Dialog::Timer:headline=L"Sleep timer";rows=stopAt?6:5;break;
    case Dialog::Sort:headline=L"Sort songs";rows=5;break;
    case Dialog::LyricSettings:
        headline=L"Lyrics settings";
        w=std::min(374.f,canvas.w()-32);
        height=142.f+(current&&lyrics.timed?58.f:0.f);
        break;
    case Dialog::LyricSources:headline=L"Lyrics sources";height=526;w=std::min(498.f,canvas.w()-32);break;
    case Dialog::LyricApi:headline=L"Custom lyrics API";height=350;w=std::min(484.f,canvas.w()-32);break;
    case Dialog::Edit:headline=L"Edit library details";height=406;break;
    case Dialog::Source:headline=L"Add from a link";height=270;break;
    default:return;
    }
    if(playerMenu){
        rows+=1+int(remotePlayer);
#if YADA_FULL
        rows+=int(showVideo);
#endif
    }
    if(rows){
        height=92+rows*(showing==Dialog::Artists?60.f:49.f);
        w=std::min(w,showing==Dialog::More||showing==Dialog::AddTo||showing==Dialog::Add||
                     showing==Dialog::Artists?352.f:320.f);
    }
    // Keep the cover actions visible. When the preferred menu would run
    // into the dock, tighten its margins first and keep 40-DIP buttons.
    bool fromCover=level==0&&peek.coverStage&&rows;
    bool tight=(fromCover&&height>peek.menu.y-22)||
        ((layer.fromPreview||showing==Dialog::More)&&rows&&height>canvas.h()-24);
    float pitch=tight?42.f:showing==Dialog::Artists?60.f:47.f;
    if(tight)height=70+rows*pitch;
    // Keep the top edge fixed as the two sections exchange space.
    constexpr float sectionHeight=46,lyricInset=14;
    const float displayHeight=current&&lyrics.timed?166.f:110.f;
    const float sourceHeight=std::clamp(canvas.h()-198.f,260.f,444.f);
    if(lyricGlass){
        tick(layer.lyricDisplay,{430,1});
        tick(layer.lyricSourcesOpen,{430,1});
        w=std::min(480.f,canvas.w()-24);
        height=2*(sectionHeight+lyricInset)+displayHeight*layer.lyricDisplay.unit()+
               sourceHeight*layer.lyricSourcesOpen.unit();
    }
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
    const bool confirmation=showing==Dialog::VocalSettings||showing==Dialog::ResetProfile||
        showing==Dialog::RemoveFolder||showing==Dialog::UpdateReady;
    auto target=popover::place(full,confirmation?Rect{}:anchor,w,height,level>0);
    if(lyricGlass)target.box={full.r()-w-12,std::min(66.f,full.b()-height-12),w,height};
    auto origin=dialogSource.w>0?dialogSource.center(std::min(92.f,dialogSource.w),std::min(48.f,dialogSource.h)):
        target.box.center(88,48);
    // The playlist picker grows out of the actual button and folds back
    // to it. Let the rows follow the moving glass in both directions.
    bool playlistPicker=layer.fromPreview&&showing==Dialog::AddTo;
    const bool connectedPanel=playlistPicker||lyricGlass;
    if(connectedPanel&&dialogSource.w>0)origin=dialogSource;
    if(setupAlert)origin=target.box.inset(12);
    auto shell=mix(origin,target.box,connectedPanel?u:1-(1-u)*(1-u));
    auto r=connectedPanel?target.box:shell.center(w,height).move(0,(1-sheet.get())*14.f);
    if(active){popup=shell;menuList={};}
    auto radius=std::min({canvas.bigSur?13.f:18+10*u,shell.w*.5f,shell.h*.5f});
    if(confirmation)canvas.box(full,0,Color::rgb(0x000000).alpha(.32f*u));
    if(setupAlert){
        radius=17;
        canvas.box(shell,radius,Color::rgb(dark?0x303033:0xf7f7f9).alpha(u));
    }else{
        if(lyricGlass){
            // Diffuse the high contrast lyric strokes behind the controls,
            // retaining the album colour, refracted edges and moving highlight.
            Lens lens{radius,reduce?0.f:.48f,0,0,mx,my};
            lens.material=Lens::Material::FrostedPanel;
            lens.opacity=u;
            canvas.glass(shell,theme.surface,lens);
        }else{
            popover::surface(canvas,theme,target,shell,radius,u,mx,my,layer.fromPreview);
            if(canvas.bigSur)canvas.box(shell,radius,theme.surface.alpha(.77f*u));
        }
    }
    hitClip=shell;
    canvas.mask(shell,radius,std::clamp((u-.19f)*1.68f,0.f,1.f));
    ItemScope content(*this,connectedPanel?lift::pickerPose(shell,r):pose);
    Rect body=r.inset(lyricGlass?lyricInset:tight?12.f:22.f);
    if(confirmation&&!setupAlert)canvas.box(shell.inset(1),radius-1,theme.surface);
    else if(!lyricGlass&&!layer.fromPreview&&(showing==Dialog::VersionsMenu||showing==Dialog::VersionName||showing==Dialog::VersionUpdate||
       showing==Dialog::AudioDevices||showing==Dialog::Endpoint||showing==Dialog::VoiceLevels||showing==Dialog::DeckLibrary||
       showing==Dialog::LyricSources||showing==Dialog::LyricApi))
        canvas.box(shell.inset(1),radius-1,theme.surface.alpha(
            showing==Dialog::LyricApi||showing==Dialog::LyricSources?1.f:.965f));
    else if(!lyricGlass&&level&&!layer.fromPreview)canvas.box(shell.inset(1),radius-1,theme.surface.alpha(.72f));
    Canvas::GlassItems lit(canvas,u);
    float x=body.x,y=body.y,wide=body.w;
    if(!setupAlert&&!lyricGlass){
        canvas.text(headline,{x+5,y,wide-49,38},w<380?20.f:23.f,theme.ink,710);
        button(A::Cancel,{body.r()-38,y-1,39,39},ic::close,L"Dismiss",theme.low,theme.sub,21);
        y+=tight?44:54;
    }
    std::array<Part,9> choices{};
    std::array<Str,9> captions{};
    size_t count=0;
    auto flush=[&]{
        if(!count)return;
        float extent=float(count)*pitch-2;
        connected({x,y,wide,extent},std::span(choices).first(count),true,15,playlistPicker?1.f:u);
        y+=extent+(tight?4:8);count=0;
    };
    auto option=[&](Action a,wchar_t glyph,View label,bool on=false,bool red=false){
        captions[count]=label;
        choices[count]={a,glyph,captions[count],on,red?Tone::Danger:Tone::Glass,true};
        ++count;
    };
    auto ok=[&](Action a,View text,bool destructive=false){
        if(layer.fromPreview){
            connected({body.r()-225,body.b()-44,225,44},{
                {A::Cancel,0,L"Cancel",false,Tone::Glass,true,.78f},
                {a,0,text,false,destructive?Tone::Negative:Tone::Filled,true}});
            return;
        }
        pill(A::Cancel,{body.r()-225,body.b()-44,94,44},0,L"Cancel",theme.low,theme.sub);
        pill(a,{body.r()-121,body.b()-44,121,44},0,text,destructive?theme.red:theme.accent,destructive?theme.surface:theme.onAccent);
    };
    auto songOptions=[&]{
        auto item=layer.subject;
        auto like=[&]{option({A::Like,chosen},ic::favorite,t->liked?L"Unlike":L"Like");};
        if(item.type==A::Expand||playerMenu){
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
#if YADA_FULL
    case Dialog::DeckLibrary:deckLibrary(layer,{x,y,wide,body.b()-y},active);break;
#endif
#if YADA_FULL
    case Dialog::VocalSettings:{
        using Mode=vocals::Mode;
        bool lead=vocal.pick==Mode::Lead;
        bool enabled=(vocal.forRoom?vocal.room:vocal.mix)!=Mode::Off;
        float bottom=body.b()-44;
        float gap=std::clamp((bottom-y-16)/258.f,.64f,1.f);
        Rect intro{x+4,y,wide-8,48*gap};
        View effect=vocal.forRoom?L"Everyone hears the backing track. Your microphone and the original file stay unchanged.":
            L"Keep A’s voice over B’s beat. Bring B’s voice back as the next song takes over.";
        node({A::Text,706},intro,effect);
        canvas.text(effect,intro,14*gap,theme.ink,550,Left,0,true);
        y+=54*gap;
        connected({x,y,wide,45*gap},{
            {{A::Vocal,1},0,L"All vocals",!lead,Tone::Soft,true},
            {{A::Vocal,2},0,L"Lead only",lead,Tone::Soft,true}});
        y+=50*gap;
        View note=lead?L"Keep harmonies and backing singers where possible.":L"Reduce both lead and backing vocals.";
        canvas.text(note,{x+5,y,wide-10,39*gap},13*gap,theme.sub,510,Left,0,true);
        y+=41*gap;
        Rect warning{x,y,wide,bottom-y-10};
        canvas.box(warning,canvas.bigSur?9:15,mix(theme.surface,theme.red,.075f));
        Str message=std::format(L"AI runs on this PC. First use downloads up to {} MB. It uses extra GPU or CPU and RAM. Some vocals may remain. Original audio plays while AI catches up.",lead?69:83);
        node({A::Text,707},warning,message);
        canvas.text(message,warning.inset(11*gap),14*gap,theme.ink,520,Left,0,true);
        float buttonWidth=(wide-(enabled?12:6))/(enabled?3:2);
        if(enabled)pill({A::Vocal,4},{x,bottom,buttonWidth,44},0,L"Turn off",theme.low,theme.red);
        pill(A::Cancel,{body.r()-2*buttonWidth-6,bottom,buttonWidth,44},0,L"Cancel",theme.low,theme.sub);
        pill({A::Vocal,3},{body.r()-buttonWidth,bottom,buttonWidth,44},0,enabled?L"Apply":L"Enable",theme.accent,theme.onAccent);
        break;
    }
    case Dialog::VoiceLevels:voiceLevelsPanel(layer,{x,y,wide,body.b()-y});break;
#endif
    case Dialog::AudioDevices:case Dialog::Endpoint:
        devicePanel(layer,{x,y,wide,body.b()-y});break;
    case Dialog::Add:
        option(A::Files,ic::file_open,L"Choose songs or a playlist");
        option(A::Directory,ic::create_new_folder,L"Add a folder");
        option(A::ManageFolders,ic::folder_open,L"Manage music folders");
        option(A::Service,ic::link,L"Open a YouTube Music link");break;
    case Dialog::More:if(t){
        if(playerMenu){
            connected({x,y,wide,pitch-2},{
                {A::Shuffle,ic::shuffle,L"Shuffle",playback.shuffled,Tone::Glass},
                {A::Repeat,playback.repeat==2?ic::repeat_one:ic::repeat,L"Repeat",playback.repeat!=0,Tone::Glass},
                {A::Lyrics,ic::lyrics,L"Lyrics",false,Tone::Glass},
                {A::Fullscreen,immersive?ic::close_fullscreen:ic::open_in_full,
                 immersive?L"Exit full screen":L"Full screen",immersive,Tone::Glass}
            });
            y+=pitch+4;
            if(remotePlayer)option(A::Timer,stopAt?ic::bedtime:ic::timer,L"Sleep timer");
#if YADA_FULL
            if(showVideo)option({A::VideoMode,0,1},ic::play_arrow,L"Music video",videoEnabled&&videoRequested==current);
#endif
            flush();
        }
        if(chosen==current){
#if YADA_FULL
            if(canPulse()){
            connected({x,y,wide,pitch-2},{
                {{A::Nav,Id(Page::Remix)},ic::graphic_eq,L"Remix",false,Tone::Glass,true},
                {A::Pulse,ic::bolt,L"Pulse",false,Tone::Glass,true}
            });
            y+=pitch+4;
            }else option({A::Nav,Id(Page::Remix)},ic::graphic_eq,soundTitle);
#else
            option({A::Nav,Id(Page::Remix)},ic::graphic_eq,soundTitle);
#endif
        }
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
            option({A::MusicCopyLink,chosen},ic::content_copy,L"Copy link");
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
        if(playlistSource)
            option(A::RemoveFromList,ic::playlist_remove,L"Remove from playlist",false,true);
        else option(A::Remove,ic::delete_,L"Remove from library",false,true);
    }break;
    case Dialog::VersionsMenu:
        option({A::VersionAction,0,1},ic::play_arrow,L"Apply full mix");
        option({A::VersionAction,0,12},ic::equalizer,L"Use EQ and bass");
        option({A::VersionAction,0,13},ic::auto_awesome,L"Use effects and speed");
        option({A::VersionAction,0,14},ic::library_music,L"Use for all songs");
        flush();
        option({A::VersionAction,0,2},ic::refresh,L"Update");
        option({A::VersionAction,0,3},ic::edit,L"Rename");
        option({A::VersionAction,0,4},ic::add,L"Duplicate");
        option({A::VersionAction,0,5},ic::favorite,editingMix.pinned?L"Clear song default":L"Default for this song",editingMix.pinned);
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
        int shown=std::min(DialogLayer::listRows,total);
        Rect area{x,y,wide,shown*pitch-(artists?groups::gap:0.f)};
        if(active)menuList=screen(area).intersect(popup);
        listScroll.bounds((total-shown)*pitch,area.h,reduce);
        if(artists&&active&&layer.pendingArtist>=0){
            if(!keyboard||layer.pendingArtist>=total)layer.pendingArtist=-1;
            else{
                float top=layer.pendingArtist*pitch;
                listScroll.jump(std::clamp(listScroll.get(),top-(shown-1)*pitch,top));
            }
        }
        int start=std::max(0,int(listScroll.get()/pitch)-1);
        int end=std::min(total,start+shown+3);
        // The viewport is one continuous group, even halfway through a
        // scroll. The last gap belongs outside its rounded bottom edge.
        bool curvedClip=artists&&total>shown;
        if(curvedClip)canvas.mask(area,canvas.bigSur?10:21);else canvas.clip(area);
        hitClip=screen(area).intersect(shell);
        auto base=pose;
        place(base.then({0,-listScroll.get()}));
        y+=start*pitch;
        if(artists){
            // The player, the song menu and a nested preview all present
            // the same credits. Keep the surrounding menu's own material.
            PreviewControls credits(*this);
            for(int i=start;i<end;++i){
                auto& credit=artistChoices[i];
                Rect row{x,y,wide,pitch-groups::gap};
                auto& n=node({A::ChooseArtist,chosen,i},row,credit.name);
                if(active&&layer.pendingArtist==i&&u>=.36f&&n.bounds.h>0){
                    focus=n.key;layer.pendingArtist=-1;
                }
                auto photo=creditPhoto(credit,t,layer.creditPhotos,active&&n.bounds.h>0);
                auto ends=groups::clipEnds(groups::ends(i,total,21,6),n.unclipped.y,n.unclipped.b(),
                                           hitClip.y,hitClip.b(),21);
                groups::Corners corners{{ends.leading,ends.leading},{ends.trailing,ends.trailing}};
                artistTile(n,row,credit.name,{},photo,false,corners);
                y+=pitch;
            }
        }else{
            auto it=std::next(lists.begin(),std::min(start,total));
            for(int i=start;i<end;i++,it++)option({A::SaveList,Id(i)},ic::queue_music,it->first);
        }
        flush();place(base);
        if(curvedClip)canvas.unmask();else canvas.unclip();
        hitClip=shell;
        if(auto thumb=scrollThumb(listScroll,area.h,area.h,28.f,16.f);thumb.max>0)
            canvas.box({body.r()+5,area.y+thumb.offset,4,thumb.size},2,theme.muted);
    }break;
    case Dialog::LyricApi:{
        bool use=layer.subject.slot!=0;
        auto value=trim(input);
        bool valid=value.empty()?!use:!lyricApiUrl(value,Track{}).empty();
        canvas.text(L"HTTPS address with {title} or {videoId}",{x+3,y,wide-6,24},15,theme.ink,630);
        canvas.text(L"Optional fields   {artist}   {album}   {duration}",{x+3,y+24,wide-6,22},13.5f,theme.sub,520);
        editField({x,y+56,wide,48},input,A::Field,active&&typing);
        auto hint=value.empty()?Str(L"Example   https://example.org/lyrics/{artist}/{title}"):
            valid?L"Server   "+Http::host(value):Str(L"Check the address and field names.");
        canvas.text(hint,{x+3,y+108,wide-6,26},13,valid||value.empty()?theme.sub:theme.red,560);
        canvas.text(L"Only the fields in the address are sent. Use a trusted server. The address is saved on this device without encryption.",
            {x+3,y+138,wide-6,58},13.5f,theme.sub,510,Left,0,true);
        connected({body.r()-280,body.b()-42,280,42},{
            {A::Cancel,0,L"Cancel",false,Tone::Soft,true,.8f},
            {A::SaveLyricApi,0,use?L"Save and use":value.empty()?L"Clear API":L"Save",false,Tone::Filled,true,1, !valid}
        });
        break;
    }
    case Dialog::LyricSources:
    case Dialog::LyricSettings:{
        if(!lyricGlass&&showing==Dialog::LyricSources){
            lyricSourcePicker(layer,{x,y,wide,body.b()-y});break;
        }
        auto stepper=[&](A action,View label,Str value,View decrease,View increase,bool low,bool high){
            Rect row{x,y,wide,44};
            Rect resetRect{x,y,wide-101,44};
            auto& reset=node({action,2},resetRect,action==A::Offset?L"Reset lyric sync":L"Reset text size");
            reset.status=value;
            state(reset,resetRect,11,theme.accent);
            canvas.text(label,{x+6,y,wide-189,44},14.5f,theme.ink,610);
            canvas.text(value,{row.r()-190,y,80,44},14,theme.sub,570,Right);
            connected({row.r()-92,y+3,92,38},{
                {{action,0},ic::remove,decrease,false,Tone::Glass,false,1,low},
                {{action,1},ic::add,increase,false,Tone::Glass,false,1,high}
            });
            y+=58;
        };
        auto display=[&]{
            lyricThemePicker({x,y,wide,44});y+=56;
            if(lyricGlass){
                stepper(A::AppleLyricSize,L"Text size",std::format(L"{}%",appleLyricSize),
                    L"Smaller lyrics",L"Larger lyrics",appleLyricSize<=80,appleLyricSize>=140);
            }
            if(auto songNow=this->active();lyrics.timed&&songNow){
                stepper(A::Offset,L"Sync",std::format(L"{:+} ms",songNow->offset),
                    L"Subtract 50 ms",L"Add 50 ms",songNow->offset<=-60000,songNow->offset>=60000);
            }
        };
        if(!lyricGlass){display();break;}
        auto section=[&](Id number,Spring& spring,View title,wchar_t icon,float extent,auto draw){
            float open=spring.unit();
            Rect header{x,y,wide,sectionHeight};
            auto& n=node({A::LyricSection,number},header,title,spring.goal>0);
            state(n,header,12,theme.ink);
            animatedIcon(n,icon,{x+5,y,28,sectionHeight},21,theme.accent);
            canvas.text(title,{x+41,y,wide-88,sectionHeight},16,theme.ink,670);
            canvas.rotatingIcon(ic::keyboard_arrow_up,{header.r()-38,y,34,sectionHeight},19,
                                theme.sub,180*(1-open));
            if(keyboard&&focus==n.key)focusLayer(header,12,theme.accent,2);
            y=header.b();
            if(open<=.001f)return;
            Rect window{x,y,wide,extent*open};
            const auto saved=hitClip;
            hitClip=screen(window).intersect(hitClip);
            const auto start=visible.size();
            // A zero-radius opacity layer does not clip DirectWrite glyphs.
            canvas.clip(window);
            if(open<.999f)canvas.mask(window,0,flow::smooth(open));
            draw();
            if(open<.999f)canvas.unmask();
            canvas.unclip();
            // Hidden rows must not receive keyboard, pointer or UIA actions.
            if(open<.96f||spring.goal==0)visible.resize(start);
            hitClip=saved;
            y=window.b();
        };
        section(0,layer.lyricDisplay,L"Display & sync",ic::tune,displayHeight,display);
        canvas.line(x+7,y,x+wide-7,y,1,theme.ink.alpha(.12f));
        section(1,layer.lyricSourcesOpen,L"Lyrics sources",ic::manage_search,sourceHeight,[&]{
            lyricSourcePicker(layer,{x,y,wide,sourceHeight});
        });
    }break;
    case Dialog::Sort:{
        View names[]={L"Title",L"Artist",L"Album",L"Duration",L"Most played"};
        wchar_t icons[]={ic::sort_by_alpha,ic::artist,ic::album,ic::schedule,ic::bar_chart};
        for(int i=0;i<5;i++)option({A::Order,Id(i)},sort==i?(descending?ic::arrow_downward:ic::arrow_upward):icons[i],names[i],sort==i);
    }break;
    case Dialog::ResetProfile:{
        constexpr View warning=L"This signs you out and deletes your local library, playlists, saved mixes, history, lyrics, settings and cache. YadaMusic will restart with default settings.";
        constexpr View safe=L"Your original music files and online account stay intact.";
        Rect description{x+5,y-4,wide-10,85},kept{x+5,y+82,wide-10,45};
        canvas.text(warning,description,15,theme.ink,530,Left,0,true);
        canvas.text(safe,kept,14,theme.sub,520,Left,0,true);
        node({A::Text,70},description,warning);
        node({A::Text,71},kept,safe);
        const bool checked=layer.resetAcknowledged;
        Rect ack{x,body.b()-111,wide,50};
        auto& n=node(A::AcknowledgeReset,ack,L"I understand this cannot be undone",checked);
        n.status=checked?L"Checked":L"Unchecked";
        canvas.box(ack,canvas.bigSur?8:15,mix(theme.surface,theme.red,.08f+.04f*n.hover.unit()));
        state(n,ack,canvas.bigSur?8:15,theme.red);
        Rect box{ack.x+15,ack.cy()-10,20,20};
        if(season::festive()){
            canvas.box(box,5,checked?theme.red:theme.red.alpha(.24f));
        }else{
            canvas.box(box,5,theme.red,checked?0.f:1.7f);
        }
        if(checked)canvas.icon(ic::check,box,17,theme.surface);
        canvas.text(n.label,{ack.x+46,ack.y,wide-54,ack.h},14.5f,theme.red,665);
        connected({x,body.b()-45,wide,45},{
            {A::Cancel,0,L"Cancel",false,Tone::Soft,true,.8f},
            {A::ConfirmReset,ic::delete_,L"Delete and restart",false,Tone::Negative,true,1.2f,
                !checked||!loaded||!loadError.empty()||resetRequested}
        });
    }break;
    case Dialog::RemoveFolder:{
        size_t songCount=layer.folderSongs?layer.folderSongs->size():0;
        bool locked=importing||together.room||!songCount;
        auto label=importing?Str(L"Importing songs…"):together.room?Str(L"Leave the room to remove songs"):
            !songCount?Str(L"No songs to remove from the library"):
            std::format(L"Also remove {} {} from library and playlists",songCount,songCount==1?L"song":L"songs");
        if(setupAlert){
            auto rgb=Color::rgb;
            auto ink=rgb(dark?0xf5f5f7:0x1d1d1f),sub=rgb(dark?0xbabac0:0x606066);
            auto blue=rgb(dark?0x0a84ff:0x007aff),white=rgb(0xffffff);
            const float cx=body.cx();
            // Finder-style folder and a small remove badge.
            canvas.box({cx-32,y,28,18},5,rgb(0x279ce5));
            canvas.box({cx-32,y+6,64,41},5,rgb(0x279ce5));
            canvas.box({cx-28,y+10,56,28},3,white);
            Rect pocket{cx-32,y+13,64,36};
            canvas.gradient(pocket,5,rgb(0x83d9ff),rgb(0x39adf7),true);
            canvas.icon(ic::music_note,pocket,25,rgb(0x1174b9),true);
            canvas.circle(cx+27,y+45,10,rgb(0xff453a));
            canvas.line(cx+22,y+45,cx+32,y+45,2.4f,white);
            auto folder=std::ranges::find(guide.folders,layer.folderPath,&Guide::MusicFolder::prefix);
            auto prompt=folder==guide.folders.end()?headline:L"Remove “"+folder->name+L"”?";
            canvas.text(prompt,{x,y+62,wide,25},17,ink,690,Mid);
            Rect path{x,y+87,wide,20};
            canvas.text(layer.folderPath,path,12,sub,480,Mid);
            node({A::Text,72},path,layer.folderPath);
            Rect info{x,y+110,wide,44};
            View caption=L"Files stay on your PC. Songs in other added folders stay in your library.";
            canvas.text(caption,info,13,ink,480,Mid,0,true);
            node({A::Text,73},info,caption);
            Rect check{x,body.b()-87,wide,40};
            auto& toggle=node(A::ForgetFolderSongs,check,label,layer.forgetSongs);
            toggle.disabled=locked;
            Rect mark{x+3,check.cy()-8,16,16};
            auto off=rgb(dark?0x57575c:0xffffff);
            canvas.box(mark,4,mix(off,blue,toggle.select.unit()));
            if(layer.forgetSongs)canvas.icon(ic::check,mark,15,white);
            else canvas.box(mark,4,sub.alpha(locked?.17f:.42f+.25f*toggle.hover.unit()),1);
            if(!locked)label=std::format(L"Also remove {} {} from\nthe library and playlists",songCount,songCount==1?L"song":L"songs");
            canvas.text(label,{x+27,check.y,wide-27,check.h},13,locked?sub:ink,500,Left,0,true);
            auto choice=[&](Action a,Rect box,View text,bool remove){
                auto& control=node(a,box,text);
                auto fill=remove?rgb(dark?0xff453a:0xe2332b):rgb(dark?0x58585d:0xe3e3e7);
                auto tint=rgb(0x000000);
                fill=mix(fill,tint,control.hover.unit()*.045f+control.press.unit()*.12f);
                canvas.gradient(box,8,mix(fill,white,.065f),fill,true);
                canvas.text(text,box,14,remove?white:ink,560,Mid);
            };
            float half=(wide-10)*.5f;
            choice(A::Cancel,{x,body.b()-36,half,36},L"Cancel",false);
            choice(A::ConfirmFolder,{x+half+10,body.b()-36,half,36},L"Remove",true);
            break;
        }
        Rect path{x+4,y,wide-8,45};
        canvas.text(layer.folderPath,path,14,theme.ink,630,Left,0,true);
        node({A::Text,72},path,layer.folderPath);
        Rect info{x+4,y+46,wide-8,46};
        View caption=L"Files stay on your PC. Songs in other added folders stay in your library.";
        canvas.text(caption,info,14,theme.sub,500,Left,0,true);
        node({A::Text,73},info,caption);
        Rect optionBox{x,body.b()-102,wide,46};
        auto& n=node(A::ForgetFolderSongs,optionBox,label,layer.forgetSongs);
        n.disabled=locked;
        auto color=locked?theme.sub:theme.red;
        canvas.box(optionBox,canvas.bigSur?8:12,color.alpha(.08f+.04f*n.hover.unit()));
        Rect mark{x+12,optionBox.cy()-9,18,18};
        canvas.box(mark,5,color,layer.forgetSongs?0.f:1.5f);
        if(layer.forgetSongs)canvas.icon(ic::check,mark,16,theme.surface);
        canvas.text(label,{x+40,optionBox.y,wide-49,optionBox.h},13.5f,color,610,Left,0,true);
        ok(A::ConfirmFolder,L"Remove",true);
    }break;
    case Dialog::UpdateReady:{
        canvas.text(L"YadaMusic "+updateVersion+L" is ready. Restart now, or keep listening and update when you quit and reopen the app.",
            {x+4,y,wide-8,72},15,theme.sub,510,Left,0,true);
        pill(A::Cancel,{body.r()-245,body.b()-44,102,44},0,L"Later",theme.low,theme.sub);
        pill(A::RestartUpdate,{body.r()-133,body.b()-44,133,44},0,L"Restart now",theme.accent,theme.onAccent);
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
                    std::ranges::any_of(dest.music->result->rows,[&](const auto& row){
                        return row.track()&&row.id==View(t->path).substr(4);
                    });
                pill({A::MusicRate,chosen,int(liked)},{x,body.b()-43,wide*.5f-5,43},ic::favorite,liked?L"Unlike online":L"Like online",theme.tint,theme.onTint);
                pill({A::MusicAdd,chosen},{x+wide*.5f+5,body.b()-43,wide*.5f-5,43},ic::playlist_add,L"Online playlist",theme.tint,theme.onTint);
            }else{
                pill({A::Like,chosen},{x,body.b()-43,wide*.5f-5,43},ic::favorite,t->liked?L"Unlike locally":L"Like locally",theme.tint,theme.onTint);
                pill(playlistSource?A::RemoveFromList:A::Remove,{x+wide*.5f+5,body.b()-43,wide*.5f-5,43},ic::delete_,
                     playlistSource?L"Remove from list":L"Remove locally",theme.low,theme.red);
            }
        }
        if(!t->online())pill(A::Reveal,{x,body.b()-43,209,43},ic::folder_open,L"Show in File Explorer",theme.tint,theme.onTint);
    }break;
    default:break;
    }
    flush();canvas.unmask();
    hitClip=full;
    if(exit)visible.resize(priorCount);
    else if(u<(connectedPanel?.70f:.36f))visible.clear();
}
}
