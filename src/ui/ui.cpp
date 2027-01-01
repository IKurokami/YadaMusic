#include "ui/sur.h"
#include "ui/sur_commands.h"
#include "plugins/views.h"

#include "ui/decks.h"
#include "groups.h"
namespace pm {
void UI::exchangeControls(UI& other)noexcept{
    using std::swap;
    swap(nativeUI,other.nativeUI);
    swap(frame,other.frame);swap(nodes,other.nodes);swap(serial,other.serial);
    swap(visible,other.visible);swap(accessible,other.accessible);
    swap(mx,other.mx);swap(my,other.my);swap(scale,other.scale);
    swap(dirty,other.dirty);swap(moving,other.moving);swap(touching,other.touching);
    swap(keyboard,other.keyboard);swap(modal,other.modal);swap(focus,other.focus);
    swap(hot,other.hot);swap(pressed,other.pressed);swap(scope,other.scope);
    swap(invoking,other.invoking);swap(previewScope,other.previewScope);
    swap(previewControls,other.previewControls);swap(fader,other.fader);
    swap(dt,other.dt);swap(clock,other.clock);swap(lastFrame,other.lastFrame);
    swap(hoverStart,other.hoverStart);swap(hitClip,other.hitClip);swap(motionTop,other.motionTop);
    swap(offsetX,other.offsetX);swap(offsetY,other.offsetY);swap(pose,other.pose);
    swap(recordArea,other.recordArea);swap(dimming,other.dimming);swap(sliderMotions,other.sliderMotions);
}
void UI::paintStart(){
    clock=now();dt=lastFrame?std::clamp(clock-lastFrame,0.,.25):0;
    // The first frame after an idle period starts a new interaction.
    if(!moving)dt=1./144.;
    lastFrame=clock;
    ++frame;moving=false;dirty=false;scope=0;visible.clear();
    hitClip={0,0,canvas.w(),canvas.h()};
}
void UI::blockBelow(){visible.clear();scope=22;hitClip={0,0,canvas.w(),canvas.h()};}
Control& UI::node(Action act,Rect r,View name,bool selected){
    size_t key=(((size_t(act.type)*1315423911u+act.arg)*1099511628211ull+uint32_t(act.slot))*1099511628211ull+scope);
    if(previewScope)key+=size_t(previewScope)*0x517cc1b727220a95ull;
    // A command can be repeated in a surface (artwork and chevron, for example).
    // Expose every occurrence under its own persistent automation identity.
    auto entry=nodes.try_emplace(key).first;
    while(entry->second.frame==frame&&entry->second.key){
        key=key*1099511628211ull+0x9e3779b9u;
        entry=nodes.try_emplace(key).first;
    }
    auto& n=entry->second;
    if(!n.key){n.key=++serial;n.select.jump(selected);n.color.jump(selected);n.shape.jump(selected);}
    // Read-only rows never become hot. Their renderer can animate hover
    // without registering an action, and a filtered-out row loses its hover.
    const bool iconHot=n.key==hot||(keyboard&&focus==n.key);
    if(reduce||canvas.bigSur||act.type==A::Text)n.iconAge=1;
    // Click feedback has its own press spring. Reuse a hover animation
    // already in flight instead of jumping the glyph back to frame zero.
    else if(n.iconAge>=1&&((iconHot&&n.hover.goal==0)||n.rippleAge==0))n.iconAge=0;
    else if(n.iconAge<1)n.iconAge=std::min(1.f,n.iconAge+float(dt)/.44f);
    if(act.type!=A::Text){n.hover.to(n.key==hot||(!canvas.bigSur&&keyboard&&focus==n.key));tick(n.hover,fastEffect);}
    else if(n.frame+1!=frame)n.hover.jump(0);
    n.action=act;n.unclipped=screen(r);n.zoom=pose.scale;n.sliderScale=0;n.bounds=n.unclipped.intersect(hitClip);n.frame=frame;
    if(n.label!=name)n.label.assign(name);
    n.status.clear();n.captionWeight=0;
    n.selected=selected;n.disabled=n.connected=false;n.range=n.edit=n.dial=n.compactCaption=false;n.artwork=n.track=n.caption={};
    n.hideTooltip=previewControls;
    if(reduce){n.pulseEnd=0;n.rippleAge=1;}
    bool held=n.key==pressed;
    n.press.to(held||n.pulseEnd>clock);n.select.to(selected);n.color.to(selected);
    n.shape.to(held?!selected:selected);
    tick(n.press,fast);tick(n.color,effect);
    if(act.type==A::Play||act.type==A::IslandPlay||act.type==A::Like){
        // The imported timelines already contain easing. Move the playhead
        // at a constant speed so a second click reverses from the same pose.
        const double duration=act.type==A::Like?10./30:8./30;
        const auto step=reduce?1.:dt/duration;
        n.select.x+=std::clamp(n.select.goal-n.select.x,-step,step);
        n.select.v=0;
        moving|=n.select.active();
        tick(n.shape,{440,.74});
    }else if(act.type==A::SeekLyric){
        // Lyric rows paint colour, hover and press, never the button
        // shape or selection spring. Keep their accessibility state.
        n.select.jump(selected);n.shape.jump(n.shape.goal);
    }else{
        tick(n.select,spatial);
        tick(n.shape,{440,.74});
    }
    if(n.pulseEnd>clock&&!reduce)moving=true;
    if(n.rippleAge<.46f&&!reduce){n.rippleAge+=float(dt);moving=true;}
    if(!previewScope&&n.bounds.w>0&&n.bounds.h>0&&act){
        visible.push_back(&n);
        if(nativeUI)nativeNode(n);
    }
    return n;
}
namespace {
// Deterministic per-card physical hash (mass, responsiveness, parallax bias) from control key.
uint64_t splitMix64(uint64_t x){
    x+=0x9e3779b97f4a7c15ull;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ull;
    x=(x^(x>>27))*0x94d049bb133111ebull;
    return x^(x>>31);
}
float cardUnit(int key,uint64_t salt){
    return float(splitMix64(uint64_t(uint32_t(key))^salt)&0xffffull)/65535.f;
}
struct NeighborField {
    int key=0;
    float cx=0,cy=0,radius=260.f;
    float strength=0,dirX=0,dirY=0;
    double stamp=-10.;
};
static NeighborField gNeighborField;
}
void UI::followPointer(Control& n,Rect r){
    r=screen(r);
    const bool activeInput=!reduce&&!touching&&!modal&&!previewScope;
    const bool inside=activeInput&&r.has(mx,my);
    // Distinct per-card physics: lighter cards feel crisper, heavier cards feel grounded,
    // all using negative bounce (-0.15 -> overdamped 1.15) for silky zero-overshoot settle.
    const float mass=0.78f+0.54f*cardUnit(n.key,0x51a7f319u);
    const float stiffness=460.f/mass;
    constexpr double kNegBounce=-0.15;
    const Token cardToken{double(stiffness),1.0-kNegBounce};
    float targetX=0.f,targetY=0.f;
    if(inside){
        targetX=std::clamp(2*(mx-r.cx())/std::max(1.f,r.w),-1.f,1.f);
        targetY=std::clamp(2*(my-r.cy())/std::max(1.f,r.h),-1.f,1.f);
        const float pressBoost=(pressed==n.key)?0.55f:0.f;
        gNeighborField.key=n.key;
        gNeighborField.cx=r.cx();
        gNeighborField.cy=r.cy();
        gNeighborField.radius=std::clamp(std::max(r.w,r.h)*2.6f,200.f,460.f);
        gNeighborField.strength=std::clamp(0.45f+pressBoost+0.25f*n.hover.unit(),0.f,1.2f);
        gNeighborField.dirX=targetX;
        gNeighborField.dirY=targetY;
        gNeighborField.stamp=clock;
    }else if(activeInput&&gNeighborField.key!=0&&gNeighborField.key!=n.key){
        const double age=clock-gNeighborField.stamp;
        if(age>=0.&&age<0.28){
            const float fade=float(std::clamp(1.0-age/0.28,0.0,1.0));
            const float vx=r.cx()-gNeighborField.cx;
            const float vy=r.cy()-gNeighborField.cy;
            const float dist=std::hypot(vx,vy);
            if(dist>1.f&&dist<gNeighborField.radius){
                const float falloff=1.f-dist/gNeighborField.radius;
                const float w=falloff*falloff*fade*gNeighborField.strength/mass;
                const float nx=vx/dist,ny=vy/dist;
                // Coupled magnetic push + directional shear from the hovered/pressed neighbor.
                targetX=std::clamp(nx*0.36f*w+gNeighborField.dirX*0.20f*w,-0.72f,0.72f);
                targetY=std::clamp(ny*0.36f*w+gNeighborField.dirY*0.20f*w,-0.72f,0.72f);
            }
        }else if(hot==0&&age>=0.28){
            gNeighborField.key=0;
            gNeighborField.strength=0.f;
        }
    }
    n.tiltX.to(targetX);
    n.tiltY.to(targetY);
    tick(n.tiltX,cardToken,.002);
    tick(n.tiltY,cardToken,.002);
}
void UI::titleLine(Control& n,View text,Rect box,float font,Color ink,int weight,int face){
    if(!n.caption.w){n.caption=screen(box);n.captionSize=font*pose.scale;n.captionWeight=weight;}
    // Long metadata stays still while browsing. Hover to read the hidden
    // portion without growing the card or shifting the neighbouring controls.
    double elapsed=clock-hoverStart-.6;
    if(!reduce&&!touching&&n.key==hot&&elapsed>0&&box.w>40){
        float width=canvas.text(text,{0,0,32000,box.h},font,{},weight,Left,face)+3;
        if(width>box.w+3){
            float overflow=width-box.w;
            double duration=std::clamp(double(overflow/45),.85,18.);
            double phase=std::fmod(elapsed,duration*2+2);
            float pos=float(std::clamp(std::min(phase,duration*2+1-phase)/duration,0.,1.));
            float offset=overflow*pos*pos*(3-2*pos);
            canvas.clip(box);
            canvas.text(text,{box.x-offset,box.y,width,box.h},font,ink,weight,Left,face);
            canvas.unclip();moving=true;return;
        }
    }
    canvas.text(text,box,font,ink,weight,Left,face);
}
void UI::toggle(Rect r,Control& n){
    if(nativeUI&&!previewScope)if(auto el=nativeUI->find(n.key)){
        el->tag="toggle";
        if(nativeFace(n,r,0,theme.muted,theme.accent))return;
    }
    float t=n.select.unit(),p=n.press.unit();
    if(canvas.bigSur)return sur::toggle(canvas,r,theme,t,p);
    auto track=mix(theme.muted,theme.accent,n.color.unit());
    canvas.box(r,r.h*.5f,track);
    float d=r.h-11+5*t+2*p;
    float x=r.x+r.h*.5f+n.select.get()*(r.w-r.h);
    Rect thumb{x-d*.5f-2*p,r.cy()-d*.5f,d+4*p,d};
    canvas.box(thumb,d*.5f,mix(theme.sub,theme.onAccent,t));
    if(t>.12f)canvas.rotatingIcon(ic::check,thumb,d*.68f,theme.accent.alpha(t),-75*(1-t),true);
}
void UI::focusLayer(Rect bounds,float radius,Color ink,float width,float inset){
    if(season::festive()){
        (void)width;(void)inset;
        // Keep the focus indication inside the control, including connected groups.
        canvas.box(bounds,radius,ink.alpha(.22f));
    }else{
        canvas.box(bounds.inset(inset),radius-inset,ink,width);
    }
}
void UI::state(Control& n,Rect r,float radius,Color c,bool overlay){
    float alpha=n.hover.unit()*.09f+n.press.unit()*.08f;
    if(overlay&&alpha>0)canvas.box(r,radius,c.alpha(alpha));
    if(!canvas.bigSur&&!reduce&&n.rippleAge<.46f){
        float t=n.rippleAge/.46f;
        canvas.mask(r,std::min(radius,std::min(r.w,r.h)*.5f));
        canvas.circle(n.rippleX+r.x,n.rippleY+r.y,std::hypot(r.w,r.h)*(1-std::pow(1-t,3.f)),c.alpha(.17f*(1-t)));canvas.unmask();
    }
    if(n.key==focus&&keyboard){
        if(previewControls)focusLayer(r,std::max(3.f,radius),c,2,2);
        else focusLayer(r,radius,season::festive()?c:theme.accent,2,-2);
    }
}
void UI::animatedIcon(const Control& n,wchar_t glyph,Rect b,float size,Color ink,bool filled){
    if(!glyph)return;
    if(glyph==0xf803){
        const float cx=b.cx(),cy=b.cy(),s=size/20.f;
        canvas.arc(cx,cy,8.3f*s,-1.57f,6.2832f,1.45f*s,ink);
        canvas.quadratic({cx-4.8f*s,cy-2.5f*s},{cx+.2f*s,cy-4.7f*s},{cx+5.1f*s,cy-1.7f*s},1.55f*s,ink);
        canvas.quadratic({cx-4.0f*s,cy+.7f*s},{cx+.1f*s,cy-1.2f*s},{cx+4.1f*s,cy+1.4f*s},1.35f*s,ink);
        canvas.quadratic({cx-3.1f*s,cy+3.6f*s},{cx,cy+2.2f*s},{cx+3.1f*s,cy+4.2f*s},1.15f*s,ink);
        return;
    }
    if(glyph==ic::favorite&&n.action.type==A::Like){
        if(!canvas.bigSur){
            float t=n.select.unit();
            const float phase=reduce||n.disabled?1.f:n.iconAge;
            if(canvas.materialIcon(glyph,b,size,ink,phase,t*t*(3-2*t))){
                moving|=phase<1;return;
            }
        }
        canvas.mediaIcon(glyph,b,size,ink,n.select.unit());
        return;
    }
    const bool skip=glyph==ic::skip_previous||glyph==ic::skip_next;
    if(skip||glyph==ic::repeat||glyph==ic::shuffle){
        // No hover loop. A skip or mode change plays the clip once.
        const float duration=skip?.38f:.44f;
        float u=reduce||n.disabled?1.f:std::clamp(n.rippleAge/duration,0.f,1.f);
        canvas.mediaIcon(glyph,b,size,ink,u);
        return;
    }
    if(!canvas.bigSur){
        const float progress=reduce||n.disabled?1.f:n.iconAge;
        const float hover=reduce||n.disabled?0.f:n.hover.unit();
        const float press=reduce||n.disabled?0.f:n.press.unit();
        const float fill=filled&&!n.selected&&!n.select.active()?1.f:
            std::max(n.select.unit(),std::max(hover*.66f,press));
        if(canvas.materialIcon(glyph,b,size*(1-.09f*press),ink,progress,fill)){
            moving|=progress<1;
            return;
        }
    }
    if(reduce||n.disabled)return canvas.icon(glyph,b,size,ink,filled);
    float h=n.hover.unit(),p=n.press.unit(),t=n.select.unit();
    bool drawn=glyph==ic::search||glyph==ic::close||glyph==ic::add||glyph==ic::graphic_eq||glyph==ic::more_horiz||glyph==ic::more_vert;
    if(!drawn&&h==0&&p==0&&(t==0||t==1))return canvas.icon(glyph,b,size,ink,filled);
    // Drive the glyph with the control springs. Reversals stay continuous,
    // and resting icons never schedule their own frames.
    float pulse=4*h*(1-h),change=4*t*(1-t);
    float dx=0,dy=0,angle=0,grow=.06f*h+.085f*pulse-.11f*p;
    switch(glyph){
    case ic::arrow_back:case ic::chevron_left:dx=-2*h-pulse;break;
    case ic::arrow_forward:case ic::chevron_right:dx=2*h+pulse;break;
    case ic::keyboard_arrow_up:case ic::arrow_upward:dy=-2*h-pulse;break;
    case ic::keyboard_arrow_down:case ic::arrow_downward:dy=2*h+pulse;break;
    case ic::settings:case ic::refresh:case ic::album:case ic::explore:angle=55*h+55*p;break;
    case ic::history:angle=-45*h-35*p;break;
    case ic::favorite:grow+=.16f*pulse+.21f*change;angle=-10*change;break;
    case ic::search:{
        float diameter=size*(.51f+.11f*h+.05f*pulse-.08f*p);
        auto lens=b.center(diameter,diameter).move(-size*.08f,-size*.08f);
        canvas.box(lens,diameter*.5f,ink,size*.087f);
        float start=diameter*.35f,end=size*(.44f-.05f*h+.08f*pulse);
        canvas.line(lens.cx()+start,lens.cy()+start,lens.cx()+end,lens.cy()+end,size*.10f,ink);
        return;
    }
    case ic::close:case ic::add:{
        float a=size*(.31f+.07f*pulse-.05f*p),c=size*(.31f-.14f*pulse+.06f*h-.05f*p);
        float x=b.cx(),y=b.cy();
        if(glyph==ic::add){
            canvas.line(x-a,y,x+a,y,.095f*size,ink);
            canvas.line(x,y-c,x,y+c,.095f*size,ink);
        }else{
            canvas.line(x-a*.83f,y-a*.83f,x+a*.83f,y+a*.83f,.095f*size,ink);
            canvas.line(x-c*.83f,y+c*.83f,x+c*.83f,y-c*.83f,.095f*size,ink);
        }
        return;
    }
    case ic::repeat_one:angle=16*pulse-27*p;break;
    case ic::more_horiz:case ic::more_vert:{
        for(int i=-1;i<=1;++i){
            float step=i*size*(.255f+.045f*h-.03f*p);
            float rise=-size*.14f*pulse*std::sin(3.14159f*h-i*.95f);
            bool across=glyph==ic::more_horiz;
            canvas.circle(b.cx()+(across?step:rise),b.cy()+(across?rise:step),size*.085f*(1+grow),ink);
        }
        return;
    }
    case ic::graphic_eq:{
        for(int i=-2;i<=2;++i){
            float x=b.cx()+i*size*.164f;
            float length=size*((.4f-.12f*std::abs(i))+.13f*pulse*std::sin(6.28f*h+i*1.8f))*(1-.16f*p);
            canvas.line(x,b.cy()-length,x,b.cy()+length,size*.092f,ink);
        }
        return;
    }
    default:dy=-1.6f*pulse;angle=10*pulse*(1-2*h)-8*p;break;
    }
    canvas.rotatingIcon(glyph,b.move(dx,dy),std::round(size*(1+grow)*2)*.5f,ink,angle,filled);
}
Control& UI::button(Action a,Rect r,wchar_t glyph,View name,Color bg,Color ink,float size,float radius,bool filled,bool selected){
    auto& n=node(a,r,name,selected);
    if(nativeUI&&nativeFace(n,r,glyph,bg,ink,false,size))return n;
    float p=n.press.unit(),h=n.hover.unit();
    if(canvas.bigSur){
        auto box=r.center(std::min(r.w,36.f),std::min(r.h,34.f));
        sur::button(canvas,box,previewControls?previewFill(bg):bg,ink,p,h,selected);
        state(n,box,sur::controlRadius(box),ink,false);
        bool command=sur::command(a,glyph);
        animatedIcon(n,glyph,box,size*.92f,command?sur::commandInk(ink,theme):ink,filled||selected||command);
        return n;
    }
    auto b=r.inset(1.9f*p-.55f*h);float rad=std::min(radius,b.h*.5f)*(1-.38f*p-.12f*h);
    if(previewControls){
        // Preserve the entire touch target, including the clear gutter.
        if(bg.a==0){bg=theme.high;b=b.inset(2);}
        bg=previewFill(bg);
        rad=std::min({rad,b.h*.5f,b.w*.5f});
    }
    canvas.box(b,rad,bg);
    state(n,b,rad,ink);
    animatedIcon(n,glyph,b,size,ink,filled);
    return n;
}
void UI::pill(Action a,Rect r,wchar_t icon,View name,Color bg,Color ink,bool selected,float font){
    auto& n=node(a,r,name,selected);float press=n.press.unit();
    if(nativeUI&&nativeFace(n,r,icon,bg,ink,true,font))return;
    if(canvas.bigSur){
        Rect box=r.center(r.w,std::min(32.f,r.h));
        if(selected){bg=theme.accent;ink=theme.onAccent;}
        sur::button(canvas,box,previewControls?previewFill(bg):bg,ink,press,n.hover.unit(),selected);
        state(n,box,sur::controlRadius(box),ink,false);
        if(icon){
            bool command=sur::command(a,icon);
            animatedIcon(n,icon,{box.x+7,box.y,20,box.h},17,command?sur::commandInk(ink,theme):ink,selected||command);
        }
        float pad=icon?30.f:5.f;
        canvas.text(name,{box.x+pad,box.y,box.w-pad-6,box.h},font*.95f,ink,550,Mid);
        return;
    }
    Rect b=r.inset(press*1.5f-.6f*n.hover.unit());auto rad=b.h*(.5f-.23f*press-.06f*n.hover.unit());
    canvas.box(b,rad,previewControls?previewFill(bg):bg);
    state(n,b,rad,ink);
    if(icon)animatedIcon(n,icon,{b.x+11,b.y,22,b.h},19,ink,selected);
    float indent=icon?37.f:6.f;
    canvas.text(name,{b.x+indent,b.y,b.w-indent-(icon?13:6),b.h},font,ink,650,Mid);
}
// Material and Apple share the dimming lens. Give each live range its
// own springs, including the two ranges in the compact playback dock.
void UI::glassTrack(Control& n,Rect r,float fraction){
    n.track=screen(r);
    bool dim=n.action.type==A::GlassDim,vertical=n.vertical;
    float extent=vertical?r.h:r.w,depth=vertical?r.w:r.h;
    if(extent<1||depth<1||n.bounds.h<=0||n.bounds.w<=0)return;
    float ratio=dim?1.f:std::clamp(std::min(depth/32.f,extent/152.f),.42f,1.f);
    if(vertical)ratio=std::min(ratio,.72f);
    const float lensScale=n.sliderScale=n.zoom*ratio;
    auto& motion=sliderMotion(n);
    float start=vertical?-n.track.b():n.track.x;
    // The playback clock already interpolates position. Let the spring
    // take over only for user scrubbing and its release.
    if(n.action.type==A::Seek&&n.key!=pressed&&!motion.lift.active())motion.position.jump(fraction);
    moving|=motion.update(frame,clock,dt,reduce,start,extent*n.zoom,lensScale,fraction,n.key==pressed);
    float pull=motion.extension/n.zoom,head=std::min(pull,0.f);
    float thick=std::max(3.f,6*ratio-.13f*std::abs(pull));
    float length=extent+std::abs(pull);
    float fill=std::clamp((motion.center-start)/n.zoom-head,0.f,length);
    auto segment=[&](float size,Color ink){
        if(size<=0)return;
        Rect line=vertical?Rect{r.cx()-thick*.5f,r.b()-head-size,thick,size}:
                           Rect{r.x+head,r.cy()-thick*.5f,size,thick};
        canvas.box(line,thick*.5f,ink);
    };
    bool night=theme.low.g<.5f;
    segment(length,night?Color::rgb(0x787880).alpha(.36f):Color::rgb(0x787878).alpha(.20f));
    segment(fill,Color::rgb(night?0x0a84ff:0x007aff));
    // At rest the shader returns a white capsule. Draw that directly
    // in the page texture so idle EQ bands need no GPU backdrop copies.
    if(!dim&&motion.lift.unit()<=.0001f){
        float d=motion.height/n.zoom,w=motion.width/n.zoom;
        auto thumb=vertical?r.center(d,w).move(0,r.b()-head-fill-r.cy()):
                            r.center(w,d).move(r.x+head+fill-r.cx(),0);
        if(!season::festive()){
            canvas.box(thumb.inset(-2).move(0,1),d*.5f+2,Color::rgb(0).alpha(.035f));
            canvas.box(thumb.inset(-1).move(0,1),d*.5f+1,Color::rgb(0).alpha(.075f));
        }
        canvas.box(thumb,d*.5f,Color::rgb(0xffffff));
    }
}
void UI::sliderThumb(const Control& n,const DimmingMotion& motion){
    if(n.action.type!=A::GlassDim&&motion.lift.unit()<=.0001f)return;
    // The optical pass must run outside all Direct2D clips and masks.
    Rect thumb=n.vertical?n.track.center(motion.height,motion.width).move(0,-motion.center-n.track.cy()):
                         n.track.center(motion.width,motion.height).move(motion.center-n.track.cx(),0);
    if(!n.bounds.has(thumb.cx(),thumb.cy())&&n.key!=pressed)return;
    float visibleHeight=thumb.intersect(n.bounds).h;
    float lift=motion.lift.unit();
    Lens lens{std::min(thumb.w,thumb.h)*.5f,lift};
    lens.material=Lens::Material::Slider;
    if(n.key!=pressed)lens.opacity=std::clamp(visibleHeight/std::min(thumb.h,n.bounds.h),0.f,1.f);
    canvas.glass(thumb,theme.high.alpha(0),lens);
    if(n.action.type!=A::GlassDim&&n.action.type!=A::Volume)return;
    if(n.vertical||n.status.empty()||n.sliderScale<.55f*n.zoom||n.status.size()>6)return;
    bool lightFace=theme.low.g>.5f&&canvas.glassDim<=78;
    auto ink=canvas.solidMaterials?theme.ink:Color::rgb(!lightFace&&lift>.63f?0xffffff:0x11121a);
    Canvas::GlassItems items(canvas,lift);
    auto label=thumb.move(0,-1.3f*lift*n.sliderScale);
    ink=ink.alpha(lens.opacity);
    canvas.text(n.status,label,(12.f+2.35f*lift)*n.sliderScale,ink,720,Mid);
}
void UI::slider(Action a,Rect r,View name,float value,float low,float high,Color c,Color rest,bool vertical){
    auto& n=node(a,r,name);n.range=true;n.vertical=vertical;n.value=value;n.lo=low;n.hi=high;
    n.track=screen(r);
    if(nativeUI&&nativeFace(n,r,0,rest,c))return;
    float f=std::clamp((value-low)/(high-low),0.f,1.f);
    if(a.type==A::DeckValue&&a.arg==Decks::Tempo)f=1-f;
    if(liquidSliders()||a.type==A::GlassDim){
        glassTrack(n,r,f);
    }else if(canvas.bigSur){
        sur::slider(canvas,r,f,c,rest,vertical,n.press.unit());
    }else if(vertical){
        auto y=std::lerp(r.b()-4,r.y+4,f);
        canvas.box({r.cx()-6,r.y,12,r.h},6,rest);
        canvas.box({r.cx()-6,y,12,r.b()-y},6,c);
        canvas.box({r.cx()-13,y-4,26,8},4,c);
    }else{
        auto x=std::lerp(r.x+4,r.r()-4,f);
        canvas.box({r.x,r.cy()-3,r.w,6},3,rest);
        canvas.box({r.x,r.cy()-3,x-r.x,6},3,c);
        canvas.circle(x,r.cy(),6+n.hover.get()+n.press.get(),c);
    }
    if(n.key==focus&&keyboard)focusLayer(r,10,theme.accent,2);
}
void UI::drawFader(const Fader& f,float level){
    auto r=f.track;
    if(canvas.bigSur&&f.kind==Fader::Panel)
        return sur::slider(canvas,r,level,theme.accent,theme.ink.alpha(.2f),false);
    if(f.kind==Fader::Cover){
        canvas.mask(r,r.w*.5f,f.opacity);
        canvas.box(r,0,Color::rgb(0x05060a).alpha(.5f+.07f*f.emphasis));
        float amount=r.h*level;
        canvas.box({r.x,r.b()-amount,r.w,amount},0,Color::rgb(0xffffff).alpha(.94f));
    }else if(f.kind==Fader::Recessed){
        float rad=r.w*.5f;
        if(!season::festive()){
            canvas.box(r.inset(-1.5f),rad+1.5f,Color::rgb(0x04050a).alpha(.30f*f.opacity));
            canvas.box(r.move(.8f,.8f),rad,Color::rgb(0xffffff).alpha(.18f*f.opacity),.9f);
        }
        canvas.mask(r,rad,f.opacity);
        canvas.box(r,0,Color::rgb(0x05060c).alpha(.56f+.10f*f.emphasis));
        float amount=r.h*level;
        canvas.box({r.x,r.b()-amount,r.w,amount},0,Color::rgb(0xffffff).alpha(.94f));
    }else if(f.kind==Fader::Panel){
        canvas.mask(r,r.h*.5f);
        canvas.box(r,0,theme.ink.alpha(.19f));
        canvas.box({r.x,r.y,r.w*level,r.h},0,theme.accent);
    }else return;
    canvas.unmask();
}
Control* UI::byKey(int key){
    if(key)for(auto p:accessible)if(p->key==key)return p;return nullptr;
}
Control* UI::at(float x,float y){
    for(auto i=accessible.rbegin();i!=accessible.rend();++i)
        if((*i)->action.type!=A::Text&&(*i)->bounds.has(x,y))return *i;
    return nullptr;
}
void UI::paintEnd(){
    std::erase_if(visible,[](auto n){return n->bounds.w<=0||n->bounds.h<=0;});
    accessible=visible;
    auto held=byKey(pressed);
    auto h=held&&held->range?held:at(mx,my);auto next=h?h->key:0;
    if(next!=hot){hot=next;hoverStart=clock;moving=true;}
    if(focus&&!byKey(focus))focus=0;
    if(pressed&&!held)pressed=0;
    if((frame%30)==0||nodes.size()>1024)std::erase_if(nodes,[&](const auto& kv){return frame-kv.second.frame>2;});
    for(auto* n:accessible)if(n->sliderScale>0){
        auto& motion=sliderMotion(*n);
        if(motion.lastFrame==frame)sliderThumb(*n,motion);
    }
    if(frame%30==0)std::erase_if(sliderMotions,[&](const auto& item){return frame-item.second.lastFrame>2;});
    if(h&&!h->hideTooltip&&!h->range&&!h->edit&&pressed==0&&clock-hoverStart>.65&&(h->bounds.w<=98||h->compactCaption)&&h->bounds.h<100&&h->label.size()){
        float w=std::min(300.f,canvas.text(h->label,{0,0,350,30},13,{},550)+24);
        auto r=h->bounds;
        Rect tip{std::clamp(r.cx()-w*.5f,6.f,canvas.w()-w-6),r.b()+7,w,32};
        if(tip.b()>canvas.h()-8)tip.y=r.y-39;
        canvas.box(tip,12,theme.ink);canvas.text(h->label,tip.inset(4),13,theme.surface,550,Mid);
    }
}
void UI::activate(Control* n){
    if(!n||n->disabled)return;
    if(!reduce)n->pulseEnd=now()+.06;
    n->rippleAge=0;n->rippleX=n->unclipped.w*.5f/n->zoom;n->rippleY=n->unclipped.h*.5f/n->zoom;
    auto previous=std::exchange(invoking,n->key);
    action(n->action);
    invoking=previous;
}
void UI::pointer(int msg,float x,float y){
    // Pointer movement within one control doesn't change the hot key.
    if(msg==WM_MOUSEMOVE&&!reduce&&!touching&&(mx!=x||my!=y)){
        auto n=byKey(hot);
        if((n&&(n->action.type==A::Drawer||n->action.type==A::VideoMode))||recordArea.has(mx,my)||recordArea.has(x,y))request();
    }
    mx=x;my=y;
    if(msg==WM_MOUSELEAVE){tracking=false;mx=my=-500;hot=0;request();return;}
    if(!tracking&&!touching&&IsWindowVisible(hwnd)){
        TRACKMOUSEEVENT evt{sizeof(evt),TME_LEAVE|TME_HOVER,hwnd,700};TrackMouseEvent(&evt);tracking=true;
    }
    auto* target=at(x,y);
    if(auto active=byKey(pressed);active&&active->range&&msg==WM_MOUSEMOVE)target=active;
    if(hot!=(target?target->key:0)){
        hot=target?target->key:0;hoverStart=now();
        KillTimer(hwnd,7);if(hot)SetTimer(hwnd,7,690,nullptr);
        request();
    }
    if(msg==WM_RBUTTONUP){if(target)context(target->action);request();return;}
    if(msg==WM_LBUTTONDOWN){
        keyboard=false;
        auto cmd=target?target->action.type:A::None;
        if(cmd!=A::Search&&cmd!=A::Suggestion&&cmd!=A::ClearSearch&&cmd!=A::DismissSearch&&cmd!=A::SubmitSearch&&cmd!=A::ForgetSearch&&cmd!=A::SearchSource){
            lostFocus();if(acceptsFocus()&&IsWindowVisible(hwnd))SetFocus(hwnd);
        }
        if(target&&target->disabled)return;
        pressed=focus=hot;startX=x;startY=y;
        if(target){
            if(!touching&&IsWindowVisible(hwnd))SetCapture(hwnd);
            pressBounds=target->bounds;target->rippleAge=0;
            pressTrack=target->track.w>0?target->track:target->bounds;
            pressInset=4*target->zoom;
            if(target->sliderScale>0){
                bool vertical=target->vertical;
                float length=vertical?pressTrack.h:pressTrack.w;
                float start=vertical?-pressTrack.b():pressTrack.x;
                pressInset=DimmingMotion::inset(length,target->sliderScale);
                float f=float((target->value-target->lo)/std::max(1.e-9,target->hi-target->lo));
                if(cmd==A::DeckValue&&target->action.arg==Decks::Tempo)f=1-f;
                float valueX=std::lerp(start+pressInset,start+length-pressInset,f);
                sliderMotion(*target).begin(vertical?-y:x,valueX,target->sliderScale,now());
            }
            target->rippleX=(x-target->unclipped.x)/target->zoom;target->rippleY=(y-target->unclipped.y)/target->zoom;
        }
        request();
    }
    auto* drag=byKey(pressed);
    if(drag&&drag->action.type==A::Scroll)dragThumb(msg,y);
    else if(drag&&drag->range){
        // Keep the mapping anchored while hover/press animations resize
        // the control or a neighbouring button changes shape.
        auto b=pressTrack;
        auto inset=pressInset;
        double t=drag->vertical?(b.b()-inset-y)/std::max(1.f,b.h-2*inset):(x-b.x-inset)/std::max(1.f,b.w-2*inset);
        if(drag->sliderScale>0){
            bool v=drag->vertical;
            t=sliderMotion(*drag).map(v?-y:x,(v?-b.b():b.x)+inset,(v?b.h:b.w)-2*inset,
                                      drag->sliderScale,msg==WM_LBUTTONUP);
        }
        if(drag->dial){
            // 270 degrees, with the gap at the bottom. Ignore the centre
            // when clicking the readout so the value cannot jump by accident.
            if(std::hypot(x-b.cx(),y-b.cy())<b.w*.17f)t=(drag->value-drag->lo)/(drag->hi-drag->lo);
            else t=.5+std::atan2(double(x-b.cx()),double(b.cy()-y))/(1.5*std::acos(-1.));
        }
        if(drag->action.type==A::DeckValue&&drag->action.arg==Decks::Tempo)t=1-t;
        auto value=std::lerp(drag->lo,drag->hi,std::clamp(t,0.,1.));
        adjust(drag->action,value,msg==WM_LBUTTONUP);
        if(drag->action.type!=A::Volume)request();
    }
    if(msg==WM_LBUTTONUP){
        bool closeToOrigin=std::hypot(startX-x,startY-y)<5;
        bool fire=drag&&!drag->disabled&&!drag->range&&(target==drag||
            (drag->connected&&closeToOrigin&&pressBounds.has(x,y)));
        if(fire&&!reduce&&drag->press.get()<.32f)drag->pulseEnd=now()+.038;
        pressed=0;
        if(GetCapture()==hwnd)ReleaseCapture();
        if(fire){
            auto prior=invoking;
            if(nativeUI)invoking=drag->key;
            action(drag->action);
            invoking=prior;
        }
        request();
    }
}
void UI::cycleFocus(bool reverse,Act only){
    if(accessible.empty())return;
    int i=0;for(auto n:accessible){if(n->key==focus)break;++i;}
    int count=int(accessible.size());if(i==count)i=reverse?0:-1;
    for(int attempt=0;attempt<count;attempt++){
        i=(i+(reverse?-1:1)+count)%count;
        auto item=accessible[i];
        if(!item->disabled&&item->action.type!=A::Text&&(only==A::None||item->action.type==only)){
            focusControl(item->key);break;
        }
    }
}
}
