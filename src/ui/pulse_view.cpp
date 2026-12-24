#include "ui/app.h"

namespace pm {
namespace {
using namespace rhythm;
using Form=shape::Form;
const auto night=Color::rgb(0x110f22),white=Color::rgb(0xfffbff),soft=Color::rgb(0xe6e1f7);
const auto mint=Color::rgb(0x87f4d7),iris=Color::rgb(0xd4b5ff),gold=Color::rgb(0xffce8c),rose=Color::rgb(0xffadb8);
constexpr float tau=6.2831853f;
Color pigment(Kind kind){
    return kind==Kind::Tap?mint:kind==Kind::PairStart||kind==Kind::PairEnd?iris:gold;
}
void ring(Canvas& c,Point p,float radius,float stroke,Color ink){
    c.arc(p.x,p.y,radius,0,tau,stroke,ink);
}
float smooth(float t){
    t=std::clamp(t,0.f,1.f);
    return t*t*(3-2*t);
}
void arrow(Canvas& c,Point p,Point direction,float size,Color ink){
    auto forward=direction*(size/std::max(.01f,distance({},direction)));
    Point side{-forward.y,forward.x};
    auto point=p+forward*.5f;
    for(float sign:{-1.f,1.f}){
        auto q=p-forward*.44f+side*(sign*.82f);
        c.line(q.x,q.y,point.x,point.y,std::max(1.5f,size*.34f),ink);
    }
}
void trail(Canvas& c,const Note& note,Rect r,float radius,float opacity,float progress=0){
    auto screen=[&](Point p){return shape::P{r.x+p.x*r.w/width,r.y+p.y*r.w/width};};
    auto a=screen(note.head),b=screen(note.bend),tip=screen(note.tip());
    auto stroke=[&](float size,Color color){c.quadratic(a,b,tip,size,color.alpha(opacity));};
    stroke(radius*1.53f+4,night.alpha(.9f));
    stroke(radius*1.53f,gold.alpha(.95f));
    stroke(radius*1.40f,Color::rgb(0x39293a));
    stroke(radius*1.20f,Color::rgb(0x51383e).alpha(.85f));
    bool reverse=note.kind==Kind::Reverse;
    bool returning=reverse&&progress>=.5f;
    if(radius>12){
        int steps=std::clamp(int(distance(note.head,note.tip())/31),3,10);
        for(int i=1;i<steps;++i){
            double t=double(i)/steps;
            if(reverse)t=returning?1-t*.5:t*.5;
            auto dot=screen(note.at(std::lerp(note.time,note.end,t)));
            c.circle(dot.x,dot.y,radius*.064f,gold.alpha((t>=progress?.9f:.24f)*opacity));
        }
    }
    Point end=returning?Point{a.x,a.y}:Point{tip.x,tip.y};
    if(reverse&&!returning){
        c.circle(end.x,end.y,radius*.53f,gold.alpha(opacity));
        arrow(c,end,note.bend-note.turn,radius*.34f,night.alpha(opacity));
    }else{
        ring(c,end,radius*.43f,std::max(1.4f,radius*.063f),gold.alpha(opacity));
        c.circle(end.x,end.y,radius*.12f,gold.alpha(opacity));
    }
}

// Frame just the opening gesture of the most demanding section. The same
// transform is applied to all heads, control points and slider ends.
void preview(Canvas& c,const Chart& map,Rect area){
    auto first=std::lower_bound(map.notes.begin(),map.notes.end(),map.peakAt,
        [](const Note& n,double at){return n.time<at;});
    if(first==map.notes.end())return;
    auto last=first+std::min<std::ptrdiff_t>(5,map.notes.end()-first);
    Point lo=first->head,hi=lo;
    for(auto i=first;i!=last;++i)for(auto p:{i->head,i->bend,i->tip()}){
        lo.x=std::min(lo.x,p.x);hi.x=std::max(hi.x,p.x);
        lo.y=std::min(lo.y,p.y);hi.y=std::max(hi.y,p.y);
    }
    auto mid=(lo+hi)*.5f;
    auto k=std::min((area.w-28)/std::max(1.f,hi.x-lo.x),(area.h-28)/std::max(1.f,hi.y-lo.y));
    float radius=std::clamp(k*map.radius,6.f,11.f);
    Rect frame{area.cx()-k*mid.x,area.cy()-k*mid.y,width*k,height*k};
    auto at=[&](Point p){return Point{frame.x+p.x*k,frame.y+p.y*k};};
    for(auto i=first;i!=last;++i){
        if(i!=first){
            auto from=at((i-1)->tail),to=at(i->head);
            bool pair=i->kind==Kind::PairEnd;
            c.line(from.x,from.y,to.x,to.y,pair?5.f:1.6f,pair?iris.alpha(.66f):white.alpha(.56f));
        }
        if(i->path())trail(c,*i,frame,radius,.94f);
    }
    for(auto i=last;i!=first;){
        --i;
        auto p=at(i->head);
        auto color=pigment(i->kind);
        c.circle(p.x,p.y,radius+1,night);
        c.circle(p.x,p.y,radius,color);
        if(i->kind==Kind::Hold)ring(c,p,radius+2,1.4f,gold);
        if(i==first)ring(c,p,radius+3,1.5f,color);
        c.text(std::to_wstring(i-first+1),{p.x-radius,p.y-radius,2*radius,2*radius},radius*1.13f,night,810,Mid);
    }
}
void patternIcon(Canvas& c,Rect box,int index,Color ink){
    float x=box.cx(),y=box.cy();
    if(index==0){
        ring(c,{x,y},8,2,ink);
        c.circle(x,y,3,ink);
    }else if(index==1){
        c.line(x-5,y+3,x+5,y-3,6,ink.alpha(.35f));
        for(float s:{-1.f,1.f})c.circle(x+s*6,y-s*3,4.5f,ink);
    }else{
        c.line(x-6,y+4,x+6,y-4,11,ink.alpha(.36f));
        c.circle(x-6,y+4,4.5f,ink);
        ring(c,{x+6,y-4},3.8f,1.5f,ink);
    }
}
}

void App::pulseBackground(Rect full){
    auto wide=current|0x8000000000000000ull;
    bool setup=pulse.phase==Phase::Setup;
    auto track=active();
    auto size=artworkSize(std::max(full.w,full.h)*scale,true);
    // No system art, icons, generated tiles or loading shimmer on the
    // playfield. A smaller copy of this same cover can stand in while
    // the full-resolution request is in flight.
    bool hasSource=track&&(track->music()||!track->path.empty());
    if(hasSource&&canvas.imageSize(wide)<size)queueCover(current,size,true);
    size_t key=hasSource?(canvas.imageSize(wide)?wide:canvas.imageSize(current)?current:0):0;
    if(key!=pulse.coverKey){
        if(!pulse.coverKey)pulse.art.jump(0);
        if(pulse.backdrop)canvas.clearScene();
        pulse.backdrop=false;
        pulse.coverKey=key;
    }
    uint32_t rgb=key&&seeds.contains(current)?seeds.at(current):0x8756dc;
    if(!dynamic)rgb=seed;
    if(pulse.paletteSeed!=rgb||pulse.night!=dark||!pulse.colors.surface.a){
        pulse.paletteSeed=rgb;pulse.night=dark;
        pulse.colors=Theme::make(rgb,dark);
    }
    pulse.art.to(1);tick(pulse.art,slowEffect);
    pulse.reveal.to(1);tick(pulse.reveal,spatial);
    pulse.page.to(1);tick(pulse.page,fast);
    bool dimmed=pulse.live()||pulse.phase==Phase::Paused||(setup&&pulse.tab==2);
    pulse.shade.to(dimmed?pulse.dim*.01:setup?0.:.36);
    tick(pulse.shade,slowEffect);

    // Cache only the settled image and scrims. The field, cursor and all
    // controls stay live. A resize/device reset discards Canvas::scene.
    const auto black=Color::rgb(0);
    if(!key){
        canvas.begin(black);
        return;
    }
    bool cache=pulse.live()&&!pending.contains(wide)&&!pulse.art.active()&&
        !pulse.shade.active()&&full.w*full.h*scale*scale<=9000000;
    if(cache&&pulse.backdrop&&canvas.stored()){
        canvas.replay(true);
        return;
    }
    if(pulse.backdrop&&!cache)canvas.clearScene();
    pulse.backdrop=cache;
    canvas.begin(black,cache);
    canvas.image(key,full,0,pulse.art.unit());
    canvas.box(full,0,black.alpha(pulse.shade.unit()));
    if(pulse.shade.unit()>=.999f){
        if(cache)canvas.replay(false);
        return;
    }
    // Separate scrims for metadata and HUD. No panel under the playfield.
    float top=std::min(160.f,full.h*.2f);
    canvas.gradient({0,0,full.w,top},0,night.alpha(.68f),night.alpha(0),true);
    float lower=setup?std::min(500.f,full.h*.65f):std::min(145.f,full.h*.2f);
    canvas.gradient({0,full.h-lower,full.w,lower},0,night.alpha(0),night.alpha(setup?.97f:.72f),true);
    if(cache)canvas.replay(false);
}

void App::pulseSlider(Action act,Rect r,View name,int value,Color ink,bool wide){
    int lo=act.type==A::PulseSetting&&act.arg==4?-200:0;
    int hi=lo?200:100;
    auto& n=node(act,r,name);
    n.range=true;n.vertical=false;n.value=value;n.lo=lo;n.hi=hi;n.track=screen(r);
    float t=float(value-lo)/(hi-lo),x=std::lerp(r.x+4,r.r()-4,t);
    float cy=r.cy(),press=n.press.unit(),hover=n.hover.unit();
    float size=std::min(r.h*.52f,wide?16.f:11.f);
    float handle=std::min(r.h-1,size+14+2*hover);
    float gap=6-press,handleW=4-press*1.6f;
    auto track=mix(theme.low,ink,.19f);
    if(wide)track=mix(theme.tint,ink,.24f);
    // A vertical handle with a gap on either side remains distinct even at
    // the minimum value. The stop dot marks the maximum without extra ticks.
    if(x-gap>r.x)canvas.box({r.x,cy-size/2,x-gap-r.x,size},size*.5f,ink);
    if(x+gap<r.r())canvas.box({x+gap,cy-size/2,r.r()-x-gap,size},size*.5f,track);
    if(x+gap+5<r.r()-4)canvas.circle(r.r()-size*.5f,cy,1.9f,ink);
    if(lo&&std::abs(x-r.cx())>9)canvas.circle(r.cx(),cy,2.2f,t>.5f?theme.low:ink);
    if(hover>0||press>0)canvas.circle(x,cy,handle*.68f,ink.alpha(.11f*hover+.06f*press));
    canvas.box({x-handleW*.5f,cy-handle/2,handleW,handle},handleW*.5f,ink);
    if(n.key==focus&&keyboard)canvas.box(r.inset(-2),12,ink,2);
}

void App::pulseSetup(Rect r){
    auto& t=theme;
    auto& map=pulse.chart;
    auto& opt=pulse.options;
    bool tiny=r.w<750,shorter=r.h<522;
    float panelWidth=std::min(r.w-(tiny?215.f:308.f),std::clamp(r.w*.435f,337.f,518.f));
    float pad=tiny?16.f:shorter?19.f:24.f;
    float radius=tiny?29.f:40.f;
    float enterOffset=1-pulse.reveal.get();
    Rect sheet{r.r()-panelWidth+enterOffset*44,r.y,panelWidth,r.h};
    float titleWidth=sheet.x-r.x-(tiny?15:44);
    float songSize=std::clamp(titleWidth*.119f,31.f,78.f);
    float bottom=r.b()+enterOffset*19;
    bool compact=tiny||shorter;
    float stripH=compact?74.f:102.f;
    float rowY=bottom-stripH-(compact?40.f:58.f);
    float subtitleH=compact?24.f:32.f;
    float x=r.x;
    // Let long names step down through the display type scale before
    // DirectWrite applies its usual ellipsis.
    float measured=canvas.text(active()->title,{0,0,24000,110},songSize,{},820,Left,0,false,-1);
    if(measured>titleWidth)songSize=std::max(compact?25.f:38.f,songSize*titleWidth/measured);
    float titleY=rowY-subtitleH-songSize*1.2f-8;
    if(pulse.coverKey)canvas.glow({x-titleWidth*.75f,titleY-115,titleWidth*2,450},night.alpha(.48f));
    canvas.text(active()->title,{x-2,titleY,titleWidth,songSize*1.22f},songSize,white,820,Left,0,false,-1);
    canvas.text(active()->artist,{x,rowY-subtitleH-6,titleWidth,subtitleH},compact?16:22,soft,590);
    Str tempo=pulse.analyzing?L"Analyzing…":pulse.analysis->bpm>0?
        std::format(L"{:.0f} BPM",pulse.analysis->bpm):L"Free rhythm";
    auto metadata=[&](wchar_t icon,View value,float left){
        float font=compact?13.f:15.f;
        canvas.icon(icon,{left,rowY,20,28},compact?17.f:20.f,soft);
        return left+25+canvas.text(value,{left+25,rowY,132,28},font,white,640)+(compact?11:24);
    };
    float nextX=metadata(ic::graphic_eq,tempo,x);
    if(!pulse.analyzing){
        nextX=metadata(ic::schedule,timeText(pulse.analysis->duration),nextX);
        if(nextX+124<x+titleWidth)
            nextX=metadata(ic::adjust,std::format(L"{} targets",map.notes.size()),nextX);
        if(resolveSpeed(fx,mixState).ratio()!=1&&nextX+88<x+titleWidth)
            metadata(ic::speed,std::format(L"{:.2f}×",resolveSpeed(fx,mixState).ratio()),nextX);
    }

    Rect strip{x,bottom-stripH,std::min(titleWidth,compact?368.f:462.f),stripH};
    if(!map.notes.empty()){
        bool tight=strip.w<345;
        float d=strip.h-10;
        Rect badge{strip.x,strip.y+5,d,d};
        canvas.form(badge,iris,Form::Sunny,.96f,-9);
        canvas.text(std::to_wstring(map.effort),{badge.x,badge.y+d*.14f,d,d*.49f},d*.39f,night,830,Mid);
        canvas.text(L"Effort",{badge.x,badge.y+d*.56f,d,d*.2f},d*.15f,night,660,Mid);
        Rect peak{badge.r()+10,strip.y+4,strip.w-d-10,strip.h-8};
        canvas.box(peak,compact?19:27,night.alpha(.69f));
        float edge=peak.x+(tight?9:19);
        if(!tight){
            canvas.text(std::format(L"Peak {}",map.peak),{edge,peak.cy()-26,100,28},compact?16:20,white,720);
            canvas.text(timeText(map.peakAt),{edge,peak.cy()+2,84,24},compact?13:15,soft,580);
            edge+=compact?82:102;
        }
        preview(canvas,map,{edge,peak.y+2,peak.r()-edge-10,peak.h-4});
        if(tight)canvas.text(std::format(L"Peak {}  ·  {}",map.peak,timeText(map.peakAt)),
            {strip.x,strip.b()-3,strip.w,22},12,soft,600,Mid);
    }else{
        float d=stripH*.72f;
        Rect stamp{strip.x,strip.cy()-d*.5f,d,d};
        if(pulse.analyzing&&!reduce)moving=true;
        canvas.form(stamp,iris,Form::Cookie,.95f,pulse.analyzing&&!reduce?float(std::fmod(clock*82,360.)):0);
        canvas.icon(pulse.analyzing?ic::graphic_eq:ic::music_off,stamp,d*.46f,night);
        canvas.text(pulse.analyzing?std::format(L"{}%",pulse.progress):L"No targets",
            {stamp.r()+10,stamp.y,titleWidth-d-10,d},compact?17:26,white,710);
    }

    // A single elevated settings sheet leaves the centre of the artwork
    // visible. The native connected group supplies the width/shape springs.
    canvas.box(sheet.move(0,7).inset(-3),radius+3,night.alpha(.15f));
    canvas.box(sheet,radius,t.surface.alpha(canvas.solidMaterials?1.f:.985f));
    float navH=shorter?40.f:46.f;
    x=sheet.x+pad;
    float w=sheet.w-2*pad;
    float y=sheet.y+pad;
    float navW=w-navH-10;
    bool icons=navW>=326;
    connected({x,y,navW,navH},{
        {{A::PulseTab,0},wchar_t(icons?ic::bubble_chart:0),L"Patterns",pulse.tab==0,Tone::Soft,true,1.13f},
        {{A::PulseTab,1},wchar_t(icons?ic::bolt:0),L"Skills",pulse.tab==1,Tone::Soft,true,1.f},
        {{A::PulseTab,2},wchar_t(icons?ic::palette:0),L"Display",pulse.tab==2,Tone::Soft,true,1.f}
    },false,tiny?13.f:15.f);
    button(A::PulseReset,{x+w-navH,y,navH,navH},ic::refresh,
        pulse.tab==2?L"Reset dim":L"Reset map settings",t.low,t.ink,21);
    y+=navH+(shorter?10:17);

    float playH=shorter?50.f:64.f;
    Rect play{x,sheet.b()-pad-playH,w,playH};
    float gap=shorter?9.f:16.f;
    Rect settingsArea{x,y+(1-pulse.page.get())*11,w,play.y-y-gap};
    float inner=tiny?13.f:17.f;
    float left=x+inner,span=w-inner*2;
    y=settingsArea.y;
    auto row=[&](int index,View label,int value,Rect box,Color color,View secondary){
        bool pattern=index>=1&&index<=3;
        float font=shorter?14.f:16.f;
        float h=std::min(34.f,box.h*.51f);
        float off=(box.h-h-21)*.5f;
        float top=box.y+off;
        if(pattern)patternIcon(canvas,{left,top,23,21},index-1,color);
        float prefix=pattern?31.f:0;
        float nameWidth=canvas.text(label,{left+prefix,top,span-prefix-52,21},font,t.ink,650);
        Str display=index==4?std::format(L"{:+} ms",value):std::to_wstring(value);
        float used=canvas.text(display,{left+span-82,top,82,21},font,color,790,Right);
        if(!secondary.empty()){
            float a=left+prefix+nameWidth+8;
            float room=left+span-a-used-17;
            if(room>46)canvas.text(secondary,{a,top,room,21},shorter?12:13,t.sub,520,Right);
        }
        pulseSlider({A::PulseSetting,Id(index)},{left,top+21,span,h},label,value,color);
    };
    bool playable=!map.notes.empty()||pulse.updating,retry=!pulse.error.empty();
    float foot=retry||(!playable&&!pulse.analyzing)?38.f:shorter?23.f:29.f;
    float space=settingsArea.h-foot;
    float join=shorter?3.f:5.f;
    Color jade=dark?mint:Color::rgb(0x006c55);
    Color peach=dark?gold:Color::rgb(0x8b4d00);
    Color violet=dark?iris:Color::rgb(0x6f43ad);
    if(pulse.tab==2)pulseDisplay({x,y,w,settingsArea.h-(retry?foot:0)});
    else if(pulse.tab==1){
        constexpr View labels[]{L"Jumps",L"Flow aim",L"Bursts",L"Stamina",L"Finger control",L"Slider tech"};
        static_assert(std::size(labels)==SkillCount);
        float blockH=(space-2*join)/3;
        for(int i=0;i<SkillCount;++i){
            auto pos=y+(i/2)*(blockH+join);
            if(i%2==0)canvas.box({x,pos,w,blockH},shorter?17:23,t.low);
            auto second=playable?std::format(L"Map {}",map.measured[i]):Str{};
            row(5+i,labels[i],opt.weights[i],{x,pos+(i%2)*blockH/2,w,blockH/2},
                i<2?jade:i<4?violet:peach,second);
        }
    }else{
        const auto tier=opt.difficulty<25?L"Easy":opt.difficulty<55?L"Normal":opt.difficulty<80?L"Hard":L"Expert";
        float big=space*.26f;
        float step=(space-big-join*2)/4;
        Rect top{x,y,w,big};
        canvas.box(top,shorter?18:25,t.tint);
        float trackH=std::min(39.f,big*.42f);
        float lineH=big-trackH-4;
        float mainY=y+lineH*.5f+3;
        canvas.text(L"Difficulty",{left,mainY-14,span-95,28},shorter?16:18,t.onTint,720);
        if(span>227){
            float tagW=shorter?66.f:76.f;
            Rect tag{left+(shorter?83.f:96.f),mainY-12,tagW,24};
            canvas.box(tag,12,t.onTint.alpha(.13f));
            canvas.text(tier,tag,shorter?12:13,t.onTint,680,Mid);
        }
        canvas.text(std::to_wstring(opt.difficulty),{left+span-80,mainY-24,80,48},
            shorter?26:35,t.onTint,820,Right);
        pulseSlider({A::PulseSetting,0},{left,top.b()-trackH-5,span,trackH},L"Difficulty",opt.difficulty,t.accent,true);
        y+=big+join;
        canvas.box({x,y,w,step*3},shorter?17:23,t.low);
        row(1,L"Singles",opt.singles,{x,y,w,step},jade,playable?std::format(L"{} notes",map.singles):Str{});
        row(2,L"Doubles",opt.doubles,{x,y+step,w,step},violet,playable?std::format(L"{} pairs",map.doubles):Str{});
        auto types=span>356&&map.holds?std::format(L"{} still · {} slide · {} return",
            map.stationary,map.holds-map.stationary-map.reverses,map.reverses):std::format(L"{} holds",map.holds);
        row(3,L"Holds",opt.holds,{x,y+2*step,w,step},peach,playable?types:Str{});
        y+=step*3+join;
        canvas.box({x,y,w,step},shorter?17:23,t.low);
        row(4,L"Timing offset",pulse.offset,{x,y,w,step},t.accent,{});
    }
    if(pulse.tab!=2||retry){
        View hint=retry?View(pulse.error):!playable&&!pulse.analyzing?L"No targets. Try a higher difficulty or another song.":
            pulse.tab==1?L"Map shows the measured demand out of 100.":L"Positive offset delays the targets.";
        canvas.text(hint,{x+1,settingsArea.b()-foot+2,w-2,foot},tiny?12:13,retry?t.red:t.sub,500,Mid,0,true);
    }
    if(playable||retry){
        auto label=pulse.startPending?L"Starting…":retry?L"Try again":L"Start round";
        auto& n=node(A::PulseStart,play,label);
        float down=n.press.unit(),hover=n.hover.unit();
        auto buttonBox=play.inset(2*down-hover);
        auto round=buttonBox.h*(.5f-.23f*down-.08f*hover);
        canvas.box(buttonBox,round,t.accent);
        state(n,buttonBox,round,t.onAccent);
        float font=shorter?18.f:21.f;
        float labelW=canvas.text(label,{0,0,400,40},font,{},790);
        Rect content=buttonBox.center(labelW+40,buttonBox.h);
        canvas.icon(retry?ic::refresh:ic::play_arrow,{content.x+hover*2,content.y,33,content.h},32,t.onAccent,true);
        canvas.text(label,{content.x+36,content.y,labelW+4,content.h},font,t.onAccent,790);
        if(w>342){
            auto key=buttonBox.center(59,26);
            key.x=buttonBox.r()-key.w-18;
            canvas.box(key,10,t.onAccent.alpha(.13f));
            canvas.text(L"Space",key,12,t.onAccent,630,Mid);
        }
    }else{
        canvas.box(play,playH/2,t.high);
        if(pulse.analyzing){
            canvas.mask(play,playH/2);
            canvas.box({play.x,play.y,play.w*pulse.progress/100.f,play.h},0,t.accent.alpha(.24f));
            canvas.unmask();
        }
        canvas.text(pulse.analyzing?L"Finding the beat…":L"Map unavailable",play,16,t.ink,630,Mid);
    }
}

namespace {
constexpr View grades[]{L"Miss",L"Good",L"Great",L"Perfect"};
const Color results[]{rose,gold,iris,mint};
void reaction(Canvas& c,const Feedback& f,Point p,float radius,float age,Rect field,bool reduce,bool retry){
    bool miss=f.cue==Cue::Miss,aim=f.cue==Cue::Aim,early=f.cue==Cue::Early;
    bool prompt=aim||early||f.cue==Cue::Late;
    bool grip=f.cue==Cue::Head||f.cue==Cue::Regrip;
    float life=prompt?.245f:grip?.20f:miss?.43f:.33f;
    if(age<0||age>=life)return;
    float t=age/life,fade=1-smooth((t-.48f)/.52f);
    auto color=early?gold:grip?gold:results[int(f.grade)];
    if(!reduce){
        float out=1-(1-t)*(1-t);
        float size=aim?radius*.38f:radius;
        ring(c,p,size*(miss?1-out*.34f:1+out*.66f),3.2f-2*t,color.alpha((1-t)*.9f));
        if(!miss&&!prompt&&!grip){
            float halo=size*(1.26f+.42f*out);
            c.glow({p.x-halo,p.y-halo,2*halo,2*halo},color.alpha(.48f*(1-out)));
            for(int i=0;i<8;++i){
                float a=tau*(i+.5f)/8;
                Point dir{std::cos(a),std::sin(a)};
                auto start=p+dir*(size*(.85f+out*(i%2?.95f:.71f)));
                auto end=start+dir*(size*(1-t)*.24f);
                c.line(start.x,start.y,end.x,end.y,2.8f-1.6f*t,color.alpha(fade));
            }
        }
    }
    if(grip)return;
    View label=retry?L"Retry":early?L"Early":aim?L"Aim":f.cue==Cue::Late?L"Late":
        f.cue==Cue::Improved?L"Better!":grades[int(f.grade)];
    float w=label.size()>=6?78.f:62.f;
    float lift=prompt||retry?radius+22:std::clamp(radius*.68f,22.f,31.f);
    float y=p.y-lift-(reduce?0:14*t);
    if(y-13<field.y)y=p.y+lift+(reduce?0:14*t);
    Rect badge{std::clamp(p.x-w/2,field.x,field.r()-w),std::clamp(y-13,field.y,field.b()-26),w,26};
    c.box(badge,13,night.alpha(.89f*fade));
    c.text(label,badge,15,color.alpha(fade),780,Mid);
}

void target(Canvas& c,const Note& note,Point p,float radius,Color color,float opacity,float focus,
            float lead,float late,float progress,bool held,bool tracking){
    bool hold=note.kind==Kind::Hold;
    if(held&&!tracking)color=rose;
    float rim=std::clamp(radius*.075f,2.f,4.6f);
    float brightness=opacity*focus;
    if(brightness>.01f){
        float edge=radius*1.88f;
        c.glow({p.x-edge,p.y-edge,2*edge,2*edge},color.alpha(.52f*brightness));
    }
    if(!held&&lead>0){
        // The approach radius is linear in song time and meets the actual
        // hit boundary exactly. Only the entrance opacity is eased.
        float halo=radius*(1+lead*2.24f);
        float weight=opacity*(.50f+.50f*focus)*(1-smooth((lead-.63f)/.37f));
        ring(c,p,halo,rim+1.8f,night.alpha(weight*.78f));
        ring(c,p,halo,rim*(.58f+.34f*focus),color.alpha(weight));
    }
    if(held){
        ring(c,p,radius*1.55f,rim+2,night.alpha(.65f));
        ring(c,p,radius*1.55f,rim,tracking?white.alpha(.62f):rose);
        c.arc(p.x,p.y,radius*1.55f,-tau*.25f,tau*progress,rim*1.56f,color);
    }
    c.circle(p.x,p.y+radius*.065f,radius+rim*1.65f,night.alpha(.72f*opacity));
    c.circle(p.x,p.y,radius+rim,night.alpha(.98f*opacity));
    c.circle(p.x,p.y,radius-rim*.72f,mix(night,color,.26f+.58f*focus).alpha(opacity));
    ring(c,p,radius,rim,mix(color,white,.88f*focus).alpha(opacity));
    if(late>0&&!held){
        c.arc(p.x,p.y,radius+rim*1.65f,-tau*.25f,tau*(1-late),rim,mix(color,rose,late));
    }
    auto ink=(focus>.43f?night:white).alpha(opacity);
    if(held){
        if(hold){
            // A stationary hold fills in place, with no fake direction.
            for(float s:{-1.f,1.f})
                c.line(p.x+s*radius*.41f,p.y-radius*.27f,p.x+s*radius*.41f,p.y+radius*.27f,radius*.14f,ink);
        }else{
            bool back=note.kind==Kind::Reverse&&progress>=.5f;
            float u=note.kind==Kind::Reverse?1-std::abs(2*progress-1):progress;
            auto tangent=(note.bend-note.head)*(1-u)+(note.tip()-note.bend)*u;
            auto dir=tangent*((back?-1.f:1.f)/std::max(.01f,distance({},tangent)));
            arrow(c,p+dir*(radius*.55f),dir,radius*.29f,ink);
        }
    }else{
        auto number=std::to_wstring(note.number);
        c.text(number,{p.x-radius,p.y-radius-(hold?.1f*radius:0),2*radius,2*radius},radius*.93f,ink,820,Mid);
        if(hold){
            c.line(p.x-radius*.23f,p.y+radius*.49f,p.x+radius*.23f,p.y+radius*.49f,rim*1.25f,ink);
            ring(c,p,radius*1.16f,rim*.72f,color.alpha(opacity));
        }
    }
}
}

void App::pulseDisplay(Rect r){
    bool compact=r.w<335||r.h<310;
    auto& t=theme;
    auto wide=current|0x8000000000000000ull;
    float gap=compact?9.f:16.f,controlH=compact?40.f:47.f;
    float controls=gap*2+controlH+61;
    Rect sample{r.x,r.y,r.w,r.h-controls};
    auto black=Color::rgb(0);
    canvas.mask(sample,compact?17:23);
    canvas.box(sample,0,black);
    if(pulse.coverKey)canvas.image(pulse.coverKey,sample,0,1-pulse.dim*.01f);
    // Demonstrate contrast with the actual playfield primitives.
    float radius=std::min(sample.w*.073f,(sample.h-34)*.21f);
    if(radius>=8){
        Note note;note.number=1;
        Point a{sample.x+sample.w*.22f,sample.cy()+radius*.3f};
        Point b{sample.x+sample.w*.58f,sample.cy()-radius*.12f};
        Point d{sample.x+sample.w*.78f,sample.cy()+radius*.62f};
        canvas.line(b.x,b.y,d.x,d.y,radius*.39f,iris.alpha(.78f));
        for(int i=3;i<=8;++i){
            auto p=a+(b-a)*(i/11.f);
            canvas.circle(p.x,p.y,1.6f,white.alpha(.64f));
        }
        note.number=3;note.kind=Kind::PairEnd;
        target(canvas,note,d,radius,iris,.83f,0,.39f,0,0,false,false);
        note.number=2;note.kind=Kind::PairStart;
        target(canvas,note,b,radius,iris,1,0,.23f,0,0,false,false);
        note.number=1;note.kind=Kind::Tap;
        target(canvas,note,a,radius,mint,1,1,.13f,0,0,false,false);
    }
    auto status=pulse.coverKey?L"Song cover":pending.contains(wide)?L"Loading cover…":L"No cover · Black background";
    canvas.text(status,{sample.x,sample.b()-31,sample.w,24},13,white,620,Mid);
    canvas.unmask();
    float y=sample.b()+gap;
    auto glyph=[&](wchar_t icon){return r.w>=360?icon:wchar_t{};};
    const Part presets[]={
        {{A::PulseDim,20},glyph(ic::wb_sunny),L"Bright",pulse.dim==20,Tone::Soft,true},
        {{A::PulseDim,58},glyph(ic::brightness_6),L"Balanced",pulse.dim==58,Tone::Soft,true},
        {{A::PulseDim,92},glyph(ic::nights_stay),L"Dark",pulse.dim==92,Tone::Soft,true}
    };
    connected({r.x,y,r.w,controlH},presets,false,compact?13:14);
    y+=controlH+gap;
    canvas.text(L"Background dim",{r.x,y,r.w-56,23},compact?15:17,t.ink,680);
    canvas.text(std::format(L"{}%",pulse.dim),{r.r()-56,y,56,23},16,t.accent,780,Right);
    pulseSlider(A::PulseDim,{r.x,y+24,r.w,34},L"Background dim",pulse.dim,t.accent,true);
}

void App::pulseField(Rect r,double time){
    const auto& map=pulse.chart;
    auto& run=pulse.session;
    auto screen=[&](Point p){return Point{r.x+p.x*r.w/width,r.y+p.y*r.w/width};};
    float radius=map.radius*r.w/width;
    auto& notes=map.notes;
    if(pulse.phase==Phase::CountIn&&!pulse.timeline.ready())
        time-=(pulse.countdown?std::max(0.,pulse.countdown-clock):1.65)*map.speed;

    bool retry=run.canImprove(map,time);
    if(retry){
        auto p=screen(notes[run.next-1].head);
        ring(canvas,p,radius,4,night.alpha(.82f));
        ring(canvas,p,radius,2.3f,gold);
        canvas.icon(ic::refresh,{p.x-radius,p.y-radius,2*radius,2*radius},radius*.88f,white);
    }
    // Keep bursts under approaching notes. Prompts are drawn last, so
    // the contracting outer ring can never slice through the text.
    auto foreground=[&](const Feedback& f){
        return f.cue==Cue::Early||f.cue==Cue::Late||f.cue==Cue::Aim||
            f.cue==Cue::Improved||(retry&&f.note+1==run.next&&f.timed());
    };
    for(size_t i=std::min(run.events,run.feedback.size());i>0;){
        const auto& f=run.recent(--i);
        float age=float((time-f.time)/map.speed);
        if(age>=0&&age<.45f&&!foreground(f))
            reaction(canvas,f,screen(f.point),radius,age,r,reduce,false);
    }
    size_t until=run.next;
    while(until<notes.size()&&notes[until].time<=time+map.preview)++until;
    auto opacity=[&](size_t i){
        float since=float((time+map.preview-notes[i].time)/map.speed);
        return smooth(since/.135f)*(i==run.next?1.f:i==run.next+1?.89f:i==run.next+2?.70f:.52f);
    };
    // All paths sit under all numbered heads. Fade the link from a
    // completed target instead of popping it off on the key-down frame.
    for(size_t i=until;i>run.next;){
        const auto& n=notes[--i];
        float alpha=opacity(i);
        if(i&&n.time-notes[i-1].end<.95*map.speed){
            auto a=screen(notes[i-1].tail),b=screen(n.head);
            Point delta=b-a;
            float span=distance(a,b);
            float link=alpha;
            if(i==run.next)link*=1-smooth(float((time-run.lastTime)/map.speed)/.105f);
            if(link>.005f&&span>radius*2){
                auto from=a+delta*(radius/span),to=b-delta*(radius/span);
                if(n.kind==Kind::PairEnd){
                    canvas.line(from.x,from.y,to.x,to.y,radius*.53f,night.alpha(.91f*link));
                    canvas.line(from.x,from.y,to.x,to.y,radius*.35f,iris.alpha(.92f*link));
                    arrow(canvas,(a+b)*.5f,delta,radius*.116f,night.alpha(link));
                }else{
                    int steps=std::clamp(int((span-radius*2)/std::max(radius*.37f,9.f)),2,16);
                    for(int j=1;j<steps;++j){
                        auto p=from+(to-from)*(float(j)/steps);
                        canvas.circle(p.x,p.y,std::clamp(radius*.052f,1.4f,3.f),white.alpha(.66f*link));
                    }
                }
            }
        }
        if(n.path()){
            float progress=float(std::clamp((time-n.time)/(n.end-n.time),0.,1.));
            trail(canvas,n,r,radius,alpha,progress);
        }
    }
    for(size_t i=until;i>run.next;){
        const auto& n=notes[--i];
        bool active=i==run.next,held=active&&run.holding>=0;
        auto p=screen(held?n.at(time):n.head);
        float lead=float(std::clamp((n.time-time)/map.preview,0.,1.));
        float late=float(std::clamp((time-n.time)/map.window,0.,1.));
        float emphasis=active?1.f:0.f;
        if(active&&i&&!held&&!reduce){
            float elapsed=float((time-run.lastTime)/map.speed);
            emphasis=std::max(smooth(elapsed/.075f),1-smooth(float((n.time-time)/map.speed)/.115f));
        }
        float progress=held?float(std::clamp((time-n.time)/(n.end-n.time),0.,1.)):0;
        target(canvas,n,p,radius,pigment(n.kind),opacity(i),emphasis,lead,late,progress,held,run.tracking);
        if(held&&!run.tracking&&pulse.synced){
            Rect label{std::clamp(p.x-52,r.x,r.r()-104),std::clamp(p.y-radius*1.56f-35,r.y,r.b()-27),104,27};
            canvas.box(label,13,night.alpha(.91f));
            canvas.text(run.down[run.holding]?L"Follow":L"Hold Z / X",label,15,rose,750,Mid);
        }
    }
    for(size_t i=std::min(run.events,run.feedback.size());i>0;){
        const auto& f=run.recent(--i);
        float age=float((time-f.time)/map.speed);
        if(age>=0&&age<.45f&&foreground(f)){
            bool reaim=f.cue==Cue::Aim&&f.note==run.next&&run.retryUntil>0;
            reaction(canvas,f,screen(reaim?notes[f.note].head:f.point),radius,age,r,reduce,
                reaim||(retry&&f.note+1==run.next&&f.timed()));
        }
    }
    if(pulse.synced&&until==run.next&&time-run.lastTime>.45*map.speed){
        auto wait=run.next<notes.size()?(notes[run.next].time-time)/map.speed:0;
        if(wait>1.5||run.next==notes.size()){
            Str text=wait>0?std::format(L"Next phrase in {:.0f} s",std::ceil(wait)):L"Last note";
            auto cue=r.center(230,48);
            canvas.box(cue,24,night.alpha(.74f));
            canvas.text(text,cue,18,white,620,Mid);
        }
    }
    if(!pulse.synced){
        Str cue=L"Buffering…";
        if(pulse.prepared&&pulse.countdown>clock){
            cue=std::format(L"Ready   {}",std::min(3,int(std::ceil((pulse.countdown-clock)/.55))));
            if(run.holding>=0)cue=run.down[run.holding]?L"Ready to resume":L"Hold Z or X";
        }
        Rect tag{r.cx()-88,r.y-4,176,39};
        canvas.box(tag,20,iris);
        canvas.text(cue,tag,17,night,780,Mid);
    }
    if(!r.has(mx,my)){pulse.traces=0;return;}
    bool held=run.down[0]||run.down[1];
    float age=float((time-std::max(run.pressedAt[0],run.pressedAt[1]))/map.speed);
    float flash=age>=0?1-smooth(age/.115f):0;
    float cursor=std::clamp(radius*.21f,6.f,11.f);
    auto ink=held||flash>.34f?gold:mint;
    if(!reduce){
        // Only the tail is sampled. The tip always uses the latest mouse
        // coordinates, with no spring, smoothing or frame of delay.
        auto pos=pulsePointer();
        auto& trace=pulse.trace;
        if(!pulse.traces||distance(pos,trace[(pulse.traces-1)%trace.size()].p)>1.5f)
            trace[pulse.traces++%trace.size()]={pos,clock};
        Point prior{mx,my};
        for(size_t i=0;i<std::min(trace.size(),pulse.traces);++i){
            auto& item=trace[(pulse.traces-1-i)%trace.size()];
            float strength=1-smooth(float(clock-item.time)/.07f);
            auto p=screen(item.p);
            if(strength<.01f||distance(p,prior)>radius*3)break;
            canvas.line(p.x,p.y,prior.x,prior.y,cursor*.92f*strength,ink.alpha(.62f*strength));
            prior=p;
        }
        if(flash>0)ring(canvas,{mx,my},cursor*(3.2f-1.6f*flash),2.f,gold.alpha(flash));
    }
    canvas.glow({mx-25,my-25,50,50},ink.alpha(.58f));
    canvas.circle(mx,my,cursor+2,night.alpha(.95f));
    ring(canvas,{mx,my},cursor,2.5f,ink);
    canvas.circle(mx,my,cursor*(held?.65f:.44f),white);
}

void App::pulseSummary(Rect full){
    auto& run=pulse.session;
    auto& t=theme;
    bool paused=pulse.phase==Phase::Paused;
    bool tight=full.h<670||full.w<780;
    float size=tight?136.f:176.f;
    float dialogH=paused?(tight?377.f:423.f):(tight?450.f:524.f);
    Rect card=full.center(std::min(full.w-46,paused?454.f:544.f),dialogH).move(0,(1-pulse.reveal.get())*42);
    canvas.box(card.move(0,7).inset(-3),42,night.alpha(.22f));
    canvas.box(card,40,t.surface);
    float gap=tight?20.f:26.f;
    float x=card.x+gap,w=card.w-2*gap,y=card.y+gap;
    canvas.text(paused?L"Paused":L"Round complete",{x,y,w,38},tight?26:30,t.ink,800,Mid);
    canvas.text(active()->title,{x,y+38,w,24},16,t.sub,570,Mid);
    y+=tight?70.f:80.f;
    if(!paused){
        // The inner segments account for all judgements. The outer arc
        // shows accuracy. A single grade is for this round only.
        auto pct=run.accuracy();
        auto rank=pct>=95?L"S":pct>=90?L"A":pct>=80?L"B":pct>=70?L"C":L"D";
        float cx=x+size*.55f,cy=y+size*.5f;
        float reveal=pulse.reveal.unit();
        canvas.form({cx-size*.4f,cy-size*.4f,size*.8f,size*.8f},t.tint,Form::Cookie,reveal,25*(1-reveal));
        ring(canvas,{cx,cy},size*.48f,8,t.high);
        canvas.arc(cx,cy,size*.48f,-tau*.25f,float(pct*.01)*tau*reveal,8,t.accent);
        canvas.text(rank,{cx-size*.5f,cy-size*.5f,size,size},size*.46f,t.onTint,850,Mid);
        float start=-tau*.25f;
        Color colors[]{rose,gold,iris,mint};
        float part=w*.25f,statY=y+size+(tight?12:16);
        constexpr View labels[]{L"Miss",L"Good",L"Great",L"Perfect"};
        for(int i=3;i>=0;--i){
            float sweep=tau*run.counts[i]/std::max(1.f,float(run.next));
            float separation=std::min(sweep*.15f,.083f);
            auto col=dark?colors[i]:mix(t.ink,colors[i],.46f);
            canvas.arc(cx,cy,size*.415f,start+separation*.5f,(sweep-separation)*reveal,4,col);
            start+=sweep;
            Rect block{x+(3-i)*part,statY,part-3,tight?54.f:64.f};
            canvas.box(block,17,mix(t.low,col,.09f));
            canvas.text(labels[i],{block.x,block.y+4,block.w,21},13,col,600,Mid);
            canvas.text(std::to_wstring(run.counts[i]),{block.x,block.y+21,block.w,block.h-24},tight?20:23,t.ink,770,Mid);
        }
        Rect data{x+size*1.2f,y,w-size*1.2f,size};
        canvas.text(L"Score",{data.x,data.cy()-61,data.w,21},15,t.sub,620,Mid);
        canvas.text(std::to_wstring(run.score),{data.x,data.cy()-45,data.w,54},tight?38:44,t.ink,820,Mid);
        for(int i=0;i<2;++i){
            Rect cell{data.x+i*data.w*.5f,data.cy()+18,data.w*.5f,20};
            canvas.text(i?L"Best combo":L"Accuracy",cell,13,t.sub,580,Mid);
            canvas.text(i?std::format(L"{}×",run.best):std::format(L"{:.1f}%",pct),
                {cell.x,cell.y+19,cell.w,28},21,t.accent,760,Mid);
        }
        auto hits=run.next-run.counts[0];
        if(hits){
            int ms=int(std::round(1000*run.timingSum/(hits*pulse.chart.speed)));
            auto average=ms?std::format(L"Average   {} ms {}",std::abs(ms),ms<0?L"early":L"late"):Str(L"Average   On beat");
            if(run.improvements)average+=std::format(L"    ·    {} improved",run.improvements);
            canvas.text(average,{x,statY+(tight?56.f:66.f),w,26},14,t.sub,630,Mid);
        }
    }else{
        Rect scores{x,y,w,tight?58.f:70.f};
        canvas.box(scores,23,t.tint);
        for(int i=0;i<3;++i){
            Rect cell{x+i*w/3,y+5,w/3,20};
            canvas.text(i==0?L"Score":i==1?L"Accuracy":L"Best combo",cell,13,t.onTint,560,Mid);
            auto val=i==0?std::to_wstring(run.score):i==1?std::format(L"{:.1f}%",run.accuracy()):std::format(L"{}×",run.best);
            canvas.text(val,{cell.x,cell.b(),cell.w,scores.h-29},22,t.onTint,790,Mid);
        }
        y=scores.b()+13;
        canvas.text(L"Background dim",{x+7,y,w-75,24},15,t.ink,640);
        canvas.text(std::format(L"{}%",pulse.dim),{x+w-76,y,69,24},15,t.accent,730,Right);
        pulseSlider(A::PulseDim,{x+7,y+24,w-14,33},L"Background dim",pulse.dim,t.accent);
    }
    y=card.b()-gap-104;
    const Part primary[]={{paused?A::PulsePause:A::PulseStart,paused?ic::play_arrow:ic::refresh,
        paused?L"Resume":L"Play again",false,Tone::Filled,true}};
    connected({x,y,w,53},primary,false,18);
    const Part commands[]={{A::PulseStart,ic::refresh,L"Restart",false,Tone::Soft,true},
        {A::PulseSetup,ic::tune,L"Settings",false,Tone::Soft,true},
        {A::PulseBack,ic::close,L"Exit",false,Tone::Soft,true}};
    connected({x,y+62,w,42},std::span(commands).subspan(paused?0:1),false,14);
}

void App::drawPulse(){
    scope=51;
    Rect full{0,0,canvas.w(),canvas.h()};
    float w=full.w,h=full.h;
    auto& run=pulse.session;
    if(pulse.phase==Phase::CountIn&&pulse.prepared){
        if(!pulse.countdown)pulse.countdown=clock+1.65;
        if(clock>=pulse.countdown){
            pulse.resumeAfter=audio->presentation().wall;
            audio->pause(false);
            pulse.phase=Phase::Running;
        }
    }
    double time=pulseTime();
    if(pulse.phase==Phase::Running&&pulse.synced){
        // Drawing can start after an expensive UI update. Do not expire a
        // target past a key that might already be waiting in the queue.
        auto settled=pulse.queueEmpty?pulse.timeline.event(pulse.queueEmpty,pulse.chart.speed)-
            pulse.offset*.001*pulse.chart.speed:time;
        run.update(pulse.chart,settled,pulsePointer());
    }
    moving|=pulse.live();
    pulseBackground(full);
    // Native connected controls use UI::theme. Localise the scene's HCT
    // colours to this pass, preserving the music player's own palette.
    struct Restore { Theme& target;Theme value;~Restore(){target=value;} } restore{theme,theme};
    theme=pulse.colors;
    bool tight=w<816||h<640;
    float margin=tight?14.f:24.f;
    float y=tight?11.f:19.f,diam=tight?40.f:46.f;
    auto chip=night.alpha(.66f);
    if(pulse.live())pulseField(pulseBounds(),time);
    if(pulse.phase!=Phase::Paused){
        button(A::PulseBack,{margin,y,diam,diam},ic::arrow_back,L"Return to player",chip,white,23);
        button(A::Fullscreen,{w-margin-diam*2-7,y,diam,diam},immersive?ic::close_fullscreen:ic::open_in_full,
            L"Full screen",chip,white,21);
        float right=w-margin-diam*2-14;
        auto glyph=pulse.sounds?ic::music_note:ic::music_off;
        auto bg=pulse.sounds?mint:chip,ink=pulse.sounds?night:white;
        if(!pulse.live())pill(A::PulseSounds,{right-133,y,133,diam},glyph,L"Hit sounds",bg,ink,pulse.sounds,15);
        else button(A::PulseSounds,{right-diam,y,diam,diam},glyph,L"Hit sounds",bg,ink,21,99,true,pulse.sounds);
    }
    if(pulse.live()){
        auto duration=std::max(.01,pulse.analysis->duration);
        double played=pulse.timeline.position();
        float fraction=float(std::clamp(played/duration,0.,1.));
        auto& pause=button(A::PulsePause,{w-margin-diam,y,diam,diam},ic::pause,L"Pause",iris,night,22,16,true);
        pause.status=pulse.synced?std::format(L"Playing · {} combo",run.combo):L"Ready";
        auto edge=w-margin-diam*3-31;
        auto start=margin+diam+15;
        float track=std::min(w*.34f,edge-start-158);
        canvas.text(active()->title,{start,y-5,track,25},tight?16:18,white,720);
        canvas.text(timeText(played)+L"  /  "+timeText(duration),{start,y+18,track,19},13,soft,560);
        canvas.wave({start-2,y+diam-7,track,19},fraction,reduce?0:2.3f,float(std::fmod(clock*32,32)),iris,white.alpha(.31f));
        canvas.text(std::format(L"{:07}",run.score),{edge-170,y-9,170,34},tight?24:29,white,800,Right);
        canvas.text(std::format(L"{:.1f}%",run.accuracy()),{edge-126,y+22,126,22},16,mint,700,Right);

        auto cy=h-(tight?31.f:39.f);
        float pop=reduce?0.f:1-smooth(float((time-run.lastTime)/pulse.chart.speed)*6);
        float d=tight?38.f:47.f;
        Rect mark{margin,cy-d/2,d,d};
        canvas.form(mark.inset(-2*pop),gold,Form::Sunny,.94f,8+pop*9);
        canvas.icon(ic::bolt,mark,d*.59f,night,true);
        canvas.text(std::format(L"{}×",run.combo),{mark.r()+9,cy-24-3*pop,154,48},tight?26:33,white,830);
        // The white marker is the last input. Fainter ticks let the
        // player see a trend without looking away from the next target.
        float half=tight?75.f:105.f;
        for(auto [fractionOfWindow,ink]:{std::pair{1.,gold},std::pair{Chart::great,iris},std::pair{Chart::perfect,mint}}){
            float side=float(half*fractionOfWindow);
            canvas.box({w/2-side,cy-3,2*side,6},3,ink.alpha(.87f));
        }
        canvas.box({w/2-1,cy-6,2,12},1,white);
        const Feedback* latest=nullptr;
        for(size_t i=0;i<std::min(run.events,run.feedback.size());++i){
            auto& hit=run.recent(i);
            float age=float((time-hit.time)/pulse.chart.speed);
            if(!hit.timed()||age<0||age>=1.5f)continue;
            float x=w/2+std::clamp(float(hit.error/pulse.chart.window),-1.f,1.f)*half;
            float opacity=1-smooth((age-.55f)/.95f);
            if(!latest){
                canvas.circle(x,cy-9,5,night.alpha(opacity));
                canvas.circle(x,cy-9,3.6f,white.alpha(opacity));
                latest=&hit;
            }else canvas.box({x-1,cy-13,2,7},1,white.alpha(.67f*opacity));
        }
        auto timing=std::format(L"{} / {}",run.next,pulse.chart.notes.size());
        if(latest){
            int ms=int(std::round(latest->error*1000/pulse.chart.speed));
            auto text=std::abs(ms)<5?Str(L"On beat"):std::format(L"{} ms {}",std::abs(ms),ms<0?L"early":L"late");
            timing=text+L"   ·   "+timing;
        }
        canvas.text(timing,{w/2-100,cy+6,200,19},12,soft,600,Mid);
        for(int i=0;i<2;++i){
            Rect key{w-margin-(2-i)*(d+4)+4,cy-d/2,d,d};
            float down=run.down[i]?1.f:1-smooth(float((time-run.pressedAt[i])/pulse.chart.speed)/.135f);
            canvas.box(key.inset(reduce?0:2*down),d*(.31f+.19f*down),mix(white.alpha(.21f),i?iris:mint,down));
            canvas.text(i?L"X":L"Z",key,18,down>.48f?night:white,760,Mid);
        }
        return;
    }
    if(pulse.phase!=Phase::Paused){
        button(A::Mute,{w-margin-diam,y,diam,diam},muted?ic::volume_off:ic::volume_up,muted?L"Unmute":L"Mute",chip,white,21);
        Rect mark{margin+diam+16,y,diam,diam};
        canvas.form(mark,iris,Form::Cookie,.94f,12);
        canvas.icon(ic::graphic_eq,mark,diam*.59f,night,true);
        canvas.text(L"Pulse",{mark.r()+7,y,119,diam},tight?23:27,white,810,Left,0,false,-.45f);
    }
    if(pulse.phase==Phase::Setup){
        float side=std::clamp(w*.081f-39,16.f,132.f);
        float space=h-(tight?102.f:132.f);
        float tall=std::clamp(space,440.f,624.f);
        float top=(h-tall)*.5f+(tight?5:13);
        pulseSetup({side,top,w-side*2,tall});
        if(top+tall+34<=h)
            canvas.text(tight?L"Aim + Z / X    ·    Hold gold    ·    Follow arrows to return    ·    S for hit sounds":
                L"Aim and tap Z or X    ·    Hold underlined notes    ·    Follow gold paths and turn at arrows    ·    S for hit sounds",
                {8,h-(tight?32.f:42.f),w-16,28},tight?12:14,soft,570,Mid);
    }else pulseSummary(full);
}
}
