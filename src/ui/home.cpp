#include "ui/home_motion.h"

#include <numbers>
namespace pm {
namespace {
constexpr float gap=3,medRatio=.62f,smallRatio=.24f;
float clamp01(float v){return std::clamp(v,0.f,1.f);}
float scatter(float progress,float order){
    // Cards at the edges start farther away and reach the grid last.
    float remaining=1-progress;
    return remaining>0?std::pow(remaining,1/(1+order*.28f)):remaining;
}
// Compute exact [left, right] spans for items at an integer M3 Expressive
// multi-browse step. Every step sums cleanly to `width` with no clipping.
void keylineBounds(float width,int total,int large,int step,int maxStep,int index,float& outL,float& outR){
    if(index<0||index>=total){outL=outR=0;return;}
    const bool hasMid=total>=large+3;
    const bool atStart=step<=0;
    const bool atEnd=step>=maxStep;
    const bool mid=!atStart&&!atEnd&&hasMid;
    const int first=atStart?0:atEnd?(total-large-2):(step-1);
    const int visible=mid?(large+3):(large+2);
    if(index<first){outL=outR=0;return;}
    if(index>=first+visible){outL=outR=width;return;}
    const float units=float(large)+medRatio+(mid?2.f:1.f)*smallRatio;
    const float gaps=float(visible-1)*gap;
    const float unitW=std::max(1.f,(width-gaps)/units);
    auto sizeAt=[&](int pos){
        if(atStart)return pos<large?unitW:pos==large?unitW*medRatio:unitW*smallRatio;
        if(atEnd)return pos==0?unitW*smallRatio:pos==1?unitW*medRatio:unitW;
        return (pos==0||pos==visible-1)?unitW*smallRatio:pos==visible-2?unitW*medRatio:unitW;
    };
    float cursor=0;
    const int local=index-first;
    for(int p=0;p<local;++p)cursor+=sizeAt(p)+gap;
    outL=cursor;
    outR=cursor+sizeAt(local);
}
}
// Material 3 Expressive Multi-browse Carousel: large hero items lead while the
// last two trailing items step down cleanly to Medium and a thin Small capsule.
// Scrolling interpolates smoothly between Start -> Mid -> End keylines.
void Carousel::configure(float width,int itemCount,bool reduce){
    count=std::max(0,itemCount);
    viewWidth=std::max(1.f,width);
    const float target=width<620?138.f:width<860?154.f:174.f;
    const int baseCols=std::max(2,int((width+gap)/(target+gap)));
    expressive=count>baseCols&&count>=3;
    float next=1.f;
    if(!expressive){
        columns=baseCols;
        maxStep=0;
        next=std::min(202.f,(width+gap)/baseCols);
        cardWidth=std::max(1.f,next-gap);
    }else{
        int ideal=int(std::round((width+gap)/(target+gap)-(medRatio+smallRatio)));
        columns=std::clamp(ideal,1,std::max(1,count-2));
        auto largeW=[&](int k){
            return (width-float(k+1)*gap)/(float(k)+medRatio+smallRatio);
        };
        while(largeW(columns)>202.f&&columns+2<count)++columns;
        while(largeW(columns)<132.f&&columns>1)--columns;
        cardWidth=std::max(1.f,largeW(columns));
        next=cardWidth+gap;
        maxStep=count>=columns+3?count-columns-1:1;
    }
    bool resized=std::abs(stride-next)>.5f&&stride>1;
    auto fraction=offset.get()/stride;
    bool last=offset.maximum()>0&&offset.goal()>=offset.maximum()-.1;
    stride=next;
    offset.bounds(std::max(0.f,float(maxStep)*stride),width,reduce);
    if(resized&&!offset.held())offset.jump(last?offset.maximum():std::round(fraction)*stride);
}
void Carousel::layout(float scrollPos,std::vector<Slot>& out)const{
    out.clear();
    if(count<=0)return;
    if(!expressive){
        float left=0;
        for(int i=0;i<count;++i){
            if(left<viewWidth+1)out.push_back({i,left,cardWidth});
            left+=stride;
        }
        return;
    }
    const float s=std::clamp(scrollPos/std::max(1.f,stride),0.f,float(maxStep));
    const int k=std::min(maxStep,std::max(0,int(std::floor(s))));
    const int k2=std::min(maxStep,k+1);
    const float t=s-float(k);
    const int first=std::max(0,(k==0?0:k==maxStep?count-columns-2:k-1)-1);
    const int last=std::min(count-1,(k2==0?columns+1:k2==maxStep?count-1:k2+columns+1)+1);
    for(int i=first;i<=last;++i){
        float l0=0,r0=0,l1=0,r1=0;
        keylineBounds(viewWidth,count,columns,k,maxStep,i,l0,r0);
        if(k==k2){l1=l0;r1=r0;}
        else keylineBounds(viewWidth,count,columns,k2,maxStep,i,l1,r1);
        float l=std::lerp(l0,l1,t),r=std::lerp(r0,r1,t);
        if(r-l>=2.f&&r>0&&l<viewWidth)out.push_back({i,l,r-l});
    }
}
void Carousel::step(int delta){
    if(offset.held())return;
    offset.advanceTo(now());snapAt=0;
    auto pos=offset.goal()/stride;
    auto current=delta>0?std::floor(pos+.001):std::ceil(pos-.001);
    offset.to((current+delta)*stride);
}
void Carousel::snap(double delay){
    if(delay>0){snapAt=now()+delay;return;}
    snapAt=0;
    if(offset.held())return;
    double pos=offset.goal();
    if(offset.phase()==ScrollMotion::Mode::Coast){
        // Let a flick travel several albums, with a finite landing distance.
        pos=offset.get()+std::clamp(offset.velocity()*.135,-3.*stride,3.*stride);
    }
    auto target=std::round(pos/stride)*stride;
    if(std::abs(pos-offset.maximum())<std::abs(target-pos))target=offset.maximum();
    offset.to(target);
}
bool Carousel::advance(double time){
    offset.advanceTo(time);
    if(snapAt&&time>=snapAt)snap();
    return offset.active()||snapAt>0;
}
Carousel* App::carousel(int section){
    if(section==-3)return &presetsRow;
    if(section==-2)return &picks;
    if(section>=0&&dest.music&&size_t(section)<dest.music->shelves.size())return &dest.music->shelves[section];
    return nullptr;
}
int App::carouselAt(float x,float y){
    if(expanded||modal||shade.active||pages.active()||searchFocus||!scroller.intersect(pageContent()).has(x,y))return -1;
    if(dest.page==Page::Remix&&presetsRow.bounds.has(x,y))return -3;
    if(picks.bounds.has(x,y)&&picks.offset.maximum()>0)return -2;
    if(dest.music&&!dest.music->local)for(size_t i=0;i<dest.music->shelves.size();++i){
        auto& row=dest.music->shelves[i];
        if(row.bounds.has(x,y)&&row.offset.maximum()>0)return int(i);
    }
    return -1;
}
void App::albumCard(Control& n,Id id,View url,Rect r,float radius,float drift,bool online,bool clipped){
    followPointer(n,r);
    // The mask and foreground buttons stay under the pointer. Artwork travels
    // with per-card parallax depth, scroll-velocity lag, and neighbor coupling.
    n.artwork=screen(r).intersect(hitClip);
    uint64_t h=uint64_t(uint32_t(n.key))^0x9e3779b97f4a7c15ull;
    h=(h^(h>>16))*0x7feb352dull;
    h=(h^(h>>15))*0x846ca68bull;
    h^=(h>>16);
    const float depthMul=0.76f+0.56f*(float(h&0xffffu)/65535.f);
    const float invMass=0.78f+0.52f*(float((h>>16)&0xffffu)/65535.f);
    const float vScroll=reduce?0.f:std::clamp(float(scroll.velocity()/2400.0),-1.f,1.f);
    const float lagY=vScroll*(invMass-1.02f)*0.55f;
    float press=n.press.unit(),hover=n.hover.unit();
    float dx=std::clamp((drift+pose.artX*.72f)*depthMul-n.tiltX.get()*(.56f*depthMul),-1.f,1.f);
    float dy=std::clamp(pose.artY*depthMul+lagY-n.tiltY.get()*(.70f*depthMul),-1.f,1.f);
    float depth=reduce?0:clamp01(std::max(std::abs(dx),std::abs(dy))+.68f*hover+press);
    float margin=std::min(30.f,std::min(r.w,r.h)*.125f);
    // Allow the filter to sample beyond the fixed outline, even at rest or
    // at fractional DPI. The shelf owns the mask for overlaid captions.
    const float bleed=canvas.bigSur&&(radius>0||clipped)?1.5f/std::max(.5f,scale*pose.scale):0;
    Rect photo=r.inset(-margin*depth-bleed);
    if(!reduce)photo=photo.move(margin*.92f*dx,margin*.92f*dy);
    if(n.key==peek.key){
        peek.image=screen(photo);
        peek.imageRadius=radius*pose.scale;
    }
    // Shelves already own a moving crop, including the partly visible ends.
    bool maskPhoto=!clipped&&(canvas.bigSur||depth>.002f)&&radius>0;
    if(maskPhoto)canvas.mask(r,radius);
    float imageRadius=clipped||maskPhoto?0.f:radius;
    if(online)musicCover(id,url,photo,imageRadius,false,true);
    else cover(id,photo,imageRadius);
    if(maskPhoto)canvas.unmask();
}
float App::shelf(float x,float y,float w,View titleText,int section){
    auto& strip=*carousel(section);
    strip.bounds={};
    auto remote=section>=0?&dest.music->result->shelves[section]:nullptr;
    int count=remote?int(std::min(remote->count,dest.music->result->rows.size()-remote->first)):int(quick.size());
    if(!count)return y;
    if(canvas.bigSur){
        // Equal pitches keep successive covers the same size throughout a
        // swipe. Retain the carousel's inertia, snap points and command IDs.
        bool feature=!remote||(dest.page==Page::Home&&section==0&&account.signedIn());
        bool trackRows=!feature&&remote&&remote->trackList;
        int rows=trackRows?std::min(4,count):1;
        const bool dense=compactHome&&dest.page==Page::Home;
        float pitch=trackRows?(dense?252.f:305.f):feature?(dense?178.f:225.f):(dense?146.f:178.f);
        int cols=std::max(trackRows?1:2,int((w+16)/pitch));
        float gutter=trackRows?22.f:16.f;
        float step=(w+gutter)/cols;
        float width=step-gutter;
        float height=trackRows?rows*58.f:feature?std::min(width*1.32f,322.f):width+50;
        int columnCount=(count+rows-1)/rows;
        strip.columns=cols;strip.count=columnCount;strip.maxStep=std::max(0,columnCount-cols);
        strip.stride=step;strip.viewWidth=w;strip.cardWidth=width;strip.expressive=false;
        strip.offset.bounds(strip.maxStep*step,w,reduce);
        float bottom=y+height+65;
        if(screen({x,y,w,bottom-y}).intersect(scroller).h<=0)return bottom;
        bool more=!remote||remote->more.valid()||strip.maxStep>0;
        float len=canvas.text(titleText,{x,y,w-120,32},19,theme.ink,710);
        if(more)button(remote?Action{A::MusicShelf,Id(section)}:Action{A::AllPicks},
            {x+std::min(len,w-120),y,30,32},ic::chevron_right,L"View all "+Str(titleText),{},theme.sub,19);
        if(strip.maxStep){
            int jump=std::max(cols-1,1);
            connected({x+w-76,y,76,32},{
                {remote?Action{A::MusicScroll,Id(section),-jump}:Action{A::Rotate,0},ic::chevron_left,L"Previous in "+Str(titleText),false,Tone::Surface,false,1,strip.offset.goal()<=.01},
                {remote?Action{A::MusicScroll,Id(section),jump}:Action{A::Rotate,1},ic::chevron_right,L"Next in "+Str(titleText),false,Tone::Surface,false,1,strip.offset.goal()>=strip.offset.maximum()-.01}
            });
        }
        y+=39;
        Rect view{x,y,w,height};
        strip.bounds=screen(view).intersect(scroller);
        if(strip.bounds.h<=0)return bottom;
        auto clip=hitClip;hitClip=hitClip.intersect(strip.bounds);
        canvas.clip(view);
        float offset=strip.offset.get();
        int first=std::max(0,int(offset/step)-1);
        for(int i=first*rows;i<std::min(count,(first+cols+3)*rows);++i){
            Rect card{x+(i/rows)*step-offset,y+(i%rows)*58,width,trackRows?56.f:height};
            if(screen(card).intersect(hitClip).w<1||screen(card).intersect(hitClip).h<1)continue;
            int slot=remote?int(remote->first)+i:i;
            auto e=remote?&dest.music->result->rows[slot]:nullptr;
            auto id=e?stableId((e->track()?L"ytm:":L"ytart:")+e->id):quick[i];
            auto t=e?nullptr:song(id);
            if(!t&&!e)continue;
            View songName=t?View(t->title):View(e->title);
            View by=t?View(t->artist):!e->artist.empty()?View(e->artist):!e->subtitle.empty()?View(e->subtitle):catalogKind(e->kind);
            auto reveal=motion(card,entryProgress(float(i/rows-first)+1),float(i/rows-first));
            auto& n=node({remote?A::MusicRow:A::Quick,id,slot},card,songName,id==current);
            LiftOrigin lift(*this,n);
            float over=n.hover.unit(),down=n.press.unit();
            Rect photo=trackRows?Rect{card.x+4,card.y+5,46,46}:Rect{card.x,card.y,width,feature?height:width};
            photo=photo.inset(down*2);
            float radius=trackRows?6.f:10.f;
            if(trackRows)state(n,card,9,theme.ink);
            else if(keyboard&&focus==n.key)focusLayer(photo,radius,theme.accent,2,2);
            // Composite art and shading together before applying coverage.
            if(feature)canvas.mask(photo,radius);
            albumCard(n,id,e?View(e->image):View{},photo,radius,0,e!=nullptr,feature);
            if(feature){
                auto black=Color::rgb(0x08080c);
                canvas.gradient({photo.x-2,photo.y+photo.h*.38f,photo.w+4,photo.h*.62f+2},0,black.alpha(0),black.alpha(.91f),true);
                float pad=width<185?10.f:14.f;
                Rect line{photo.x+pad,photo.b()-60,photo.w-pad*2,28};
                titleLine(n,songName,line,width<185?15.f:18.f,Color::rgb(0xffffff),670,canvas.typography.song);
                canvas.text(by,line.move(0,22),13,Color::rgb(0xffffff).alpha(.88f),450);
                canvas.unmask();
            }else{
                float left=trackRows?photo.r()+11:card.x;
                float top=trackRows?card.cy()-21:photo.b()+5;
                Rect line{left,top,card.r()-left-(trackRows?36.f:1.f),21};
                titleLine(n,songName,line,14,theme.ink,550,canvas.typography.song);
                canvas.text(by,line.move(0,20),13,theme.sub);
                if(trackRows)button({A::MusicMore,id,slot},{card.r()-33,card.cy()-16,32,32},ic::more_horiz,L"More options",{},theme.sub,18);
            }
            if(over>.01f||id==current){
                auto play=Rect{photo.r()-38,photo.y+9,29,29};
                if(trackRows)play=photo.center(28,28);
                float opacity=id==current?1.f:over;
                canvas.circle(play.cx(),play.cy(),play.w*.5f,Color::rgb(0).alpha(.52f*opacity));
                canvas.play(play.inset(4),id==current&&playing?1.f:0.f,Color::rgb(0xffffff).alpha(opacity));
            }
        }
        canvas.unclip();hitClip=clip;
        return bottom;
    }
    const dock::Span span(w,pageBounds(0).w-48,pageBounds(1).w-48,
                          dest.page==Page::Home&&panel.active()&&!dockOrigin.w);
    static thread_local std::vector<Carousel::Slot> slots;
    float heroW;
    if(span.t>0)home::slots(strip,span,count,reduce,slots,heroW);
    else{
        strip.configure(w,count,reduce);
        heroW=strip.cardWidth;
    }
    auto category=remote&&dest.music->result->rows[remote->first].kind==yt::Kind::Category;
    const float side=std::min(202.f,heroW);
    const float height=category?std::clamp(side*.65f,99.f,136.f):side;
    const float cardH=category?height:side+46;
    float bottom=y+cardH+61;
    if(screen({x,y,w,bottom-y}).b()<=scroller.y||y-scroll.get()>=scroller.b())return bottom;
    bool scrolling=strip.offset.maximum()>.5;
    {
        auto titleMotion=motion({x,y,w,39});
        float right=x+w;
        if(scrolling){
            int jump=std::max(strip.columns-1,1);
            right-=76;
            connected({right,y+2,76,32},{
                {remote?Action{A::MusicScroll,Id(section),-jump}:Action{A::Rotate,0},ic::chevron_left,L"Previous in "+Str(titleText),false,Tone::Surface,false,1,strip.offset.goal()<=.01},
                {remote?Action{A::MusicScroll,Id(section),jump}:Action{A::Rotate,1},ic::chevron_right,L"Next in "+Str(titleText),false,Tone::Surface,false,1,strip.offset.goal()>=strip.offset.maximum()-.01}
            });
            right-=8;
        }
        if(remote&&(remote->more.valid()||scrolling)){
            right-=84;
            pill({A::MusicShelf,Id(section)},{right,y,84,36},0,L"View all",theme.high,theme.ink,false,13);
        }
        canvas.text(titleText,{x+1,y,std::max(0.f,right-x-13),39},w<620?19.f:21.f,theme.ink,710,Left,0,false,-.36f);
    }
    y+=44;
    Rect local{x,y,w,cardH+2};
    strip.bounds=screen(local).intersect(scroller);
    if(strip.bounds.h<=0)return bottom;
    auto saved=hitClip;hitClip=hitClip.intersect(strip.bounds);
    canvas.clip(local);
    bool fadePicks=section==-2&&loading.home&&loading.progress<1;
    if(fadePicks)canvas.mask(local,0,clamp01((loading.progress-.06f)/.61f));
    float travel=strip.offset.get();
    if(span.t==0)strip.layout(travel,slots);
    const bool atStart=travel<=1.f;
    const int lastShown=slots.empty()?0:slots.back().index;
    const int firstShown=slots.empty()?0:slots.front().index;
    for(const auto& item:slots){
        int i=item.index;
        float left=x+item.x,tileW=item.w;
        float offset=(left+tileW*.5f-local.cx())/(local.w*.5f);
        float enter=!reduce&&section==-2?scatter(arrival.get(),std::abs(offset)+.08f*(i-firstShown)):0;
        left+=enter*(left+tileW*.5f-local.cx())*.54f;
        float sy=y+std::max(0.f,enter)*15;
        Rect tile=Rect{left,sy,tileW,cardH}.intersect(local);
        if(tile.w<2)continue;
        auto vertical=motion({left,sy,tileW,local.h},1,0,flow::Axis::Y,false);
        auto horizontal=motion({left,sy,tileW,cardH},1,0,flow::Axis::X,!scrolling||strip.expressive);
        int slot=remote?int(remote->first)+i:i;
        auto entry=remote?&dest.music->result->rows[slot]:nullptr;
        bool playable=!entry||entry->track();
        auto id=entry?stableId((playable?L"ytm:":L"ytart:")+entry->id):quick[i];
        auto track=entry?nullptr:song(id);
        if(!track&&!entry)continue;
        View name=entry?View(entry->title):View(track->title);
        View artistName=track?View(track->artist):!entry->artist.empty()?View(entry->artist):
            !entry->subtitle.empty()?View(entry->subtitle):catalogKind(entry->kind);
        bool selected=playable&&id==current;
        float shown=clamp01(tile.w/heroW);
        float shrink=1-shown;
        Action click{entry?A::MusicRow:A::Quick,id,slot};
        auto& card=node(click,tile,entry?Str(name)+L" · "+Str(catalogKind(entry->kind)):Str(name),selected);
        LiftOrigin origin(*this,card);
        float hover=card.hover.unit(),p=card.press.unit();
        float distance=(tile.cx()-local.cx())/(w*.5f);
        float drift=std::clamp(float(strip.offset.velocity()/2850.)+.18f*distance,-1.f,1.f);
        // Keep Large and Medium cards aligned; subtly tuck the narrow Small
        // trailing capsule so the expressive hierarchy reads at a glance.
        float smallFactor=clamp01((.52f-shown)/.30f);
        float lift=reduce?0:std::min(12.f,height*.056f)*smallFactor;
        float pillMax=std::min(28.f,tile.w*.5f);
        float outer=std::max(14.f,pillMax);
        float seam=std::lerp(6.f+2*hover-2*p,std::min(22.f,tile.w*.46f),smallFactor);
        bool edgeLead=(i==firstShown&&atStart)||(i==0);
        bool edgeTrail=(i==lastShown)||(i+1==count);
        groups::Ends outline{
            edgeLead?outer:std::min(outer,seam),
            edgeTrail?outer:std::min(outer,seam)
        };
        if(shown<.38f)outline={pillMax,pillMax};
        auto ink=selected?theme.onTint:theme.ink;
        if(entry&&entry->kind==yt::Kind::Channel){
            auto info=entry->subtitle.empty()?catalogKind(entry->kind):View(entry->subtitle);
            Rect artTile=tile;artTile.y+=lift;artTile.h=std::max(24.f,tile.h-2*lift);
            artistTile(card,artTile,name,info,{id,entry->image},false,groups::Corners{outline,outline});
            continue;
        }
        if(category){
            groups::Corners corners{outline,outline};
            Rect art=tile;art.y+=lift;art.h=std::max(24.f,tile.h-2*lift);
            Rect imageRect{art.cx()-side*.5f,art.y,side,art.h};
            imageRect.x+=(tile.cx()-imageRect.cx())*(reduce?0.f:.5f);
            groupClip(art,corners,[&]{moodArt(card,imageRect,shown>.66f?name:View{},i,false,drift);},&card);
            groupTile(art,corners,{},card,theme.ink);
            card.artwork=screen(art).intersect(hitClip);
            continue;
        }
        Rect surface=tile;
        if(smallFactor>0){
            surface.y+=lift;surface.h=std::max(32.f,tile.h-2*lift);
            // Smoothly pull the Small capsule slightly into the artwork height
            // as text fades away, giving the tail an unmistakable M3 Expressive feel.
            surface.h=std::lerp(surface.h,std::min(surface.h,height),smallFactor);
            surface.y=sy+(cardH-surface.h)*.5f;
        }
        groupCell(surface,outline,mix(theme.low.alpha(.64f),theme.tint,card.color.unit()),&card,ink,false);
        float pad=std::lerp(8.f,4.f,smallFactor);
        float inset=std::min((height-2*pad)*.24f,2.f*p+(height-2*pad)*.11f*enter);
        float artH=std::max(24.f,surface.h-46*(1.f-smallFactor)-2*(pad+inset));
        Rect visArt{surface.x+pad+inset,surface.y+pad+inset,std::max(4.f,surface.w-2*(pad+inset)),artH};
        visArt=visArt.intersect(surface);
        float base=std::min(20.f,visArt.h*.14f);
        float radius=std::min(.5f*std::min(visArt.w,visArt.h),
                              std::lerp(base,26.f,smallFactor)+hover*8-4*p+enter*side*.18f);
        if(canvas.bigSur)radius=std::min(8.f,radius);
        if(visArt.w>2&&visArt.h>2){
            canvas.mask(visArt,radius);
            float coverEdge=std::max(height-2*(pad+inset),visArt.h);
            Rect imageRect{visArt.cx()-coverEdge*.5f,visArt.cy()-coverEdge*.5f,coverEdge,coverEdge};
            imageRect.x+=std::clamp(drift*12.f*shrink,-coverEdge*.12f,coverEdge*.12f);
            albumCard(card,id,entry?View(entry->image):View{},imageRect,0,drift,bool(entry));
            canvas.unmask();card.artwork=screen(visArt).intersect(hitClip);
            if(card.key==peek.key)peek.imageRadius=radius*pose.scale;
        }
        if((playable||(entry&&entry->kind==yt::Kind::Radio))&&shown>.50f){
            float a=clamp01((shown-.50f)*3.5f)*(selected?1.f:hover);
            if(a>.002f){
                float d=39+5*hover-4*p;
                Rect play{visArt.r()-d-8,visArt.b()-d-8+(1-a)*10,d,d};
                auto fill=selected?theme.accent:theme.surface;
                auto pInk=selected?theme.onAccent:theme.ink;
                canvas.form(play,fill.alpha(.97f*a),shape::Form::Cookie,
                    std::clamp(.42f+.58f*hover+.4f*card.select.unit(),0.f,1.f),-23+hover*51);
                home::playBadge(canvas,play,selected?morph.unit():0,pInk.alpha(a));
            }
        }
        if(shown>.48f){
            bool menu=entry&&entry->track()&&shown>.86f;
            float textWidth=std::max(12.f,surface.w-2*pad-(menu?27.f:2.f));
            float a=clamp01((shown-.48f)*3.0f)*clamp01(1-1.65f*enter);
            canvas.clip(surface);
            titleLine(card,name,{surface.x+pad+1,surface.y+height-3,textWidth,22},shown<.75f?14.f:15.5f,ink.alpha(a),675);
            canvas.text(artistName,{surface.x+pad+1,surface.y+height+19,textWidth,19},shown<.75f?12.f:13.f,(selected?ink.alpha(.82f):theme.sub).alpha(a),500);
            if(menu)button({A::MusicMore,id,slot},{surface.r()-pad-28,surface.y+height-1,28,38},ic::more_vert,L"Song options",{},ink,20);
            canvas.unclip();
        }
    }
    if(fadePicks)canvas.unmask();
    canvas.unclip();hitClip=saved;
    return bottom;
}
float App::homeTop(float x,float y,float w){
#if YADA_NEW_YEAR
    if(season::festive())return newYearHome(x,y,w);
#endif
    if(canvas.bigSur){
        heading(L"Home");
        barTools=Tools::Home;
        return y-10;
    }
    SYSTEMTIME local{};GetLocalTime(&local);
    bool night=local.wHour<6||local.wHour>=18;
    View greeting=local.wHour<5?L"Good night":local.wHour<12?L"Good morning":local.wHour<18?L"Good afternoon":L"Good evening";
    const bool signedIn=account.signedIn();
    const float line=compactHome?40:52;
    float size=std::clamp((w-69)/7.6f,20.f,compactHome?25.f:32.f);
    auto drop=reduce?0.f:1-arrival.get();
    if(signedIn){
        const auto& channel=account.channels[account.active];
        Str identity=L"YouTube Music";
        if(!channel.name.empty()&&channel.name!=identity)identity+=L"  ·  "+channel.name;
        canvas.text(identity,{x+2-50*drop,y-29*drop,w-4,22},14,theme.accent,650);
        y+=22;
    }
    {
        auto greetingMotion=motion({x,y,w,line});
        float len=canvas.text(greeting,{x-50*drop,y-29*drop,w-62,line},size,theme.ink,765,Left,0,false,-.8f);
        Rect emblem{x+len+12-50*drop,y+5-29*drop,line-9,line-9};
        auto& stats=node({A::Nav,Id(Page::Stats)},emblem,L"Listening stats");
        float f=stats.hover.get()-stats.press.get();
        float arrive=reduce||canvas.bigSur?1:std::min(nav.unit(),arrival.unit());
        float u=clamp01(arrive-.68f*stats.press.unit());
        canvas.form(emblem,theme.alt,night?shape::Form::Cookie:shape::Form::Sunny,u,-85*(1-u)+29*f);
        canvas.rotatingIcon(night?ic::nights_stay:ic::wb_sunny,emblem,22,theme.onAlt,-14+f*19,true);
        if(keyboard&&focus==stats.key)canvas.box(emblem.inset(-2),24,theme.accent,2);
    }
    return y+line+4;
}
flow::Pose App::rankedCard(Rect r,Id id,int slot,bool dial){
    if(previewScope||reduce||r.w<=0||r.h<=0)return pose;
    auto& card=(dial?dialCards:pickCards)[id];
    // Only a change of rank starts a transfer. Scroll and window resize
    // stay directly attached to the viewport. Shape the new title once,
    // even when a small row takes the place of the large first pick.
    if(card.slot==slot&&!card.position.active()){card.position.place(r);return pose;}
    card.slot=slot;
    if(!card.position.follow(r,std::min(dt,1./30.),{310,.98},reduce))return pose;
    moving=true;
    auto box=card.position.get();
    auto scaleToFit=std::min({1.f,box.w/r.w,box.h/r.h});
    return pose.then({box.cx()-r.cx()*scaleToFit,box.cy()-r.cy()*scaleToFit,scaleToFit});
}
float App::localHome(float x,float y,float w){
    if(loading.home)loading.firstControl=visible.size();
    if(!quick.empty()){
        if(loading.home&&loading.progress<1)canvas.mask(scroller,0,clamp01((loading.progress-.06f)/.61f));
        y=canvas.bigSur?shelf(x,y,w,L"Top Picks for You",-2):homeSection(x,y,w,SIZE_MAX);
        if(loading.home&&loading.progress<1)canvas.unmask();
    }
    else if(grouping||(loading.home&&loading.waiting)){
        y=loadingShelf(x,y,w,true);
        return loadingMixes(x,y,w);
    }
    if(canvas.bigSur){
        if(!speedDial.empty()){
            int cols=std::max(2,int((w+16)/173));
            float step=(w+16)/cols,d=step-16;
            auto len=canvas.text(L"Recently Played",{x,y,w-68,32},19,theme.ink,710);
            button({A::Nav,Id(Page::History)},{x+len,y,32,32},ic::chevron_right,L"Listening history",{},theme.sub,19);
            y+=39;
            for(int i=0;i<std::min(cols,int(speedDial.size()));++i){
                auto id=speedDial[i];auto t=song(id);if(!t)continue;
                Rect box{x+i*step,y,d,d+47};
                if(screen(box).intersect(scroller).h<=0)continue;
                auto& n=node({A::SpeedDial,id,i},box,t->label(),id==current);
                LiftOrigin origin(*this,n);
                Rect photo{box.x,y,d,d};
                albumCard(n,id,{},photo,9,0);
                state(n,photo,9,theme.ink);
                titleLine(n,t->title,{box.x,photo.b()+5,d,21},14,theme.ink,560,canvas.typography.song);
                canvas.text(t->artist,{box.x,photo.b()+25,d,20},13,theme.sub);
            }
            y+=d+64;
        }
        // Keep local actions reachable with a row of album-backed mixes.
        canvas.text(L"Made for You",{x,y,w,32},19,theme.ink,710);
        y+=39;
        float width=(w-15)*.5f;
        for(int i=0;i<2;++i){
            Rect box{x+i*(width+15),y,width,104};
            if(screen(box).intersect(scroller).h<=0)continue;
            auto label=quick.empty()?(i?L"Search for music":L"Open library"):(i?L"Daily Mix":L"Your Mix");
            auto& n=node(quick.empty()?(i?A::Search:A::Import):(i?A::Daily:A::Mix),box,label);
            canvas.box(box,9,theme.low);
            const auto& mixSongs=i?daily:quick;
            auto art=Rect{box.x+10,y+10,84,84};
            if(!mixSongs.empty())albumCard(n,mixSongs.front(),{},art,8,0);
            else animatedIcon(n,i?ic::search:ic::add,art,29,theme.accent);
            n.artwork=screen(art);
            canvas.text(label,{art.r()+13,y+25,width-116,30},17,theme.ink,680);
            canvas.text(quick.empty()?(i?L"YouTube Music":L"On this device"):i?L"Picked for you":L"Play on shuffle",{art.r()+13,y+52,width-116,24},13,theme.sub);
            state(n,box,9,theme.ink);
        }
        return y+124;
    }
    // Keep the greeting, section labels and controls steady while only
    // the covers, captions and promo tiles crossfade out of their slots.
    bool fadePromos=loading.home&&loading.progress<1;
    if(fadePromos)canvas.mask(scroller,0,clamp01((loading.progress-.16f)/.64f));
    y=mixTiles(x,y,w);
    if(fadePromos)canvas.unmask();
    return speedDialView(x,y,w);
}
float App::mixTiles(float x,float y,float w){
    if(compactHome&&!canvas.bigSur&&dest.page==Page::Home){
        const bool any=!quick.empty();
        const bool stack=w<340;
        float width=stack?w:(w-4)*.5f;
        for(int i=0;i<2;i++){
            Rect box{x+(stack?0:i*(width+4)),y+(stack?i*48.f:0),width,44};
            if(screen(box).intersect(scroller).h<=0)continue;
            Action action=any?Action(i?A::Daily:A::Mix):i?Action(A::Search):Action(A::Nav,Id(Page::Library));
            const auto label=any?(i?L"Daily mix":L"Play your mix"):(i?L"Search for music":L"Open library");
            pill(action,box,any?(i?ic::queue_music:ic::shuffle):(i?ic::search:ic::library_music),
                 label,i?theme.tint:theme.alt,i?theme.onTint:theme.onAlt,false,14);
        }
        return y+(stack?104:56);
    }
    bool any=!quick.empty(),stack=w<home::mixStackWidth;
    float gapX=3,tile=stack?w:(w-gapX)*.5f;
    float h=stack?124.f:std::clamp(tile*.33f,126.f,168.f);
    for(int i=0;i<2;i++){
        Rect r{x+(stack?0:i*(tile+gapX)),y+(stack?i*(h+3):0),tile,h};
        float enter=reduce?0.f:scatter(arrival.get(),1.8f+.65f*i);
        r=r.move((i?1:-1)*tile*.17f*enter,enter*101);
        if(screen(r).b()<scroller.y||screen(r).y>scroller.b())continue;
        auto flow=motion(r);
        Action action=any?Action(i?A::Daily:A::Mix):i?Action(A::Search):Action(A::Nav,Id(Page::Library));
        auto& n=node(action,r,any?(i?L"Daily mix":L"Play your mix"):(i?L"Search for music":L"Open library"));
        LiftOrigin origin(*this,n);
        followPointer(n,r);
        float hover=n.hover.unit(),p=n.press.unit(),dx=n.tiltX.get(),dy=n.tiltY.get();
        float scrollDepth=reduce?0.f:std::clamp((screen(r).cy()-scroller.cy())/scroller.h,-.5f,.5f);
        auto b=r.inset(2*p);
        float seam=8+3*hover-3*p;
        auto corners=groups::gridCell(stack?i:0,stack?0:i,2,stack?1:2,32.f,seam);
        if(stack)corners=i==0?groups::Corners{{32,32},{seam,seam}}:groups::Corners{{seam,seam},{32,32}};
        auto bg=i?theme.tint:theme.alt;
        auto ink=i?theme.onTint:theme.onAlt;
        float size=std::clamp(tile*.083f,25.f,41.f);
        float pad=std::clamp(tile*.065f,19.f,32.f);
        float width=tile*.53f;
        groupClip(b,corners,[&]{
            canvas.box(b,0,bg);
            if(!i){
                float d=std::min(h*1.12f,tile*.45f);
                auto disc=b.center(d,d).move(tile*.27f+dx*7,-10+dy*6-scrollDepth*14);
                n.artwork=screen(disc).intersect(hitClip);
                canvas.form(disc.inset(-12),ink.alpha(.11f),shape::Form::Sunny,1,18+hover*35-54*enter);
                if(any){
                    canvas.maskForm(disc,shape::Form::Cookie,clamp01(1-p*.53f-enter*.51f),-12+34*hover-25*p-56*enter);
                    cover(quick[std::min<size_t>(quick.size()-1,1)],disc.inset(-6).move(-dx*4,-dy*4),0);
                    canvas.unmask();
                }else{
                    canvas.form(disc,ink.alpha(.14f),shape::Form::Clover,1,16+hover*38);
                    animatedIcon(n,ic::headphones,disc,d*.42f,ink,true);
                }
                float badge=std::min(69.f,h*.39f);
                auto fab=Rect{b.r()-badge-19,b.b()-badge*.87f-11,badge,badge}.move(-dx*6,-dy*5-5*hover);
                if(!season::festive())canvas.form(fab.inset(-4),bg,shape::Form::SoftSquare,hover,-17+hover*24+151*enter);
                canvas.form(fab,ink,shape::Form::SoftSquare,hover,-17+hover*24+151*enter);
                canvas.rotatingIcon(any?ic::shuffle:ic::library_music,fab,28+hover*3,bg,hover*15-p*34,true);
            }else{
                float side=std::min(h*.67f,tile*.255f);
                Rect top{b.r()-side-pad,b.cy()-.5f*side,side,side};
                n.artwork=screen(top).intersect(hitClip);
                if(any)for(int j=std::min(3,int(daily.size()))-1;j>=0;--j){
                    float d=side-j*3;
                    auto art=top.center(d,d).move(-j*(side*.18f+hover*4)+dx*4*(1-j),-j*5+dy*(6-j*4)+scrollDepth*(12-j*6));
                    float angle=12-j*18+hover*(7-j*7)-p*13+enter*(33-j*33);
                    if(!season::festive())canvas.form(art.inset(-3),bg,shape::Form::SoftSquare,1,angle);
                    canvas.maskForm(art,shape::Form::SoftSquare,1,angle);
                    cover(daily[j],art.inset(-d*.115f),0);
                    canvas.unmask();
                }else{
                    canvas.form(top.inset(-8),theme.accent,shape::Form::Sunny,1-p,-16+hover*33);
                    animatedIcon(n,ic::search,top,side*.45f,theme.onAccent);
                }
            }
        },&n);
        auto titleY=b.cy()-size-8;
        auto titleX=b.x+pad-3*dx;
        canvas.text(any?(i?L"Daily":L"Your"):(i?L"Find":L"Your"),{titleX,titleY,width,size+3},size,ink,820,Left,0,false,-.9f);
        canvas.text(any?L"Mix":L"music",{titleX,titleY+size*.91f,width,size+3},size,ink,820,Left,0,false,-.9f);
        auto note=any?(i?L"Picked for today":L"Play on shuffle"):(i?L"Search songs and artists":L"Open library");
        canvas.text(note,{titleX+2,titleY+size*1.99f+4,width,24},tile<330?13.f:14.5f,ink.alpha(.84f),550);
        if(i)animatedIcon(n,ic::arrow_forward,{b.r()-46+4*hover,b.b()-38,34,30},22,ink,true);
        groupTile(b,corners,{},n,ink);
    }
    return y+(stack?2*h+3:h)+25+(reduce?0.f:scatter(arrival.get(),2.5f)*106);
}
}
