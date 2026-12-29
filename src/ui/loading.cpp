#if YADA_NEW_YEAR
#include "ui/new_year.h"
#endif
#include "ui/home_motion.h"
#include <numbers>

namespace pm {
namespace {
using P=yt::Page;

float ease(float v){
    v=std::clamp(v,0.f,1.f);
    return v*v*(3-2*v);
}
float easeOut(float v){
    v=std::clamp(v,0.f,1.f);
    float inv=1.f-v;
    return 1.f-inv*inv*inv;
}
constexpr float tau=2*std::numbers::pi_v<float>;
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
PageContent::Placeholder::Kind classifyControl(const Control& n,bool featured){
    if(featured||n.action.type==A::Daily||n.action.type==A::Mix)return PageContent::Placeholder::Promo;
    const auto& r=n.unclipped.w>1?n.unclipped:n.bounds;
    if(r.h<=94.f&&r.w>r.h*1.9f){
        if(n.artwork.w>1&&n.artwork.cx()>r.cx())return PageContent::Placeholder::Mood;
        return PageContent::Placeholder::Row;
    }
    return PageContent::Placeholder::Card;
}
}
void App::loadingArt(Rect photo,float radius,size_t key,float alpha){
    if(photo.w<1||photo.h<1||alpha<=0)return;
    if(canvas.bigSur){
        float blend=reduce?.3f:.3f+.12f*std::sin(float(std::fmod(clock,6.283185307))*3+float(key%7));
        canvas.box(photo,radius,mix(theme.low,theme.high,blend).alpha(alpha));
        return;
    }
    if(previewControls){
        canvas.icon(ic::music_note,photo,std::min(photo.w,photo.h)*.38f,theme.accent.alpha(alpha));
        return;
    }
#if YADA_NEW_YEAR
    if(season::festive()){
        if(radius>0)canvas.mask(photo,radius);else canvas.clip(photo);
        canvas.box(photo,0,theme.low.alpha(alpha));
        newyear::loading(canvas,photo,theme.accent.alpha(alpha),clock,key,reduce);
    }else
#endif
    {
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
    }
    if(radius>0)canvas.unmask();else canvas.unclip();
    moving|=!reduce;
}
void App::loadingFrame(){
    auto& page=*dest.music;
    if(page.busy&&!page.replacing){
        if(!loading.waiting)loading.started=clock;
        loading.waiting=true;
        // Only guest Home shows locally ranked picks before the online shelves.
        loading.home=dest.page==Page::Home&&account.active<0&&!accountBusy&&quick.empty()&&page.result->rows.empty();
        loading.firstRow=page.result->rows.size();
        loading.progress=1;
        loading.shapes.clear();
        loading.sample=clock;
        loading.originScroll=scroll.get();
        loading.originWidth=scroller.w;
    }else if(loading.waiting){
        loading.waiting=false;
        bool instant=reduce||loading.shapes.empty()||clock-loading.started<.08;
        loading.started=clock;
        loading.progress=instant?1.f:.25f;
    }else if(loading.progress<1){
        // Use elapsed time so slow frames cannot stretch the reveal.
        loading.progress=std::min(1.f,.25f+float((clock-loading.started)/.20));
    }
    if(!loading.waiting&&(reduce||loading.progress>=1))loading={};
}
void App::beginResults(){
    if(!loading.home)loading.firstControl=visible.size();
    if(loading.progress>=1||loading.firstRow)return;
    // Fade the real content in smoothly while matching skeletons settle over it.
    float alpha=ease(loading.progress/.72f);
    if(alpha<.999f){
        canvas.mask(scroller,0,alpha);
        loading.layer=true;
    }
}
void App::paintPlaceholder(const Placeholder& item,size_t order,float settle,Id image){
    float fade=1-ease((settle-.05f)/.88f);
    if(fade<=0)return;
    // Smoothly decelerate the morph phase from loading.sample instead of
    // freezing abruptly the instant the network response arrives.
    auto line=[&](Rect text,float phase,float opacity,Color strong){
        if(text.w<=0||text.h<=0)return;
        float shift=phase*(1-settle);
        text.w*=.94f+.06f*shift+.06f*settle;
        text.y+=shift*1.4f;
        canvas.box(text,text.h*.5f,mix(theme.sub,strong,.33f).alpha(opacity*fade));
    };
    double liveTime=reduce?loading.sample:loading.sample+.26*double(easeOut(settle));
#if YADA_NEW_YEAR
    if(season::festive()){
        float shimmer=reduce?0:std::sin(float(std::fmod(liveTime,6.283185307)*4)-order*.65f);
        auto strong=theme.accent;
        bool feature=item.kind==Placeholder::Promo||item.kind==Placeholder::Mood;
        if(item.kind!=Placeholder::Heading){
            auto r=item.surface;
            float radius=std::min(r.h*.5f,item.kind==Placeholder::Row?17.f:24.f);
            canvas.box(r,radius,mix(theme.low,theme.high,.34f+.17f*shimmer).alpha(fade));
            canvas.mask(r,radius);
            newyear::loading(canvas,item.photo,strong.alpha(fade),liveTime,order,reduce);
            if(image&&settle>.04f&&canvas.imageSize(image))
                canvas.image(image,item.photo,12,ease(settle*2.2f)*fade);
            canvas.unmask();
        }
        line(item.title,shimmer,feature?.23f:.19f,strong);
        line(item.byline,-shimmer,.116f,strong);
    }else
#endif
    if(canvas.bigSur){
        float pulse=reduce?0:std::sin(float(std::fmod(liveTime,6.283185307))*3-order*.41f);
        if(item.kind!=Placeholder::Heading){
            const auto photo=item.photo;
            auto tone=mix(theme.low,theme.high,.46f+.24f*pulse);
            if(item.kind==Placeholder::Promo||item.kind==Placeholder::Mood)
                canvas.box(item.surface,10,theme.low.alpha(fade));
            if(photo.w>0&&photo.h>0){
                float radius=sur::artworkRadius(std::min(photo.w,photo.h));
                if(!image||settle<=.04f||!canvas.image(image,photo,radius,ease(settle*2.2f)*fade))
                    canvas.box(photo,radius,tone.alpha(fade));
            }
        }
        line(item.title,pulse,.15f,theme.sub);
        line(item.byline,-pulse,.10f,theme.sub);
    }else{
        auto wave=beat(liveTime,order,reduce);
        auto r=item.surface;
        auto f=item.photo;
        Color background=order%3==1?theme.alt:theme.tint;
        Color strong=order%3==1?theme.onAlt:theme.accent;
        bool row=item.kind==Placeholder::Row;
        bool feature=item.kind==Placeholder::Promo||item.kind==Placeholder::Mood;
        bool heading=item.kind==Placeholder::Heading;
        if(!heading){
            auto surface=feature?mix(theme.low,background,.72f):row?theme.low:mix(theme.low,background,.42f);
            float radius=std::min(r.h*.5f,(row?18.f:24.f)+(row?4.f:16.f)*wave.morph*(1-settle));
            canvas.box(r,radius,surface.alpha(fade));
            float d=std::min(f.w,f.h);
            float amount=wave.morph*(1-settle)+settle;
            float angle=wave.angle+settle*(90.f*std::ceil((wave.angle+16.f)/90.f)-wave.angle);
            float extent=std::lerp(row?.96f:feature?.91f:.58f,1.02f,settle);
            auto stamp=f.center(d*extent,d*extent).move(.075f*d*wave.x*(1-settle),.054f*d*wave.y*(1-settle));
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
                if(image&&settle>.04f&&canvas.imageSize(image)){
                    canvas.maskForm(stamp,wave.form,amount,angle);
                    canvas.image(image,f.inset(-.06f*d*(1-settle)),0,ease(settle*2.2f)*fade);
                    canvas.unmask();
                }
                canvas.unmask();
            }else canvas.form(stamp,strong.alpha(.27f*fade),wave.form,amount,angle);
        }
        line(item.title,wave.x,feature?.23f:.19f,strong);
        line(item.byline,wave.y,.116f,strong);
    }
}
void App::placeholder(Placeholder item){
    auto bounds=screen(item.kind==Placeholder::Heading?item.title:item.surface);
    if(bounds.b()<scroller.y||bounds.y>scroller.b()||bounds.x>scroller.r()||bounds.r()<scroller.x)return;
    paintPlaceholder(item,loading.shapes.size());
    // A local ranking may still be pending after the network transition.
    // Only the active transition owns geometry for the next frame.
    if(reduce||!loading.waiting)return;
    // Keep the last presented screen geometry relative to the current scroll.
    for(auto* box:{&item.surface,&item.photo,&item.title,&item.byline})*box=screen(*box);
    loading.shapes.push_back(item);moving=true;
}
float App::loadingShelf(float x,float y,float w,bool quickPicks){
    Carousel pattern;
    const dock::Span span(w,pageBounds(0).w-48,pageBounds(1).w-48,
                          dest.page==Page::Home&&panel.active()&&!dockOrigin.w);
    std::vector<Carousel::Slot> slots;
    float d;
    home::slots(pattern,span,16,true,slots,d);
    d=std::min(232.f,d);
    float cardH=d+46;
    if(quickPicks)canvas.text(L"Quick picks",{x,y,w,39},w<620?22.f:25.f,theme.ink,710);
    else placeholder({Placeholder::Heading,{},{},{x,y+10,std::min(w*.48f,215.f),19}});
    y+=50;
    canvas.clip({x,y-4,w,cardH+12});
    for(const auto& item:slots){
        float shown=std::clamp(item.w/std::max(1.f,d),0.f,1.f);
        float smallFactor=std::clamp((.52f-shown)/.30f,0.f,1.f);
        float h=std::lerp(cardH,d,smallFactor);
        float top=y+(cardH-h)*.5f;
        Rect r{x+item.x,top,item.w,h};
        Rect photo{r.x,r.y,r.w,std::min(d,h)};
        float fraction=item.index%3==1?.82f:item.index%3==2?.65f:.73f;
        Rect titleRect=shown>.48f?Rect{r.x+4,r.y+d+8,std::max(12.f,(r.w-8)*fraction),13}:Rect{};
        Rect byline=shown>.48f?Rect{r.x+4,r.y+d+29,std::max(10.f,(r.w-8)*(1.28f-fraction)),9}:Rect{};
        placeholder({Placeholder::Card,r,photo,titleRect,byline});
    }
    canvas.unclip();
    return y+cardH+22;
}
float App::loadingMixes(float x,float y,float w){
    bool stack=w<home::mixStackWidth;
    constexpr float gapX=3.f;
    float width=stack?w:(w-gapX)*.5f;
    float h=stack?146.f:std::clamp(width*.39f,148.f,202.f);
    for(int i=0;i<2;i++){
        Rect r{x+(stack?0:i*(width+gapX)),y+(stack?i*(h+3):0),width,h};
        float d=std::min(width*.42f,h);
        Rect art{r.r()-d-15,r.cy()-d*.5f,d,d};
        placeholder({Placeholder::Promo,r,art,{r.x+25,r.cy()-31,r.w*.35f,25},
            {r.x+25,r.cy()+12,r.w*.26f,18}});
    }
    return y+(stack?2*h+3:h)+25;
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
    // Collect real loaded controls and classify them by visual shape so a
    // skeleton never leaps across unrelated sections or morphs Card <-> Row.
    struct Target {
        Control* control{};
        Placeholder::Kind kind{};
        Rect box{},photo{};
    };
    std::vector<Target> targets;
    targets.reserve(visible.size()-std::min(visible.size(),loading.firstControl));
    for(size_t j=loading.firstControl;j<visible.size();++j){
        auto* n=visible[j];
        auto box=n->unclipped.w>1?n->unclipped:n->bounds;
        if(box.w<8||box.h<8||n->bounds.w<4||n->bounds.h<4)continue;
        bool featured=false;
        switch(n->action.type){
        case A::MusicRow:
            if(dest.page==Page::Search&&dest.music&&!loading.firstRow&&!dest.music->search.featured.empty()
                &&size_t(n->action.slot)==dest.music->search.featured.front())featured=true;
            else if(n->action.slot<0||size_t(n->action.slot)<loading.firstRow)continue;
            break;
        case A::Daily:case A::Mix:case A::Quick:break;
        default:continue;
        }
        auto photo=n->artwork.w>2?n->artwork:box;
        targets.push_back({n,classifyControl(*n,featured),box,photo});
    }

    const float scrollShift=loading.originScroll-scroll.get();
    const bool allowMorph=!reduce&&std::abs(scroller.w-loading.originWidth)<=24.f&&std::abs(scrollShift)<=160.f;
    const float maxDist=std::clamp(std::min(scroller.w,scroller.h)*.26f,132.f,228.f);

    // Greedy closest-pair matching strictly within the same visual kind and
    // a bounded spatial radius. Nearby items glide seamlessly into place;
    // mismatched or far-off skeletons dissolve calmly in-place instead.
    std::vector<int> match(loading.shapes.size(),-1);
    if(allowMorph&&!targets.empty()&&!loading.shapes.empty()){
        struct Pair {
            size_t shape{},target{};
            float cost{};
        };
        std::vector<Pair> pairs;
        for(size_t i=0;i<loading.shapes.size();++i){
            const auto& s=loading.shapes[i];
            if(s.kind==Placeholder::Heading)continue;
            float scx=s.surface.cx(),scy=s.surface.cy()+scrollShift;
            for(size_t j=0;j<targets.size();++j){
                const auto& tgt=targets[j];
                if(tgt.kind!=s.kind)continue;
                if(loading.home&&tgt.control->action.type!=A::Quick&&s.kind==Placeholder::Card&&s.surface.cy()<scroller.cy())continue;
                float dx=tgt.box.cx()-scx;
                float dy=(tgt.box.cy()-scy)*1.35f; // prefer same-row alignment
                float dist=std::hypot(dx,dy);
                if(dist>maxDist)continue;
                float sizeDiff=std::abs(tgt.box.w-s.surface.w)+std::abs(tgt.box.h-s.surface.h);
                if(sizeDiff>std::max(s.surface.w,s.surface.h)*1.35f)continue;
                pairs.push_back({i,j,dist+sizeDiff*.35f});
            }
        }
        std::ranges::sort(pairs,{},&Pair::cost);
        std::vector<bool> usedShape(loading.shapes.size()),usedTarget(targets.size());
        for(const auto& p:pairs){
            if(usedShape[p.shape]||usedTarget[p.target])continue;
            usedShape[p.shape]=true;
            usedTarget[p.target]=true;
            match[p.shape]=int(p.target);
        }
    }

    const float viewW=std::max(1.f,scroller.w),viewH=std::max(1.f,scroller.h);
    for(size_t i=0;i<loading.shapes.size();++i){
        auto item=loading.shapes[i];
        // Keep skeletons anchored to the scrolled content coordinate frame.
        if(scrollShift!=0){
            for(auto* r:{&item.surface,&item.photo,&item.title,&item.byline})*r=r->move(0,scrollShift);
        }
        // Spatial top-left diagonal stagger rather than raw vector index.
        const auto& anchor=item.kind==Placeholder::Heading?item.title:item.surface;
        float normY=std::clamp((anchor.cy()-scroller.y)/viewH,0.f,1.f);
        float normX=std::clamp((anchor.cx()-scroller.x)/viewW,0.f,1.f);
        float delay=.12f*std::clamp(normY*.72f+normX*.28f,0.f,1.f);
        float localT=std::clamp((loading.progress-delay)/(1.f-delay),0.f,1.f);
        if(localT>=1.f)continue;
        float t=ease(localT);
        float travel=easeOut(localT);
        int matchedIdx=match[i];
        Id id=0;
        if(matchedIdx>=0){
            const auto& tgt=targets[matchedIdx];
            Rect box=tgt.box;
            Rect photo=tgt.photo;
            Rect name,sub;
            if(item.kind==Placeholder::Promo){
                auto d=std::min(box.h,box.w*.45f);
                photo={box.r()-d-9,box.cy()-d*.5f,d,d};
                name={box.x+29,box.cy()-32,box.w*.29f,23};
                sub={box.x+29,box.cy()+6,box.w*.22f,18};
            }else if(item.kind==Placeholder::Mood){
                photo={box.r()-69,box.cy()-32,64,64};
                name={box.x+17,box.cy()-7,box.w*.45f,14};
            }else if(item.kind==Placeholder::Row){
                name={photo.r()+13,photo.cy()-13,std::min(item.title.w,std::max(40.f,box.r()-photo.r()-48)),12};
                sub={name.x,photo.cy()+10,std::min(item.byline.w,name.w*.75f),9};
            }else{
                name={box.x+4,photo.b()+10,std::max(0.f,std::min(item.title.w,box.w-8)),13};
                sub={box.x+4,photo.b()+31,std::max(0.f,std::min(item.byline.w,box.w-8)),10};
            }
            item.surface=mix(item.surface,box,travel);
            item.photo=mix(item.photo,photo,travel);
            if(item.title.w>0)item.title=mix(item.title,name,travel);
            if(item.byline.w>0)item.byline=mix(item.byline,sub,travel);
            if(item.kind==Placeholder::Card)id=tgt.control->action.arg;
        }else if(item.kind!=Placeholder::Heading){
            // Calm in-place settle without leaping upward or shrinking sharply.
            float shrink=1.f-.06f*t;
            auto settleRect=[&](Rect& r){
                if(r.w<=0||r.h<=0)return;
                r=r.center(r.w*shrink,r.h*shrink);
            };
            settleRect(item.surface);
            settleRect(item.photo);
            settleRect(item.title);
            settleRect(item.byline);
        }
        for(auto* r:{&item.surface,&item.photo,&item.title,&item.byline})*r=r->move(-offsetX,-offsetY);
        paintPlaceholder(item,i,t,id);
    }
    moving=true;
}
}
