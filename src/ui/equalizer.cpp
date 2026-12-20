#include "ui/app.h"

#include <numbers>
namespace pm {
void App::equalizer(){
    constexpr View presets[]={L"Flat",L"Rock",L"Pop",L"Hip hop",L"Jazz",L"Classical",L"Electronic",L"Bass"};
    constexpr View hz[]={L"31",L"62",L"125",L"250",L"500",L"1k",L"2k",L"4k",L"8k",L"16k"};
    constexpr float pi=std::numbers::pi_v<float>;
    eq.power.to(fx.enabled);eq.graph.to(eq.curve);
    tick(eq.power,spatial);tick(eq.graph,spatial);
    float power=eq.power.unit(),graph=eq.graph.unit();
    auto accent=mix(mix(theme.tint,theme.accent,.46f),theme.accent,power);
    auto ink=mix(theme.onTint,theme.onAccent,power);
    float x=mainRect.x+24,w=mainRect.w-48,y=mainRect.y+20;
    bool compact=w<625;
    bool shortPane=mainRect.h<515;
    button(A::Back,{x,y+2,42,42},ic::arrow_back,L"Back",theme.low,theme.ink);
    canvas.text(L"Equalizer",{x+54,y,w-220,46},compact?28.f:33.f,theme.ink,745,Left,0,false,-.55f);
    button(A::ResetEQ,{x+w-158,y+1,44,44},ic::refresh,L"Reset",theme.low,theme.ink,23);
    button(A::GraphEQ,{x+w-108,y+1,44,44},eq.curve?ic::equalizer:ic::multiline_chart,
        eq.curve?L"Show bands":L"Show curve",eq.curve?theme.tint:theme.low,theme.ink,24,99,false,eq.curve);
    Rect powerRect{x+w-58,y-1,58,48};
    auto& powerButton=node(A::ToggleEQ,powerRect,fx.enabled?L"Turn equalizer off":L"Turn equalizer on",fx.enabled);
    auto powerFill=mix(theme.high,theme.accent,power);
    auto powerInk=mix(theme.ink,theme.onAccent,power);
    auto switchRect=powerRect.inset(2*powerButton.press.unit());
    float corner=24-power*9-5*powerButton.press.unit();
    canvas.box(switchRect,corner,powerFill);state(powerButton,switchRect,corner,powerInk);
    canvas.arc(switchRect.cx(),switchRect.cy()+1,9,-.31f*pi,1.62f*pi,2.4f,powerInk);
    canvas.line(switchRect.cx(),switchRect.cy()-10,switchRect.cx(),switchRect.cy()-.6f,2.4f,powerInk);
    y+=shortPane?52.f:61.f;beginScroll(y);
    connected({x,y,w,42},{{{A::Nav,Id(Page::Remix)},ic::graphic_eq,
        !active()?L"Play a song to remix it":mixState.resolve().overrideBass?L"Remix · Speed and bass resume on Original":mixState.choice.enabled?L"Remix · Global speed applies after Original":L"Remix",
        mixState.choice.enabled,Tone::Soft,true,1,!active()}});
    y+=52;
    // The selected chip stretches and contracts independently of its
    // neighbours. Two rows keep all presets available beside the player.
    int cols=compact?4:8;
    for(int row=0;row<8/cols;++row){
        float slot=(w+6)/cols;
        for(int j=0;j<cols;++j){
            int i=j+row*cols;
            auto chip=Rect{x+j*slot,y+10*(1-entryProgress(i*.63f)),slot-6,40};
            auto chipMotion=motion(chip,entryProgress(i*.63f));
            auto& n=node({A::Preset,Id(i)},chip,presets[i],preset==i);
            float t=n.select.unit(),press=n.press.unit();
            auto face=chip.inset(1.8f*press).move(0,-1.25f*n.hover.unit());
            auto fill=mix(theme.low,theme.accent,n.color.unit());
            auto fg=mix(theme.ink,theme.onAccent,n.color.unit());
            float radius=std::lerp(15.f,20.f,t)-7*press;
            canvas.box(face,radius,fill);state(n,face,radius,fg);
            canvas.text(presets[i],face,slot<86?13.f:14.5f,fg,590+int(110*t),Mid);
        }
        y+=shortPane?43.f:47.f;
    }
    y+=6;
    float speedH=compact?116.f:72.f;
    // Leave room for both gaps, the speed controls and the bottom dials.
    float available=mainRect.b()-y-speedH-2*13-24;
    float dialSpace=std::clamp(available-250,170.f,200.f);
    float height=shortPane?std::clamp(mainRect.b()-y-19,182.f,249.f):std::clamp(available-dialSpace,234.f,398.f);
    Rect panelRect{x,y,w,height};
    {
        auto panelMotion=motion(panelRect);
        float col=(w-22)/10;
        auto panelFill=mix(theme.low,theme.tint,.105f*power);
        canvas.box(panelRect,30,panelFill);
        View name=preset<0?View(L"Custom"):presets[preset];
        float labelW=std::max(80.f,canvas.text(name,{0,0,200,32},15,{},700)+38);
        auto badge=Rect{panelRect.cx()-labelW*.5f,y+(shortPane?7:13),labelW,shortPane?28.f:33.f};
        canvas.box(badge,17,theme.tint);
        canvas.text(name,badge,15,theme.onTint,700,Mid);
        canvas.text(L"±12 dB",{x+20,badge.y,99,badge.h},13,theme.sub,590);
        canvas.text(fx.enabled?L"On":L"Off",{panelRect.r()-115,badge.y,94,badge.h},13,fx.enabled?theme.accent:theme.sub,650,Right);
        float top=y+(shortPane?75:92),base=panelRect.b()-(shortPane?34:41);
        float thick=std::clamp(col*.59f,22.f,39.f);
        float end=thick*.5f;
        std::array<shape::P,10> centers;
        std::array<Control*,10> controls{};
        for(int i=0;i<10;++i){
            auto& band=eq.bands[i];
            auto lane=Rect{x+11+i*col,top,col,base-top};
            auto& n=node({A::Band,Id(i)},lane,Str(hz[i])+L" Hz");
            float cx=lane.cx();
            n.range=n.vertical=true;n.lo=-12;n.hi=12;n.value=fx.bands[i];
            // Use the centre of the rounded end caps as the true range endpoints.
            n.track=screen({lane.x,top+end-4,col,base-top-2*end+8});
            band.to(fx.bands[i]);if(n.key==pressed)band.jump(band.goal);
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
            canvas.box(value,15-6*p,fill.alpha(.38f+.62f*arrivalFraction));
            auto level=int(fx.bands[i]);
            auto numberInk=power>.5f?theme.onAlt:theme.ink;
            canvas.text(level?std::format(L"{:+}",level):Str(L"0"),value,13,mix(numberInk,theme.onAccent,highlight),670,Mid);
            float width=std::min(col-7,(thick+3*h+4*p)*(1-.59f*graph));
            auto rest=Rect{cx-width*.5f,top,width,base-top};
            canvas.box(rest,width*.5f,mix(theme.high,theme.muted,.23f+.15f*h).alpha(1-.46f*graph));
            float heightToThumb=std::max(width,base-cy+width*.5f);
            canvas.box({rest.x,base-heightToThumb,width,heightToThumb},width*.5f,
                mix(accent,theme.ink,.06f*h).alpha(1-.91f*graph));
            canvas.text(Str(hz[i])+(col>=58?L" Hz":L""),{lane.x-1,base+6,col+2,24},
                col>=58?12.5f:12.f,theme.sub,590,Mid);
            if(keyboard&&focus==n.key)canvas.box(rest.inset(-3),width*.5f+3,theme.accent,2);
        }
        if(graph>.005f)canvas.curve(centers,4,theme.accent.alpha(graph));
        for(int i=0;i<10;++i){
            auto [cx,cy]=centers[i];auto& n=*controls[i];
            auto p=n.press.unit(),h=n.hover.unit();
            float d=std::min(thick*.74f,22.f)+h*2+p*3;
            if(graph>.001f)canvas.circle(cx,cy,d*.72f,theme.accent.alpha(graph));
            float enter=entryProgress(float(i)+2);
            float angle=eq.bands[i].get()*10+38*h-41*p+graph*40-116*(1-enter);
            canvas.form({cx-d*.5f,cy-d*.5f,d,d},mix(ink,theme.onAccent,graph),shape::Form::Cookie,enter*(1-.67f*p),angle);
        }
    }
    y=panelRect.b()+13;
    {
        const auto mode=fx.speed.mode;
        const bool normal=mode==SpeedMode::Normal;
        Rect card{x,y,w,speedH};
        auto speedMotion=motion(card,entryProgress(2));
        canvas.box(card,26,theme.low);
        float cy=compact?y+32:card.cy();
        bool icon=w>390;
        if(icon)canvas.icon(ic::speed,{x+16,cy-15,30,30},25,theme.accent);
        float left=x+(icon?55:15);
        auto detail=normal?L"Original speed":mode==SpeedMode::Nightcore?L"Higher pitch":L"Pitch preserved";
        canvas.text(L"Playback speed",{left,cy-22,130,24},15,theme.ink,670);
        canvas.text(detail,{left,cy+1,130,21},13,theme.sub,540);
        float right=card.r()-14;
        Rect modes=compact?Rect{x+12,card.b()-52,w-24,40}:Rect{left+138,cy-21,right-166-(left+138),42};
        connected(modes,{
            {{A::SpeedMode,Id(SpeedMode::Normal)},0,L"Normal",normal,Tone::Soft},
            {{A::SpeedMode,Id(SpeedMode::Nightcore)},0,L"Nightcore",mode==SpeedMode::Nightcore,Tone::Soft},
            {{A::SpeedMode,Id(SpeedMode::SpeedUp)},0,L"Speed Up",mode==SpeedMode::SpeedUp,Tone::Soft}
        },false,modes.w<300?13.f:14.f);
        auto rateText=std::format(L"{:.2f}×",fx.speed.ratio());
        auto step=[&](int delta,float center,bool disabled){
            auto& n=button({A::SpeedStep,0,delta},{center-19,cy-19,38,38},delta<0?ic::remove:ic::add,
                delta<0?L"Decrease speed":L"Increase speed",theme.high,disabled?theme.muted:theme.ink,21);
            n.disabled=disabled;
            n.status=rateText;
        };
        step(-1,right-129,normal||fx.speed.percent<=PlaybackSpeed::minimum);
        step(1,right-19,normal||fx.speed.percent>=PlaybackSpeed::maximum);
        canvas.text(rateText,{right-110,cy-18,72,36},18,normal?theme.sub:theme.accent,710,Mid);
        y=card.b()+13;
    }
    float cardW=(w-24)/3;
    float cardH=std::clamp(mainRect.b()-y-24,170.f,209.f);
    auto dial=[&](int index,View label,Action action,Action toggleAction,Spring& motionValue,float v,float max,View suffix){
        Rect card{x+(cardW+12)*index,y,cardW,cardH};
        auto dialMotion=motion(card,entryProgress(float(index+2)));
        canvas.box(card,28,theme.low);
        float d=std::min({cardW-36,cardH-68,121.f});
        auto face=card.center(d,d).move(0,-20);
        auto& n=node(action,face.inset(-8),label);
        n.range=n.dial=true;n.lo=0;n.hi=max;n.value=v;n.track=screen(face);
        motionValue.to(v);
        if(pressed==n.key)motionValue.jump(v);
        tick(motionValue,spatial,.003);
        float phase=std::clamp(motionValue.get()/max,0.f,1.f);
        float radius=d*.5f-4;
        float turn=pi*1.5f,from=pi*.75f;
        auto activeInk=index?mix(theme.accent,theme.alt,.18f):theme.accent;
        float weight=4+n.hover.unit()+2*n.press.unit();
        canvas.arc(face.cx(),face.cy(),radius,from,turn,4,theme.muted.alpha(.66f));
        canvas.arc(face.cx(),face.cy(),radius,from,turn*phase,weight,activeInk,2.5f,
            reduce?0.f:phase*3.f+n.hover.unit()*4.f);
        float angle=from+turn*phase;
        canvas.circle(face.cx()+radius*std::cos(angle),face.cy()+radius*std::sin(angle),6.5f+n.press.unit()*2,
            v?activeInk:theme.sub);
        canvas.text(std::to_wstring(int(v))+Str(suffix),face.center(d-6,33),d<100?17.f:20.f,theme.ink,710,Mid);
        if(keyboard&&focus==n.key)canvas.box(face.inset(-8),d*.5f+8,theme.accent,2);
        auto b=Rect{card.cx()-24,card.b()-62,48,27};
        auto& sw=node(toggleAction,b.inset(-4),Str(v?L"Disable ":L"Enable ")+Str(label),v>0);
        toggle(b,sw);
        if(keyboard&&focus==sw.key)canvas.box(b.inset(-3),16,theme.accent,2);
        canvas.text(label,{card.x+4,card.b()-33,card.w-8,25},14.5f,theme.ink,640,Mid);
    };
    dial(0,L"Bass boost",A::Bass,A::ToggleBass,eq.bass,fx.bass,12,L" dB");
    dial(1,L"Crossfade",A::Fade,A::ToggleFade,eq.fade,float(fx.fade),15,L" s");
    auto card=Rect{x+2*(cardW+12),y,cardW,cardH};
    {
        auto levelMotion=motion(card,entryProgress(4));
        auto& normalize=node(A::Normalize,card,L"ReplayGain",fx.normalize);
        auto f=normalize.select.unit();
        canvas.box(card,28,mix(theme.low,theme.tint,f*.63f));
        auto seal=card.center(std::min(cardW-31,91.f),std::min(cardW-31,91.f)).move(0,-22);
        canvas.form(seal,mix(theme.high,theme.accent,normalize.color.unit()),shape::Form::Sunny,
            .26f+.74f*f,-16+f*47+normalize.hover.unit()*14);
        for(int i=-3;i<=3;++i){
            float barHeight=std::lerp(9.f+float((i+4)*13%37),27.f,f);
            canvas.box({seal.cx()+i*7-2,seal.cy()-barHeight*.5f,4,barHeight},2,mix(theme.sub,theme.onAccent,f));
        }
        toggle({card.cx()-24,card.b()-62,48,27},normalize);
        canvas.text(L"ReplayGain",{card.x+4,card.b()-33,card.w-8,25},14.5f,theme.ink,640,Mid);
        state(normalize,card,28,theme.ink);
    }
    endScroll(card.b());
}
}
