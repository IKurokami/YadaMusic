#include "ui/app.h"

namespace pm {
namespace {
constexpr shape::Form forms[]={shape::Form::Sunny,shape::Form::SoftSquare,shape::Form::Cookie,
    shape::Form::Clover,shape::Form::Diamond,shape::Form::Fan};
}
void App::openTuner(){
    // Use tracks already returned by discovery, plus the local library. The
    // station is an in-app collection. No remote playlist is created.
    Ids pool=all;
    std::unordered_set<Id> unique(pool.begin(),pool.end());
    auto add=[&](const Destination& d){
        if(!d.music)return;
        unsigned count=0;
        for(auto& e:d.music->result.rows){
            if(auto id=rememberMusic(e);id&&unique.insert(id).second){
                pool.push_back(id);
                if(++count>=120)break;
            }
        }
    };
    add(dest);
    if(auto home=std::find_if(backstack.rbegin(),backstack.rend(),[](const auto& d){return d.page==Page::Home;});
        home!=backstack.rend())add(*home);
    open({Page::Tuner,Tab::Songs,L"Music tuner",std::move(pool)});
}
void App::buildStation(){
    if(dest.page!=Page::Tuner||tunerArtists.empty())return;
    std::vector<Ids> chosenGroups;
    Ids other,station;
    std::unordered_set<Id> selected,included;
    for(auto& group:groups){
        if(std::ranges::find(tunerArtists,group.title)!=tunerArtists.end()){
            auto& pool=chosenGroups.emplace_back(group.ids);
            selected.insert(pool.begin(),pool.end());
            std::shuffle(pool.begin(),pool.end(),rng);
        }else other.insert(other.end(),group.ids.begin(),group.ids.end());
    }
    if(chosenGroups.empty())return;
    std::erase_if(other,[&](Id id){return selected.contains(id)||!included.insert(id).second;});
    std::shuffle(other.begin(),other.end(),rng);
    std::shuffle(chosenGroups.begin(),chosenGroups.end(),rng);
    // Rotate through the selected artists, then widen the selection only
    // when requested. The first song always belongs to a chosen artist.
    while(!chosenGroups.empty()&&station.size()<60){
        for(auto& group:chosenGroups){
            if(group.empty()||station.size()>=60)continue;
            auto id=group.back();group.pop_back();
            if(!included.insert(id).second)continue;
            station.push_back(id);
            int extra=variety==2?2:variety==1?1:0;
            while(extra--&&!other.empty()&&station.size()<60){
                station.push_back(other.back());other.pop_back();
            }
        }
        std::erase_if(chosenGroups,[](auto& g){return g.empty();});
    }
    if(station.empty())return;
    if(variety==2&&station.size()<20)while(!other.empty()&&station.size()<20){
        station.push_back(other.back());other.pop_back();
    }
    auto titleText=tunerArtists.front()+L" radio";
    if(tunerArtists.size()>1)titleText=std::format(L"{} + {} radio",tunerArtists.front(),tunerArtists.size()-1);
    open({Page::Collection,Tab::Songs,std::move(titleText),std::move(station)});
}
void App::tuner(){
    heading(L"Music tuner",ic::arrow_back);
    float x=mainRect.x+24,w=mainRect.w-48,y=mainRect.y+80;
    if(groups.empty()){
        empty(ic::radio,L"Find an artist",L"Pick a song on Home or add music from your PC.",A::GoHome,L"Go to Home");
        return;
    }
    auto canBuild=!tunerArtists.empty();
    auto& playButton=node(A::BuildStation,{x+w-168,y-57,168,44},L"Create radio");
    playButton.disabled=!canBuild;
    Rect create=playButton.bounds.inset(2*playButton.press.unit());
    auto bg=canBuild?theme.accent:theme.low,ink=canBuild?theme.onAccent:theme.sub;
    canvas.box(create,22-8*playButton.press.unit(),bg);state(playButton,create,22,ink);
    canvas.rotatingIcon(ic::radio,{create.x+12,create.y,30,create.h},21,ink,playButton.hover.unit()*15,true);
    canvas.text(L"Create radio",{create.x+46,create.y,create.w-58,create.h},15,ink,650,Mid);
    bool compact=w<560||mainRect.h<540;
    auto feature=Rect{x,y,w,compact?80.f:112.f};
    canvas.box(feature,28,theme.tint);
    auto label=tunerArtists.empty()?Str(L"Choose artists"):std::format(L"{} selected",tunerArtists.size());
    auto count=std::min(4,int(tunerArtists.size()));
    float d=compact?49.f:73.f;
    auto titleWidth=w-std::max(2,count)*d*.66f-82;
    canvas.text(label,{x+21,feature.cy()-31,titleWidth,35},compact?22.f:26.f,theme.onTint,760);
    canvas.text(compact?L"Build your station":L"Make a station from your library and discoveries.",
        {x+21,feature.cy()+6,titleWidth,24},14,theme.onTint.alpha(.82f),520);
    for(int i=std::max(2,count)-1;i>=0;--i){
        auto b=Rect{feature.r()-d-23-i*d*.66f,feature.cy()-d*.5f,d,d};
        auto angle=17.f-i*26.f+13*(1-nav.unit());
        if(i>=count){
            canvas.form(b,i?theme.alt:theme.accent,i?shape::Form::SoftSquare:shape::Form::Sunny,.9f,angle);
            canvas.icon(i?ic::artist:ic::radio,b,26,i?theme.onAlt:theme.onAccent);
            continue;
        }
        auto group=std::ranges::find(groups,tunerArtists[tunerArtists.size()-1-i],&Group::title);
        if(group==groups.end())continue;
        canvas.form(b.inset(-3),theme.tint,shape::Form::Cookie,1,angle);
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
    float gap=3,slot=(w+gap)/cols,s=std::min(slot-28,117.f),rh=s+55;
    int first=std::max(0,int(scroll.get()/rh)-1)*cols;
    int total=int(groups.size());
    int end=std::min(total,first+(int(scroller.h/rh)+3)*cols);
    for(int i=first;i<end;++i){
        auto& group=groups[i];
        int rowIdx=i/cols,colIdx=i%cols;
        auto cell=Rect{x+colIdx*slot,y+rowIdx*rh,slot-gap,rh-3};
        auto artistMotion=motion(cell);
        bool on=std::ranges::find(tunerArtists,group.title)!=tunerArtists.end();
        auto& n=node({A::TunerArtist,Id(i)},cell,L"Radio artist, "+group.title,on);
        float f=n.select.unit(),p=n.press.unit(),h=n.hover.unit();
        int inRow=std::min(cols,std::max(0,total-rowIdx*cols));
        auto corners=groups::gridCell(rowIdx,colIdx,total,cols,24.f,7.f+2*h-2*p);
        auto sc=screen(cell);
        corners=groups::clipCorners(corners,sc.y,sc.b(),scroller.y,scroller.b(),24.f,colIdx==0,colIdx+1==inRow);
        groupTile(cell,corners,mix(theme.low,theme.tint,n.color.unit()),n,theme.ink);
        auto disc=Rect{cell.cx()-s*.5f,cell.y+12,s,s}.inset(3*p+3*f);
        float angle=(i%2?-1.f:1.f)*(10+32*f+16*h);
        if(f>.001f)canvas.form(disc.inset(-4),theme.accent.alpha(f),shape::Form::Cookie,f,angle);
        if(f<=.001f)albumCard(n,group.ids.front(),{},disc,s*.5f,0);
        else{
            canvas.maskForm(disc,shape::Form::Cookie,.7f+.3f*f,angle);
            albumCard(n,group.ids.front(),{},disc,0,0);canvas.unmask();
        }
        if(f>.001f){
            auto tickBox=Rect{disc.r()-28,disc.b()-28,31,31};
            canvas.form(tickBox,theme.accent.alpha(f),shape::Form::SoftSquare,f,45*(1-f));
            canvas.rotatingIcon(ic::check,tickBox,20,theme.onAccent.alpha(f),-90*(1-f),true);
        }
        canvas.text(group.title,{cell.x+7,cell.b()-36,cell.w-14,29},14.5f,theme.ink,650,Mid);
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
    float gap=3,slot=(w+gap)/cols;
    float h=stack?73.f:std::clamp(w*.132f,111.f,156.f);
    for(int i=0;i<4;i++){
        auto [action,label,icon]=links[i];
        auto enter=entryProgress(i*1.9f);
        auto b=Rect{x+slot*(i%cols),y+(h+gap)*(i/cols)+20*(1-enter),slot-gap,h};
        auto linkMotion=motion(b,enter);
        auto& n=node(action,b,label);
        followPointer(n,b);
        auto ink=i==0?theme.onAlt:i==1?theme.onTint:i==2?theme.onAccent:theme.ink;
        auto bg=i==0?theme.alt:i==1?theme.tint:i==2?theme.accent:theme.high;
        float p=n.press.unit(),hover=n.hover.unit();
        auto face=b.inset(p*2);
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
        if(!stack)canvas.icon(ic::arrow_forward,{face.r()-47+5*hover,face.y+12,36,36},21,ink);
        groupTile(face,corners,{},n,ink);
    }
    return y+(h+gap)*(4/cols)+18;
}
float App::speedDialView(float x,float y,float w){
    if(speedDial.empty())return y;
    int cols=w>=916?4:w>=635?3:2;
    int count=std::min(int(speedDial.size()),cols*2);
    float gap=3,slot=(w+gap)/cols;
    if(screen({x,y,w,196}).b()<scroller.y||y-scroll.get()>scroller.b())return y+68+((count+cols-1)/cols)*67;
    {
        auto labelMotion=motion({x,y,w,40});
        canvas.text(L"Speed dial",{x+1,y,w-64,40},24,theme.ink,710,Left,0,false,-.36f);
        button({A::Nav,Id(Page::History)},{x+w-53,y,53,38},ic::history,L"Listening history",theme.low,theme.ink,20);
    }
    y+=50;
    for(int i=0;i<count;++i){
        auto id=speedDial[i];
        auto track=song(id);if(!track)continue;
        int rowIdx=i/cols,colIdx=i%cols;
        auto r=Rect{x+colIdx*slot,y+rowIdx*67,slot-gap,64};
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
        Rect photo{b.x+7,b.cy()-25,50,50};
        albumCard(n,id,{},photo,13+10*h,0);
        titleLine(n,track->title,{b.x+68,b.cy()-23,b.w-80,24},15,id==current?theme.onTint:theme.ink,665);
        canvas.text(track->artist,{b.x+68,b.cy()+2,b.w-80,20},13,id==current?theme.onTint.alpha(.82f):theme.sub,520);
        if(h>.01f||id==current){
            float a=id==current?1:h;
            canvas.box(photo,13+10*h,Color::rgb(0x080b14).alpha(a*.46f));
            canvas.play(photo.center(31,31),id==current?morph.unit():0,Color::rgb(0xffffff).alpha(a));
        }
    }
    return y+18+((count+cols-1)/cols)*67;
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
    auto& entries=dest.music->result.rows;
    int columns=std::clamp(int(w/222),2,6);
    float dx=(w+3)/columns,dy=90;
    int first=std::max(0,int((scroller.y+scroll.get()-y)/dy)-1)*columns;
    int last=std::min(int(count),first+(int(scroller.h/dy)+3)*columns);
    for(int i=first;i<last;++i){
        auto slot=int(start)+i;
        auto& entry=entries[slot];
        int rowIdx=i/columns,colIdx=i%columns;
        Rect tile{x+dx*colIdx,y+dy*rowIdx,dx-3,dy-3};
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
    auto& entries=dest.music->result.rows;
    bool videos=entries[start].kind==yt::Kind::Video;
    int columns=std::clamp(int(w/(videos?248.f:184.f)),2,videos?5:7);
    float gap=3,pad=8;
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
        auto ink=selected?theme.onTint:theme.ink;
        groupTile(card,corners,mix(theme.low.alpha(.62f),theme.tint,n.color.unit()),n,ink);
        auto art=tile.inset(2*p);
        float radius=std::min(height*.42f,16+8*h-5*p);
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
            canvas.play(play.center(d*.82f,d*.82f),selected?morph.unit():0,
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
    bool artistPage=source.kind==yt::Kind::Channel;
    auto heroMotion=motion(r);
    auto& n=node({A::MusicOfficial,0,-1},r,L"Open in YouTube Music");
    n.disabled=!source.valid();
    n.status=caption;
    followPointer(n,r);
    auto bg=artistPage?theme.alt:theme.tint;
    auto ink=artistPage?theme.onAlt:theme.onTint;
    canvas.box(r,28,bg);canvas.mask(r,28);
    float h=n.hover.unit();
    float s=height-23,drift=reduce?0:std::clamp(scroll.get()/height,-.5f,1.f);
    Rect art{x+14,y+12,s,s};
    art=art.move(-2*n.tiltX.get(),drift*11-2*n.tiltY.get());
    canvas.form(art.inset(-24).move(17,11),ink.alpha(.09f),shape::Form::Sunny,1,17+h*36);
    if(!image.empty())albumCard(n,stableId(L"ytart:"+source.id),image,art,artistPage?s*.5f:22,drift,true);
    else{
        canvas.form(art,ink.alpha(.13f),shape::Form::Clover,1,-21+h*45);
        canvas.icon(artistPage?ic::artist:ic::album,art,s*.48f,ink,true);
    }
    auto tx=art.r()+25,tw=r.r()-tx-57;
    canvas.text(caption,{tx,r.cy()-53,tw,68},w<605?21.f:26.f,ink,755,Left,0,true,-.44f);
    canvas.text(subtitle,{tx,r.cy()+23,tw,25},14.5f,ink.alpha(.79f),550);
    if(!n.disabled)canvas.rotatingIcon(ic::open_in_new,{r.r()-55,r.y+13,44,44},22,ink,14*h);
    canvas.unmask();state(n,r,28,ink);
    return y+height+14;
}
}
