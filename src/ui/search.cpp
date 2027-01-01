// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/search_title.h"
#include "plugins/views.h"

namespace pm::spotifyui {
int searchSource();
uint8_t sourceBadgeForSlot(int slot);
int feedInserting(int domain);
float feedInsertProgress(int domain, double dt, bool reduce, bool& outAnimating);
float searchInsertFactor(int slot, int inserting, float baseT);
}

namespace pm {
namespace {
using K=yt::Kind;
using F=yt::Filter;
using G=SearchIndex;
using Form=shape::Form;

Id resultId(const yt::Entry& e){return stableId((e.track()?L"ytm:":L"ytart:")+e.id);}
Str byline(const yt::Entry& e){
    if(!e.artist.empty()&&e.artist!=e.title)return e.artist;
    if(!e.subtitle.empty()&&e.subtitle!=e.title)return e.subtitle;
    return Str(catalogKind(e.kind));
}
}
float App::searchHeading(bool local){
    float x=mainRect.x+24,y=pageContent().y+19,w=mainRect.w-48;
    bool stack=w<471,miniSource=w<576&&!stack;
    bool spSearch=spotifyActive()&&spotify.searchMode&&!local;
    const int srcMode=spotifyActive()?(local?3:spSearch?2:spotifyui::searchSource()):1;
    float sources=std::min(w-3,spotifyActive()?(miniSource?312.f:448.f):(miniSource?209.f:268.f));
    auto target=Rect{x+2,y,stack?w-3:w-sources-16,43};
    float size=w>636?31.f:26.f;
    auto& i=island;
    barBack=!backstack.empty();
    auto queryWidth=canvas.text(i.submitted,{0,0,2048,45},size,{},725);
    if(queryWidth>target.w)size=std::max(21.f,size*target.w/queryWidth);
    if(i.title.advance(target,size,725,dt,reduce))moving=true;
    if(!i.title.flying)canvas.text(i.submitted.empty()?View(L"Search"):View(i.submitted),
        target,size,theme.ink,725,Left,0,false,-size*.015f);
    if(stack)y+=48;
    if(spotifyActive()){
        connected({stack?x:x+w-sources,y+2,sources,40},{
            {{A::Spotify,Id(105),0},miniSource?wchar_t{}:ic::auto_awesome,L"All",srcMode==0,Tone::Surface,true,0.72f},
            {{A::Spotify,Id(105),1},miniSource?wchar_t{}:ic::play_circle,miniSource?L"YTM":L"YouTube Music",srcMode==1,Tone::Surface,true,1.25f},
            {{A::Spotify,Id(105),2},miniSource?wchar_t{}:plugins::views::spotifySymbol,L"Spotify",srcMode==2,Tone::Surface,true,0.88f},
            {{A::Spotify,Id(105),3},miniSource?wchar_t{}:ic::library_music,L"Library",srcMode==3,Tone::Surface,true,0.84f}
        },false,miniSource?11.5f:13.f);
    }else if(dest.music)connected({stack?x:x+w-sources,y+2,sources,40},{
        {{A::SearchSource,0},miniSource?wchar_t{}:ic::play_circle,L"YouTube Music",!local,Tone::Surface,true,1.5f},
        {{A::SearchSource,1},miniSource?wchar_t{}:ic::library_music,L"Library",local,Tone::Surface,true}
    },false,miniSource?12.5f:13.5f);
    if(local)barTools=Tools::Sort;
    y+=56;
    if(roomSearch())return roomSearchTools(x,y,w);
    if(local||spSearch)return y;
    auto& page=*dest.music;
    auto category=page.query.filter;
    auto resolved=page.result->appliedFilter.value_or(category);
    bool playlists=category==F::Playlists||category==F::Featured||category==F::Community;
    constexpr View labels[]={L"All",L"Songs",L"Videos",L"Albums",L"Artists",L"Playlists"};
    constexpr wchar_t icons[]={ic::auto_awesome,ic::music_note,ic::slideshow,ic::album,ic::artist,ic::playlist_play};
    bool compact=w<613,wrap=w<410;
    float font=w<481&&!wrap?12.25f:13.5f;
    float widths[6]{},sum=0;
    for(int j=0;j<6;++j){
        widths[j]=canvas.text(labels[j],{0,0,118,28},font,{},635)+(compact?26:49);
        sum+=widths[j]+(j?3:0);
    }
    float left=x;
    for(int j=0;j<6;++j){
        if(wrap&&j==3){y+=38;left=x;}
        bool checked=F(j)==category||(playlists&&j==int(F::Playlists));
        auto width=wrap?(w-6)/3:widths[j]*std::min(1.f,(w-15)/(sum-15));
        Rect r{left,y,width,35};
        auto& n=node({A::MusicFilter,Id(j)},r,labels[j],checked);
        float sel=n.color.unit();
        auto ink=mix(theme.sub,theme.onAccent,sel);
        int cols=wrap?3:6;
        groupTile(r,groups::grid(j/cols,j%cols,6/cols,cols,17.5f,5+2*n.hover.unit()-n.press.unit()),
                  mix(theme.low,theme.accent,sel),n,ink);
        if(!compact)animatedIcon(n,icons[j],{r.x+11,r.y,21,r.h},18,ink,checked);
        float pad=compact?2.f:34.f;
        canvas.text(labels[j],{r.x+pad,y,width-pad-(compact?2:11),35},font,ink,635,Mid);
        left=r.r()+3;
    }
    page.playlistTypes.to(playlists);
    tick(page.playlistTypes,{410,.92});
    auto u=page.playlistTypes.unit();
    if(u>.001f){
        Rect types{x,y+43,std::min(380.f,w),35};
        Rect clip{x,y+36,w,43*u};
        auto previousClip=hitClip;
        hitClip=screen(clip).intersect(hitClip);
        auto before=visible.size();
        canvas.clip(clip);
        auto optionsMotion=motion(types,u,0,flow::Axis::None);
        connected(types,{
            {{A::MusicFilter,Id(F::Featured)},0,L"Featured playlists",resolved!=F::Community},
            {{A::MusicFilter,Id(F::Community)},0,L"Community playlists",resolved==F::Community}
        },false,w<340?12.f:13.f);
        canvas.unclip();hitClip=previousClip;
        if(!playlists||u<.6f)visible.resize(before);
    }
    return y+52+43*u;
}
void App::searchHero(Rect r,size_t index,bool local,groups::Corners corners){
    auto track=local?song(items[index]):nullptr;
    if(local&&!track)return;
    auto entry=local?nullptr:&dest.music->result->rows[index];
    auto id=local?items[index]:resultId(*entry);
    bool playable=local||entry->track();
    bool artistResult=entry&&entry->kind==K::Channel;
    bool selected=playable&&id==current;
    auto slot=int(index);
    auto& label=local?track->title:entry->title;
    auto meta=local?track->artist:byline(*entry);
    if(!local&&!artistResult&&meta!=catalogKind(entry->kind))meta=Str(catalogKind(entry->kind))+L"  ·  "+meta;
    auto& n=node({local?A::Select:A::MusicRow,id,slot},r,
        local?track->label():label+L" · "+Str(catalogKind(entry->kind)),selected);
    LiftOrigin origin(*this,n);
    if(artistResult){
        artistTile(n,r,label,meta,{id,entry->image},true);
        return;
    }
    float hotness=n.hover.unit(),down=n.press.unit();
    float boost=5*hotness-6*down;
    auto adj=[&](float c){return std::max(4.f,std::min(std::min(r.w,r.h)*.5f,c+boost));};
    groups::Corners activeCorners{{adj(corners.top.leading),adj(corners.top.trailing)},
                                  {adj(corners.bottom.leading),adj(corners.bottom.trailing)}};
    bool dense=r.h<196||r.w<402;
    float pad=dense?17.f:25.f;
    float d=std::min(r.w*.408f,r.h-30);
    Rect photo{r.r()-d-std::min(24.f,r.w*.05f),r.cy()-d*.5f,d,d};
    auto ink=theme.onTint;
    auto bg=mix(theme.tint,theme.accent,.035f+.07f*hotness);
    groupClip(r,activeCorners,[&]{
        if(canvas.bigSur){
            ink=theme.ink;
            canvas.box(r,0,theme.low);
            albumCard(n,id,local?View{}:View(entry->image),photo,9,0,!local);
            return;
        }
        canvas.gradient(r,0,bg,mix(theme.tint,theme.alt,.44f));
        auto offset=reduce?0.f:photo.w*(.08f*pose.artY+.04f*hotness);
        auto halo=photo.inset(-.21f*d).move(.09f*d,offset);
        canvas.form(halo,ink.alpha(.082f),Form::Sunny,.8f,17+hotness*26+offset*.6f);
        canvas.form(photo.inset(-.065f*d).move(0,offset*.5f),theme.alt,Form::SoftSquare,
            1,-9+9*hotness);
        albumCard(n,id,local?View{}:View(entry->image),photo,d*.157f,0,!local);
    },&n);
    auto stamp=Rect{r.x+pad-1,r.y+(dense?13:21),22,24};
    canvas.rotatingIcon(local?ic::library_music:ic::auto_awesome,stamp,20,ink,-15*hotness,true);
    float tw=photo.x-r.x-pad-std::max(14.f,d*.132f);
    const uint8_t srcBadge=(!local&&spotifyActive()&&spotifyui::searchSource()==0)?spotifyui::sourceBadgeForSlot(slot):uint8_t(0);
    View topLabel=local?L"In your library":srcBadge==3?L"Top result  ·  YTM & Spotify":
        srcBadge==2?L"Top result  ·  Spotify":L"Top result";
    canvas.text(topLabel,{stamp.r()+6,stamp.y,tw-23,24},13,ink,660);
    float h=dense?37.f:43.f;
    float actionTop=r.b()-h-(dense?14:20);
    float titleTop=stamp.b()+4,room=actionTop-titleTop-30;
    auto headingText=SearchTitle::fit(canvas,label,tw,room,std::clamp(std::min(tw*.151f,r.h*.173f),20.f,38.f));
    Rect headingBox{r.x+pad,titleTop+(room-headingText.height)*.5f,tw,headingText.height};
    n.caption=screen(headingBox);n.captionSize=headingText.size*pose.scale;
    headingText.draw(canvas,label,headingBox,ink);
    canvas.text(meta,{r.x+pad+1,headingBox.b()+1,tw,22},dense?13.f:14.5f,ink.alpha(.86f),535);
    bool adding=roomSearch()&&playable;
    auto caption=adding?(together.status.can(lan::AddSongs)?L"Add to room":L"Request"):
        playable?(selected&&playing?L"Pause":L"Play"):
        entry->kind==K::Album?L"View album":entry->kind==K::Playlist?L"View playlist":L"Open";
    float capw=canvas.text(caption,{0,0,184,h},14,{},680);
    Rect go{r.x+pad,actionTop,std::min(tw,capw+54),h};
    auto goInk=theme.onAccent;
    canvas.box(go,canvas.bigSur?7:h*.5f-6*down,theme.accent);
    animatedIcon(n,adding?ic::add:playable?(selected&&playing?ic::pause:ic::play_arrow):ic::arrow_forward,
        {go.x+11+2*hotness,go.y,23,h},21,goInk,true);
    canvas.text(caption,{go.x+38,go.y,go.w-41,h},14,goInk,680);
    if(playable){
        auto left=go.r()+7;
        if(tw>=go.w+2*h+12){
            if(local)button({A::Like,id,slot},{left,go.y,h,h},ic::favorite,track->liked?L"Unlike":L"Like",ink.alpha(.09f),ink,20,99,track->liked,track->liked);
            else button({A::MusicCopyLink,0,slot},{left,go.y,h,h},ic::content_copy,L"Copy link",ink.alpha(.09f),ink,19);
            left+=h+4;
        }
        if(left+h<photo.x-3)button({local?A::More:A::MusicMore,id,slot},{left,go.y,h,h},ic::more_vert,L"Song options",ink.alpha(.09f),ink,20);
    }
    if(keyboard&&focus==n.key)groupTile(r,activeCorners,{},n,ink);
}

void App::searchTrack(Rect r,size_t index,int rank,groups::Ends outline){
    auto& entry=dest.music->result->rows[index];
    auto id=resultId(entry);
    bool selected=current==id;
    auto slot=int(index);
    auto& n=node({A::MusicRow,id,slot},r,entry.title+L" · "+Str(catalogKind(entry.kind)),selected);
    if(roomSearch())n.status=entry.artist;
    LiftOrigin origin(*this,n);
    float hover=n.hover.unit();
    auto ink=selected?theme.onTint:theme.ink;
    auto sr=screen(r);
    outline=groups::clipEnds(outline,sr.y,sr.b(),scroller.y,scroller.b(),22);
    groupCell(r,outline,mix(theme.low.alpha(.74f),theme.tint,n.color.unit()),&n,ink);
    float left=r.x+9;
    if(rank&&r.w>=416){
        canvas.text(std::to_wstring(rank),{left-3,r.y,27,r.h},13,selected?ink:theme.sub,610,Mid);
        left+=27;
    }
    Rect photo{left,r.cy()-23,entry.kind==K::Video?71.f:46.f,46};
    albumCard(n,id,entry.image,photo,canvas.bigSur?7:12+4*hover,0,true);
    if(hover>.01f||selected||roomSearch()){
        auto a=selected||roomSearch()?1.f:hover;
        canvas.box(photo,canvas.bigSur?7:12+4*hover,Color::rgb(0).alpha(.36f*a));
        canvas.rotatingIcon(roomSearch()?ic::add:selected&&playing?ic::graphic_eq:ic::play_arrow,photo,23,Color::rgb(0xffffff).alpha(a),-17*(1-a),true);
    }
    float right=r.r()-91;
    connected({right,r.cy()-20,83,40},{
        {{A::MusicCopyLink,0,slot},ic::content_copy,L"Copy link",false,Tone::Row},
        {{A::MusicMore,id,slot},ic::more_vert,L"Song options",false,Tone::Row}
    });
    if(entry.seconds&&r.w>427){
        right-=57;
        canvas.text(timeText(entry.seconds),{right,r.y,47,r.h},13,theme.sub,550,Right);
    }
    const uint8_t srcBadge=(spotifyActive()&&spotifyui::searchSource()==0)?spotifyui::sourceBadgeForSlot(slot):uint8_t(0);
    if((srcBadge==2||srcBadge==3)&&r.w>480){
        right-=24;
        Rect mark{right,r.cy()-9,18,18};
        Color bg=srcBadge==3?theme.accent.alpha(.18f):theme.ink.alpha(.08f);
        canvas.circle(mark.cx(),mark.cy(),9,bg);
        canvas.icon(plugins::views::spotifySymbol,mark,12.5f,srcBadge==3?theme.accent:theme.sub,true);
        right-=4;
    }
    auto x=photo.r()+12+hover;
    titleLine(n,entry.title,{x,r.cy()-23,right-x-9,24},15.5f,ink,665);
    auto sub=byline(entry);
    if(!entry.album.empty()&&entry.album!=entry.title&&entry.album!=sub)sub+=L"  ·  "+entry.album;
    canvas.text(sub,{x,r.cy()+1,right-x-9,21},13.5f,selected?ink:theme.sub,500);
}
void App::searchTile(Rect r,size_t index,groups::Corners corners){
    auto& e=dest.music->result->rows[index];
    auto id=resultId(e);
    auto slot=int(index);
    bool selected=e.track()&&current==id;
    auto& n=node({A::MusicRow,id,slot},r,e.title+L" · "+Str(catalogKind(e.kind)),selected);
    LiftOrigin origin(*this,n);
    auto hover=n.hover.unit(),down=n.press.unit();
    if(e.kind==K::Channel){
        artistTile(n,r,e.title,byline(e),{id,e.image},false,corners);
        return;
    }
    bool video=e.kind==K::Video;
    auto ink=selected?theme.onTint:theme.ink;
    groupTile(r,corners,mix(theme.low.alpha(canvas.bigSur?0.f:.66f),theme.tint,n.color.unit()),n,ink);
    Rect inner=r.inset(8);
    auto d=std::max(24.f,inner.h-57.f);
    auto source=Rect{inner.x,inner.y,inner.w,d};
    float radius=canvas.bigSur?8.f:std::min(d*.19f,20.f)+5*hover-4*down;
    if(canvas.bigSur){
        if(e.kind==K::Album)source=inner.center(d,d).move(0,-28.5f);
    }else if(e.kind==K::Album){
        // Give an album a visible vinyl edge without cutting the square art.
        source.w=d;
        auto disc=source.move(std::max(0.f,inner.w-d-6+6*hover),0).inset(3.f);
        canvas.circle(disc.cx(),disc.cy(),disc.w*.5f,mix(Color::rgb(0x13141c),theme.accent,.18f));
        for(float size:{.78f,.86f,.94f})
            canvas.box(disc.center(size*disc.w,size*disc.w),disc.w*.5f,Color::rgb(0xffffff).alpha(.19f),.85f);
    }else if(!video){
        canvas.box(source.inset(8).move(0,-2),14,theme.tint);
        canvas.box(source.inset(4).move(0,2),16,theme.accent.alpha(.53f));
        source.y+=6;source.h=std::max(12.f,source.h-6);
    }
    albumCard(n,id,e.image,source,radius,0,true);
    if(hover>.01f||selected){
        float a=selected?1.f:hover;
        auto playBtn=source.center(42,42).move(0,8*(1-a));
        canvas.box(playBtn,21,theme.accent.alpha(a));
        animatedIcon(n,e.track()?(selected&&playing?ic::pause:ic::play_arrow):ic::arrow_forward,
            playBtn,21,theme.onAccent.alpha(a),true);
    }
    if(video&&e.seconds>0){
        Rect time{source.r()-59,source.b()-29,51,22};
        canvas.box(time,8,Color::rgb(0).alpha(.77f));
        canvas.text(timeText(e.seconds),time,12.5f,Color::rgb(0xffffff),595,Mid);
    }
    const uint8_t srcBadge=(spotifyActive()&&spotifyui::searchSource()==0)?spotifyui::sourceBadgeForSlot(slot):uint8_t(0);
    if(!video&&(srcBadge==2||srcBadge==3)){
        Rect badge{source.x+7,source.y+7,22,22};
        canvas.circle(badge.cx(),badge.cy(),11,srcBadge==3?theme.accent.alpha(.90f):Color::rgb(0x0b0e14).alpha(.72f));
        canvas.icon(plugins::views::spotifySymbol,badge,13.5f,srcBadge==3?theme.onAccent:Color::rgb(0xffffff),true);
    }
    auto width=inner.w-(video?40:2);
    Rect caption{inner.x+1,source.b()+7,width,22};
    canvas.text(e.title,caption,15.5f,ink,680);
    n.caption=screen(caption);n.captionSize=15.5f*pose.scale;
    canvas.text(byline(e),{inner.x+1,source.b()+30,width,20},13.5f,selected?ink:theme.sub,500);
    if(video){
        button({A::MusicMore,id,slot},{inner.r()-35,source.b()+10,36,36},ic::more_vert,L"Song options",
            theme.surface.alpha(.76f),ink,19);
        button({A::MusicCopyLink,0,slot},{source.x+7,source.y+7,32,32},ic::content_copy,
            L"Copy link",Color::rgb(0x11111a).alpha(.73f),Color::rgb(0xffffff),17);
    }
}
float App::searchResults(float x,float y,float w){
    auto& page=*dest.music;
    auto& search=page.search;
    bool allResults=page.query.filter==F::All;
    auto visibleAt=[&](float yy,float h){return yy+offsetY<scroller.b()&&yy+offsetY+h>scroller.y;};
    if(allResults&&!items.empty()){
        if(visibleAt(y,63))row({x,y,w,63},items.front(),0,false,false,arrivals[0].unit());
        y+=76;
    }
    auto& hits=search.featured;
    const bool spCombined=spotifyActive()&&spotifyui::searchSource()==0;
    bool spInsertMoving=false;
    const int spInserting=spCombined?spotifyui::feedInserting(1):0;
    const float spBaseT=spCombined&&spInserting?spotifyui::feedInsertProgress(1,0,reduce,spInsertMoving):1.f;
    auto slotReveal=[&](int slot,float base){
        return spInserting?std::min(base,spotifyui::searchInsertFactor(slot,spInserting,spBaseT)):base;
    };
    if(!hits.empty()){
        SearchLead lead(w,hits.size()-1);
        Rect r{x,y,lead.width,lead.height};
        if(visibleAt(y,r.h)){
            auto animation=motion(r,slotReveal(int(hits[0]),arrivals[0].unit()));
            groups::Corners heroCorners=hits.size()==1?groups::Corners{{28,28},{28,28}}:
                lead.split?groups::Corners{{28,7},{28,7}}:groups::Corners{{28,28},{7,7}};
            searchHero(r,hits[0],false,heroCorners);
        }
        auto left=lead.split?r.r()+3:x;
        auto top=lead.split?y:r.b()+3;
        for(size_t j=1;j<hits.size();++j){
            Rect line{left,top,w+x-left,65};
            if(visibleAt(top,65)){
                auto animation=motion(line,slotReveal(int(hits[j]),arrivals[j].unit()));
                searchTrack(line,hits[j],int(j),groups::ends(int(j-1),int(hits.size()-1),22,6));
            }
            top+=68;
        }
        y=(lead.split||hits.size()==1?r.b():top-5)+19;
    }
    // Let a short visual section share a band with a second kind of result.
    // A disclosure always gets the full height it needs, including mid-flight.
    std::array<bool,G::Count> placed{};
    auto pair=[&](G::Group a,G::Group b,float left){
        if(placed[a]||placed[b]||search.groups[a].empty()||search.groups[b].empty())return;
        auto first=searchGroup(a,x,y,left);
        auto second=searchGroup(b,x+left+23,y,w-left-23);
        y=std::max(first,second);
        placed[a]=placed[b]=true;
    };
    if(allResults&&w>=840){
        auto albums=search.groups[G::Albums].size();
        float side=std::min(w*.545f,232.f*std::max(1.f,float(albums)));
        if(albums&&albums<=4)pair(G::Albums,G::Tracks,side);
        else if(!albums)pair(G::Videos,G::Tracks,w*.51f);
        auto artists=search.groups[G::Artists].size();
        if(artists&&artists<=3){
            auto left=std::min(w*.49f,230.f*artists);
            pair(G::Artists,G::Playlists,left);
            pair(G::Artists,G::Videos,left);
            pair(G::Artists,G::Albums,left);
        }
    }
    for(auto g:{G::Albums,G::Tracks,G::Videos,G::Artists,G::Playlists,G::Other}){
        if(!placed[g]&&!search.groups[g].empty())y=searchGroup(g,x,y,w);
    }
    return y;
}
float App::searchGroup(size_t g,float x,float y,float w){
    constexpr View names[]={L"Songs",L"Albums",L"Artists",L"Playlists",L"Videos",L"More results"};
    auto& page=*dest.music;
    auto& group=page.search.groups[g];
    bool allResults=page.query.filter==F::All;
    auto visibleAt=[&](float yy,float h){return yy+offsetY<scroller.b()&&yy+offsetY+h>scroller.y;};
    bool songs=g==G::Tracks,video=g==G::Videos;
    int cols=G::columns(G::Group(g),w,int(group.size()),allResults);
    float stride=(w+3)/cols,width=stride-3;
    float innerW=std::max(1.f,width-16);
    float d=video?innerW*9/16:g==G::Albums?innerW*.875f:g==G::Artists?innerW*.86f:innerW;
    float height=songs?65.f:d+73;
    float step=height+3.f;
    int count=int(group.size());
    int lines=(count+cols-1)/cols;
    int compact=allResults?std::min(lines,songs?4:1):lines;
    bool more=compact<lines;
    auto& open=page.disclosures[g];
    if(more)tick(open,{310,.91});
    float u=more?open.unit():1.f;
    if(allResults){
        if(visibleAt(y,44)){
            auto head=motion({x,y,w,40});
            canvas.text(names[g],{x+1,y,w-(more?129:1),40},23,theme.ink,720,Left,0,false,-.34f);
            if(more){
                bool expandedGroup=open.goal>.5;
                Rect target{x+w-120,y+2,120,36};
                auto caption=expandedGroup?Str(L"Show less"):std::format(L"Show all {}",count);
                auto& n=node({A::SearchExpand,g},target,caption+L" · "+Str(names[g]),expandedGroup);
                canvas.box(target,canvas.bigSur?7:18-5*n.press.unit(),theme.low);
                state(n,target,18,theme.ink);
                canvas.text(caption,{target.x+8,target.y,83,target.h},13,theme.ink,640,Mid);
                canvas.rotatingIcon(ic::expand_more,{target.r()-34,target.y,28,target.h},19,theme.ink,180*u);
            }
        }
        y+=47;
    }
    auto full=std::lerp(float(compact),float(lines),u)*step-(step-height);
    if(visibleAt(y,full)){
        auto saved=hitClip;
        bool clip=more&&u>0&&u<1;
        if(clip){
            Rect area{x-5,y-3,w+10,full+3};
            canvas.clip(area);hitClip=screen(area).intersect(saved);
        }
        auto first=std::max(0,int((scroller.y-offsetY-y)/step));
        auto last=std::min(lines,int((std::min(scroller.b()-offsetY-y,full)-1)/step)+1);
        const bool spCombined=spotifyActive()&&spotifyui::searchSource()==0;
        bool dummyAnim=false;
        const int spInserting=spCombined?spotifyui::feedInserting(1):0;
        const float spBaseT=spCombined&&spInserting?spotifyui::feedInsertProgress(1,0,reduce,dummyAnim):1.f;
        for(int line=first;line<last;++line){
            for(int col=0;col<cols;++col){
                auto j=line*cols+col;
                if(j>=count)break;
                Rect tile{x+stride*col,y+line*step,width,height};
                float baseProg=std::min(line<compact?1.f:u,arrivals[std::min(size_t(j+1),arrivals.size()-1)].unit());
                float progress=spInserting?std::min(baseProg,spotifyui::searchInsertFactor(int(group[j]),spInserting,spBaseT)):baseProg;
                auto animation=motion(tile,progress,float(j-compact*cols));
                if(songs){
                    auto inColumn=std::min(u>0?lines:compact,(count-col+cols-1)/cols);
                    searchTrack(tile,group[j],allResults?0:j+1,groups::ends(line,inColumn,22,6));
                }else{
                    int visibleLines=u>.001f?lines:compact;
                    int shownCount=std::min(count,visibleLines*cols);
                    int inRow=std::min(cols,std::max(0,shownCount-line*cols));
                    auto corners=groups::gridCell(line,col,shownCount,cols,22.f,6.f);
                    auto st=screen(tile);
                    corners=groups::clipCorners(corners,st.y,st.b(),scroller.y,scroller.b(),22.f,col==0,col+1==inRow);
                    searchTile(tile,group[j],corners);
                }
            }
        }
        if(clip){canvas.unclip();hitClip=saved;}
    }
    return y+full+19;
}
void App::searchLibrary(){
    float x=mainRect.x+24,w=mainRect.w-48;
    auto y=searchHeading(true);
    if(grouping){empty(ic::manage_search,L"Searching library…",{});return;}
    if(items.empty()){
        empty(ic::manage_search,L"No library matches",L"Try another artist or song title.");
        return;
    }
    beginScroll(y);scope=4;
    auto first=Rect{x,y,w,std::clamp(w*.34f,178.f,216.f)};
    if(first.b()+offsetY>scroller.y){
        auto animation=motion(first,arrivals[0].unit());
        searchHero(first,0,true);
    }
    y=first.b()+15;
    if(items.size()>1&&!roomSearch()){
        auto motionHeader=motion({x,y,w,41},arrivals[1].unit());
        connected({x,y,226,41},{
            {A::PlayAll,ic::play_arrow,L"Play all",false,Tone::Filled,true,1,false,true},
            {A::ShuffleAll,ic::shuffle,L"Shuffle",false,Tone::Accent,true}
        });
        canvas.text(std::format(L"{} songs",items.size()),{x+234,y,w-236,41},13,theme.sub,555,Right);
        y+=55;
    }
    auto line=std::max(0,int((scroller.y-offsetY-y)/68));
    for(size_t i=1+line;i<items.size();++i){
        float top=y+68*(i-1);
        if(top+offsetY>scroller.b())break;
        row({x,top,w,65},items[i],i,false,false,arrivals[std::min(i+1,arrivals.size()-1)].unit());
    }
    endScroll(y+68*(items.size()-1));
}
}
