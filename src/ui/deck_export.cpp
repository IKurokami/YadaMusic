// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "audio/beat_fx.h"
#include <nlohmann/json.hpp>
#include <fstream>

namespace pm {
namespace {
using Json=nlohmann::json;
using Stems=std::array<float,4>;
struct DeckFrame {
    double position{};
    Stems gain{};
    DjStrip strip;
    int pad{};
    bool running{};
};
DeckFrame readFrame(const Json& row){
    DeckFrame f;
    f.position=row.at(0).get<double>();
    f.gain=row.at(1).get<Stems>();
    auto eq=row.at(2).get<std::array<int,6>>();
    f.strip={eq[0],eq[1],eq[2],eq[3],eq[4],eq[5]};
    f.pad=row.at(3).get<int>();
    f.running=row.at(4).get<bool>();
    if(!std::isfinite(f.position)||f.position<0||f.position>86400||
       std::ranges::any_of(f.gain,[](float v){return !std::isfinite(v)||v<0||v>4;}))
        throw std::runtime_error("Invalid deck position or stem gain");
    return f;
}
// Input is four aligned stereo pairs per source frame, float32 at 48 kHz.
// Only the material supplied by the session is ever read. Both passes run
// the same automation, channel processors and equal-power crossfader.
struct ExportChannel {
    std::ifstream file;
    std::vector<float> input,stereo;
    DjChannel channel;
    BeatFx effect;
    AudioScope scope;
    std::array<float,AudioScope::bandCount> bands{};
    float peak{};
    Stems activity{};
    void render(const DeckFrame& state,const Stems& next,const DjMix& m,int side,unsigned n,double bpm){
        input.resize(n*8);stereo.resize(n*2);
        if(!file.read(reinterpret_cast<char*>(input.data()),std::streamsize(input.size()*sizeof(float))))
            throw std::runtime_error("The stem audio ends before the timeline");
        activity.fill(0);peak=0;
        for(unsigned j=0;j<n;++j){
            float left=0,right=0;
            for(int k=0;k<4;++k){
                float v=std::lerp(state.gain[k],next[k],float(j)/n);
                auto p=input.data()+8*j+2*k;
                left+=p[0]*v;right+=p[1]*v;
                activity[k]=std::max(activity[k],v*std::max(std::abs(p[0]),std::abs(p[1])));
            }
            stereo[2*j]=left;stereo[2*j+1]=right;
        }
        auto& unit=m.beat(side);
        int mode=m.fxOn&&(m.route==2||m.route==side)?unit.effect:0;
        effect.process(stereo.data(),n,mode,unit.depth,bpm,unit.beats());
        channel.process(stereo.data(),n,m.strip(side),m.gain(side),bpm,&peak);
    }
};
Str caption(const Json& j){return wide(j.get<std::string>());}
}

int App::renderDeckSet(){
    std::ifstream source(cfg.deckProject,std::ios::binary);
    if(!source)throw std::runtime_error("Cannot open deck project");
    auto first=std::istreambuf_iterator<char>(source);
    Json project=Json::parse(first,std::istreambuf_iterator<char>());
    int fps=project.at("fps").get<int>();
    double bpm=project.at("bpm").get<double>();
    const bool tape=project.value("captured",false);
    if(tape&&cfg.deckAudio)throw std::runtime_error("Use the recorded master");
    // Live takes stream one line at a time. Keep the legacy set format for scripted sessions.
    const bool streaming=tape&&project.contains("frameCount");
    auto& timeline=project["frames"];
    const size_t frameCount=streaming?project.at("frameCount").get<size_t>():timeline.size();
    std::ifstream moves;
    if(streaming)moves.open(cfg.deckProject.parent_path()/L"frames.jsonl",std::ios::binary);
    if(fps<24||fps>60||Audio::rate%fps||bpm<45||bpm>240||!frameCount||
       (streaming?!moves:!timeline.is_array()))
        throw std::runtime_error("Invalid deck render clock");
    auto output=GetStdHandle(STD_OUTPUT_HANDLE);
    if(!output||output==INVALID_HANDLE_VALUE)throw std::runtime_error("Redirect the output to a file or an encoder");
    auto folder=cfg.deckProject.parent_path();
    auto channels=std::make_unique<ExportChannel[]>(2);
    auto& m=decks.mix;
    current=1;playing=true;decks.engaged=true;dark=true;reduce=false;m.sync=1;
    theme=Theme::make(0x6563ed,true);
    theme.bg=Color::rgb(0x0b0e18);theme.low=Color::rgb(0x171d2b);
    theme.surface=Color::rgb(0x242b3c);theme.high=Color::rgb(0x1b2132);
    theme.accent=Color::rgb(0x69e0ff);theme.alt=Color::rgb(0xff91ab);
    theme.onAccent=theme.onAlt=Color::rgb(0x111523);
    theme.tint=Color::rgb(0x203b4e);theme.onTint=theme.accent;
    volume=1;mx=my=-10;
    for(int i=0;i<2;++i){
        const auto& spec=project.at("decks").at(i);
        auto& d=decks.deck[i];
        d.id=i+1;d.keep=d.quantize=true;
        auto& t=tracks[d.id];t.id=d.id;
        t.title=caption(spec.at("title"));t.artist=caption(spec.at("artist"));
        t.duration=spec.at("duration").get<double>();
        double sourceBpm=spec.at("bpm").get<double>();
        if(sourceBpm<30||sourceBpm>300||!(t.duration>0&&t.duration<=86400))
            throw std::runtime_error("Invalid source tempo or duration");
        d.grid={sourceBpm,spec.at("phase").get<double>(),1,16};
        int speed=int(std::round(100*bpm/sourceBpm));
        if(i)m.speed={SpeedMode::SpeedUp,speed,true};
        else{length=t.duration;fx.studio.speed=speed;fx.studio.keep=true;}
        m.side[i].bpm=sourceBpm*(i?m.speed.ratio():resolveSpeed(fx,mixState).ratio());
        m.side[i].bend=bpm/m.side[0].bpm;
        if(!tape){
        auto file=folder/caption(spec.at("stems"));
        if(!fs::is_regular_file(file))throw std::runtime_error("Missing deck stems");
        channels[i].file.open(file,std::ios::binary);
        }
        if(!cfg.deckAudio){
            channels[i].scope.active=true;
            auto image=artworkFile(folder/caption(spec.at("cover")),640);
            auto key=d.id|0x8000000000000000ull;
            if(!image.data.empty())canvas.upload(key,image,1024);
            else noArt.insert(key);
            d.envelope=spec.at("wave").get<std::vector<float>>();
            for(size_t n=0;n<d.envelope.size();++n){
                auto& peak=d.peaks[n*d.peaks.size()/d.envelope.size()];
                peak=std::max(peak,d.envelope[n]);
            }
            size_t pad=0;
            for(auto& cue:spec.at("cues")){
                if(pad==d.hot.size())break;
                d.hot[pad++]=cue.get<double>();
            }
        }
    }
    auto& scenes=project.at("scenes");
    if(scenes.empty())throw std::runtime_error("Missing set sections");
    size_t scene=0;
    unsigned frames=Audio::rate/fps;
    std::vector<float> master(2*frames);
    ComPtr<ID3D11Texture2D> staging;
    std::ifstream recorded;
    if(tape){
        recorded.open(folder/caption(project.at("masterFile")),std::ios::binary);
        if(!recorded)throw std::runtime_error("Missing master");
        recorded.seekg(project.at("masterStart").get<long long>()*8);
    }
    auto name=caption(project.at("title"));
    auto total=double(frameCount)/fps;
    std::string raw;
    Json frame;
    for(size_t index=0;index<frameCount;++index){
        if(streaming){
            if(!std::getline(moves,raw))throw std::runtime_error("Incomplete performance");
            frame=Json::parse(raw);
        }
        auto& line=streaming?frame:timeline[index];
        auto& next=streaming?line:timeline[std::min(index+1,frameCount-1)];
        double seconds=double(index)/fps;
        m.cross=std::clamp(line.at(0).get<int>(),0,100);
        auto params=line.at(1).get<std::array<int,4>>();
        auto& unit=m.units[0];
        unit.effect=std::clamp(params[0],0,8);m.fxOn=unit.effect>0;
        m.route=std::clamp(params[1],0,2);unit.division=std::clamp(params[2],0,5);
        unit.depth=std::clamp(params[3],0,100);
        if(tape&&line.size()>=10){
            m.linked=line.at(7).get<bool>();
            auto second=line.at(6).get<std::array<int,4>>();
            m.units[1].effect=std::clamp(second[0],0,8);
            m.units[1].division=std::clamp(second[2],0,5);
            m.units[1].depth=std::clamp(second[3],0,100);
            m.sync=-1;
            for(int i=0;i<2;++i){
                double tempo=line.at(8+i).get<double>();
                if(tempo>0){
                    auto speed=int(std::round(100*tempo/decks.deck[i].grid.bpm));
                    if(i)m.speed.percent=speed;
                    else fx.studio.speed=speed;
                    // The speed knob is integer-valued. Restore the fractional
                    // bend too, so both the waveform and the BPM match the take.
                    double base=i?m.speed.ratio():resolveSpeed(fx,mixState).ratio();
                    auto& side=m.side[i];
                    side.bpm=decks.deck[i].grid.bpm*base;
                    side.bend=side.bpm>0?tempo/side.bpm:1.;
                }
            }
        }
        DeckFrame state[2];
        for(int i=0;i<2;++i){
            auto& d=decks.deck[i];
            auto& side=m.side[i];
            auto& row=state[i]=readFrame(line.at(i+2));
            d.scrub=row.position;d.hotKey=row.pad;
            side.strip=row.strip;
            if(i)m.runB=row.running;
            else{position=row.position;m.holdA=!row.running;}
            if(tape){
                auto& ch=channels[i];ch.activity=row.gain;
                if(line.size()>4){
                    ch.peak=line.at(4+i).get<float>();
                    decks.peaks[i]=ch.peak;
                }
            }else channels[i].render(row,next.at(i+2).at(1).get<Stems>(),m,i,frames,bpm);
        }
        if(tape){
            std::ranges::fill(master,0.f);
            recorded.read(reinterpret_cast<char*>(master.data()),frames*8LL);
        }else for(size_t n=0;n<master.size();++n)master[n]=channels[0].stereo[n]+channels[1].stereo[n];
        if(cfg.deckAudio){
            DWORD written{},bytes=DWORD(master.size()*sizeof(float));
            if(!WriteFile(output,master.data(),bytes,&written,nullptr)||written!=bytes)
                throw std::runtime_error("Audio output closed");
            continue;
        }
        audio->meterA=channels[0].peak;audio->meterB=channels[1].peak;
        audio->rms=std::max(channels[0].peak,channels[1].peak)*.25f;
        while(scene+1<scenes.size()&&scenes[scene+1].at(0).get<double>()<=seconds)++scene;
        paintStart();clock=seconds;dt=1./fps;
        canvas.begin(theme.bg);
        scroller=hitClip={0,0,1536,864};
        canvas.icon(ic::graphic_eq,{19,9,44,44},30,theme.accent,true);
        canvas.text(L"YadaMusic",{67,8,150,44},24,theme.ink,780);
        canvas.text(L"REMIX",{214,9,95,44},14,theme.accent,760);
        canvas.text(name,{320,6,896,48},27,theme.ink,760,Mid);
        double beats=seconds*bpm/60.;
        for(int k=0;k<4;++k)
            canvas.box({1252.f+21*k,25,16,11},5,int(beats)%4==k?theme.accent:theme.muted);
        canvas.text(timeText(seconds)+L"   /   "+timeText(total),{1340,8,170,44},17,theme.ink,680,Right);
        beatStrip({18,61,1500,104});
        drawDeck({18,173,504,589},0);
        drawMixer({530,173,476,589});
        drawDeck({1014,173,504,589},1);
        // Draw the post-fader spectrum in each native platter's groove.
        // Anchor it to the actual jog control, including any layout scaling.
        for(auto* hit:visible){
            if(hit->action.type!=A::DeckValue||hit->action.arg!=Decks::Jog)continue;
            auto side=hit->action.slot;
            auto& ch=channels[side];
            ch.scope.push(tape?master.data():ch.stereo.data(),frames);
            auto r=hit->unclipped;
            auto color=side?theme.alt:theme.accent;
            for(int j=0;j<int(ch.bands.size());++j){
                auto& amount=ch.bands[j];
                amount=std::max(amount*float(std::exp(-12.*dt)),ch.scope.bands[j].load()*(tape?std::min(1.f,ch.peak*4):1.f));
                auto inner=r.w*.318f;
                auto outer=inner+2+r.w*.096f*std::clamp(amount*2.3f,0.f,1.f);
                for(int direction:{-1,1}){
                    float phase=(j+.5f)*3.14159265f/float(ch.bands.size());
                    auto dx=direction*std::sin(phase),dy=-std::cos(phase);
                    canvas.line(r.cx()+inner*dx,r.cy()+inner*dy,r.cx()+outer*dx,r.cy()+outer*dy,
                                3.7f,color.alpha(std::min(1.f,.21f+amount*2.6f)));
                }
            }
        }
        constexpr View parts[]{L"Vocals",L"Drums",L"Bass",L"Music"};
        for(int i=0;i<2;++i){
            auto color=i?theme.alt:theme.accent;
            for(int k=0;k<4;++k){
                Rect r{18.f+996*i+127*k,770,123,58};
                auto v=state[i].gain[k];
                auto power=std::clamp(channels[i].activity[k]*2,0.f,1.f);
                canvas.box(r,16,mix(theme.low,color,v>0?.08f+.2f*power:0.f));
                canvas.text(parts[k],{r.x,r.y+3,r.w,30},15,v>0?color:theme.sub,680,Mid);
                canvas.box({r.x+13,r.b()-17,r.w-26,5},2.5f,theme.muted);
                if(v>0)canvas.box({r.x+13,r.b()-17,(r.w-26)*std::min(v,1.f),5},2.5f,color);
            }
        }
        Str label=caption(scenes.at(scene).at(1));
        if(tape&&line.size()>10&&line[10]!="")label=caption(line[10]);
        canvas.text(label,{531,770,474,31},21,theme.ink,710,Mid);
        canvas.text(std::format(L"BAR {:03}    /    BEAT {}",1+int(beats)/4,1+int(beats)%4),
                    {531,801,474,26},13,theme.sub,660,Mid);
        canvas.box({20,844,1496,5},2.5f,theme.muted);
        canvas.box({20,844,float(1496*seconds/total),5},2.5f,mix(theme.accent,theme.alt,m.cross*.01f));
        for(auto& point:scenes){
            float x=20+float(point.at(0).get<double>()/total*1496);
            canvas.circle(x,846.5f,4,theme.ink);
        }
        paintEnd();
        canvas.endVideoFrame(output,staging);
    }
    return 0;
}
}
