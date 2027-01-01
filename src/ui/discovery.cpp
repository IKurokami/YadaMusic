#include "ui/home_motion.h"
#include "models/station.h"
#include "plugins/views.h"

namespace pm::spotifyui {
bool sourceFlag(int idx);
}

namespace pm {
namespace {
constexpr shape::Form forms[]={shape::Form::Sunny,shape::Form::SoftSquare,shape::Form::Cookie,
    shape::Form::Clover,shape::Form::Diamond,shape::Form::Fan};
}
void App::openTuner(){
    // Use tracks already returned by discovery, plus the local library. The
    // station is an in-app collection. No remote playlist is created.
    Ids pool;
    std::unordered_set<Id> extra;
    auto add=[&](const Destination& d){
        if(!d.music)return;
        unsigned count=0;
        for(auto& entry:d.music->result->rows){
            auto id=rememberMusic(entry);
            auto track=song(id);
            // Played or liked online tracks already belong to all.
            if(!track||track->plays||track->liked||!extra.insert(id).second)continue;
            pool.push_back(id);
            if(++count>=120)break;
        }
    };
    add(dest);
    if(auto home=std::find_if(backstack.rbegin(),backstack.rend(),[](const auto& d){return d.page==Page::Home;});
        home!=backstack.rend())add(*home);
    // An empty override uses the library directly.
    if(!pool.empty())pool.insert(pool.begin(),all.begin(),all.end());
    open({Page::Tuner,Tab::Songs,L"Music tuner",std::move(pool)});
}
void App::buildStation(bool preview){
    if(preview){stationRequest.request_stop();stationPreview.clear();}
    if(dest.page!=Page::Tuner||grouping||tunerArtists.empty())return;
    auto caption=tunerArtists.front()+L" radio";
    if(tunerArtists.size()>1)caption=std::format(L"{} + {} radio",tunerArtists.front(),tunerArtists.size()-1);
    if(!preview&&!stationPreview.empty()){
        stationRequest.request_stop();
        open({Page::Collection,Tab::Songs,std::move(caption),std::exchange(stationPreview,{})});
        return;
    }
    std::vector<Ids> selectedArtists;
    for(auto& name:tunerArtists)if(auto group=findArtist(groups,artistsByName,name))
        selectedArtists.push_back(group->ids);
    if(selectedArtists.empty())return;
    stationRequest.request_stop();stationRequest=std::stop_source{};
    auto stop=stationRequest.get_token();
    auto deliver=[this,stop,preview,caption=std::move(caption)](Ids station)mutable{
        if(stop.stop_requested()||dest.page!=Page::Tuner||station.empty())return;
        if(preview){stationPreview=std::move(station);request();return;}
        open({Page::Collection,Tab::Songs,std::move(caption),std::move(station)});
    };
    Ids pool=variety?items:Ids{};
    if(items.size()<backgroundOrder||cfg.preview){
        deliver(makeStation(std::move(selectedArtists),std::move(pool),variety,rng));
        return;
    }
    sortWorker.enqueueInteractive([this,stop,selectedArtists=std::move(selectedArtists),pool=std::move(pool),
                                  mode=variety,seed=rng(),deliver=std::move(deliver)]()mutable{
        if(stop.stop_requested()||closing)return;
        try{
            std::mt19937 random(seed);
            auto station=makeStation(std::move(selectedArtists),std::move(pool),mode,random);
            post([deliver=std::move(deliver),station=std::move(station)]()mutable{deliver(std::move(station));});
        }catch(...){
            post([this,stop]{if(!stop.stop_requested())messageError(L"Couldn't create radio");});
        }
    });
}
void App::tuner(){
    heading(canvas.bigSur?L"Radio":L"Music tuner",ic::arrow_back);
    float x=mainRect.x+24,w=mainRect.w-48,y=pageContent().y+(canvas.bigSur?10.f:80.f);
    const bool hasSpotify=spotifyActive();
    const bool spRadio=hasSpotify&&spotifyui::sourceFlag(3);
    if(hasSpotify){
        connected({x,y,std::min(w,312.f),canvas.bigSur?36.f:40.f},{
            {{A::Spotify,Id(103),0},ic::radio,L"This device",!spRadio,Tone::Surface,true},
            {{A::Spotify,Id(103),1},plugins::views::spotifySymbol,L"Spotify Radio",spRadio,Tone::Surface,true}
        },false,w<360?12.5f:13.5f);
        y+=canvas.bigSur?48.f:52.f;
    }
    if(spRadio){
        bool compact=w<560||pageContent().h<540;
        Rect feature{x,y,w,compact?102.f:120.f};
        canvas.box(feature,canvas.bigSur?10:28,canvas.bigSur?theme.low:theme.tint);
        Color ink=canvas.bigSur?theme.ink:theme.onTint;
        Color sub=canvas.bigSur?theme.sub:theme.onTint.alpha(.82f);
        View titleText=spotify.radioLoaded&&!spotify.radio.name.empty()?wide(spotify.radio.name):View(L"Spotify Radio");
        View descText=!spotifySignedIn()?L"Sign in to Spotify to build radio mixes from what's playing":
            !spotify.radioSeedTitle.empty()?wide("Based on "+spotify.radioSeedTitle):
            L"Seed a Spotify mix from the song currently playing";
        float d=compact?46.f:64.f;
        Rect badge{feature.r()-d-22,feature.cy()-d*.5f,d,d};
        if(canvas.bigSur)canvas.icon(ic::radio,badge,compact?28.f:38.f,theme.accent,true);
        else{
            canvas.form(badge,theme.accent,shape::Form::Sunny,.95f,12.f);
            canvas.icon(ic::radio,badge,compact?24.f:30.f,theme.onAccent,true);
        }
        float tw=std::max(120.f,badge.x-feature.x-36);
        canvas.text(titleText,{x+21,feature.y+(compact?14.f:18.f),tw,30},compact?20.f:24.f,ink,750);
        canvas.text(descText,{x+21,feature.y+(compact?42.f:48.f),tw,22},13.5f,sub,520);
        if(!spotifySignedIn()){
            pill({A::Spotify,Id(spotifyui::Op::OpenHub),int(spotifyui::HubTab::Account)},
                 {x+21,feature.b()-44,154,34},ic::login,L"Sign in",theme.accent,theme.onAccent,true,13.f);
        }else{
            float bx=x+21;
            float seedW=std::min(tw,214.f);
            pill({A::Spotify,Id(spotifyui::Op::RadioFromCurrent)},
                 {bx,feature.b()-44,seedW,34},ic::radio,L"Seed from current song",
                 theme.accent,theme.onAccent,true,13.f);
            bx+=seedW+8;
            if(spotify.radioLoaded&&!spotify.radio.items.empty()&&bx+96<=feature.r()-16){
                pill({A::Spotify,Id(spotifyui::Op::PlayAll),0},{bx,feature.b()-44,92,34},
                     ic::play_arrow,L"Play",theme.surface.alpha(.9f),theme.ink,false,13.f);
                bx+=100;
                if(!spotify.radio.uri.empty()&&bx+108<=feature.r()-16){
                    button({A::Spotify,Id(spotifyui::Op::OpenExternal),-13},{bx,feature.b()-44,36,34},
                           ic::open_in_new,L"Open in Spotify",theme.surface.alpha(.75f),theme.ink,17);
                }
            }
        }
        y=feature.b()+14;
        beginScroll(y);
        if(spotify.radioBusy)providerNotice.wait(catalog::Source::Spotify,L"Building Spotify radio…");
        if(!spotify.radioError.empty()){
            canvas.text(wide(spotify.radioError),{x+2,y,w-4,44},13.5f,theme.red,560,Left,0,true);
            y+=48;
        }else if((spotify.radioLoaded||spotify.radioBusy)&&!spotify.radio.items.empty()){
            const bool mat=!canvas.bigSur;
            for(size_t i=0;i<spotify.radio.items.size();++i)
                spotifyRenderItemRow(x,y,w,spotify.radio.items[i],int(i),int(spotify.radio.items.size()),mat,theme.accent);
        }else if(!spotify.radioBusy){
            canvas.text(L"Play any track, then click \"Seed from current song\" to generate a Spotify Radio mix.",
                        {x+2,y,w-4,44},14,theme.sub,510,Left,0,true);
            y+=48;
        }
        endScroll(y+10);
        return;
    }
    if(grouping){empty(ic::radio,L"Gathering artists…",{});return;}
    if(groups.empty()){
        empty(ic::radio,L"Find an artist",L"Pick a song on Home or add music from your PC.",A::GoHome,L"Go to Home");
        return;
    }
    barTools=Tools::Radio;
    bool compact=w<560||pageContent().h<540;
    auto feature=Rect{x,y,w,compact?80.f:112.f};
    canvas.box(feature,canvas.bigSur?10:28,canvas.bigSur?theme.low:theme.tint);
    auto label=tunerArtists.empty()?Str(L"Choose artists"):std::format(L"{} selected",tunerArtists.size());
    const bool hasPreview=!stationPreview.empty()&&!previewScope;
    auto count=std::min(4,int(hasPreview?stationPreview.size():tunerArtists.size()));
    float d=compact?49.f:73.f;
    float step=std::min(d*.66f,std::max(0.f,(w-204-d)/std::max(1,count-1)));
    auto titleWidth=w-d-std::max(1,count-1)*step-53;
    if(hasPreview)label=std::format(L"{} {}",stationPreview.size(),stationPreview.size()==1?L"song":L"songs");
    canvas.text(label,{x+21,feature.cy()-31,titleWidth,35},compact?22.f:26.f,canvas.bigSur?theme.ink:theme.onTint,760);
    constexpr View blends[]={L"Selected artists only",L"Mix in other artists",L"Explore more artists"};
    canvas.text(blends[variety],{x+21,feature.cy()+6,titleWidth,24},14,canvas.bigSur?theme.sub:theme.onTint.alpha(.82f),520);
    for(int i=std::max(2,count)-1;i>=0;--i){
        auto b=Rect{feature.r()-d-23-i*step,feature.cy()-d*.5f,d,d};
        auto angle=17.f-i*26.f+13*(canvas.bigSur?0.f:1-nav.unit());
        if(i&&step<10)continue;
        if(hasPreview&&i<count){
            auto trackId=stationPreview[i];
            canvas.box(b.inset(-2),canvas.bigSur?9:15,theme.tint);
            cover(trackId,b,canvas.bigSur?7:13);
            continue;
        }
        if(hasPreview)continue;
        if(i>=count){
            if(canvas.bigSur){
                if(i==0)canvas.icon(ic::radio,b,compact?29.f:40.f,theme.accent,true);
                continue;
            }
            canvas.form(b,i?theme.alt:theme.accent,i?shape::Form::SoftSquare:shape::Form::Sunny,.9f,angle);
            canvas.icon(i?ic::artist:ic::radio,b,26,i?theme.onAlt:theme.onAccent);
            continue;
        }
        auto group=findArtist(groups,artistsByName,tunerArtists[tunerArtists.size()-1-i]);
        if(!group)continue;
        if(canvas.bigSur){cover(group->ids.front(),b,7);continue;}
        if(!season::festive())canvas.form(b.inset(-3),theme.tint,shape::Form::Cookie,1,angle);
        canvas.maskForm(b,shape::Form::Cookie,1,angle);
        cover(group->ids.front(),b,0);canvas.unmask();
    }
    y=feature.b()+12;
    connected({x,y,w,42},{
        {{A::TunerMode,0},ic::adjust,L"Focused",variety==0,Tone::Surface,true},
        {{A::TunerMode,1},ic::tune,L"Balanced",variety==1,Tone::Surface,true},
        {{A::TunerMode,2},ic::auto_awesome,L"Discovery",variety==2,Tone::Surface,true}
    },false,compact?13.f:14.5f);
    y+=54;
    beginScroll(y);
    int cols=std::clamp(int(w/143),3,10);
    float gap=canvas.bigSur?10.f:groups::gap,slot=(w+gap)/cols,s=std::min(slot-28,117.f),rh=s+55;
    int first=std::max(0,int((scroll.get()+scroller.y-y)/rh)-1)*cols;
    int total=int(groups.size());
    int end=std::min(total,first+(int(scroller.h/rh)+3)*cols);
    for(int i=first;i<end;++i){
        auto& group=groups[i];
        int rowIdx=i/cols,colIdx=i%cols;
        auto cell=Rect{x+colIdx*slot,y+rowIdx*rh,slot-gap,rh-gap};
        auto artistMotion=motion(cell);
        bool on=std::ranges::find(tunerArtists,group.title)!=tunerArtists.end();
        auto& n=node({A::TunerArtist,Id(i)},cell,L"Radio artist, "+group.title,on);
        LiftOrigin origin(*this,n);
        auto corners=groups::gridCell(rowIdx,colIdx,total,cols,22,6);
        auto sr=screen(cell);
        corners=groups::clipCorners(corners,sr.y,sr.b(),scroller.y,scroller.b(),22,colIdx==0,colIdx+1==cols||i+1==total);
        artistTile(n,cell,group.title,{},artistPhoto(group.ids),false,corners);
    }
    endScroll(y+(int(groups.size())+cols-1)/cols*rh);
}
float App::discoveryLinks(float x,float y,float w){
    using P=yt::Page;
    struct Entry {Action action;View title;wchar_t icon;};
    const Entry links[]={
        {{A::Catalog,Id(P::Releases)},L"New releases",ic::album},
        {{A::Catalog,Id(P::Trending)},L"Charts",ic::trending_up},
        {{A::Catalog,Id(P::Moods)},L"Moods & genres",ic::routine},
        {{A::Nav,Id(Page::Tuner)},L"Music tuner",ic::radio}
    };
    bool stack=w<680;
    int cols=stack?2:4;
    float gap=canvas.bigSur?12.f:3.f,slot=(w+gap)/cols;
    float h=canvas.bigSur?(stack?54.f:84.f):stack?73.f:std::clamp(w*.132f,111.f,156.f);
    for(int i=0;i<4;i++){
        auto [action,label,icon]=links[i];
        auto enter=entryProgress(i*1.9f);
        auto b=Rect{x+slot*(i%cols),y+(h+gap)*(i/cols)+20*(1-enter),slot-gap,h};
        auto linkMotion=motion(b,enter);
        auto& n=node(action,b,label);
        followPointer(n,b);
        if(canvas.bigSur){
            auto face=b.inset(n.press.unit());
            auto symbol=Rect{face.x+12,face.cy()-15,30,30};
            bool narrow=!stack&&face.w<220;
            if(narrow)symbol.y=face.y+10;
            auto hue=i==0?theme.alt:i==2?theme.red:theme.accent;
            canvas.box(face,10,mix(theme.low,theme.high,n.hover.unit()));
            animatedIcon(n,icon,symbol,24,hue,true);
            auto titleBox=narrow?Rect{face.x+14,face.b()-35,face.w-22,26}:
                Rect{symbol.r()+8,face.y,face.w-75,face.h};
            canvas.text(i==3?L"Radio":label,titleBox,15,theme.ink,630);
            animatedIcon(n,ic::chevron_right,{face.r()-30,narrow?face.y+10:face.cy()-15,26,30},16,theme.sub);
            continue;
        }
        auto ink=i==0?theme.onAlt:i==1?theme.onTint:i==2?theme.onAccent:theme.ink;
        auto bg=i==0?theme.alt:i==1?theme.tint:i==2?theme.accent:theme.high;
        float p=n.press.unit(),hover=n.hover.unit();
        auto face=b.inset(p*2);
        n.artwork=screen(face).intersect(hitClip);
        auto corners=groups::gridCell(i/cols,i%cols,4,cols,26.f,7.f+2*hover-2*p);
        float d=stack?49.f:h*.53f;
        auto center=Rect{face.x+14,face.y+(stack?(h-d)*.5f:12),d,d}.move(-2*n.tiltX.get(),-3*n.tiltY.get());
        float angle=-24+31*hover-17*p-82*(1-enter);
        auto deco=face.center(h*1.22f,h*1.22f).move(face.w*.41f+9*n.tiltX.get(),-h*.34f+7*n.tiltY.get()+pose.artY*h*.12f);
        groupClip(face,corners,[&]{
            canvas.box(face,0,bg);
            canvas.form(deco,ink.alpha(.085f),forms[(i+2)%6],.7f+.3f*hover,47+hover*60);
            canvas.form(center,ink.alpha(.17f),forms[i],enter*(.65f+.35f*hover),angle);
        },&n);
        canvas.rotatingIcon(icon,center,stack?24.f:30.f,ink,-8+13*hover,true);
        auto text=stack?Rect{center.r()+10,face.y,face.w-86,h}:Rect{face.x+15,face.b()-44,face.w-23,35};
        canvas.text(label,text,stack?15.f:slot<204?17.f:19.5f,ink,725,Left,0,false,-.3f);
        if(!stack)animatedIcon(n,ic::arrow_forward,{face.r()-47+5*hover,face.y+12,36,36},21,ink);
        groupTile(face,corners,{},n,ink);
    }
    return y+(h+gap)*(4/cols)+18;
}
float App::speedDialView(float x,float y,float w){
    if(speedDial.empty())return y;
    const dock::Span span(w,pageBounds(0).w-48,pageBounds(1).w-48,panel.active()&&!dockOrigin.w);
    const bool dense=compactHome&&!canvas.bigSur&&dest.page==Page::Home;
    const float stride=dense?46:58;
    auto columns=[dense](float width){return dense?std::clamp(int((width+3)/173),1,7):width>=916?4:width>=635?3:2;};
    const int wide=columns(span.wide),side=columns(span.side);
    const int cols=span.t<.5f?wide:side;
    const int count=std::min(int(speedDial.size()),cols*2);
    auto rows=[&](int n){return std::min(2,(int(speedDial.size())+n-1)/n);};
    const float gap=3,slot=span.blend((span.wide+gap)/wide,(span.side+gap)/side);
    const float bottom=y+stride+span.blend(float(rows(wide)),float(rows(side)))*stride;
    if(screen({x,y,w,202}).b()<scroller.y||y-scroll.get()>scroller.b())return bottom;
    {
        auto labelMotion=motion({x,y,w,40});
        canvas.text(L"Speed dial",{x+1,y,w-64,40},dense?17.f:24.f,theme.ink,710,Left,0,false,-.36f);
        button({A::Nav,Id(Page::History)},{x+w-53,y,53,38},ic::history,L"Listening history",theme.low,theme.ink,20);
    }
    y+=stride-8;
    for(int i=0;i<count;++i){
        auto id=speedDial[i];
        auto track=song(id);if(!track)continue;
        int rowIdx=i/cols,colIdx=i%cols;
        auto r=Rect{x+colIdx*slot,y+rowIdx*stride,std::min(slot-gap,w-colIdx*slot),stride-3};
        if(r.w<85)continue;
        float opacity=flow::smooth((r.w-85)/55);
        if(wide!=side&&i>=side)opacity*=flow::smooth(std::abs(span.t-.5f)*2);
        if(opacity<.01f)continue;
        home::CellFade fade(canvas,r,opacity);
        ItemScope rank(*this,rankedCard(r,id,i,true));
        auto tileMotion=motion(r);
        auto& n=node({A::SpeedDial,id,i},r,track->label(),id==current);
        LiftOrigin origin(*this,n);
        float p=n.press.unit(),h=n.hover.unit();
        auto b=r.inset(1.5f*p);
        int inRow=std::min(cols,std::max(0,count-rowIdx*cols));
        auto corners=groups::gridCell(rowIdx,colIdx,count,cols,22.f,6.f+2*h-2*p);
        auto sb=screen(b);
        corners=groups::clipCorners(corners,sb.y,sb.b(),scroller.y,scroller.b(),22.f,colIdx==0,colIdx+1==inRow);
        groupTile(b,corners,mix(theme.low,theme.tint,n.color.unit()),n,theme.ink);
        float edge=dense?33:42;
        Rect photo{b.x+7,b.cy()-.5f*edge,edge,edge};
        albumCard(n,id,{},photo,canvas.bigSur?7:13+10*h,0);
        float tx=photo.r()+(dense?8:11);
        titleLine(n,track->title,{tx,b.cy()-(dense?20:23),b.r()-tx-12,dense?21.f:24.f},dense?14.f:15.f,id==current?theme.onTint:theme.ink,665);
        canvas.text(track->artist,{tx,b.cy()+(dense?0:2),b.r()-tx-12,dense?19.f:20.f},dense?12.f:13.f,id==current?theme.onTint.alpha(.82f):theme.sub,520);
        if(h>.01f||id==current){
            float a=id==current?1:h;
            canvas.box(photo,canvas.bigSur?7:13+10*h,Color::rgb(0x080b14).alpha(a*.46f));
            canvas.play(photo.center(31,31),id==current?morph.unit():0,Color::rgb(0xffffff).alpha(a));
        }
    }
    return bottom;
}
void App::moodArt(Control& n,Rect r,View name,int variant,bool compact,float parallax){
    constexpr uint32_t day[]={0xbde9e0,0xffdda0,0xffbfaf,0xf5c3e7,0xc7d5ff,0xdaceff,0xd9edac,0xb1e8ff};
    constexpr uint32_t night[]={0x204e48,0x593e16,0x63352d,0x61304b,0x293c61,0x493869,0x384c1e,0x1c485b};
    constexpr wchar_t glyphs[]={ic::nights_stay,ic::east,ic::bolt,ic::wb_sunny,ic::adjust,ic::slideshow,
        ic::headphones,ic::piano,ic::favorite,ic::album,ic::radio,ic::graphic_eq};
    followPointer(n,r);
    float h=n.hover.unit(),p=n.press.unit(),px=n.tiltX.get(),py=n.tiltY.get();
    auto bg=mix(Color::rgb((dark?night:day)[variant%8]),theme.tint,.15f);
    auto ink=mix(theme.ink,Color::rgb((dark?day:night)[variant%8]),.69f);
    if(canvas.bigSur){
        canvas.gradient(r,0,mix(theme.low,bg,.71f),bg,true);
        canvas.icon(glyphs[variant%std::size(glyphs)],{r.r()-46,r.cy()-19,36,38},23,ink,true);
        canvas.text(name,{r.x+15,r.y,r.w-65,r.h},16,ink,645,Left,0,true);
        return;
    }
    canvas.box(r,0,bg);
    float d=compact?r.h*.85f:r.h*.7f;
    Rect stamp{r.r()-d*.81f,r.y-7,d,d};
    stamp=stamp.move(px*6+parallax*17,py*8+pose.artY*d*.19f);
    if(compact)stamp.y=r.cy()-d*.5f;
    float angle=variant*43.f+24+h*44-p*42;
    canvas.form(stamp.inset(-18),ink.alpha(.08f),forms[(variant+3)%6],.84f+.16f*h,-angle*.6f);
    canvas.form(stamp,ink.alpha(.19f),forms[variant%6],.95f-.6f*p,angle);
    auto glyph=compact?stamp.move(-d*.18f,0):Rect{r.x+11,r.y+11,36,36};
    if(name.empty())return;
    if(!compact)canvas.form(glyph,ink.alpha(.12f),shape::Form::SoftSquare,.61f+.39f*h,-17+38*h);
    canvas.rotatingIcon(glyphs[variant%std::size(glyphs)],glyph,compact?28.f:21.f,ink,-6+11*h,true);
    auto text=compact?Rect{r.x+17,r.y,r.w-89,r.h}:Rect{r.x+15,r.b()-47,r.w-25,39};
    canvas.text(name,text.move(-2*px,0),compact?17.f:r.w<145?15.5f:18.f,ink,710,Left,0,compact,-.22f);
}
float App::moodsGrid(float x,float y,float w,size_t start,size_t count){
    auto& entries=dest.music->result->rows;
    int columns=std::clamp(int(w/222),2,6);
    float gap=canvas.bigSur?10.f:3.f;
    float dx=(w+gap)/columns,dy=canvas.bigSur?75.f:90.f;
    int first=std::max(0,int((scroller.y+scroll.get()-y)/dy)-1)*columns;
    int last=std::min(int(count),first+(int(scroller.h/dy)+3)*columns);
    for(int i=first;i<last;++i){
        auto slot=int(start)+i;
        auto& entry=entries[slot];
        int rowIdx=i/columns,colIdx=i%columns;
        Rect tile{x+dx*colIdx,y+dy*rowIdx,dx-gap,dy-gap};
        auto tileMotion=motion(tile);
        auto id=stableId((entry.track()?L"ytm:":L"ytart:")+entry.id);
        auto& n=node({A::MusicRow,id,slot},tile,entry.title);
        LiftOrigin origin(*this,n);
        float h=n.hover.unit(),p=n.press.unit();
        auto b=tile.inset(1.5f*p);
        int inRow=std::min(columns,std::max(0,int(count)-rowIdx*columns));
        auto corners=groups::gridCell(rowIdx,colIdx,int(count),columns,24.f,6.f+2*h-2*p);
        auto sb=screen(b);
        corners=groups::clipCorners(corners,sb.y,sb.b(),scroller.y,scroller.b(),24.f,colIdx==0,colIdx+1==inRow);
        groupClip(b,corners,[&]{moodArt(n,b,entry.title,slot,true);},&n);
        groupTile(b,corners,{},n,theme.ink);
    }
    return y+((int(count)+columns-1)/columns)*dy;
}
void App::likedArtwork(Rect art,float radius,float hover){
    // Liked Music has no stable album cover. Keep the same emblem when
    // lifting its tile into a preview, in both light and dark palettes.
    float side=std::min(art.w,art.h);
    float u=reduce?0:std::clamp(hover,0.f,1.f);
    if(canvas.bigSur){
        canvas.gradient(art,8,Color::rgb(0xff7899),Color::rgb(0xd42053),true);
        canvas.icon(ic::favorite,art,side*(.46f+.03f*u),Color::rgb(0xffffff),true);
        return;
    }
    canvas.mask(art,radius);
    canvas.box(art,0,theme.tint);
    auto stamp=art.center(side*.77f,side*.77f);
    canvas.form(stamp.move(-side*.41f,side*.36f),theme.alt.alpha(.68f),shape::Form::SoftSquare,1,20-12*u);
    canvas.form(stamp.move(side*.34f,-side*.4f),theme.accent.alpha(.24f),shape::Form::Clover,1,-15+22*u);
    canvas.form(stamp.inset(-side*.025f*u),theme.accent,shape::Form::Cookie,.88f+.12f*u,-12+32*u);
    canvas.rotatingIcon(ic::favorite,stamp.move(0,side*.013f),side*(.44f+.03f*u),theme.onAccent,-7+7*u,true);
    canvas.unmask();
}
float App::releaseGrid(float x,float y,float w,size_t start,size_t count){
    auto& entries=dest.music->result->rows;
    bool videos=entries[start].kind==yt::Kind::Video;
    int columns=std::clamp(int(w/(videos?248.f:184.f)),2,videos?5:7);
    float gap=canvas.bigSur?10.f:3.f,pad=canvas.bigSur?4.f:8.f;
    float dx=(w+gap)/columns,width=dx-gap,innerW=std::max(1.f,width-2*pad);
    float height=videos?innerW*9/16:innerW,cardH=height+53+2*pad,dy=cardH+gap;
    int first=std::max(0,int((scroller.y+scroll.get()-y)/dy)-1)*columns;
    int last=std::min(int(count),first+(int(scroller.h/dy)+3)*columns);
    for(int i=first;i<last;++i){
        int slot=int(start)+i;
        auto& entry=entries[slot];
        int rowIdx=i/columns,colIdx=i%columns;
        Rect card{x+dx*colIdx,y+dy*rowIdx,width,cardH};
        Rect tile{card.x+pad,card.y+pad,innerW,height};
        auto tileMotion=motion(card);
        auto id=stableId((entry.track()?L"ytm:":L"ytart:")+entry.id);
        bool selected=entry.track()&&current==id;
        auto& n=node({A::MusicRow,id,slot},card,
            entry.title+L" · "+Str(catalogKind(entry.kind)),selected);
        LiftOrigin origin(*this,n);
        float h=n.hover.unit(),p=n.press.unit();
        int inRow=std::min(columns,std::max(0,int(count)-rowIdx*columns));
        auto corners=groups::gridCell(rowIdx,colIdx,int(count),columns,24.f,7.f+2*h-2*p);
        auto sc=screen(card);
        corners=groups::clipCorners(corners,sc.y,sc.b(),scroller.y,scroller.b(),24.f,colIdx==0,colIdx+1==inRow);
        if(entry.kind==yt::Kind::Channel){
            artistTile(n,card,entry.title,entry.subtitle.empty()?catalogKind(entry.kind):View(entry.subtitle),
                       {id,entry.image},false,corners);
            continue;
        }
        auto ink=selected?theme.onTint:theme.ink;
        groupTile(card,corners,mix(theme.low.alpha(canvas.bigSur?0.f:.62f),theme.tint,n.color.unit()),n,ink);
        auto art=tile.inset(2*p);
        float radius=canvas.bigSur?8.f:std::min(height*.42f,16+8*h-5*p);
        if(entry.kind==yt::Kind::Playlist&&entry.id==L"LM"){
            n.artwork=screen(art).intersect(hitClip);
            likedArtwork(art,radius,h);
        }else albumCard(n,id,entry.image,art,radius,0,true);
        if(entry.track()&&(h>.002f||selected)){
            float d=36+7*h-3*p;
            Rect play{art.r()-d-8,art.b()-d-8,d,d};
            float a=selected?1.f:h;
            canvas.form(play,(selected?theme.accent:theme.surface).alpha(a),
                shape::Form::Cookie,.58f+.42f*h,-19+42*h);
            home::playBadge(canvas,play,selected?morph.unit():0,
                (selected?theme.onAccent:theme.ink).alpha(a));
        }
        float tw=innerW-(entry.track()?31.f:4.f);
        titleLine(n,entry.title,{tile.x+1,tile.b()+7,tw,23},15.5f,ink,680);
        View by=entry.artist.empty()?View(entry.subtitle):View(entry.artist);
        canvas.text(by.empty()?catalogKind(entry.kind):by,
            {tile.x+1,tile.b()+30,tw,20},13.f,selected?ink.alpha(.82f):theme.sub,510);
        if(entry.track())button({A::MusicMore,id,slot},{tile.r()-29,tile.b()+9,30,38},
            ic::more_vert,L"Song options",{},ink,20);
    }
    return y+((int(count)+columns-1)/columns)*dy;
}
float App::detailHero(float x,float y,float w,View caption,View subtitle,View image){
    auto& source=dest.music->query.source;
    float height=w<605?137.f:184.f;
    auto r=Rect{x,y,w,height};
    if(screen(r).b()<scroller.y||screen(r).y>scroller.b())return y+height+14;
    bool artistSource=source.kind==yt::Kind::Channel;
    auto heroMotion=motion(r);
    auto& n=node({A::MusicCopyLink,0,-1},r,L"Copy link");
    LiftOrigin origin(*this,n);
    n.disabled=!source.valid();
    n.status=caption;
    followPointer(n,r);
    if(artistSource){
        artistTile(n,r,caption,subtitle,artistPhoto(source,image));
        return y+height+14;
    }
    auto bg=theme.tint;
    auto ink=theme.onTint;
    canvas.box(r,canvas.bigSur?10:28,bg);canvas.mask(r,canvas.bigSur?10:28);
    float h=n.hover.unit();
    float s=height-23,drift=reduce?0:std::clamp(scroll.get()/height,-.5f,1.f);
    Rect art{x+14,y+12,s,s};
    art=art.move(-2*n.tiltX.get(),drift*11-2*n.tiltY.get());
    if(!canvas.bigSur)canvas.form(art.inset(-24).move(17,11),ink.alpha(.09f),shape::Form::Sunny,1,17+h*36);
    if(!image.empty())albumCard(n,stableId(L"ytart:"+source.id),image,art,canvas.bigSur?9:22,drift,true);
    else{
        canvas.form(art,ink.alpha(.13f),shape::Form::Clover,1,-21+h*45);
        canvas.icon(ic::album,art,s*.48f,ink,true);
    }
    auto tx=art.r()+25,tw=r.r()-tx-57;
    canvas.text(caption,{tx,r.cy()-53,tw,68},w<605?21.f:26.f,ink,755,Left,0,true,-.44f);
    canvas.text(subtitle,{tx,r.cy()+23,tw,25},14.5f,ink.alpha(.79f),550);
    if(!n.disabled)canvas.rotatingIcon(ic::content_copy,{r.r()-55,r.y+13,44,44},22,ink,14*h);
    canvas.unmask();state(n,r,canvas.bigSur?10:28,ink);
    return y+height+14;
}
}
