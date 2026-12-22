#include "ui/app.h"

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
}
float App::homeSection(float x,float y,float w,size_t section){
    bool local=section==SIZE_MAX;
    auto& result=dest.music->result;
    auto group=local?nullptr:&result.shelves[section];
    int total=local?int(quick.size()):int(std::min(group->count,result.rows.size()-group->first));
    if(!total)return y;
    bool trackList=group&&group->trackList&&account.webSignedIn()&&!compactHome;
    auto kind=local?(total>=3?Layout::Spotlight:Layout::Chart):trackList?Layout::Chart:layoutFor(result,section);
    if(!local&&!trackList&&section>0&&total>=3){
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
    float gap=12,unit=std::clamp(w*.092f,65.f,80.f);
    // A short personalized collection should use the whole row. Determine
    // the number of occupied slots before sizing the art and its hit area.
    int cols=std::min(total,std::clamp(int((w+gap)/220),2,5));
    int limit=0;
    float height=0;
    bool narrow=w<570;
    switch(kind){
    case Layout::Chart:
        cols=std::min(total,w>=910?3:w>=555?2:1);
        if(trackList)cols=std::min(cols,(total+3)/4);
        limit=std::min(total,cols*(cols==1&&!trackList?5:4));
        if(trackList){height=std::min(limit,4)*unit-5;break;}
        height=((limit+cols-1)/cols)*unit-5;break;
    case Layout::Folders:
        limit=cols;
        height=std::clamp(w/cols*.97f,206.f,290.f);break;
    case Layout::Albums:case Layout::Portraits:
        cols=std::min(total,std::clamp(int(w/169),2,6));
        limit=cols;
        height=std::min(cols<=4?264.f:226.f,(w+gap)/cols-gap)+62;break;
    case Layout::Spotlight:
        limit=std::min(total,5);
        height=(limit-1)*unit-5;
        if(limit<4){kind=Layout::Chart;cols=1;height=limit*unit-5;}
        break;
    case Layout::Cinema:
        limit=std::min(total,narrow?3:5);
        height=std::clamp(w*.414f,213.f,365.f);break;
    case Layout::Mosaic:
        limit=std::min(total,narrow?4:6);
        cols=(limit+1)/2;
        height=std::clamp(w*.355f,210.f,318.f);break;
    }
    float bottom=y+height+80;
    if(screen({x,y,w,bottom-y}).b()<scroller.y||screen({x,y,w,1}).y>scroller.b())return bottom;
    View name=local?L"Quick picks":View(group->title);
    bool more=limit<total||(group&&group->more.valid());
    {
        auto headingMotion=motion({x,y,w,40});
        canvas.text(name,{x+1,y,w-(more?129:0),40},narrow?22.f:25.f,theme.ink,730,Left,0,false,-.42f);
        if(more){
            Action show=local?Action{A::AllPicks}:Action{A::MusicShelf,section};
            pill(show,{x+w-117,y+1,117,37},ic::arrow_forward,L"View all",theme.high,theme.ink,false,13.5f);
        }
    }
    y+=50;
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
        ItemScope rank(*this,local?rankedCard(r,id,slot,false):pose);
        if(screen(r).b()<scroller.y||screen(r).y>scroller.b())continue;
        float enter=reduce||!local?0.f:1-arrival.get();
        r=r.move(enter*(r.cx()-x-w*.5f)*.21f,enter*(15+7*i));
        auto cardMotion=motion(r);
        Action act{local?A::Quick:A::MusicRow,id,slot};
        auto& card=node(act,r,local?Str(label):Str(label)+L" · "+Str(catalogKind(e->kind)),selected);
        LiftOrigin origin(*this,card);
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
            canvas.play(mark.center(mark.w*.76f,mark.h*.76f),selected?morph.unit():0,theme.onAccent);
        };
        if(row){
            auto outline=kind==Layout::Spotlight?groups::ends(i-1,limit-1,21,6):
                trackList?groups::ends(i%4,std::min(4,limit-i/4*4),21,6):
                groups::ends(i/cols,(limit-i%cols+cols-1)/cols,21,6);
            groupCell(b,outline,mix(theme.low,theme.tint,card.color.unit()),&card,theme.ink);
            float lead=!trackList&&kind==Layout::Chart&&b.w>272?38.f:7.f;
            if(lead>10)canvas.text(std::to_wstring(i+1),{b.x,b.y,lead,b.h},16,theme.accent,735,Mid);
            float d=b.h-13;
            Rect art{b.x+lead,b.cy()-d*.5f,d,d};
            image(art,12+h*9);
            if(selected||h>.002f){
                auto a=selected?1.f:h;
                canvas.box(art,12+h*9,Color::rgb(0x060510).alpha(.49f*a));
                canvas.play(art.center(32,32),selected?morph.unit():0,Color::rgb(0xffffff).alpha(a));
            }
            float tx=art.r()+12,tw=b.r()-tx-(playable?36:10);
            titleLine(card,label,{tx,b.cy()-23,tw,24},15.5f,selected?theme.accent:theme.ink,660);
            canvas.text(byline,{tx,b.cy()+1,tw,21},13.5f,theme.sub,510);
            menu(b.r()-2,b.cy(),theme.sub);
        }else if(kind==Layout::Folders){
            // Two sleeves tuck behind the front pocket. Keep the cover
            // upright even as the backing and the tab flex on hover.
            float tab=27+h*4,lip=b.b()-67;
            canvas.box({b.x,b.y,b.w*.46f,tab+30},20,color);
            canvas.box({b.x,b.y+tab-7,b.w,b.h-tab+7},24,color);
            auto backing=mix(color,ink,.135f);
            canvas.box({b.x+9,b.y+tab+3,b.w-18,b.h-tab-18},19,backing);
            float d=std::min(b.w-39,b.h-76);
            Rect coverBox{b.cx()-d/2,lip-d+18-8*h+4*p,d,d};
            canvas.form(coverBox.inset(-3).move(5,2),ink.alpha(.2f),Form::SoftSquare,1,6+h*6);
            image(coverBox,17+h*7);
            canvas.box({b.x,lip,b.w,67},21,color);
            canvas.box({b.x,lip,b.w*.42f,40},14,color);
            float tw=b.w-(playable?53:45);
            titleLine(card,label,{b.x+14,lip+9,tw,25},16,ink,710);
            canvas.text(byline,{b.x+14,lip+33,b.w-28,22},13.5f,ink.alpha(.78f),525);
            if(playable)menu(b.r()-4,lip+23,ink);
            else canvas.rotatingIcon(ic::arrow_forward,{b.r()-39,lip+9,30,28},18,ink,-40+40*h);
            state(card,{b.x,b.y+tab-6,b.w,b.h-tab+6},23,ink,false);
        }else if(kind==Layout::Portraits||kind==Layout::Albums){
            float d=std::min(b.w,b.h-62);
            Rect art{b.cx()-d*.5f,b.y,d,d};
            if(kind==Layout::Portraits){
                canvas.form(art,color,Form::Cookie,1,7+24*h);
                image(art.inset(9-6*h),d*.5f);
            }else{
                auto sleeve=art.inset(d*.058f).move(-d*.055f,0);
                canvas.circle(art.r()-d*.395f,art.cy(),d*.395f,theme.ink);
                for(int j=0;j<3;++j)canvas.box(art.center(d*.75f,d*.75f).move(d*.105f,0).inset(j*5.f),d,theme.surface.alpha(.24f),1);
                image(sleeve.move(-5*h,0),16+10*h);
            }
            state(card,art,20,theme.ink,false);
            auto align=kind==Layout::Portraits?Mid:Left;
            float start=kind==Layout::Portraits?b.x:art.x;
            Rect caption{start+3,art.b()+6,b.r()-start-6,24};
            float measured=canvas.text(label,caption,16,theme.ink,680,align);
            if(align==Mid&&measured<caption.w)caption=caption.center(measured,caption.h);
            card.caption=screen(caption);card.captionSize=16*pose.scale;
            canvas.text(byline,{start+3,art.b()+31,b.r()-start-6,21},13,theme.sub,510,align);
        }else if(kind==Layout::Spotlight){
            float radius=31+7*h;
            canvas.box(b,radius,theme.tint);canvas.mask(b,radius);
            float d=std::min(b.w*.90f,b.h-65);
            Rect disc{b.cx()-d/2,b.y+(b.h-64-d)*.5f,d,d};
            canvas.form(disc.inset(-29),theme.onTint.alpha(.085f),Form::Sunny,1,7+h*25);
            canvas.maskForm(disc,Form::Cookie,.92f+.08f*h,-12+h*20);
            image(disc,0);canvas.unmask();
            if(playable)playMark({b.r()-64,b.y+16,48,48});
            float tw=b.w-32-(playable?27:0);
            titleLine(card,label,{b.x+17,b.b()-64,tw,29},19,theme.onTint,740);
            canvas.text(byline,{b.x+18,b.b()-35,tw,22},14,theme.onTint.alpha(.8f),530);
            canvas.unmask();state(card,b,radius,theme.onTint);
            menu(b.r()-7,b.b()-40,theme.onTint);
        }else{
            // Full-bleed poster tiles: varying aspect ratios keep video
            // thumbnails legible. The mask crops instead of stretching them.
            float radius=hero?31.f:kind==Layout::Mosaic?(i%3==0?b.h*.5f:23.f):19.f;
            radius=std::max(9.f,radius-9*p+5*h);
            canvas.mask(b,radius);
            image(b,0);
            canvas.gradient(b,0,Color::rgb(0x090719).alpha(.02f),Color::rgb(0x080412).alpha(.91f),true);
            canvas.unmask();state(card,b,radius,theme.ink);
            auto white=Color::rgb(0xffffff);
            float inset=hero?20.f:radius>=b.h*.44f?26.f:13.f;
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
