#include "ui/app.h"
#include "ui/sur.h"

#include <numbers>
namespace pm {
void App::studioFader(Rect cell,Action action,View label,int value,int lo,int hi,Str status,
                      groups::Corners corners,bool emphasis){
    if(screen(cell).intersect(hitClip).h<=0)return;
    auto& n=node(action,cell,label);
    n.range=true;n.vertical=false;n.lo=lo;n.hi=hi;n.value=value;n.status=std::move(status);
    float press=n.press.unit(),hover=n.hover.unit();
    auto amount=std::clamp(float(value-lo)/(hi-lo),0.f,1.f);
    auto fill=emphasis?theme.tint:mix(theme.low,theme.tint,.22f*amount);
    auto ink=emphasis?theme.onTint:theme.ink;
    groupTile(cell,corners,fill,n,ink);
    float pad=cell.w<225?12.f:16.f;
    float statusW=canvas.text(n.status,{0,0,180,24},14,{},690)+4;
    float top=cell.y+(cell.h-57)*.5f;
    canvas.text(label,{cell.x+pad,top,cell.w-2*pad-statusW-4,25},cell.w<224?13.5f:14.5f,ink,650);
    canvas.text(n.status,{cell.r()-pad-statusW,top,statusW,25},14,theme.accent,690,Right);
    // The tile owns input. The track defines the value endpoints.
    Rect rail{cell.x+pad,top+25,cell.w-2*pad,32};
    n.track=screen(rail);
    float thumb=std::lerp(rail.x+4,rail.r()-4,amount);
    if(liquidSliders()){
        glassTrack(n,rail,amount);
        return;
    }
    else if(canvas.bigSur)sur::slider(canvas,rail,amount,theme.accent,theme.muted,false,press);
    float h=11+2*hover+2*press;
    if(!canvas.bigSur&&thumb>rail.x+6)canvas.box({rail.x,rail.cy()-h*.5f,thumb-rail.x-6,h},h*.5f,theme.accent);
    if(!canvas.bigSur&&thumb<rail.r()-6)canvas.box({thumb+6,rail.cy()-h*.5f,rail.r()-thumb-6,h},h*.5f,theme.muted);
    if(action.type==A::MixValue&&action.arg==Studio::Speed){
        float normal=std::lerp(rail.x+4,rail.r()-4,.375f);
        if(std::abs(normal-thumb)>8)canvas.circle(normal,rail.cy(),2.2f,normal<thumb?theme.onAccent:theme.sub);
    }
    float handle=5-press;
    if(!canvas.bigSur)canvas.box({thumb-handle*.5f,rail.cy()-13-hover,handle,26+2*hover},3,theme.accent);
}

void App::studioEq(Rect area,const RemixParams& profile){
    if(screen(area).intersect(hitClip).h<=0)return;
    float x=area.x,y=area.y,w=area.w;
    const auto& tone=profile.eq;
    int preset=tone.preset;
    constexpr View presets[]={L"Flat",L"Rock",L"Pop",L"Hip hop",L"Jazz",L"Classical",L"Electronic",L"Bass"};
    constexpr View hz[]={L"31",L"62",L"125",L"250",L"500",L"1k",L"2k",L"4k",L"8k",L"16k"};
    constexpr float pi=std::numbers::pi_v<float>;
    eq.power.to(tone.enabled);eq.graph.to(eq.curve);
    tick(eq.power,spatial);tick(eq.graph,spatial);
    float power=eq.power.unit(),graph=eq.graph.unit();
    auto accent=mix(mix(theme.tint,theme.accent,.46f),theme.accent,power);
    auto ink=mix(theme.onTint,theme.onAccent,power);
    const bool compact=w<540;
    auto inView=[&](Rect box){return screen(box).intersect(hitClip).h>0;};
    float tools=compact?46.f:145.f;
    canvas.text(L"Equalizer",{x+4,y,116,40},19,theme.ink,710);
    int amount=mixState.compare?0:profile.intensity;
    Str hint=!tone.enabled?L"Off":!amount?L"Bypassed":amount<100?
        std::format(L"Output {}%   ·   ±12 dB",amount):preset<0?L"Custom   ·   ±12 dB":L"±12 dB";
    canvas.text(hint,{x+115,y,w-tools-180,40},13,theme.sub,580);
    connected({area.r()-tools-56,y,tools,40},{
        {A::GraphEQ,eq.curve?ic::equalizer:ic::multiline_chart,eq.curve?L"Show bands":L"Show curve",
         eq.curve,Tone::Surface,!compact}
    });
    Rect powerRect{area.r()-50,y,50,40};
    auto& powerButton=node(A::ToggleEQ,powerRect,tone.enabled?L"Turn equalizer off":L"Turn equalizer on",tone.enabled);
    auto powerFill=mix(theme.high,theme.accent,power);
    auto powerInk=mix(theme.ink,theme.onAccent,power);
    auto switchRect=powerRect.inset(2*powerButton.press.unit());
    float corner=canvas.bigSur?7.f:24-power*9-5*powerButton.press.unit();
    canvas.box(switchRect,corner,powerFill);state(powerButton,switchRect,corner,powerInk);
    canvas.arc(switchRect.cx(),switchRect.cy()+1,9,-.31f*pi,1.62f*pi,2.4f,powerInk);
    canvas.line(switchRect.cx(),switchRect.cy()-10,switchRect.cx(),switchRect.cy()-.6f,2.4f,powerInk);
    y+=46;
    // Each row keeps its outside contour as the selected preset changes.
    static_assert(std::size(presets)==std::size(StudioEq::curves));
    int cols=w<626?4:8;
    for(int row=0;row<8/cols;++row){
        if(!inView({x,y,w,50})){y+=39;continue;}
        float slot=(w+3)/cols;
        for(int j=0;j<cols;++j){
            int i=j+row*cols;
            auto chip=Rect{x+j*slot,y+10*(1-entryProgress(i*.63f)),slot-3,36};
            auto chipMotion=motion(chip,entryProgress(i*.63f));
            auto& n=node({A::Preset,Id(i)},chip,presets[i],preset==i);
            float t=n.select.unit(),press=n.press.unit();
            auto fill=mix(theme.low,theme.accent,n.color.unit());
            auto fg=mix(theme.ink,theme.onAccent,n.color.unit());
            groupCell(chip,groups::ends(j,cols,20,6+2*n.hover.unit()-2*press),fill,&n,fg,false);
            canvas.text(presets[i],chip.move(0,press-n.hover.unit()),slot<86?13.f:14.5f,fg,590+int(110*t),Mid);
        }
        y+=39;
    }
    y+=6;
    Rect panelRect{x,y,w,area.b()-y};
    if(inView(panelRect)){
        auto panelMotion=motion(panelRect);
        float col=(w-22)/10;
        auto panelFill=mix(theme.low,theme.tint,.105f*power);
        canvas.box(panelRect,canvas.bigSur?10:30,panelFill);
        float top=y+45,base=panelRect.b()-35;
        canvas.line(x+14,(top+base)*.5f,panelRect.r()-14,(top+base)*.5f,1,theme.sub.alpha(.2f));
        float thick=std::clamp(col*.59f,22.f,39.f);
        float end=thick*.5f;
        std::array<shape::P,10> centers;
        std::array<Control*,10> controls{};
        for(int i=0;i<10;++i){
            auto& band=eq.bands[i];
            auto lane=Rect{x+11+i*col,top,col,base-top};
            auto& n=node({A::Band,Id(i)},lane,Str(hz[i])+L" Hz");
            float cx=lane.cx();
            n.range=n.vertical=true;n.lo=-12;n.hi=12;n.value=tone.bands[i];
            // Use the centre of the rounded end caps as the true range endpoints.
            n.track=screen({lane.x,top+end-4,col,base-top-2*end+8});
            band.to(tone.bands[i]);if(n.key==pressed)band.jump(band.goal);
            tick(band,{420,.77},.007);
            auto arrivalFraction=n.key==pressed?1.f:entryProgress(float(i)+2);
            float f=std::clamp((band.get()+12)/24.f,0.f,1.f)*arrivalFraction;
            float cy=std::lerp(base-end,top+end,f);
            centers[i]={cx,cy};controls[i]=&n;
            float h=n.hover.unit(),p=n.press.unit();
            float d=std::min(col-7,32.f+4*h+4*p);
            Rect value{cx-d*.5f,top-37,d,30};
            auto highlight=std::max(h*.48f,p);
            auto fill=mix(mix(theme.high,theme.alt,.22f+power*.6f),theme.accent,highlight);
            canvas.box(value,canvas.bigSur?6:15-6*p,fill.alpha(.38f+.62f*arrivalFraction));
            auto level=tone.bands[i];
            auto label=!level?Str(L"0"):level==std::round(level)?std::format(L"{:+}",int(level)):std::format(L"{:+.1f}",level);
            n.status=label+L" dB";
            auto numberInk=power>.5f?theme.onAlt:theme.ink;
            canvas.text(label,value,label.size()>3?11.f:13.f,mix(numberInk,theme.onAccent,highlight),670,Mid);
            float width=canvas.bigSur?4.f:std::min(col-7,(thick+3*h+4*p)*(1-.59f*graph));
            auto rest=Rect{cx-width*.5f,top,width,base-top};
            if(liquidSliders()){
                glassTrack(n,lane,f);
                if(n.sliderScale>0)centers[i].y=(-sliderMotion(n).center-pose.dy)/pose.scale;
            }else{
                canvas.box(rest,width*.5f,mix(theme.high,theme.muted,.23f+.15f*h).alpha(1-.46f*graph));
                float heightToThumb=std::max(width,base-cy+width*.5f);
                canvas.box({rest.x,base-heightToThumb,width,heightToThumb},width*.5f,
                    mix(accent,theme.ink,.06f*h).alpha(1-.91f*graph));
            }
            canvas.text(Str(hz[i])+(col>=58?L" Hz":L""),{lane.x-1,base+6,col+2,24},
                col>=58?12.5f:12.f,theme.sub,590,Mid);
            if(keyboard&&focus==n.key)focusLayer(rest,width*.5f,theme.accent,2,-3);
        }
        if(graph>.005f){
            canvas.curve(centers,4,theme.accent.alpha(graph));
            if(amount!=100&&tone.enabled){
                auto applied=centers;
                for(auto& point:applied)point.y=std::lerp((base+top)*.5f,point.y,amount*.01f);
                canvas.curve(applied,2,theme.ink.alpha(.64f*graph));
            }
        }
        for(int i=0;i<10;++i){
            if(liquidSliders())continue;
            auto [cx,cy]=centers[i];auto& n=*controls[i];
            auto p=n.press.unit(),h=n.hover.unit();
            float d=std::min(thick*.74f,22.f)+h*2+p*3;
            if(canvas.bigSur){
                canvas.circle(cx,cy,8+p,theme.ink.alpha(.27f));
                canvas.circle(cx,cy,7+p,Color::rgb(0xffffff));
                continue;
            }
            if(graph>.001f)canvas.circle(cx,cy,d*.72f,theme.accent.alpha(graph));
            float enter=entryProgress(float(i)+2);
            float angle=eq.bands[i].get()*10+38*h-41*p+graph*40-116*(1-enter);
            canvas.form({cx-d*.5f,cy-d*.5f,d,d},mix(ink,theme.onAccent,graph),shape::Form::Cookie,enter*(1-.67f*p),angle);
        }
    }
}
}
