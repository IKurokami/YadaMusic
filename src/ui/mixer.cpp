#include "ui/app.h"
#include "ui/sur.h"
#include "ui/beat_strip.h"
#include "audio/auto_tempo.h"
#include <numbers>

namespace pm {
namespace {
using D=Decks;
constexpr float pi=std::numbers::pi_v<float>;
// The leading columns light one dot at a time. A second wave settles the
// entire strip into solid segments after the hold has committed.
void holdSegments(Canvas& canvas,Rect r,float progress,float finish,float opacity,bool reduce){
    constexpr int count=18;
    const float dx=r.w/count;
    const float edge=progress*(count+1);
    auto red=Color::rgb(0xd62f49),light=Color::rgb(0xffadb3);
    canvas.mask(r,10);
    canvas.box(r,10,Color::rgb(0x19191c).alpha(opacity));
    for(int k=0;k<count;k++){
        float fill=std::clamp(edge-k,0.f,1.f);
        float flash=reduce?0.f:std::max(0.f,1-std::abs((finish>=0?finish*(count+5):edge-1.5f)-k)*.46f);
        float solid=finish<0?0.f:std::clamp((finish*(count+5)-k-1)*.5f,0.f,1.f);
        Rect bar{r.x+dx*k+.6f,r.y,dx-1.2f,r.h};
        auto color=mix(red,light,flash*.86f);
        canvas.box(bar,0,mix(Color::rgb(0x2e2e33),color,fill*(.46f+solid*.54f)).alpha(opacity));
        if(solid>=1||!fill||reduce)continue;
        int dots=std::max(1,int(bar.w/2.7f));
        float step=bar.w/dots;
        for(int j=0;j<dots;j++)for(int row=0;row<12;row++){
            float threshold=float((j*5+row*7+k*3)%13)/13;
            if(fill<=threshold)continue;
            float x=bar.x+(j+.5f)*step,y=r.y+(row+.5f)*r.h/12;
            canvas.circle(x,y,std::min(1.f,step*.39f),mix(color,light,.17f).alpha(opacity*(1-solid)));
        }
    }
    canvas.unmask();
}
constexpr View fxNames[]{L"Off",L"Echo",L"Delay",L"Flanger",L"Phaser",L"Trans",L"Roll",L"Reverb",L"Spiral"};
constexpr View divisions[]{L"⅛",L"¼",L"½",L"1",L"2",L"4"};
}

void App::deckLibrary(DialogLayer& layer,Rect body,bool active){
    Rect search{body.x,body.y,body.w,45};
    auto& field=node(A::Field,search,L"Search DJ library");
    field.edit=true;
    canvas.box(search,canvas.bigSur?9:20,theme.low);
    if(active&&typing)focusLayer(search,canvas.bigSur?9:20,theme.accent,1.5f);
    canvas.icon(ic::search,{search.x+4,search.y,38,search.h},20,theme.sub);
    Rect text{search.x+42,search.y,search.w-84,search.h};
    if(input.empty())canvas.text(L"Song, artist or album",text.move(2,0),14.5f,theme.sub);
    if(active&&typing){focus=field.key;editText(text,input,theme.ink,theme.accent);}
    else canvas.text(input,text,15,theme.ink);
    if(!input.empty())button(A::ClearSearch,{search.r()-39,search.y+5,35,35},ic::close,L"Clear DJ search",{},theme.sub,18);

    auto& list=layer.scroll;
    auto key=searchKey(input);
    if(layer.deckFilter!=key||layer.deckRevision!=trackRevision){
        layer.deckFilter=std::move(key);layer.deckRevision=trackRevision;
        layer.deckRows.clear();layer.deckScanned=0;list.jump(0);
    }
    // Use the library's stable order, independent of the playing source.
    // Keep work per frame bounded even while typing into a large library.
    bool filtered=!layer.deckFilter.empty();
    if(filtered&&active){
        auto end=std::min(all.size(),layer.deckScanned+2048);
        while(layer.deckScanned<end){
            auto id=all[layer.deckScanned++];
            if(auto t=song(id);t&&t->folded.contains(layer.deckFilter))layer.deckRows.push_back(id);
        }
        if(end<all.size())moving=true;
    }
    const auto& rows=filtered?layer.deckRows:all;
    Rect view{body.x,search.b()+12,body.w,std::max(1.f,body.b()-search.b()-12)};
    constexpr float step=59;
    list.bounds(std::max(0.f,rows.size()*step-view.h),view.h,reduce);
    auto saved=hitClip;
    hitClip=screen(view).intersect(saved);
    if(active)menuList=hitClip;
    canvas.clip(view);
    if(rows.empty())canvas.text(filtered&&layer.deckScanned<all.size()?L"Searching…":L"No tracks found",
                                view,15,theme.sub,600,Mid);
    int first=std::max(0,int(list.get()/step));
    int end=std::min(int(rows.size()),first+int(view.h/step)+2);
    const int targets=this->active()?2:1;
    for(int j=first;j<end;++j){
        auto id=rows[j];auto t=song(id);if(!t)continue;
        Rect row{view.x,view.y+j*step-list.get(),view.w-6,step-3};
        canvas.box(row,canvas.bigSur?9:15,theme.low);
        cover(id,{row.x+7,row.cy()-21,42,42},10);
        float width=row.w<380?54.f:72.f;
        float labelW=row.w-targets*width-76;
        canvas.text(t->title,{row.x+59,row.y+5,labelW,25},15,theme.ink,665);
        auto info=t->artist;
        if(t->duration>0)info+=(info.empty()?Str{}:L" · ")+timeText(t->duration);
        canvas.text(info,{row.x+59,row.y+29,labelW,21},13,theme.sub,510);
        for(int i=0;i<targets;++i){
            auto c=i?theme.alt:theme.accent;
            Rect area{row.r()-7-(targets-i)*width,row.cy()-18,width-3,36};
            Str label=i?L"Load B":L"Load A";
            auto& n=node({A::DeckLibrary,id,i},area,label+L" · "+t->title,decks.deck[i].id==id);
            auto ink=n.selected?(i?theme.onAlt:theme.onAccent):theme.ink;
            groupCell(area,{14,14},n.selected?c:mix(theme.surface,c,.13f),&n,ink,false);
            canvas.text(width<60?(i?L"B":L"A"):View(label),area,13,ink,700,Mid);
        }
    }
    if(auto guide=scrollThumb(list,view.h,view.h,23.f,14.f);guide.max>0)
        canvas.box({view.r()-3,view.y+guide.offset,3,guide.size},2,theme.sub.alpha(.45f));
    canvas.unclip();hitClip=saved;
}

void App::beatStrip(Rect r){
    if(screen(r).intersect(hitClip).h<=0)return;
    auto& m=decks.mix;
    const bool compact=r.w<610;
    canvas.box(r,canvas.bigSur?9:22,theme.low);
    const bool shortStrip=r.h<60;
    const float label=compact?34.f:87.f,tools=shortStrip?196.f:compact?105.f:146.f;
    Rect graph{r.x+label,r.y+6,r.w-label-tools,r.h-12};
    const double pixels=std::clamp(graph.w/5.f,68.f,250.f);
    BeatLane lanes[2]{};
    for(int i=0;i<2;++i){
        auto& d=decks.deck[i];
        double base=i?m.speed.ratio():resolveSpeed(fx,mixState).ratio();
        auto& lane=lanes[i];
        lane={std::max(0.,deckPosition(i)),base*m.multiplier(i),d.bpm(),d.phase()};
        auto color=i?theme.alt:theme.accent;
        float half=graph.h*.5f;
        Rect row{graph.x,graph.y+i*half+1,graph.w,half-2};
        canvas.text(i?L"B":L"A",{r.x+5,row.y,25,row.h},15,color,790,Mid);
        if(!compact){
            Str tempo=d.bpm()?std::format(L"{:.1f}",d.bpm()*lane.rate):d.scanning?L"…":L"Tap";
            canvas.text(tempo,{r.x+30,row.y,50,row.h},13.5f,theme.ink,620,Mid);
        }
        canvas.box(row,6,mix(theme.surface,color,.06f));
        canvas.clip(row);
        canvas.line(row.x,row.cy(),row.r(),row.cy(),1,color.alpha(.3f));
        // Peak buckets come from the same decoded samples as the seek
        // overview. Never synthesize a waveform for an unscanned stream.
        if(!d.envelope.empty()){
            constexpr double hz=D::Deck::samplesPerSecond;
            auto start=lane.at(-row.w*.5/pixels)-d.envelopeStart;
            auto end=lane.at(row.w*.5/pixels)-d.envelopeStart;
            auto first=std::max(0,int(std::floor(start*hz)));
            int last=std::min(int(d.envelope.size()),int(std::ceil(end*hz)));
            auto step=std::max(1,int(std::round(2.5*hz*lane.rate/pixels)));
            float width=float(step*pixels/(hz*lane.rate));
            for(int k=first-first%step;k<last;k+=step){
                float peak=*std::max_element(d.envelope.begin()+k,d.envelope.begin()+std::min(k+step,last));
                float x=row.x+float((k/hz-start)*pixels/lane.rate);
                float h=std::clamp(peak,0.f,1.f)*(row.h-5);
                if(h>0)canvas.box({x,row.cy()-h*.5f,std::max(1.f,width-.65f),h},.6f,color.alpha(x<row.cx()?.44f:.80f));
            }
        }
        if(!d.tapped&&!d.beats.empty()){
            const auto end=lane.at(row.w*.5/pixels);
            auto it=std::lower_bound(d.beats.begin(),d.beats.end(),lane.at(-row.w*.5/pixels));
            for(;it!=d.beats.end()&&*it<=end;++it){
                float x=row.cx()+float((*it-lane.time)*pixels/lane.rate);
                bool bar=std::binary_search(d.downbeats.begin(),d.downbeats.end(),*it);
                canvas.line(x,row.y,x,row.b(),bar?2.3f:1.f,bar?color:theme.ink.alpha(.68f));
            }
        }else if(lane.bpm>0){
            double beat=lane.period()*pixels,origin=row.cx()+lane.nearest()*pixels;
            for(double x=origin-std::floor((origin-row.x)/beat)*beat;x<row.r();x+=beat){
                auto at=lane.at((x-row.cx())/pixels);
                if(at<-.001)continue;
                canvas.line(float(x),row.y,float(x),row.b(),1.5f,theme.ink.alpha(.72f));
                canvas.box({float(x)-3,i?row.y:row.b()-4,6,4},1.5f,color);
            }
        }else if(d.envelope.empty())
            canvas.text(d.scanning?L"Analyzing…":L"Tap BPM to set beats",row,12,theme.sub,580,Mid);
        canvas.unclip();
    }
    canvas.box({graph.cx()-2,graph.y-2,4,graph.h+4},2,theme.low);
    canvas.box({graph.cx()-1,graph.y-2,2,graph.h+4},1,theme.ink);
    Str status=L"Beat match";
    if(lanes[0].bpm&&lanes[1].bpm){
        int ms=int(std::round(lanes[1].lag(lanes[0])*1000));
        status=std::abs(ms)<=12?L"On beat":std::format(L"B {} {} ms",ms>0?L"late":L"early",std::abs(ms));
    }
    node({A::Text,0,217},graph,L"Beat match").status=status;
    Rect right{graph.r()+6,r.y+6,tools-12,r.h-12};
    Rect caption=shortStrip?Rect{right.x,r.y,right.w-98,r.h}:Rect{right.x,right.y,right.w,right.h-37};
    canvas.text(status,caption,compact?11.f:12.5f,theme.ink,640,Mid);
    Rect action=shortStrip?Rect{right.r()-96,r.cy()-17,96,34}:Rect{right.x,right.b()-36,right.w,36};
    if(cfg.deckProject.empty())
        pill(A::DeckLibrary,action,compact?0:ic::search,L"Find tracks",theme.tint,theme.onTint,false,13);
    else{
        canvas.box(action,canvas.bigSur?9:18,theme.tint);
        canvas.text(std::format(L"{:.1f} BPM",m.tempo(0)),action,15,theme.onTint,740,Mid);
    }
}

void App::deckSurface(float x,float& y,float w){
    if(together.guest()){
        canvas.text(L"Live mix · The host operates the decks",{x,y,w,42},17,theme.ink,650);
        y+=48;return;
    }
    const auto& automatic=fx.automatic;
    const bool stackAuto=w<620;
    const bool tight=scroller.h<400;
    const float strip=tight?44.f:std::clamp(scroller.h*.13f,74.f,96.f);
    const float barH=tight?34.f:42.f;
    const float tabW=std::min(114.f,(w-128)/3);
    const float left=x+w-3*tabW;
    canvas.text(automatic.mode?L"Auto Remix":L"Manual",{x+6,y,w-3*tabW-8,barH},tight?16.f:19.f,theme.ink,730);
    auto& feedback=decks.tabs;
    auto& contact=decks.contact;
    constexpr View labels[]{L"Manual",L"Mashup",L"Vinahouse"};
    constexpr wchar_t icons[]{ic::tune,ic::shuffle,ic::bolt};
    // Retarget the same springs on a reversal, including during a hold.
    // The indicator's trailing edge catches up after the leading edge.
    bool initial=feedback.selected.x<0;
    auto follow=[&](Spring& s,double target,Token token){
        if(initial||previewScope)s.jump(target);
        else{s.to(target);tick(s,token,.001);}
    };
    follow(feedback.selected,automatic.mode,{635,.88});
    follow(feedback.trail,automatic.mode,{310,.93});
    follow(feedback.automatic,automatic.mode!=AutoRemix::Off,{320,.97});
    if(automatic.mode){
        feedback.lastAuto=automatic;
        follow(feedback.vinahouse,automatic.mode==AutoRemix::Vinahouse,{365,.94});
    }
    const auto next=playback.next();
    const Track* deckTracks[]{active(),next&&playback.repeat!=2?song(playback.queue[*next]):nullptr};
    bool reading[2]{};
    for(int i=0;i<2;i++){
        auto t=deckTracks[i];
        auto& info=feedback.overview[i];
        if(info&&(!t||info->id!=t->id)){
            info.reset();feedback.wave[i].jump(0);feedback.reading[i].jump(0);
        }
        if(automatic.mode&&t){
            auto latest=audio->overview[i].load();
            if(latest&&latest->id==t->id){
                reading[i]=latest->reading&&playing;
                if(!latest->reading)info=std::move(latest);
            }
        }
        follow(feedback.reading[i],reading[i],{245,.94});
    }
    // One wave travels through the tab and the deck that is being read.
    // Leave the icon and the long-press reset in their original bounds.
    const bool animate=!reduce&&!previewScope&&playing;
    const float phase=animate?float(std::fmod(clock,1.2)/1.2)*2*pi:0.f;
    auto bars=[&](float cx,float cy,int count,float offset,float alpha,Color color){
        for(int k=0;k<count;k++){
            float pulse=.5f+.5f*std::cos(phase-offset-k*1.1f);
            float h=3+alpha*(3+11*pulse*pulse);
            canvas.box({cx+(k-(count-1)*.5f)*4-1.25f,cy-h*.5f,2.5f,h},1.25f,color.alpha(alpha*(.55f+.45f*pulse)));
        }
    };
    float indicator=std::clamp(feedback.selected.get(),0.f,2.f);
    float trail=std::clamp(feedback.trail.get(),0.f,2.f);
    if(canvas.bigSur){
        canvas.box({left,y,3*tabW,barH},8,theme.ink.alpha(.105f));
        canvas.box({left+indicator*tabW+2,y+2,tabW-4,barH-4},6,dark?theme.muted:theme.surface);
    }else canvas.box({left,y+barH-1,3*tabW,1},.5f,theme.muted.alpha(.25f));
    for(int i=0;i<3;i++){
        Action a{A::Deck,D::ManualMix+Id(i)};
        Rect tab{left+tabW*i,y,tabW,barH};
        auto& n=node(a,tab,labels[i],automatic.mode==i);
        if(n.bounds.h<=0)continue;
        auto ink=mix(theme.sub,theme.accent,n.select.unit());
        state(n,tab.inset(2),10,ink);
        bool held=contact.active&&contact.button==a;
        if(held)n.hideTooltip=true;
        double age=held?clock-contact.down:clock-feedback.ended;
        bool finished=!held&&feedback.tab==a.arg&&feedback.completed;
        float progress=0,opacity=0;
        if(held){
            progress=std::clamp(float(age*1000/D::resetDelay),0.f,1.f);
            opacity=std::clamp(float((age-.09)*12),0.f,1.f);
            moving=true;
        }else if(feedback.tab==a.arg){
            float tail=std::clamp(float((age-(finished?.61:0))/.19),0.f,1.f);
            opacity=(1-tail)*(finished?1.f:std::clamp((feedback.progress*.001f*D::resetDelay-.09f)*12,0.f,1.f));
            progress=finished?1.f:feedback.progress*(1-tail);
            moving|=tail<1;
        }
        if(i&&i==automatic.mode){
            if(reading[0]||reading[1])n.status=L"Reading tempo";
            float amount=(1-opacity)*std::max(feedback.reading[0].unit(),feedback.reading[1].unit());
            if(amount>0&&tab.w>=44){
                int count=tab.w>=60?3:1;
                float d=15+count*2.f;
                bars(tab.cx()-d,tab.cy()-2,count,0,amount,ink);
                bars(tab.cx()+d,tab.cy()-2,count,3.3f,amount,ink);
                moving|=animate;
            }
        }
        if(opacity<1){
            float lift=flow::smooth(n.select.unit());
            float size=22+2*lift-1.4f*n.press.unit();
            auto icon=tab.move(0,-.5f-1.5f*lift);
            if(lift<1)canvas.icon(icons[i],icon,size,ink.alpha((1-opacity)*(1-lift)));
            if(lift>0)canvas.icon(icons[i],icon,size,ink.alpha((1-opacity)*lift),true);
        }
        if(opacity>0){
            Rect fill=tab.inset(2);
            holdSegments(canvas,fill,progress,finished?float(age/.49):-1.f,opacity,reduce);
            auto white=Color::rgb(0xffffff).alpha(opacity);
            if(finished)canvas.rotatingIcon(ic::check,fill,22,white,reduce?0:float(-26*std::max(0.,1-age*7)),true);
            else canvas.rotatingIcon(ic::refresh,fill,21,white,reduce?0:progress*360);
        }
    }
    float leading=std::min(indicator,trail),stretch=std::abs(indicator-trail);
    if(!canvas.bigSur)canvas.box({left+(leading+.5f)*tabW-17,y+barH-3,34+stretch*tabW,3},1.5f,theme.accent);
    y+=barH+(tight?2:6);
    const float top=y;
    float automaticAmount=feedback.automatic.unit();
    float vinaAmount=feedback.vinahouse.unit();
    float deckHeight=std::clamp(scroller.h-strip-barH-18,436.f,645.f);
    float zoom=std::clamp((scroller.h-strip-barH-18)/deckHeight,.83f,1.f);
    float manualHeight=performancePanel(x,top,w,false)+strip+6+(w>=940?deckHeight*zoom:w>=638?deckHeight*2+6:deckHeight*3+12)+9+48+53;
    float autoHeight=(stackAuto?368.f:184.f)+78+105+(stackAuto?50*flow::smooth(vinaAmount):0);
    float panelHeight=std::lerp(manualHeight,autoHeight,automaticAmount);
    if(feedback.automatic.active()||feedback.vinahouse.active())panelHeight=std::round(panelHeight*2)*.5f;

    // The two faces share a viewport and a single animated layout height.
    // Keep outgoing controls out of hit testing and accessibility.
    auto deckPanel=[&](bool isAuto,auto draw){
        // Fade through the page surface. At most one deck face is painted
        // per frame, including on rapid reversals. Text stays at native scale.
        constexpr float crossover=.41f;
        if(isAuto!=(automaticAmount>=crossover))return;
        float amount=isAuto?(automaticAmount-crossover)/(1-crossover):1-automaticAmount/crossover;
        float alpha=flow::smooth(amount*1.65f);
        if(alpha<=0)return;
        float shift=(isAuto?1.f:-1.f)*std::min(45.f,w*.06f)*(1-amount)*(1-amount);
        Rect clip{x-2,top-1,w+4,panelHeight+1};
        auto oldClip=hitClip;
        auto first=visible.size();
        if(amount<1){
            hitClip=hitClip.intersect(screen(clip));
            canvas.clip(clip);
        }
        {
            ItemScope slide(*this,pose.then({shift,0}));
            draw(top);
        }
        if(amount<1){
            if(alpha<1)canvas.box(clip,0,theme.surface.alpha(1-alpha));
            canvas.unclip();hitClip=oldClip;
        }
        if(isAuto!=bool(automatic.mode)||alpha<.5f)visible.resize(first);
    };
    deckPanel(true,[&](float y){
        const auto& options=feedback.lastAuto;
        const bool vina=options.mode==AutoRemix::Vinahouse;
        float cardW=stackAuto?w:(w-8)*.5f;
        for(int i=0;i<2;i++){
            auto t=deckTracks[i];
            auto color=i?theme.alt:theme.accent;
            Rect card{x+(stackAuto?0:i*(cardW+8)),y,cardW,176};
            canvas.box(card,canvas.bigSur?9:24,mix(theme.low,color,.055f));
            Rect r{card.x+16,y+16,cardW-32,144};
            if(t)cover(t->id,{r.x,r.y,54,54},15,true);
            else canvas.icon(ic::queue_music,{r.x,r.y,54,54},26,color);
            canvas.text(i?L"B   /   UP NEXT":L"A   /   NOW PLAYING",{r.x+67,r.y,r.w-67,16},11,color,740);
            canvas.text(t?t->title:L"No next song",{r.x+67,r.y+16,r.w-67,23},17,theme.ink,740);
            canvas.text(t?t->artist:L"Add a song to the queue",{r.x+67,r.y+39,r.w-67,18},13,theme.sub,510);
            const auto& info=feedback.overview[i];
            Rect wave{r.x,r.y+68,r.w,44};
            auto pos=i?0.:audio->position.load();
            bool graph=info&&!info->streaming&&info->duration>0;
            follow(feedback.wave[i],graph,{285,.88});
            if(graph){
                float dx=wave.w/float(info->peaks.size());
                for(size_t k=0;k<info->peaks.size();k++){
                    float open=feedback.wave[i].active()?flow::reveal(feedback.wave[i].unit(),float(k)*.033f):1.f;
                    float halfHeight=std::max(1.f,wave.h*.5f*info->peaks[k]*open);
                    float x0=(float(k)+.34f)*dx;
                    canvas.line(wave.x+x0,wave.cy()-halfHeight,wave.x+x0,wave.cy()+halfHeight,
                                dx*.68f,color.alpha(x0<wave.w*pos/info->duration?.95f:.44f));
                }
                if(options.drops&&info->drop>=0){
                    float mark=wave.x+wave.w*float(info->drop/info->duration);
                    canvas.line(mark,wave.y,mark,wave.b(),2,theme.ink);
                    canvas.box({mark-3,wave.y-2,6,6},3,theme.ink);
                }
            }else if(t){
                if(reading[i]){
                    bars(wave.x+10,wave.cy(),5,i*pi,feedback.reading[i].unit(),color);
                    canvas.text(L"Reading tempo…",{wave.x+32,wave.y,wave.w-32,wave.h},14,color,580);
                    moving|=animate&&screen(wave).intersect(hitClip).h>0;
                }else{
                    View message=info&&info->streaming?(info->bpm?L"Live analysis":L"Analyze on playback"):
                                 !playing?L"Play to analyze tempo":L"Waiting for audio…";
                    canvas.text(message,wave,14,color,580);
                }
            }
            if(t&&info&&(!info->streaming||info->bpm)){
                auto bpm=info->bpm?std::format(L"{:.1f} BPM",info->bpm):Str(L"Free tempo");
                canvas.text(bpm,{r.x,r.b()-23,100,23},14,color,690);
                Str status=options.drops&&info->drop>=0?L"Drop  "+timeText(info->drop):
                    info->streaming?L"Live":L"Queue blend";
                canvas.text(status,{r.x+106,r.b()-23,r.w-106,23},13,theme.sub,590,Right);
            }
            if(stackAuto||i)y+=card.h+8;
        }
        float half=(w-6)*.5f;
        auto info=feedback.overview[0];
        double bpm=info&&info->id==current?info->bpm:0.;
        if(bpm>0){
            auto plan=automix::tempo(options,bpm,mixState.token);
            if(!feedback.tempo.x||options.manual(mixState.token))feedback.tempo.jump(plan.target);
            follow(feedback.tempo,plan.target,{410,.96});
            int displayed=std::clamp(int(std::round(feedback.tempo.x)),plan.minimum,plan.maximum);
            studioFader({x,y,half,70},{A::DeckValue,D::AutoTempo},
                options.manual(mixState.token)?L"Tempo":half<220?L"Auto":L"Auto tempo",
                displayed,plan.minimum,plan.maximum,
                std::format(L"{} BPM",displayed),groups::grid(0,0,1,2,22,7),true);
        }else{
            canvas.box({x,y,half,70},canvas.bigSur?9:22,theme.tint);
            canvas.text(L"Auto tempo",{x,y,half,70},14,theme.onTint,670,Mid);
        }
        studioFader({x+half+6,y,half,70},{A::DeckValue,D::AutoDepth},L"Intensity",automatic.depth,0,100,
            std::format(L"{}%",automatic.depth),groups::grid(0,1,1,2,22,7));
        y+=78;
        // Morph the shared drop control in place. Drums and bass unfold
        // to its right without moving the queue button on wide screens.
        float full=stackAuto?w:w-164;
        float firstWidth=std::lerp(std::min(w*.5f,220.f),full/3-2,vinaAmount);
        pill({A::Deck,D::AutoDrop},{x,y,firstWidth,42},firstWidth>132?ic::auto_awesome:0,L"Auto drop",
            options.drops?theme.tint:theme.low,options.drops?theme.onTint:theme.ink);
        float show=stackAuto?flow::smooth((vinaAmount-.65f)/.35f):flow::smooth((vinaAmount-.06f)/.94f);
        if(show>0){
            auto before=visible.size();
            float start=firstWidth+4;
            Rect row{x+start,y,full-start,42};
            if(show<1)canvas.clip(row);
            {
                ItemScope slide(*this,pose.then({-26*(1-show),0}));
                connected(row,{
                    {{A::Deck,D::AutoDrums},0,L"Drums",options.drums,Tone::Soft,true},
                    {{A::Deck,D::AutoBass},0,L"Bass",options.bass,Tone::Soft,true}
                });
            }
            if(show<1){
                canvas.box(row,0,theme.surface.alpha(1-show));
                canvas.unclip();
            }
            if(!vina||show<.5f)visible.resize(before);
        }
        if(stackAuto)y+=50*flow::smooth(vinaAmount);
        pill({A::Nav,Id(Page::Queue)},{x+w-156,y,156,42},ic::queue_music,L"Play queue",theme.high,theme.ink);
        bool enabled=vocal.mix!=vocals::Mode::Off;
        pill({A::Vocal,0},{x,y+50,w,42},ic::graphic_eq,vocalLabel(false),
            enabled?theme.tint:theme.low,enabled?theme.onTint:theme.ink);
    });
    deckPanel(false,[&](float y){
        y+=performancePanel(x,y,w,true);
        float h=deckHeight;
        // The physical deck, mixer and deck take 34 %, 32 %, 34 % of the face.
        // Below the minimum pad width, move whole modules, never individual keys.
        beatStrip({x,y,w,strip});y+=strip+6;
        float middle=std::clamp(w*.32f,318.f,478.f);
        if(w>=940){
            // Keep the pads and crossfader in view on short laptop screens.
            ItemScope face(*this,pose.then({x,y,zoom}));
            middle/=zoom;
            float side=(w/zoom-middle-12)/2;
            drawDeck({0,0,side,h},0);
            drawMixer({side+6,0,middle,h});
            drawDeck({w/zoom-side,0,side,h},1);
            y+=h*zoom+9;
        }else{
            if(w>=638){
                float side=(w-6)/2;
                drawDeck({x,y,side,h},0);drawDeck({x+side+6,y,side,h},1);
                y+=h+6;
            }else{
                drawDeck({x,y,w,h},0);y+=h+6;
                drawDeck({x,y,w,h},1);y+=h+6;
            }
            drawMixer({x,y,w,h});y+=h+9;
        }
        bool narrow=w<640;
        connected({x,y,w,42},{
            {{A::Deck,D::Neutral},ic::refresh,L"Reset decks",false,Tone::Surface,true},
            {{A::Deck,D::Split},ic::headphones,devicePrefs.dedicated()?L"DJ headphones":L"Split cue",
             devicePrefs.dedicated()?!routes.aux.empty()&&!audio->auxFailed:decks.mix.split,Tone::Soft,true},
            {{A::Nav,Id(Page::Queue)},ic::queue_music,L"Play queue",false,Tone::Soft,true}
        },false,narrow?12.5f:14.f);
        y+=48;
        const unsigned micFx=audio->mic.effects.load();
        float indent=narrow?0.f:128.f;
        if(!narrow)canvas.text(L"Local mic",{x+12,y,112,42},14,theme.sub,650);
        connected({x+indent,y,w-indent,42},{
            {{A::Deck,D::MicEq},0,L"Voice EQ",bool(micFx&Microphone::VoiceEq),Tone::Soft,true},
            {{A::Deck,D::MicEcho},0,L"Mic echo",bool(micFx&Microphone::Echo),Tone::Soft,true},
            {{A::Deck,D::Talkover},0,L"Talkover",bool(micFx&Microphone::Talkover),Tone::Soft,true}
        },false,narrow?12.5f:14.f);
    });
    y=top+panelHeight;
}

void App::drawDeck(Rect r,int i){
    if(screen(r).intersect(hitClip).h<=0)return;
    auto& m=decks.mix;auto& d=decks.deck[i];auto& p=m.side[i];
    auto track=i?song(d.id):active();
    Str prefix=i?L"Deck B ":L"Deck A ";
    bool live=playing&&(i?m.runB:!m.holdA);
    auto c=i?theme.alt:theme.accent,on=i?theme.onAlt:theme.onAccent;
    auto plate=mix(theme.low,c,i?.067f:.04f);
    auto text=theme.ink;
    canvas.box(r,canvas.bigSur?9:31,plate);
    auto b=r.inset(12);
    auto key=[&](Id id,Rect area,View label,View help,bool checked=false,float corner=12,float size=12){
        auto& n=node({A::Deck,id,i},area,prefix+Str(help),checked);
        float t=n.color.unit();
        auto fg=mix(text,on,t);
        float rad=std::min(area.h*.5f,corner+5*n.shape.unit()-3*n.press.unit());
        groupCell(area,{rad,rad},mix(theme.surface,c,t),&n,fg,false);
        canvas.text(label,area.move(0,n.press.unit()-n.hover.unit()),size,fg,650,Mid);
    };
    auto badge=Rect{b.x,b.y,38,38};
    canvas.form(badge,c,i?shape::Form::SoftSquare:shape::Form::Cookie,.91f,live&&!reduce?float(std::fmod(clock*9,360)):0);
    canvas.text(i?L"B":L"A",badge,18,on,780,Mid);
    if(!track){
        canvas.text(L"Load a local track",{b.x+49,b.y,b.w-50,38},17,text,680);
        if(!canvas.bigSur)canvas.form(b.center(146,146),theme.tint,shape::Form::Cookie,.88f,-12);
        canvas.icon(ic::library_music,b.center(84,84),58,canvas.bigSur?theme.accent:theme.onTint);
        pill(A::Import,{b.x+12,b.b()-60,b.w-24,44},ic::add,L"Add music",theme.surface,text);
        return;
    }
    double baseRate=i?m.speed.ratio():resolveSpeed(fx,mixState).ratio();
    double rate=baseRate*m.multiplier(i);
    double time=std::max(0.,deckPosition(i));
    double duration=i?track->duration:length;
    float progress=duration>0?float(std::clamp(time/duration,0.,1.)):0;
    float spanRatio=1.f/(1<<d.zoom);
    float origin=std::clamp(progress-spanRatio*.5f,0.f,1-spanRatio);
    progress=(progress-origin)/spanRatio;
    float titleW=b.w-139;
    canvas.text(track->title,{b.x+46,b.y-2,titleW,23},b.w<345?15.f:17.f,text,725);
    Str status=track->artist.empty()?timeText(time)+L" / "+timeText(duration):track->artist;
    if(d.adjustEnd)status=d.adjustEnd==1?L"Jog · adjust IN":L"Jog · adjust OUT";
    else if(p.loop)status=std::format(L"Loop · {:.2f} s",p.seconds);
    else if(d.automatic)status=L"Active loop · "+timeText(d.automatic->time);
    else if(d.selectKey)status=L"Choose a Hot Cue";
    else if(d.marking)status=L"IN  "+timeText(d.in)+L"  ·  Set OUT";
    else if(p.key)status=std::format(L"Key {:+} st",p.key);
    canvas.text(status,{b.x+46,b.y+19,titleW,20},12,theme.sub,540);
    auto bpm=d.bpm()?std::format(L"{:.1f} BPM",d.bpm()*rate):d.scanning?Str(L"Analyzing"):Str(L"Tap BPM");
    key(D::Tap,{b.r()-90,b.y+1,90,36},bpm,L"tap BPM",d.tapped>0,18);
    Rect wave{b.x+2,b.y+43,b.w-4,35};
    auto& seek=node({A::DeckValue,D::Seek,i},wave,prefix+L"seek");
    seek.range=true;seek.lo=origin*duration;seek.hi=(origin+spanRatio)*duration;seek.value=time;seek.track=screen(wave);seek.disabled=duration<=0;
    seek.status=timeText(time)+L" / "+timeText(duration);
    float px=wave.x+4+progress*(wave.w-8);
    bool peaks=std::ranges::any_of(d.peaks,[](float v){return v>0;});
    if(peaks){
        int bars=std::min(int((wave.w-8)/3),int(d.peaks.size()));
        for(int n=0;n<bars;++n){
            float f=float(n)/bars,l=wave.x+4+(wave.w-8)*f;
            size_t index=std::min(d.peaks.size()-1,size_t((origin+f*spanRatio)*d.peaks.size()));
            float h=2+26*std::sqrt(std::min(1.f,d.peaks[index]));
            canvas.box({l,wave.cy()-h*.5f,2.1f,h},1,l<=px?c:theme.sub.alpha(.46f));
        }
    }else{
        canvas.box({wave.x+4,wave.cy()-3,wave.w-8,6},3,theme.muted);
        canvas.box({wave.x+4,wave.cy()-3,progress*(wave.w-8),6},3,c);
    }
    auto waveMarker=[&](double t,float y,Color color){
        if(duration>0&&t>=seek.lo&&t<=seek.hi)
            canvas.circle(wave.x+4+(wave.w-8)*float((t-seek.lo)/(seek.hi-seek.lo)),y,3,color);
    };
    for(auto at:d.hot)if(at)waveMarker(*at,wave.y+2,c);
    for(auto mark:d.memory)waveMarker(mark.time,wave.b()-2,text);
    progress=origin+progress*spanRatio;
    canvas.box({px-1.6f,wave.y,3.2f,wave.h},2,c);
    state(seek,wave,10,c);
    float stride=(b.w+3)/6;
    constexpr Id commands[]{D::In,D::Out,D::Loop,D::Half,D::Twice,D::Sync};
    View names[]{L"IN",d.shift?L"Vinyl":L"OUT",d.shift?L"Active":p.loop?L"Exit":L"4 beat",
        d.shift?L"Delete":p.loop?L"½":L"‹ Cue",d.shift?L"Save":p.loop?L"2×":L"Cue ›",
        d.shift?L"Range":m.sync>=0&&decks.master==i?L"Master":L"Sync"};
    constexpr View hints[]{L"loop in",L"loop out",L"four beat loop",L"previous cue or halve loop",L"next cue or double loop",L"beat sync"};
    for(int j=0;j<6;++j)
        key(commands[j],{b.x+stride*j,b.y+84,stride-3,32},names[j],d.shift&&j>0?names[j]:hints[j],
            j==0?d.marking||d.adjustEnd==1:j==1?d.shift?d.vinyl:d.adjustEnd==2:j==2?bool(p.loop):j==5&&(m.sync>=0||m.smart),9,stride<52?11.f:12.f);

    // Platter above the mode keys. A's centre retains the original XY gesture.
    // Platter scratches, rim bends tempo, Shift searches. The waveform is absolute.
    float padHeight=std::clamp(r.h*.077f,37.f,48.f),base=b.b()-2*padHeight-40;
    float free=base-b.y-124;
    float diameter=std::min({free-5,b.w-46,335.f});
    float cx=b.cx(),cy=b.y+119+free*.5f,radius=diameter*.5f;
    Rect platter{cx-radius,cy-radius,diameter,diameter};
    auto& jog=node({A::DeckValue,D::Jog,i},platter,prefix+(d.shift?L"jog search":L"jog wheel"));
    jog.range=jog.dial=true;jog.lo=0;jog.hi=duration;jog.value=time;jog.disabled=duration<=0;jog.track=screen(platter);
    auto vinyl=mix(Color::rgb(0x1a1a2b),c,dark?.17f:.22f);
    canvas.circle(cx,cy,radius,mix(theme.high,c,.18f));
    canvas.circle(cx,cy,radius-7,vinyl);
    float phi=reduce?0.f:float(std::fmod(time*.55,1.))*2*pi;
    for(int k=0;k<60;k++){
        float a=k*2*pi/60+phi;
        float r0=radius-(k%5?13:17);
        canvas.line(cx+r0*std::cos(a),cy+r0*std::sin(a),cx+(radius-10)*std::cos(a),cy+(radius-10)*std::sin(a),
                    k%5?1.f:2.f,Color::rgb(0xffffff).alpha(k%5?.36f:.87f));
    }
    for(int k=0;k<4;k++)canvas.arc(cx,cy,radius*(.67f+.045f*k),0,2*pi,1,Color::rgb(0xffffff).alpha(.14f));
    canvas.arc(cx,cy,radius-3,-pi*.5f,2*pi*progress,5,c);
    canvas.circle(cx+(radius-3)*std::sin(progress*2*pi),cy-(radius-3)*std::cos(progress*2*pi),4.5f,c);
    if(keyboard&&focus==jog.key)focusLayer(platter,radius,c,2,-2);
    Rect art=platter.center(diameter*.58f,diameter*.58f);
    canvas.circle(cx,cy,art.w*.5f+4,theme.surface);
    if(i)cover(d.id,art,art.w*.5f,true);
    else jogArt(art);
    float stampW=std::min(100.f,diameter*.65f);
    Rect stamp{cx-stampW*.5f,cy+diameter*.16f,stampW,24};
    canvas.box(stamp,canvas.bigSur?7:12,theme.surface.alpha(.93f));
    canvas.text(timeText(time),stamp,12.5f,text,740,Mid);
    key(D::Quantize,{b.x,b.y+124,36,32},L"Q",L"quantize cues",d.quantize,16);
    key(D::Pitch,{b.r()-45,b.y+124,45,32},L"Key",L"key lock",i?d.keep:mixState.songSettings(fx.studio).keep,16);
    key(D::Shift,{b.x,base-34,50,30},L"Shift",L"shift",d.shift,11);
    canvas.text(std::format(L"{:.2f}×",rate),{b.r()-54,base-34,54,30},13,text,710,Right);
    // Transport left, two rows of four pads, tempo on the right on BOTH decks.
    float transport=std::clamp(b.w*.143f,43.f,54.f);
    float start=b.x+transport+7,step=(b.r()-start-43)/4;
    key(D::Cue,{b.x,base+5,transport,transport},L"CUE",L"cue",!live&&d.cue>0,28);
    auto play=Rect{b.x,b.b()-transport,transport,transport};
    auto& n=node({A::Deck,D::Start,i},play,prefix+(live?L"pause":L"play"),live);
    float corner=canvas.bigSur?8.f:play.h*(.5f-n.shape.unit()*.18f);
    canvas.box(play,corner,c);state(n,play,corner,on);
    canvas.play(play.center(26,26),n.select.unit(),on);
    constexpr View modes[]{L"Hot cue",L"Pad FX",L"Jump",L"Sample",L"Keys",L"FX 2",L"Loop",L"Key ±"};
    for(int j=0;j<4;++j){
        int mode=j+(d.shift?4:0);
        auto caption=d.mode>=4&&j==d.mode-4?modes[d.mode]:modes[mode];
        key(D::Mode+j,{start+j*step,base,step-3,31},caption,modes[mode],d.mode%4==j,9,step<54?10.5f:12.f);
    }
    constexpr View padFx[]{L"Verb",L"LPF",L"Drive",L"Orbit",L"Vocal",L"Bass",L"Echo",L"HPF"};
    constexpr View loopBeats[]{L"¼",L"½",L"1",L"2",L"4",L"8",L"16",L"32"};
    constexpr View drums[]{L"Kick",L"Snare",L"Hat",L"Clap",L"Tom",L"Rim",L"Bell",L"Chord"};
    for(int j=0;j<8;++j){
        Rect pad{start+(j%4)*step,base+36+(j/4)*(padHeight+4),step-3,padHeight};
        Str label=std::to_wstring(j+1);
        bool onPad=false;
        switch(d.mode){
        case 0:
            onPad=d.hot[j].has_value();
            if(onPad)label=d.shift?L"Clear":timeText(*d.hot[j]);
            if(!cfg.deckProject.empty())onPad=d.hotKey==j+1;
            break;
        case 1:label=Str(padFx[j])+(d.shift?L"+":L"");onPad=p.pads&(257u<<j);break;
        case 2:label=d.shift&&j>=6?Str(j==6?L"÷2":L"×2"):std::format(L"{:+}",d.jump(j));break;
        case 3:
            if(d.shift)label=decks.sampleSlots&(1u<<(8*i+j))?L"Stop":L"Load";
            else if(m.samples[8*i+j])label=std::format(L"S{}",8*i+j+1);
            else label=drums[j];
            break;
        case 4:case 7:
            if(d.shift&&j>=6)label=j==6?L"Up":L"Down";
            else if(d.shift&&d.mode==4){label=L"Clear";onPad=d.hot[j].has_value();}
            else if(d.selectKey){label=std::format(L"Cue {}",j+1);onPad=d.hot[j].has_value();}
            else{label=std::format(L"{:+}",d.note(j));onPad=p.key==d.note(j);}
            break;
        case 5:label=Str(fxNames[j+1])+(d.shift?L"+":L"");onPad=m.fxOn&&(m.route==i||m.route==2)&&m.beat(i).effect==j+1;break;
        case 6:label=loopBeats[j];onPad=p.loop&&d.loopPad==j;break;
        }
        auto& hit=node({A::Deck,D::Pad+j,i},pad,prefix+Str(modes[d.mode])+L" "+std::to_wstring(j+1)+L" · "+label,onPad);
        auto u=hit.color.unit(),press=hit.press.unit();
        auto fill=mix(mix(theme.surface,c,(j<4?.14f:.08f)+.12f*hit.hover.unit()),c,u);
        auto fg=mix(text,on,u);
        groupTile(pad,groups::grid(j/4,j%4,2,4,15,6+4*press),fill,hit,fg);
        auto shortcut=deckKeyHint(D::Pad+j,i);
        bool hint=!shortcut.empty()&&pad.h>=37&&shortcut!=label;
        canvas.text(label,pad.move(0,press-(hint?6.f:0.f)),d.mode==0&&!onPad?15.f:step<56?10.5f:12.f,fg,710,Mid);
        if(hint)canvas.text(shortcut,{pad.x,pad.b()-17+press,pad.w,14},10.f,fg.alpha(.78f),620,Mid);
    }
    int span=d.span();
    int lo=std::max(70,100-span),hi=100+span;
    auto tempo=Rect{b.r()-39,base+3,39,b.b()-base-7};
    for(int j=0;j<=10;++j){
        float y=std::lerp(tempo.y+4,tempo.b()-4,j*.1f);
        canvas.line(tempo.x+3,y,tempo.r()-3,y,1,theme.sub.alpha(j%5?.24f:.55f));
    }
    // Tempo edits the same target as Studio. The readout and BPM above
    // include Intensity and any temporary DJ tempo changes.
    float target=i?float(baseRate*100):float(mixState.songSettings(fx.studio).speed);
    slider({A::DeckValue,D::Tempo,i},tempo,prefix+L"tempo",std::clamp(target,float(lo),float(hi)),float(lo),float(hi),c,theme.muted,true);
}


void App::drawMixer(Rect r){
    if(screen(r).intersect(hitClip).h<=0)return;
    auto& m=decks.mix;
    auto ink=theme.ink;
    canvas.box(r,canvas.bigSur?9:28,theme.high);
    auto b=r.inset(10);
    float col=std::min(100.f,b.w*.218f);
    float left=b.x+col*.5f,right=b.r()-col*.5f,channel=(b.w-2*col)/2;
    // A few pixels of the mixer can enter below the decks while the
    // window is resizing. Avoid shaping every lower dial and label.
    auto inView=[&](Rect area){return screen(area.inset(-2)).intersect(hitClip).h>0;};
    auto key=[&](Id id,int slot,Rect area,View label,View name,bool selected=false){
        if(!inView(area))return;
        auto& n=node({A::Deck,id,slot},area,name,selected);
        auto fill=mix(theme.surface,theme.accent,n.color.unit()),fg=mix(ink,theme.onAccent,n.color.unit());
        float rad=std::min(14.f+3*n.hover.unit(),area.h*.5f);
        groupCell(area,{rad,rad},fill,&n,fg,false);
        canvas.text(label,area.move(0,n.press.unit()),area.w<68?11.f:12.5f,fg,680,Mid);
    };
    auto dial=[&](Id id,int slot,float cx,float cy,float size,int value,int lo,int hi,View name,Color color){
        Rect face{cx-size*.5f,cy-size*.5f,size,size};
        if(!inView(face))return;
        auto& n=node({A::DeckValue,id,slot},face,name);
        n.dial=n.range=true;n.track=screen(face);n.lo=lo;n.hi=hi;n.value=value;
        n.status=id==D::Trim&&value==lo?Str(L"Muted"):std::to_wstring(value)+(hi<100?L" dB":L"%");
        float radius=size*.5f-4,angle=pi*.75f,arc=pi*1.5f;
        float turn=angle+arc*(value-lo)/(hi-lo);
        canvas.circle(cx,cy,radius,theme.surface);
        canvas.arc(cx,cy,radius,angle,arc,3.5f,theme.sub.alpha(.22f));
        float zero=lo<0?angle+arc*(-lo)/(hi-lo):angle;
        canvas.arc(cx,cy,radius,std::min(turn,zero),std::abs(turn-zero),3.5f+n.hover.unit(),color);
        canvas.circle(cx+radius*std::cos(turn),cy+radius*std::sin(turn),3.4f+n.press.unit(),color);
        canvas.text(id==D::Trim&&value==lo?Str(L"−∞"):std::to_wstring(value),face,size<43?11.f:12.5f,ink,710,Mid);
        if(keyboard&&focus==n.key)focusLayer(face,size/2,color,2);
    };
    auto label=[&](float cx,float y,View caption){
        Rect area{cx-col*.5f,y,col,19};
        if(inView(area))canvas.text(caption,area,11.5f,theme.sub,650,Mid);
    };
    auto part=[&](float cx,float y,float h){return Rect{cx-col*.5f+1,y,col-2,h};};
    key(D::LoadA,0,part(left,b.y,34),L"Load A",L"Load A");
    key(D::LoadB,1,part(right,b.y,34),L"Load B",L"Load B");
    float first=b.x+col+3,last=b.r()-col-3;
    button({A::Deck,D::Prev},{first,b.y,32,34},ic::chevron_left,L"Browse previous song",theme.surface,ink,19);
    button({A::Deck,D::Next},{last-32,b.y,32,34},ic::chevron_right,L"Browse next song",theme.surface,ink,19);
    auto track=song(decks.browse);
    Rect browse{first+34,b.y,last-first-68,34};
    auto& librarySwitch=node({A::Deck,D::Browse},browse,decks.queueOnly?L"Browse library":L"Browse play queue",decks.queueOnly);
    if(track)librarySwitch.status=track->title;
    canvas.text(!cfg.deckProject.empty()?L"STEMS":track?track->title:L"Library",browse,12,ink,710,Mid);
    state(librarySwitch,browse,12,ink);
    float start=b.y+41,end=b.b()-45,space=end-start;
    float row=std::min(62.f,(space-101)/5),face=std::min(row-1,52.f);
    float cueY=start+row*5+3;
    for(int j=0;j<2;++j){
        auto& side=m.side[j];auto& s=side.strip;
        float cx=b.cx()+(j?1:-1)*std::min(channel*.62f,65.f);
        auto color=j?theme.alt:theme.accent;
        Str prefix=j?L"Deck B ":L"Deck A ";
        int v[]{s.trim,s.high,s.mid,s.low,s.filter};
        constexpr View names[]{L"Trim",L"High",L"Mid",L"Low",L"Filter"};
        for(int k=0;k<5;++k){
            auto y=start+(k+.5f)*row;
            Rect caption{b.cx()-22,y-10,44,20};
            if(!j&&inView(caption))canvas.text(names[k],caption,11.5f,theme.sub,670,Mid);
            dial(D::Trim+k,j,cx,y,face,v[k],k==4?-100:k?-26:-60,k==4?100:k?6:9,prefix+Str(names[k]),color);
        }
        key(D::Listen,j,{cx-25,cueY,50,30},L"CUE",prefix+L"headphone cue",side.cue);
        Rect lane{cx-20,cueY+39,40,end-cueY-41};
        for(int k=0;k<9;++k){
            float y=std::lerp(lane.y+4,lane.b()-4,k/8.f);
            canvas.line(cx-17,y,cx+17,y,1,theme.sub.alpha(k%4?.28f:.55f));
        }
        slider({A::DeckValue,D::Level,j},lane,prefix+L"channel level",float(s.level),0,100,color,theme.muted,true);
        auto& peak=decks.peaks[j];
        float measured=playing?(decks.engaged?(j?audio->meterB.load():audio->meterA.load()):j?0:audio->rms.load()*2):0;
        peak=reduce||!playing?measured:std::max(measured,peak-float(dt*2.4));
        for(int k=0;k<12;k++){
            auto cell=lane.h/12;
            float db=20*std::log10(std::max(.001f,peak));
            bool lit=db>=-33.f+3*k;
            canvas.box({b.cx()+(j?2:-8),lane.b()-(k+1)*cell,6,cell-1.7f},2,lit?(k==11?theme.red:color):theme.sub.alpha(.18f));
        }
    }
    float size=std::min(49.f,space*.115f);
    auto knob=[&](Id id,float cx,float y,View title,View name,int value){
        label(cx,y,title);
        dial(id,0,cx,y+19+size*.5f,size,value,0,100,name,theme.accent);
    };
    auto mic=audio->mic.status();
    bool sharedMic=together.room&&together.sharingMic;
    bool starting=together.startingMic||mic.state==Microphone::State::Starting;
    bool hearSelf=sharedMic?together.room->monitoring():mic.enabled();
    key(D::Mic,0,part(left,start+3,32),starting?L"Mic…":sharedMic?hearSelf?L"Hear on":L"Hear off":
        hearSelf?L"Mic on":L"Mic off",together.startingMic?L"Room microphone is starting":
        sharedMic?hearSelf?L"Stop hearing myself":L"Hear myself":
        starting?L"Cancel microphone start":hearSelf?L"Disable local microphone":L"Enable local microphone",hearSelf);
    dial(D::MicLevel,0,left,start+41+size*.5f,size,micLevel(),0,maxMicLevel(),L"Microphone level",theme.accent);
    key(D::Color,0,part(left,start+space*.27f,36),L"Smart CFX",L"Smart color FX",m.colorFx);
    knob(D::Blend,left,start+space*.40f,L"Cue mix",L"Headphone cue to master mix",m.blend);
    knob(D::Phones,left,start+space*.61f,L"Phones",L"Headphone level",m.phones);
    key(D::Smart,0,part(left,end-44,40),col>81?L"Smart fader":L"Smart",L"Smart fader",m.smart);
    knob(D::Master,right,start,L"Master",L"Master level",int(std::round(volume*100)));
    key(D::MasterCue,0,part(right,start+size+25,31),L"CUE",L"Master cue",(devicePrefs.dedicated()||m.split)&&m.blend==100);
    float fy=start+std::max(size+60.f,space*.29f);
    const auto& unit=m.beat(m.route);
    bool shifted=decks.deck[0].shift||decks.deck[1].shift;
    label(right,fy,m.linked?L"Beat FX":L"Single FX");
    View route=m.route==0?L"A":m.route==1?L"B":m.linked?L"A + B":L"A* + B";
    key(D::Route,0,part(right,fy+22,30),shifted?(m.linked?L"Single":L"Multi"):route,
        shifted?L"Switch Beat FX mode":L"Beat FX channel",!m.linked);
    key(D::SelectFx,0,part(right,fy+56,32),fxNames[unit.effect],L"Select beat effect");
    label(right,fy+90,Str(divisions[unit.division])+L" beat");
    float half=(col-4)*.5f;
    key(D::Division,0,{right-half-1,fy+110,half,28},L"−",L"Shorter beat");
    key(D::Division,1,{right+1,fy+110,half,28},L"+",L"Longer beat");
    if(space>=380)knob(D::Depth,right,fy+142,L"Depth",L"Beat FX depth",unit.depth);
    else dial(D::Depth,0,right,fy+162,38,unit.depth,0,100,L"Beat FX depth",theme.accent);
    bool release=m.fxOn&&shifted;
    key(D::FxPower,0,part(right,end-41,37),release?L"Release":m.fxOn?L"FX on":L"FX off",
        release?L"Release FX":L"Beat FX power",m.fxOn);
    Rect rail{b.x+39,b.b()-37,b.w-78,37};
    if(!inView(rail))return;
    canvas.text(L"A",{b.x,b.b()-37,34,37},14,ink,710,Mid);
    canvas.text(L"B",{b.r()-34,b.b()-37,34,37},14,ink,710,Mid);
    auto& f=node({A::DeckValue,D::Cross},rail,L"Crossfader");
    f.range=true;f.lo=0;f.hi=100;f.value=m.cross;f.track=screen(rail);
    float xpos=rail.x+4+(rail.w-8)*m.cross*.01f;
    if(canvas.bigSur){
        if(liquidSliders())glassTrack(f,rail,m.cross*.01f);
        else sur::slider(canvas,rail,m.cross*.01f,theme.accent,theme.surface,false,f.press.unit());
        state(f,rail,7,ink);
    }else{
        canvas.box({rail.x,rail.cy()-5,rail.w,10},5,theme.surface);
        canvas.box({rail.x,rail.cy()-5,xpos-rail.x,10},5,theme.accent);
        canvas.box({rail.cx()-1.5f,rail.cy()-8,3,16},1,theme.sub);
        canvas.box({xpos-6,rail.cy()-15,12,30},5,ink);state(f,rail,18,ink);
    }
}
}
