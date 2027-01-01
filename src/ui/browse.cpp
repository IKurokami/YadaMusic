#include "ui/app.h"
#include "ui/folder_motion.h"
#include "ui/record_row.h"
#include "ui/sur.h"
#include <ctime>
namespace pm {
void App::body(){
    if(!loaded&&(dest.page!=Page::Home||!dest.music)){
        // Reflect the selected destination even when SQLite is busy.
        switch(dest.page){
        case Page::Home:heading(L"Home");break;
        case Page::Queue:heading(L"Play queue");break;
        case Page::Library:heading(L"Library");break;
        case Page::Search:heading(L"Search");break;
        default:heading(L"Loading library…");break;
        }
        return;
    }
    switch(dest.page){
    case Page::Home:musicView();break;
#if YADA_FULL
    case Page::Osu:osuView();break;
#endif
    case Page::Remix:remixPanel();break;
    case Page::Settings:preferences();break;
    case Page::Plugins:pluginStore();break;
    case Page::Lyrics:lyricView();break;
    case Page::Stats:stats();break;
    case Page::Bookmarks:bookmarks();break;
    case Page::Tuner:tuner();break;
    case Page::Music:musicView();break;
    case Page::Liked:case Page::Playlists:case Page::Search:
        if((dest.page==Page::Search&&spotify.searchMode&&spotifyActive())||
           (dest.page==Page::Liked&&spotify.likedMode&&spotifyActive())||
           (dest.page==Page::Playlists&&spotify.playlistsMode&&spotifyActive())||
           (dest.music&&!dest.music->local))musicView();else library();break;
    case Page::Accounts:accounts();break;
    default:library();break;
    }
}
void App::empty(wchar_t icon,View label,View sub,Action act,View command){
    auto b=pageContent().inset(23);
    bool compact=b.h<395;
    float d=compact?65.f:112.f;
    if(dest.page==Page::Library||dest.page==Page::Search||dest.page==Page::Lyrics||
       (accountSection(dest.page)&&dest.music)){
        b.y+=compact?104:115;b.h-=compact?104:115;
    }else{b.y+=48;b.h-=48;}
    float enter=reduce?1:std::min(canvas.bigSur?1.f:nav.unit(),tabArrival.unit());
    enter=std::min(enter,entryProgress(3));
    auto r=b.center(d,d).move(0,(compact?-59.f:-68.f)+28*(1-enter));
    if(canvas.bigSur){
        canvas.icon(icon,r,d*.62f,theme.accent.alpha(enter),true);
    }else{
    canvas.form(r.inset(-4).move(-d*.44f,7),theme.alt.alpha(.57f),shape::Form::SoftSquare,.12f,-35-48*(1-enter));
    canvas.form(r.inset(-3).move(d*.42f,-4),theme.high,shape::Form::Clover,enter,18+77*enter);
    canvas.form(r,theme.tint,shape::Form::Cookie,enter,-28+enter*48);
    canvas.rotatingIcon(icon,r,d*.44f,theme.onTint,-32*(1-enter),true);
    }
    canvas.text(label,b.center(b.w,38).move(0,compact?-2.f:16.f),compact?21.f:25.f,theme.ink,710,Mid);
    canvas.text(sub,b.center(b.w,43).move(0,compact?30.f:58.f),14.5f,theme.sub,470,Mid,0,true);
    const auto actionBox=b.center(168,42).move(0,compact?79.f:115.f);
    if(act)pill(act,actionBox,ic::add,command,theme.accent,theme.onAccent);
    const float bottom=act?actionBox.b():b.cy()+(compact?52.f:80.f);
    dest.previewBottom=std::min(mainRect.h,bottom-mainRect.y+32);
}
void App::heading(View name,wchar_t icon){
    barBack=icon||(!backstack.empty()&&dest.page!=Page::Home);
    if(canvas.bigSur){
        barTitle=name;
        return;
    }
    float x=mainRect.x+24,y=pageContent().y+13;
    auto t=entryProgress(0);
    canvas.text(name,{x,y+17*(1-t),mainRect.r()-x-24,44},mainRect.w>570?28.f:24.f,theme.ink.alpha(.38f+.62f*t),730);
}
void App::row(Rect r,Id id,size_t index,bool inQueue,bool history,float progress){
    auto ptr=song(id);if(!ptr)return;auto& t=*ptr;
    bool selected=inQueue?index==playback.cursor:id==current;
    bool queueRow=inQueue&&dest.page==Page::Queue;
    bool moved=pageRows.raised==int(index);
    bool lifted=moved||(sortable()&&(int(index)==reorder.from||int(index)==reorder.settling));
    auto rowMotion=motion(r,progress,0,flow::Axis::Y,lifted||reorder.from>=0);
    QueueReveal swipe(*this,r,id,int(index),false,queueRow);
    auto& n=node({inQueue?A::Jump:A::Select,id,int(index)},r,t.label(),selected);
    LiftOrigin origin(*this,n);
    const bool artistSong=artistDetailPage()&&!inQueue;
    auto fill=mix(theme.low.alpha(.73f),theme.tint,n.color.unit());
    if(canvas.bigSur&&!lifted)fill=mix(theme.low.alpha(index%2?.55f:0.f),theme.tint,n.color.unit());
    if(artistSong&&!lifted)fill=mix(theme.low.alpha(.12f),theme.tint,n.color.unit());
    if(lifted){
        auto amount=moved?pageRows.emphasis.unit():reorder.lift.unit();
        if(!season::festive())canvas.box(r.move(0,5*amount).inset(-3*amount),20,Color::rgb(0x080816).alpha(.18f*amount));
        fill=mix(fill,selected||moved?theme.tint:theme.high,amount);
        if(queueRow)fill.a=std::lerp(fill.a,1.f,flow::smooth(amount*2));
    }
    // The search hero stands alone. Its list starts with the next song.
    int first=dest.page==Page::Search&&index>0?1:0;
    int count=dest.page==Page::Search&&!index?1:int(items.size())-first;
    int slot=reorder.from>=0&&sortable()?int(movedIndex(int(index),reorder.from,reorder.to)):int(index);
    if(queueRow){
        int split=queueSections(false).split;
        if(split>=0){
            if(slot<split)count=split;
            else{first=split;count-=split;}
        }
    }
    float lift=moved?pageRows.emphasis.unit():lifted?reorder.lift.unit():0;
    lift=std::max(lift,swipe.lift);
    auto sr=screen(r);
    auto outline=groups::clipEnds(groups::ends(slot-first,count,22,6,lift),sr.y,sr.b(),scroller.y,scroller.b(),22);
    groupCell(r,outline,fill,&n,theme.ink);
    float x=r.x+9;
    if(artistSong&&r.w>510){
        canvas.text(std::to_wstring(index+1),{x,r.y,30,r.h},13,selected?theme.accent:theme.sub,580,Mid);
        x+=38;
    }
    float size=canvas.bigSur?44.f:38.f;
    Rect thumb{x,r.cy()-size*.5f,size,size};
    auto thumbRadius=canvas.bigSur?6.f:11+8*n.select.unit()+3*n.hover.unit();
    if(artistSong&&!reduce&&r.w>380)x+=vinyl::revealRecord(canvas,n,thumb,theme.accent);
    albumCard(n,id,{},thumb,thumbRadius,0);
    if(selected&&playing){
        canvas.box(thumb,thumbRadius,Color::rgb(0).alpha(.48f));
        if(recordFrame&&meterBounds.w==0&&n.key!=peek.key){
            meterBounds=screen(thumb);meterClip=scroller;
        }else for(int i=0;i<4;++i){
            float d=reduce?10+i*2:float(13+6*std::sin(clock*10+i*2.2));
            canvas.box({thumb.cx()-9+i*5,thumb.cy()-d*.5f,3,d},2,Color::rgb(0xffffff));
        }
    }else if(n.hover.unit()>.02f){
        float a=n.hover.unit();
        canvas.box(thumb,thumbRadius,Color::rgb(0x0a0811).alpha(.39f*a));
        canvas.rotatingIcon(roomSearch()?ic::add:ic::play_arrow,thumb,21+4*a,Color::rgb(0xffffff).alpha(a),-22*(1-a),true);
    }
    x+=size+13;
    float right=r.r()-9;
    // Retire the trailing tools as the card narrows. The title and cover
    // stay together and invisible buttons cannot intercept the next press.
    float tools=swipe.lift>0?flow::smooth((r.w-319)/56):1.f;
    auto controls=visible.size();
    if(tools>0&&tools<1)canvas.mask(r,0,tools);
    if(sortable()&&tools>0){
        right-=41;
        auto& handle=button({A::Reorder,id,int(index)},{right+2,r.cy()-21,41,42},ic::drag_indicator,
            L"Drag to reorder",lifted?theme.tint:Color{},lifted?theme.onTint:theme.sub,23);
        handle.disabled=items.size()<2;
        if(lifted&&keyboard&&reorder.id==id)focus=handle.key;
    }
    const bool queueTools=!inQueue&&!roomSearch()&&!together.guest()&&!previewScope&&r.w>=(sortable()?570:510);
    bool revealTools=false;
    if(queueRow&&sortable()&&tools>0){
        right-=127;
        connected({right,r.cy()-19,123,38},{
            {{A::Up,id,int(index)},ic::keyboard_arrow_up,L"Move up",false,Tone::Row,false,1,index==0},
            {{A::Down,id,int(index)},ic::keyboard_arrow_down,L"Move down",false,Tone::Row,false,1,index+1==playback.queue.size()},
            {{A::RemoveQueue,id,int(index)},ic::close,L"Remove from queue",false,Tone::Row,false,1,
             selected&&together.guest()&&!together.status.can(lan::SkipSongs)}
        });
    }else if(!queueRow){
        right-=85;
        connected({right,r.cy()-20,85,40},{
            {{A::Like,id,int(index)},ic::favorite,t.liked?L"Unlike":L"Like",t.liked,Tone::Row},
            {{A::More,id,int(index)},canvas.bigSur?ic::more_horiz:ic::more_vert,L"Song options",false,Tone::Row}
        });
        // Swap duration for queue controls without shifting any text or buttons.
        // Negative slots distinguish library rows from queue occurrences.
        if(queueTools){
            const int source=-1-int(index);
            auto focusedRow=keyboard?byKey(focus):nullptr;
            revealTools=touching||sr.intersect(hitClip).has(mx,my)||
                (focusedRow&&focusedRow->action.arg==id&&
                 (focusedRow->action.slot==source||focusedRow->action.slot==int(index)));
            if(revealTools){
                connected({right-86,r.cy()-20,82,40},{
                    {{A::AddNext,id,source},ic::queue_play_next,L"Play next, "+t.title,false,Tone::Row},
                    {{A::Append,id,source},ic::queue_music,L"Add to queue, "+t.title,false,Tone::Row}
                });
            }
        }
    }
    if(tools>0&&tools<1){
        canvas.unmask();
        visible.resize(controls);
        right=std::lerp(r.r()-9,right,flow::smooth(tools*3));
    }
    float durationWidth=sortable()?466.f:340.f;
    if(r.w>durationWidth){
        float opacity=queueRow?flow::smooth((r.w-durationWidth)/42):1.f;
        auto stamp=right-62;
        right-=(queueTools?90:62)*flow::smooth(opacity*3);
        if(!revealTools){
            auto info=history?std::format(L"{}×",t.plays):t.duration>0?timeText(t.duration):Str{};
            canvas.text(info,{stamp,r.y,52,r.h},13,theme.sub.alpha(opacity),550,Right);
        }
    }
    if(r.w>610&&!inQueue&&!artistSong){
        float albumWidth=(right-x)*.37f;right-=albumWidth;
        canvas.text(t.album,{right,r.y,albumWidth-12,r.h},14,theme.sub);
    }
    x+=2*n.hover.unit()-n.press.unit();
    auto by=inQueue?roomCredit(index,t.artist):artistSong&&t.artist==dest.title?t.album:t.artist;
    titleLine(n,t.title,{x,r.cy()-(by.empty()?12.f:23.f),right-x-9,24},15.5f,selected?theme.onTint:theme.ink,660,canvas.typography.song);
    if(queueRow&&!together.guest()&&index>playback.cursor&&index<playback.sourceStart())
        by=by.empty()?L"Queued":L"Queued · "+by;
    if(inQueue&&together.status.live)n.status=by;
    canvas.text(by,{x,r.cy()+1,right-x-9,21},13.5f,theme.sub,480);
}
void App::list(float y,const Ids& data,bool isQueue,bool history){
    bool artistDetail=dest.page==Page::Collection&&dest.tab==Tab::Artists&&!dest.playlist;
    beginScroll(y);scope=4;
    if(artistDetail)rowsTop=y=artistPage(dest.title);
    const float stride=songStride(),rowH=stride-3;
    auto sections=isQueue&&dest.page==Page::Queue?queueSections(false):QueueSections{};
    int top=std::max(0,int((scroll.get()+scroller.y-y)/stride)-1);
    int end=std::min(int(data.size()),top+int(scroller.h/stride)+4);
    bool sorting=sortable()&&reorder.from>=0&&reorder.from<int(data.size());
    if(sections.split>=top&&sections.split<end)
        queueDivider({mainRect.x+24,y+(sections.split+pageRows.divider.get())*stride,mainRect.w-48,QueueSections::gap});
    if(sorting)groupCell({mainRect.x+24,y+sections.top(reorder.to,stride),mainRect.w-48,rowH},
        groups::ends(reorder.to,int(data.size()),22,6),theme.tint.alpha(.42f));
    if(!previewScope){pageRows.first=std::min(top,end);pageRows.end=end;}
    auto draw=[&](int i){
        Rect r{mainRect.x+24,y+sections.top(i,stride)+pageRows.offset(i)*stride,mainRect.w-48,rowH};
        if(!sorting&&pageEntry<1){
            float lag=1-entryProgress(float(i-top)+2);
            r=r.move(0,23*lag).inset(3*lag);
        }
        if(dest.page==Page::Library&&tabArrival.active()){
            float delay=.045f*std::min(i-top,6);
            r.x+=tabDirection*(1-std::clamp((tabArrival.unit()-delay)/(1-delay),0.f,1.f))*45;
        }
        if(sortable()){
            float goal=sorting?sections.top(int(movedIndex(i,reorder.from,reorder.to)),stride)-sections.top(i,stride):0;
            if(goal||reorder.neighbors.contains(i)){
                auto& shift=reorder.neighbors[i];shift.to(goal);
                tick(shift,{490,.81},.05);r.y+=shift.get();
            }
        }
        if(screen(r).b()>=scroller.y&&screen(r).y<=scroller.b())row(r,data[i],i,isQueue,history);
    };
    for(int i=top;i<end;++i){
        if((sorting&&i==reorder.from)||i==pageRows.raised)continue;
        draw(i);
    }
    if(pageRows.raised>=0&&pageRows.raised<int(data.size())&&pageRows.raised!=reorder.from)
        draw(pageRows.raised);
    if(sorting){
        auto area=scroller.intersect(pageContent());
        float cy=std::clamp(reorder.y-reorder.grab,area.y+rowH*.5f,area.b()-rowH*.5f);
        float pad=24-4*reorder.lift.unit();
        row({mainRect.x+pad,cy+scroll.get()-rowH*.5f,mainRect.w-2*pad,rowH},data[reorder.from],reorder.from,isQueue,history);
    }
    endScroll(y+sections.top(int(data.size()),stride));
}
void App::collections(float y){
    beginScroll(y);scope=4;
    bool sleeves=canvas.bigSur&&(dest.tab==Tab::Albums||dest.page==Page::Playlists);
    int col=std::max(2,int((mainRect.w-30)/(sleeves?162:canvas.bigSur?170:145)));
    bool artists=dest.page==Page::Library&&dest.tab==Tab::Artists;
    float gap=sleeves?18.f:artists?groups::gap:3.f,pad=sleeves?0.f:8.f,d=(mainRect.w-48-(col-1)*gap)/col,artSide=std::max(16.f,d-2*pad),cardH=artSide+53+2*pad,stride=cardH+gap;
    int total=int(groups.size());
    int top=std::max(0,int((scroll.get()+scroller.y-y)/stride)-1)*col;
    int end=std::min(total,top+(int(scroller.h/stride)+4)*col);
    for(int i=top;i<end;i++){
        auto& g=groups[i];
        int rowIdx=i/col,colIdx=i%col;
        Rect r{mainRect.x+24+colIdx*(d+gap),y+rowIdx*stride,d,cardH};
        float lag=std::min(i-top,9)*.042f;
        float enter=std::min(entryProgress(float(i-top)+1),std::clamp((tabArrival.unit()-lag)/(1-lag),0.f,1.f));
        r.x+=tabDirection*(1-enter)*53;r.y+=(1-enter)*18;
        auto tileMotion=motion(r,enter,float(i-top));
        View collectionName=g.title;
        if(sleeves&&collectionName.empty()){
            auto only=g.ids.size()==1?song(g.ids.front()):nullptr;
            collectionName=only?View(only->title):L"Unknown album";
        }
        auto& n=node({A::Collection,Id(i)},r,collectionName);
        LiftOrigin origin(*this,n);
        float h=n.hover.unit(),p=n.press.unit();
        int inRow=std::min(col,std::max(0,total-rowIdx*col));
        auto corners=groups::gridCell(rowIdx,colIdx,total,col,24.f,7.f+2*h-2*p);
        auto sr=screen(r);
        corners=groups::clipCorners(corners,sr.y,sr.b(),scroller.y,scroller.b(),24.f,colIdx==0,colIdx+1==inRow);
        if(artists){
            auto summary=std::format(L"{} {}",g.ids.size(),g.ids.size()==1?L"song":L"songs");
            artistTile(n,r,g.title,summary,artistPhoto(g.ids),false,corners);
            continue;
        }
        const bool folderTile=dest.page==Page::Library&&dest.tab==Tab::Folders;
        if(folderTile){
            if(keyboard&&focus==n.key)focusLayer(r,18,theme.accent,2,-2);
        }else if(sleeves)state(n,r,10,theme.ink,false);
        else groupTile(r,corners,mix(theme.low.alpha(.64f),theme.tint,n.color.unit()),n,theme.ink);
        float rad=canvas.bigSur?8.f:16+h*8;
        Rect art{r.x+pad,r.y+pad,artSide,artSide};
        if(!folderTile)art=art.inset(2*p);
        n.artwork=screen(art).intersect(hitClip);
        auto playlist=dest.page==Page::Playlists&&!g.smartId?lists.find(g.title):lists.end();
        const auto& ids=playlist!=lists.end()?playlist->second:g.ids;
        bool liftingFolder=n.key==peek.key&&!peek.parent&&peek.stack.size()==1&&
            peek.stack.back().kind==PreviewKind::Folder&&folderTile;
        if(folderTile){
            // Reuse the tile's vertical motion spring to carry the fan through
            // quick pointer changes and the hand-off to the folder preview.
            n.tiltY.to(hot==n.key||pressed==n.key||(keyboard&&focus==n.key)||(liftingFolder&&peek.shown()));
            tick(n.tiltY,{210,.87});
            folder::Pocket pocket(art,n.tiltY.unit());
            if(!canvas.solidMaterials&&!canvas.framebuffer()){
                float w=pocket.rear.w;
                canvas.glow(pocket.rear.center(w*1.35f,w*.98f).move(-.08f*w,-.10f*w),
                            Color::rgb(0x7e88ff).alpha(.19f+.09f*pocket.fan));
                canvas.glow(pocket.rear.center(w*1.14f,w*.78f).move(.15f*w,-.12f*w),
                            Color::rgb(0xff8ec0).alpha(.14f+.06f*pocket.fan));
            }
            auto back=Color::rgb(dark?0x575760:0xe1e3ed);
            canvas.box(pocket.tab,pocket.radius,back);
            canvas.gradient(pocket.rear,pocket.radius,back,Color::rgb(dark?0x303551:0xc3d2f4),true);
            if(!liftingFolder){
                int count=int(ids.size());
                int first=0;
                if(auto pos=folderPositions.find(g.title);pos!=folderPositions.end()){
                    const auto& saved=pos->second;
                    if(saved.first+3<=count&&ids[saved.first]==saved.song)first=saved.first;
                }
                for(int j=std::min(3,count)-1;j>=0;--j){
                    auto [face,angle]=pocket.sleeve(j,count);
                    folder::Turn turn(canvas,face,angle);
                    cover(ids[first+j],face,canvas.bigSur?sur::artworkRadius(face.w):pocket.radius,false,true);
                }
                folder::lip(canvas,pocket,dark);
            }
            n.artwork=screen(art);
        }else if(playlist!=lists.end()&&ids.size()>=4){
            followPointer(n,art);
            canvas.mask(art,rad);
            float half=(art.w-3)*.5f;
            for(int j=0;j<4;++j){
                Rect cell{art.x+(j%2)*(half+3),art.y+(j/2)*(half+3),half,half};
                canvas.clip(cell);
                float k=j%2?-1.f:1.f;
                cover(ids[j],cell.inset(-5).move(n.tiltX.get()*4*k,n.tiltY.get()*4*k),0);
                canvas.unclip();
            }
            canvas.unmask();
        }else if(!ids.empty())albumCard(n,ids.front(),{},art,rad,0);else{
            canvas.box(art,rad,theme.tint);animatedIcon(n,dest.tab==Tab::Folders?ic::folder:ic::queue_music,art,54,theme.onTint);
        }
        if(g.smartId){
            auto badge=Rect{art.x+7,art.y+7,27,27};
            canvas.box(badge,13.5f,Color::rgb(0x5942ce));
            canvas.icon(ic::tune,badge,18,Color::rgb(0xffffff));
        }
        if(sleeves){
            auto albumArtist=dest.tab==Tab::Albums&&!ids.empty()?song(ids.front()):nullptr;
            auto detail=albumArtist?albumArtist->artist:std::format(L"{} {}",ids.size(),ids.size()==1?L"song":L"songs");
            canvas.box(art,rad,Color::rgb(0).alpha(.18f*n.hover.unit()));
            titleLine(n,collectionName,{r.x,art.b()+5,d,21},14,theme.ink,590);
            if(g.smartId)detail=L"Smart Mix · "+detail;
            canvas.text(detail,{r.x,art.b()+25,d,19},13,theme.sub,450);
            continue;
        }
        auto label=dest.tab==Tab::Folders?fs::path(g.title).filename().wstring():g.title;
        if(label.empty()&&dest.tab==Tab::Folders)label=g.title;
        Rect caption{r.x+pad+2,r.y+pad+artSide+7,artSide-4,22};
        if(liftingFolder)n.caption=screen(caption);
        else titleLine(n,label,caption,15.5f,theme.ink,670);
        canvas.text((g.smartId?L"Smart Mix · ":L"")+std::format(L"{} {}",ids.size(),ids.size()==1?L"song":L"songs"),{r.x+pad+2,r.y+pad+artSide+30,artSide-4,20},13,theme.sub);
    }
    endScroll(y+((total+col-1)/col)*stride);
}
void App::folderLenses(size_t first){
    if(canvas.solidMaterials||pages.visible()||sidebar.active||pagePull.x||pullRefresh.active()||
       nav.unit()<.999f||backPreview||shade.entering||pages.swapping||pages.quick.unit()<1)return;
    for(size_t index=first;index<visible.size();++index){
        auto& item=*visible[index];
        if(item.action.type!=A::Collection)continue;
        folder::Pocket pocket(item.artwork,item.tiltY.unit());
        auto r=pocket.front;
        if(r.y<scroller.y||r.b()>scroller.b()||r.w<4)continue;
        if(item.key!=peek.key)
            folder::glass(canvas,pocket,dark,mx,my,std::min(tabArrival.unit(),pageEntry));
    }
}
}
