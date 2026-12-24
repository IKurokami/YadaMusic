#include "ui/app.h"
#include <numbers>

namespace pm {
namespace {
using P=yt::Page;
constexpr float tau=2*std::numbers::pi_v<float>;
float ease(float v){
    v=std::clamp(v,0.f,1.f);
    return v*v*(3-2*v);
}
struct ShapeBeat {
    shape::Form form;
    float morph,angle,x,y;
};
// Every transition passes through the same pill silhouette with zero
// derivative. Change the destination outline only at that shared keyframe.
ShapeBeat beat(double seconds,size_t order,bool still){
    constexpr shape::Form sequence[]={shape::Form::Sunny,shape::Form::Cookie,
        shape::Form::SoftSquare,shape::Form::Clover,shape::Form::Fan,shape::Form::Diamond};
    double cycles=(still?.44:seconds*.78)+(order%17)*.134;
    auto phase=float(cycles-std::floor(cycles));
    auto step=size_t(std::floor(cycles))%std::size(sequence);
    float f=float(std::fmod(cycles,6.));
    float u=.5f-.5f*std::cos(tau*phase);
    float a=-24.f+f*120.f-11.f*std::sin(tau*phase);
    return {sequence[(step+order)%std::size(sequence)],u,a,std::sin(tau*f/3),std::cos(tau*f/2)};
}
}
void App::loadingArt(Rect photo,float radius,size_t key,float alpha){
    if(photo.w<1||photo.h<1||alpha<=0)return;
    if(previewControls){
        canvas.icon(ic::music_note,photo,std::min(photo.w,photo.h)*.38f,theme.accent.alpha(alpha));
        return;
    }
    auto b=beat(clock,key%53,reduce);
    float size=std::min(photo.w,photo.h);
    auto fill=mix(theme.tint,theme.alt,.45f+.32f*b.x);
    auto ink=mix(theme.accent,theme.onAlt,.38f);
    if(radius>0)canvas.mask(photo,radius);else canvas.clip(photo);
    canvas.box(photo,0,fill.alpha(alpha));
    auto center=photo.center(.54f*size,.54f*size).move(.092f*b.x*size,.075f*b.y*size);
    canvas.form(center.inset(-.18f*size).move(.25f*size,-.21f*size),
        ink.alpha(.078f*alpha),shape::Form::Clover,1-.54f*b.morph,-b.angle*.5f);
    canvas.form(center,ink.alpha(.25f*alpha),b.form,b.morph,b.angle);
    if(size>70){
        float dot=.068f*size;
        canvas.circle(photo.cx()-.31f*size,photo.cy()+size*(.24f-.11f*b.y),
            dot*(1-.4f*b.morph),ink.alpha(.16f*alpha));
    }
    if(radius>0)canvas.unmask();else canvas.unclip();
    moving|=!reduce;
}
void App::loadingFrame(){
    auto& page=*dest.music;
    if(page.busy){
        loading.waiting=true;
        // Only guest Home shows locally ranked picks before the online shelves.
        loading.home=dest.page==Page::Home&&account.active<0&&!accountBusy&&quick.empty()&&page.result->rows.empty();
        loading.firstRow=page.result->rows.size();
        loading.progress=1;
        loading.shapes.clear();
        loading.sample=clock;
    }else if(loading.waiting){
        loading.waiting=false;
        loading.progress=loading.shapes.empty()||reduce?1.f:0.f;
    }
    if(!loading.waiting&&(reduce||loading.progress>=1))loading={};
}
void App::beginResults(){
    if(!loading.home)loading.firstControl=visible.size();
    if(loading.progress>=1||loading.firstRow)return;
    // Let the destination run normal layout now, including art requests.
    // The transient layer only controls its opacity while the slots move.
    float alpha=ease((loading.progress-.06f)/.68f);
    if(alpha<.999f){
        canvas.mask(scroller,0,alpha);
        loading.layer=true;
    }
}
void App::paintPlaceholder(const Placeholder& item,size_t order,float settle,Id image){
    float fade=1-ease((settle-.08f)/.84f);
    if(fade<=0)return;
    auto wave=beat(loading.sample,order,reduce);
    auto r=item.surface;
    auto f=item.photo;
    Color background=order%3==1?theme.alt:theme.tint;
    Color strong=order%3==1?theme.onAlt:theme.accent;
    bool row=item.kind==Placeholder::Row;
    bool feature=item.kind==Placeholder::Promo||item.kind==Placeholder::Mood;
    bool heading=item.kind==Placeholder::Heading;
    if(!heading){
        auto surface=feature?mix(theme.low,background,.72f):row?theme.low:mix(theme.low,background,.42f);
        float radius=std::min(r.h*.5f,(row?18.f:27.f)+(row?5.f:20.f)*wave.morph*(1-settle));
        canvas.box(r,radius,surface.alpha(fade));
        float d=std::min(f.w,f.h);
        float amount=wave.morph*(1-settle)+settle;
        float angle=wave.angle+settle*(90.f*std::ceil((wave.angle+16.f)/90.f)-wave.angle);
        float extent=std::lerp(row?.96f:feature?.91f:.57f,1.05f,settle);
        auto stamp=f.center(d*extent,d*extent).move(.088f*d*wave.x*(1-settle),.063f*d*wave.y*(1-settle));
        if(!row&&d>44){
            canvas.mask(r,radius);
            auto shadow=stamp.inset(-.21f*d).move(.25f*d,-.11f*d);
            canvas.form(shadow,strong.alpha(.078f*fade),shape::Form::Clover,.92f-.47f*wave.morph,-angle*.5f);
            auto satellite=stamp.center(.32f*d,.32f*d).move(-.27f*d,.25f*d);
            canvas.form(satellite,strong.alpha(.15f*fade),shape::Form::SoftSquare,1-wave.morph,-angle*.5f+40);
            canvas.form(stamp,strong.alpha((.32f+.06f*wave.y)*fade),wave.form,amount,angle);
            canvas.circle(stamp.cx()+d*.32f,stamp.cy()-.31f*d,.042f*d,strong.alpha(.31f*fade));
            // A cached cover appears inside the moving outline first. Its
            // crop converges on the live image, already drawn underneath.
            if(image&&settle>.025f&&canvas.imageSize(image)){
                canvas.maskForm(stamp,wave.form,amount,angle);
                canvas.image(image,f.inset(-.075f*d*(1-settle)),0,ease(settle*2.4f)*fade);
                canvas.unmask();
            }
            canvas.unmask();
        }else canvas.form(stamp,strong.alpha(.27f*fade),wave.form,amount,angle);
    }
    auto line=[&](Rect text,float phase,float opacity){
        if(text.w<=0||text.h<=0)return;
        float shift=phase*(1-settle);
        text.w*=.93f+.07f*shift+.07f*settle;
        text.y+=shift*1.75f;
        canvas.box(text,text.h*.5f,mix(theme.sub,strong,.33f).alpha(opacity*fade));
    };
    line(item.title,wave.x,feature?.23f:.19f);
    line(item.byline,wave.y,.116f);
}
void App::placeholder(Placeholder item){
    auto bounds=screen(item.kind==Placeholder::Heading?item.title:item.surface);
    if(bounds.b()<scroller.y||bounds.y>scroller.b()||bounds.x>scroller.r()||bounds.r()<scroller.x)return;
    paintPlaceholder(item,loading.shapes.size());
    // A local ranking may still be pending after the network transition.
    // Only the active transition owns geometry for the next frame.
    if(reduce||!loading.waiting)return;
    // Keep the last presented screen geometry. On completion it can be
    // different from the final row height, column count and scroll offset.
    for(auto* box:{&item.surface,&item.photo,&item.title,&item.byline})*box=screen(*box);
    loading.shapes.push_back(item);moving=true;
}
float App::loadingShelf(float x,float y,float w,bool quickPicks){
    Carousel pattern;pattern.configure(w,16,true);
    float dx=pattern.stride,d=dx-13;
    if(quickPicks)canvas.text(L"Quick picks",{x,y,w,39},w<620?22.f:25.f,theme.ink,710);
    else placeholder({Placeholder::Heading,{},{},{x,y+10,std::min(w*.48f,215.f),19}});
    y+=50;
    canvas.clip({x,y-4,w,d+63});
    for(int i=0;i<=pattern.columns&&i*dx<w;++i){
        Rect r{x+i*dx,y,d,d};
        float fraction=i%3==1?.82f:i%3==2?.65f:.73f;
        placeholder({Placeholder::Card,r,r,{r.x+2,r.b()+13,d*fraction,13},
            {r.x+2,r.b()+37,d*(1.28f-fraction),9}});
    }
    canvas.unclip();
    return y+d+75;
}
float App::loadingMixes(float x,float y,float w){
    bool stack=w<558;
    float width=stack?w:(w-14)*.5f;
    float h=stack?146.f:std::clamp(width*.39f,148.f,202.f);
    for(int i=0;i<2;++i){
        Rect r{x+(stack?0:i*(width+14)),y+(stack?i*(h+12):0),width,h};
        float d=std::min(width*.42f,h);
        Rect art{r.r()-d-15,r.cy()-d*.5f,d,d};
        placeholder({Placeholder::Promo,r,art,{r.x+25,r.cy()-31,r.w*.35f,25},
            {r.x+25,r.cy()+12,r.w*.26f,18}});
    }
    return y+(stack?2*h+12:h)+25;
}
float App::loadingResults(float x,float y,float w){
    auto p=dest.music->query.page;
    auto more=loading.firstRow>0;
    if(p==P::Discover||p==P::Explore){
        y=loadingShelf(x,y,w,false);
        if(!more&&screen({x,y,w,1}).y<scroller.b())y=loadingShelf(x,y,w,false);
        return y;
    }
    if(!more&&p==P::Search&&dest.music->query.filter==yt::Filter::All){
        SearchLead lead(w);
        Rect r{x,y,lead.width,lead.height};
        auto d=lead.diameter();
        placeholder({Placeholder::Promo,r,{r.r()-d-19,r.cy()-d*.5f,d,d},
            {x+23,r.cy()-30,r.w*.37f,22},{x+23,r.cy()+10,r.w*.26f,13}});
        auto left=lead.split?r.r()+15:x,top=lead.split?y:r.b()+12;
        auto width=x+w-left;
        for(int i=0;i<4;++i){
            placeholder({Placeholder::Row,{left,top,width,63},{left+11,top+9,45,45},
                {left+68,top+13,width*.43f,14},{left+68,top+38,width*.27f,10}});
            top+=68;
        }
        y=top+14;
        placeholder({Placeholder::Heading,{},{},{x,y+10,135,17}});
        y+=47;
        int cols=std::clamp(int((w+15)/180),w<333?1:2,7);
        auto step=(w+15)/cols,side=(step-15)*.875f;
        for(int j=0;j<cols;++j){
            Rect item{x+j*step,y,side,side};
            placeholder({Placeholder::Card,item,item,{item.x,item.b()+12,side*.7f,13},{item.x,item.b()+36,side*.49f,11}});
        }
        return y+side+76;
    }
    bool playlistGrid=p==P::MyPlaylists&&!dest.music->addSong;
    if(p==P::Releases||p==P::Moods||playlistGrid){
        if(!playlistGrid){
            placeholder({Placeholder::Heading,{},{},{x,y+11,std::min(185.f,w*.46f),18}});
            y+=48;
        }
        bool mood=p==P::Moods;
        int cols=playlistGrid?std::clamp(int(w/184.f),2,7):std::clamp(int(w/(mood?222.f:248.f)),2,mood?6:5);
        float gap=mood?11.f:14.f,dx=(w+gap)/cols;
        float h=mood?87.f:playlistGrid?dx-gap:(dx-gap)*9/16,dy=h+(mood?10:72);
        int rows=more?1:std::min(6,int(scroller.h/dy)+1);
        for(int i=0;i<rows*cols;++i){
            Rect tile{x+(i%cols)*dx,y+(i/cols)*dy,dx-gap,h};
            if(mood){
                auto mark=Rect{tile.r()-76,tile.cy()-32,64,64};
                placeholder({Placeholder::Mood,tile,mark,{tile.x+16,tile.cy()-6,std::max(30.f,tile.w*.36f),13}});
            }else placeholder({Placeholder::Card,tile,tile,{tile.x+2,tile.b()+12,tile.w*.75f,14},
                {tile.x+2,tile.b()+36,tile.w*.49f,10}});
        }
        return y+rows*dy;
    }
    if(p==P::Trending){
        placeholder({Placeholder::Heading,{},{},{x,y+10,152,17}});
        y+=46;x+=49;w-=49;
    }
    if(p==P::Likes&&!more)y+=54;
    int rows=more?2:std::clamp(int(scroller.h/68)+1,3,14);
    for(int i=0;i<rows;++i){
        auto r=Rect{x,y,w,63};
        float tw=std::min(419.f,w*(.37f+(i%3)*.046f));
        placeholder({Placeholder::Row,r,{x+9,y+9,44,44},{x+68,y+14,tw,13},{x+68,y+39,tw*.63f,9}});
        y+=68;
    }
    return y;
}
void App::endResults(){
    if(loading.layer){canvas.unmask();loading.layer=false;}
    if(loading.progress>=1)return;
    // The real controls have their final layout now. Pair only like kinds:
    // a short shelf must never send its spare cover across a promo panel.
    std::vector<Control*> songs,promos,quickCards;
    for(size_t j=loading.firstControl;j<visible.size();++j){
        auto* n=visible[j];
        if(n->bounds.w<8||n->bounds.h<8)continue;
        switch(n->action.type){
        case A::MusicRow:
            if(dest.page==Page::Search&&dest.music&&!loading.firstRow&&!dest.music->search.featured.empty()
                &&size_t(n->action.slot)==dest.music->search.featured.front()){
                promos.push_back(n);break;
            }
            if(n->action.slot>=0&&size_t(n->action.slot)>=loading.firstRow)songs.push_back(n);
            break;
        case A::Daily:case A::Mix:promos.push_back(n);break;
        case A::Quick:quickCards.push_back(n);break;
        default:break;
        }
    }
    size_t songIndex=0,mixIndex=0,quickIndex=0;
    bool topPicks=loading.home;
    auto take=[](const auto& list,size_t& i)->Control*{return i<list.size()?list[i++]:nullptr;};
    for(size_t i=0;i<loading.shapes.size();++i){
        auto item=loading.shapes[i];
        if(item.kind==Placeholder::Promo||item.kind==Placeholder::Heading)topPicks=false;
        auto* n=item.kind==Placeholder::Heading?nullptr:item.kind==Placeholder::Promo?take(promos,mixIndex):
            topPicks?take(quickCards,quickIndex):take(songs,songIndex);
        float delay=.015f*std::min(i,size_t(12));
        auto t=ease((loading.progress-delay)/.82f);
        if(t>=1)continue;
        auto travel=1-std::pow(1-t,3.f);
        if(n){
            Rect box=n->bounds;
            Rect photo=n->artwork.w>2?n->artwork:box;
            Rect name,sub;
            if(item.kind==Placeholder::Promo){
                auto d=std::min(box.h,box.w*.45f);
                photo={box.r()-d-9,box.cy()-d*.5f,d,d};
                name={box.x+29,box.cy()-32,box.w*.29f,23};
                sub={box.x+29,box.cy()+6,box.w*.22f,18};
            }else if(item.kind==Placeholder::Mood){
                photo={box.r()-69,box.cy()-32,64,64};
                name={box.x+17,box.cy()-7,box.w*.45f,14};
            }else if(box.w>photo.w+79&&box.h<=90){
                name={photo.r()+13,photo.cy()-13,box.w*.34f,12};
                sub={name.x,photo.cy()+10,box.w*.22f,9};
            }else{
                box=photo;
                name={photo.x+1,photo.b()+11,photo.w*.76f,13};
                sub={photo.x+1,photo.b()+35,photo.w*.53f,10};
            }
            item.surface=mix(item.surface,box,travel);
            item.photo=mix(item.photo,photo,travel);
            item.title=mix(item.title,name,travel);
            if(item.byline.w>0)item.byline=mix(item.byline,sub,travel);
        }else{
            auto shrink=[&](Rect& r){
                r=r.center(r.w*(1-.42f*t),r.h*(1-.33f*t)).move(0,-13*t);
            };
            for(auto* r:{&item.surface,&item.photo,&item.title,&item.byline})shrink(*r);
        }
        for(auto* r:{&item.surface,&item.photo,&item.title,&item.byline})*r=r->move(-offsetX,-offsetY);
        auto id=n&&item.kind==Placeholder::Card?n->action.arg:0;
        paintPlaceholder(item,i,t,id);
    }
    loading.progress=std::min(1.f,loading.progress+float(std::min(.04,dt)/.48));
    moving=true;
}
}
