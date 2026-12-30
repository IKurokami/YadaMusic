#if YADA_NEW_YEAR
#include "ui/new_year.h"
#endif
#include "ui/home_motion.h"

namespace pm {
namespace {
using K=yt::Kind;
using Form=shape::Form;
enum class Layout { Spotlight, Chart, Folders, Cinema, Portraits, Mosaic, Albums };

// Use the actual mix of objects. The same Home shelf can be a playlist
// collection on one account and a set of tracks on another.
Layout layoutFor(const yt::Result& result,size_t index){
    const auto& shelf=result.shelves[index];
    if(shelf.first>=result.rows.size())return Layout::Chart;
    int videos=0,lists=0,artists=0,albums=0;
    auto n=int(std::min(shelf.count,result.rows.size()-shelf.first));
    for(int i=0;i<n;++i){
        auto kind=result.rows[shelf.first+i].kind;
        videos+=kind==K::Video;artists+=kind==K::Channel;
        lists+=kind==K::Playlist||kind==K::Radio;albums+=kind==K::Album;
    }
    if(n<3)return Layout::Chart;
    if(artists*2>=n)return Layout::Portraits;
    if(albums*2>=n)return Layout::Albums;
    if(lists*2>=n)return Layout::Folders;
    if(videos*2>=n)return Layout::Cinema;
    auto name=lower(shelf.title);
    if(name.contains(L"trending")||name.contains(L"chart")||name.contains(L"top "))return Layout::Chart;
    return index%2?Layout::Spotlight:Layout::Mosaic;
}
struct SectionGrid {
    Layout kind;
    int cols,limit;
    float width,unit,height;
    Rect cell(float x,float y,int i,bool trackList)const{
        constexpr float gap=3;
        const float w=width;
        const bool narrow=w<570;
        const bool hero=i==0&&(kind==Layout::Spotlight||kind==Layout::Cinema);
        const bool row=kind==Layout::Chart||(kind==Layout::Spotlight&&!hero);
        Rect r{x,y,w,height};
        if(kind==Layout::Spotlight){
            float split=w*(narrow?.414f:.455f);
            if(hero)r.w=split-gap;
            else r={x+split,y+(i-1)*unit,w-split,unit-3};
        }else if(kind==Layout::Cinema){
            float split=w*(narrow?.61f:.503f);
            if(hero)r.w=split-gap;
            else{
                int sideCols=(limit<=3)?1:2;
                float dx=(w-split+gap)/sideCols,dy=(height+gap)*.5f;
                r={x+split+(i-1)%sideCols*dx,y+(i-1)/sideCols*dy,dx-gap,dy-gap};
                if(limit==4&&i==3)r.w=w-split;
            }
        }else if(kind==Layout::Mosaic){
            int line=i%2,at=i/2,count=(limit+1-line)/2;
            float dy=(height+gap)/2;
            float dx=(w+gap)/count,shift=dx*(line?-.26f:.26f);
            r={x+at*dx+(at?shift:0),y+line*dy,dx-gap,dy-gap};
            if(!at)r.w+=shift;
            if(at==count-1)r.w-=shift;
        }else if(trackList){
            auto dx=(w+gap)/cols;
            r={x+i/4*dx,y+i%4*unit,dx-gap,unit-3};
        }else{
            auto dx=(w+gap)/cols;
            r={x+i%cols*dx,y+i/cols*unit,dx-gap,row?unit-3:height};
            if(row&&i==limit-1&&i%cols+1<cols)r.w=x+w-r.x;
        }
        return r;
    }
};
SectionGrid measureSection(Layout kind,int total,bool trackList,float w,bool dense){
    if(dense){
        // Keep the text column usable alongside the 34-DIP cover and menu.
        const int cols=std::min(total,std::clamp(int((w+3)/195),1,7));
        const int limit=std::min(total,cols*4);
        constexpr float stride=48;
        return {Layout::Chart,cols,limit,w,stride,((limit+cols-1)/cols)*stride-3};
    }
    float gap=3,unit=std::clamp(w*.079f,56.f,66.f);
    // A short personalized collection should use the whole row. Determine
    // the number of occupied slots before sizing the art and its hit area.
    int cols=std::min(total,std::clamp(int((w+gap)/192),2,6));
    int limit=0;
    float height=0;
    bool narrow=w<570;
    switch(kind){
    case Layout::Chart:
        cols=std::min(total,w>=810?3:w>=500?2:1);
        if(trackList)cols=std::min(cols,(total+3)/4);
        limit=std::min(total,cols*(cols==1&&!trackList?5:4));
        if(trackList){height=std::min(limit,4)*unit-5;break;}
        height=((limit+cols-1)/cols)*unit-5;break;
    case Layout::Folders:
        limit=cols;
        height=std::clamp(w/cols*.92f,178.f,244.f);break;
    case Layout::Albums:case Layout::Portraits:
        cols=std::min(total,std::clamp(int(w/145),2,8));
        limit=cols;
        height=std::min(cols<=4?220.f:196.f,(w+gap)/cols-gap)+62;break;
    case Layout::Spotlight:
        limit=std::min(total,5);
        height=(limit-1)*unit-5;
        if(limit<4){kind=Layout::Chart;cols=1;height=limit*unit-5;}
        break;
    case Layout::Cinema:
        limit=std::min(total,narrow?3:5);
        height=std::clamp(w*.36f,188.f,310.f);break;
    case Layout::Mosaic:
        limit=std::min(total,narrow?4:6);
        cols=(limit+1)/2;
        height=std::clamp(w*.31f,185.f,272.f);break;
    }
    return {kind,cols,limit,w,unit,height};
}
}
float App::homeSection(float x,float y,float w,size_t section){
    bool local=section==SIZE_MAX;
    auto& result=*dest.music->result;
    auto group=local?nullptr:&result.shelves[section];
    int total=local?int(quick.size()):int(std::min(group->count,result.rows.size()-group->first));
    if(!total)return y;
    const bool dense=compactHome&&!canvas.bigSur&&dest.page==Page::Home;
    bool trackList=group&&group->trackList&&account.webSignedIn()&&!dense;
    auto kind=dense?Layout::Chart:local?(total>=3?Layout::Spotlight:Layout::Chart):trackList?Layout::Chart:layoutFor(result,section);
    if(!dense&&!local&&!trackList&&section>0&&total>=3){
        // Alternate within a run of like shelves. A run of three playlist
        // shelves should have a pocket on each side of the record sleeves.
        size_t run=1;
        while(run<=section&&kind==layoutFor(result,section-run))++run;
        if(run%2==0){
            if(kind==Layout::Folders)kind=Layout::Albums;
            else if(kind==Layout::Albums)kind=Layout::Folders;
            else if(kind==Layout::Mosaic)kind=Layout::Spotlight;
            else if(kind==Layout::Cinema)kind=Layout::Chart;
            else if(kind==Layout::Chart)kind=Layout::Spotlight;
            else kind=Layout::Mosaic;
        }
    }
    const dock::Span span(w,pageBounds(0).w-48,pageBounds(1).w-48,panel.active()&&!dockOrigin.w);
    const auto wide=measureSection(kind,total,trackList,span.wide,dense);
    const auto side=span.t>0?measureSection(kind,total,trackList,span.side,dense):wide;
    kind=wide.kind;
    const auto& activeGrid=span.t<.5f?wide:side;
    const int cols=activeGrid.cols,limit=activeGrid.limit;
    const bool narrow=w<570;
    const float height=span.blend(wide.height,side.height);
    float bottom=y+height+(dense?45:62);
    if(screen({x,y,w,bottom-y}).b()<scroller.y||screen({x,y,w,1}).y>scroller.b())return bottom;
    View name=local?L"Quick picks":View(group->title);
    bool more=limit<total||(group&&group->more.valid());
    {
        const float header=dense?32:40;
        auto headingMotion=motion({x,y,w,header});
        canvas.text(name,{x+1,y,w-(more?98:0),header},dense?17.f:narrow?19.f:21.f,theme.ink,730,Left,0,false,-.42f);
        if(more){
            Action show=local?Action{A::AllPicks}:Action{A::MusicShelf,section};
            pill(show,{x+w-86,y+1,86,dense?30.f:37.f},0,L"View all",theme.high,theme.ink,false,13.5f);
        }
    }
    y+=dense?35:44;
    for(int i=0;i<limit;++i){
        int slot=local?i:int(group->first)+i;
        auto e=local?nullptr:&result.rows[slot];
        bool playable=local||e->track();
        auto id=local?quick[slot]:stableId((playable?L"ytm:":L"ytart:")+e->id);
        auto t=local?song(id):nullptr;
        if(local&&!t)continue;
        auto label=local?View(t->title):View(e->title);
        auto byline=local?View(t->artist):!e->artist.empty()?View(e->artist):
            !e->subtitle.empty()?View(e->subtitle):catalogKind(e->kind);
        auto url=local?View{}:View(e->image);
        bool selected=playable&&id==current;
        bool hero=i==0&&(kind==Layout::Spotlight||kind==Layout::Cinema);
        bool row=kind==Layout::Chart||(kind==Layout::Spotlight&&!hero);
        // Keep shared cells on a continuous path. Rows which wrap at the
        // breakpoint fade through the gap rather than crossing other songs.
        auto from=wide.cell(x,y,i,trackList),to=side.cell(x,y,i,trackList);
        bool wrap=kind==Layout::Chart&&!trackList&&wide.cols!=side.cols&&i>=std::min(wide.cols,side.cols);
        bool extra=i>=std::min(wide.limit,side.limit);
        float opacity=1;
        Rect r=mix(from,to,span.t);
        if(extra||wrap){
            bool leaving=span.t<.5f;
            opacity=flow::smooth(std::abs(span.t-.5f)*2);
            if(opacity<.01f)continue;
            r=leaving?from:to;
            float pitch=span.blend((wide.width+3)/wide.cols,(side.width+3)/side.cols);
            if(kind==Layout::Chart||kind==Layout::Albums||kind==Layout::Portraits||kind==Layout::Folders){
                r.x=x+(trackList?i/4:i%cols)*pitch;
                r.w=std::min(pitch-3,x+w-r.x);
                if(r.w<96)continue;
                opacity*=flow::smooth((r.w-96)/54);
            }else{
                r.x=x+(r.x-x)*w/activeGrid.width;
                r.w*=w/activeGrid.width;
            }
        }
        ItemScope rank(*this,local?rankedCard(r,id,slot,false):pose);
        if(screen(r).b()<scroller.y||screen(r).y>scroller.b())continue;
        float enter=reduce||!local?0.f:1-arrival.get();
        r=r.move(enter*(r.cx()-x-w*.5f)*.21f,enter*(15+7*i));
        home::CellFade fade(canvas,r,opacity);
        auto cardMotion=motion(r);
        Action act{local?A::Quick:A::MusicRow,id,slot};
        auto& card=node(act,r,local?Str(label):Str(label)+L" · "+Str(catalogKind(e->kind)),selected);
        LiftOrigin origin(*this,card);
        // Portraits occupy the same cells as their neighbours, including
        // the offset rows in a mosaic and the sides of a spotlight.
        auto portrait=[&](groups::Corners corners){
            if(!e||e->kind!=yt::Kind::Channel)return false;
            auto info=e->subtitle.empty()?catalogKind(e->kind):View(e->subtitle);
            artistTile(card,r,label,info,{id,url},false,corners);
            return true;
        };
        auto h=card.hover.unit(),p=card.press.unit();
        auto b=r.inset(1.7f*p);
        auto color=i%3==0?theme.tint:i%3==1?theme.alt:mix(theme.high,theme.accent,.16f);
        auto ink=i%3==0?theme.onTint:i%3==1?theme.onAlt:theme.ink;
        auto menu=[&](float right,float cy,Color fg){
            if(!playable)return;
            button({local?A::More:A::MusicMore,id,slot},{right-32,cy-19,32,38},ic::more_vert,L"Song options",{},fg,20);
        };
        auto image=[&](Rect art,float radius){
            albumCard(card,id,url,art,radius,0,!local);
        };
        auto playMark=[&](Rect mark){
            canvas.form(mark,theme.accent,Form::Cookie,.54f+.46f*h,-16+28*h);
            home::playBadge(canvas,mark,selected?morph.unit():0,theme.onAccent);
        };
        if(row){
            auto sb=screen(b);
            groups::Corners corners{};
            if(kind==Layout::Spotlight){
                auto outline=groups::clipEnds(groups::ends(i-1,limit-1,24,6),sb.y,sb.b(),scroller.y,scroller.b(),24);
                corners={{7.f,outline.leading},{7.f,outline.trailing}};
            }else if(trackList){
                int rowIdx=i%4,colIdx=i/4,colCount=std::min(4,limit-colIdx*4);
                int rows=(std::min(limit,4));
                int topCols=(limit+rows-1)/rows;
                int rowCols=(limit-rowIdx+rows-1)/rows;
                bool isBottom=rowIdx+1==colCount;
                corners={
                    {rowIdx==0&&colIdx==0?22.f:6.f,rowIdx==0&&colIdx+1==topCols?22.f:6.f},
                    {isBottom&&colIdx==0?22.f:6.f,isBottom&&colIdx+1==rowCols?22.f:6.f}
                };
                corners=groups::clipCorners(corners,sb.y,sb.b(),scroller.y,scroller.b(),22.f,colIdx==0,colIdx+1==rowCols);
            }else{
                int rowIdx=i/cols,colIdx=i%cols;
                int inRow=std::min(cols,std::max(0,limit-rowIdx*cols));
                corners=groups::gridCell(rowIdx,colIdx,limit,cols,22.f,6.f);
                if(cols==1){
                    auto outline=groups::ends(i,limit,22,6);
                    corners={{outline.leading,outline.leading},{outline.trailing,outline.trailing}};
                }
                corners=groups::clipCorners(corners,sb.y,sb.b(),scroller.y,scroller.b(),22.f,colIdx==0,colIdx+1==inRow);
            }
            if(portrait(corners))continue;
            groupTile(b,corners,mix(theme.low,theme.tint,card.color.unit()),card,theme.ink);
            float lead=dense?5.f:!trackList&&kind==Layout::Chart?7.f+31*flow::smooth((b.w-268)/18):7.f;
            if(lead>10)canvas.text(std::to_wstring(i+1),{b.x,b.y,lead,b.h},16,theme.accent,735,Mid);
            float d=b.h-(dense?10:13);
            Rect art{b.x+lead,b.cy()-d*.5f,d,d};
            image(art,canvas.bigSur?7:12+h*9);
            if(selected||h>.002f){
                auto a=selected?1.f:h;
                canvas.box(art,canvas.bigSur?7:12+h*9,Color::rgb(0x060510).alpha(.49f*a));
                canvas.play(art.center(32,32),selected?morph.unit():0,Color::rgb(0xffffff).alpha(a));
            }
            float tx=art.r()+(dense?8:12),tw=b.r()-tx-(playable?36:10);
            titleLine(card,label,{tx,b.cy()-(dense?20:23),tw,dense?21.f:24.f},dense?14.f:15.5f,selected?theme.accent:theme.ink,660);
            canvas.text(byline,{tx,b.cy()+1,tw,dense?18.f:21.f},dense?12.f:13.5f,theme.sub,510);
            menu(b.r()-2,b.cy(),theme.sub);
        }else if(kind==Layout::Folders){
            // Group folder cards horizontally while keeping each tab silhouette crisp.
            auto outline=groups::ends(i,limit,24.f,7.f+2*h-2*p);
            if(portrait({outline,outline}))continue;
            groupCell(b,outline,mix(theme.low.alpha(.58f),theme.tint,card.color.unit()),&card,theme.ink,false);
            auto inner=b.inset(8);
            float tab=23+h*3,lip=inner.b()-63;
            canvas.box({inner.x,inner.y,inner.w*.46f,tab+26},17,color);
            canvas.box({inner.x,inner.y+tab-6,inner.w,inner.h-tab+6},20,color);
            auto backing=mix(color,ink,.135f);
            canvas.box({inner.x+8,inner.y+tab+3,inner.w-16,inner.h-tab-16},16,backing);
            float d=std::min(inner.w-32,inner.h-72);
            Rect coverBox{inner.cx()-d/2,lip-d+16-7*h+3*p,d,d};
            if(!season::festive())canvas.form(coverBox.inset(-3).move(4,2),ink.alpha(.2f),Form::SoftSquare,1,6+h*6);
            image(coverBox,15+h*6);
            canvas.box({inner.x,lip,inner.w,63},18,color);
            canvas.box({inner.x,lip,inner.w*.42f,36},12,color);
            float tw=inner.w-(playable?50:42);
            titleLine(card,label,{inner.x+12,lip+8,tw,24},15.5f,ink,710);
            canvas.text(byline,{inner.x+12,lip+31,inner.w-24,20},13.f,ink.alpha(.78f),525);
            if(playable)menu(inner.r()-3,lip+21,ink);
            else canvas.rotatingIcon(ic::arrow_forward,{inner.r()-36,lip+8,28,26},18,ink,-40+40*h);
        }else if(kind==Layout::Portraits||kind==Layout::Albums){
            auto outline=groups::ends(i,limit,24.f,7.f+2*h-2*p);
            if(portrait({outline,outline}))continue;
            auto cardInk=selected?theme.onTint:theme.ink;
            groupCell(b,outline,mix(theme.low.alpha(.62f),theme.tint,card.color.unit()),&card,cardInk,false);
            auto inner=b.inset(9);
            float d=std::min(inner.w,inner.h-54);
            Rect art{inner.cx()-d*.5f,inner.y,d,d};
            {
                auto sleeve=art.inset(d*.058f).move(-d*.055f,0);
                canvas.circle(art.r()-d*.395f,art.cy(),d*.395f,theme.ink);
                for(int j=0;j<3;++j)canvas.box(art.center(d*.75f,d*.75f).move(d*.105f,0).inset(j*5.f),d,theme.surface.alpha(.24f),1);
                image(sleeve.move(-4*h,0),14+8*h);
            }
            float start=art.x;
            Rect caption{start+2,art.b()+6,inner.r()-start-4,23};
            canvas.text(label,caption,15.5f,cardInk,680);
            card.caption=screen(caption);card.captionSize=15.5f*pose.scale;
            canvas.text(byline,{start+2,art.b()+29,inner.r()-start-4,20},13,selected?cardInk.alpha(.82f):theme.sub,510);
        }else if(kind==Layout::Spotlight){
            groups::Corners corners{{28.f,7.f},{28.f,7.f}};
            if(portrait(corners))continue;
            float d=std::min(b.w*.90f,b.h-65);
            Rect disc{b.cx()-d/2,b.y+(b.h-64-d)*.5f,d,d};
            groupClip(b,corners,[&]{
#if YADA_NEW_YEAR
                if(season::festive()){
                    canvas.gradient(b,0,dark?Color::rgb(0x193368):Color::rgb(0xffedc5),theme.tint,true);
                    float radius=d*.5f;
                    for(int side:{-1,1}){
                        float x0=disc.cx()+side*(radius+25),y0=disc.cy()+side*radius*.39f;
                        newyear::burst(canvas,x0,y0,side<0?24.f:16.f,.43f,theme.accent.alpha(.77f),15,h*.46f);
                        canvas.circle(x0-6,y0-radius*.37f,1.6f,theme.accent.alpha(.7f));
                        canvas.circle(x0+12,y0+radius*.38f,1.2f,theme.accent.alpha(.64f));
                    }
                }else
#endif
                {
                    canvas.box(b,0,theme.tint);
                    canvas.form(disc.inset(-29),theme.onTint.alpha(.085f),Form::Sunny,1,7+h*25);
                }
                canvas.maskForm(disc,Form::Cookie,.92f+.08f*h,-12+h*20);
                image(disc,0);canvas.unmask();
            },&card);
            if(playable)playMark({b.r()-64,b.y+16,48,48});
            float tw=b.w-32-(playable?27:0);
            titleLine(card,label,{b.x+17,b.b()-64,tw,29},19,theme.onTint,740);
            canvas.text(byline,{b.x+18,b.b()-35,tw,22},14,theme.onTint.alpha(.8f),530);
            groupTile(b,corners,{},card,theme.onTint);
            menu(b.r()-7,b.b()-40,theme.onTint);
        }else{
            // Full-bleed poster tiles grouped with rounded outer corners and tight inner seams.
            float seam=7.f+2*h-2*p;
            groups::Corners corners{{28,28},{28,28}};
            if(kind==Layout::Cinema){
                if(hero)corners={{28,seam},{28,seam}};
                else{
                    int sideCols=limit<=3?1:2;
                    int sideRows=(limit-1+sideCols-1)/sideCols;
                    int sr=(i-1)/sideCols,sc=(i-1)%sideCols;
                    bool fullLast=limit==4&&i==3;
                    corners={{sr==0&&sideCols==1?seam:seam,sr==0&&(fullLast||sc+1==sideCols)?28:seam},
                             {seam,sr+1==sideRows&&(fullLast||sc+1==sideCols)?28:seam}};
                }
            }else if(kind==Layout::Mosaic){
                int line=i%2,at=i/2,rowCount=(limit+1-line)/2;
                corners={{line==0&&at==0?28:seam,line==0&&at+1==rowCount?28:seam},
                         {line==1&&at==0?28:seam,line==1&&at+1==rowCount?28:seam}};
            }
            if(portrait(corners))continue;
            groupClip(b,corners,[&]{
                image(b,0);
                canvas.gradient(b,0,Color::rgb(0x090719).alpha(.02f),Color::rgb(0x080412).alpha(.91f),true);
            },&card);
            groupTile(b,corners,{},card,theme.ink);
            auto white=Color::rgb(0xffffff);
            float inset=hero?20.f:14.f;
            float tw=b.w-inset-(playable?37:inset);
            auto ty=b.b()-(hero?72:55);
            titleLine(card,label,{b.x+inset,ty,tw,hero?33.f:24.f},hero?22.f:15.f,white,720);
            canvas.text(byline,{b.x+inset,ty+(hero?33:23),tw,21},hero?15.f:12.5f,white.alpha(.85f),520);
            menu(b.r()-6,ty+18,white);
            if(playable&&(hero||selected))playMark({b.x+16,b.y+15,45,45});
        }
    }
    return bottom;
}
}
