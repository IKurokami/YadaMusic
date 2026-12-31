// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada.hpp"
#include <algorithm>
#include <array>
#include <cmath>

// Only public SDK calls. All state belongs to the UI thread.
namespace yada::visualizer {
constexpr float tau=6.28318530718f;
constexpr const char* names[]={"Orbit","Spectrum","Waveform","Particles"};
struct Scene {
    int view{};
    int listen{},karaoke{};
    float gain=1;
    uint32_t left=0x50f5e3,right=0xff77c6,center=0x9384ff;
    bool follow{};
    double last{},time{};
    float bands[32]{},energy{},beat{};
    std::array<std::array<float,128>,4> traces{};
    void configure(Event e){
        auto choice=e.get("setting.view");
        auto first=e.get("setting.listen"),second=e.get("setting.karaoke");
        for(int i=0;i<4;++i){
            if(choice==names[i])view=i;
            if(first==names[i])listen=i;
            if(second==names[i])karaoke=i;
        }
        auto palette=e.get("setting.palette");
        if(palette=="Sunset"){left=0xffd773;center=0xff774a;right=0xff4386;}
        if(palette=="Glacier"){left=0xc7fff3;center=0x36cffa;right=0x747bff;}
        follow=palette=="Theme";
        auto level=e.get("setting.gain");
        gain=level=="Soft"?.65f:level=="Strong"?2.1f:1.35f;
    }
    void step(const YadaLiveV1& data,double now,bool live){
        float dt=float(std::clamp(now-last,0.,.065));last=now;
        if(live)time+=dt;
        auto smooth=[&](float& v,float sample){
            if(!live){v=0;return;}
            float target=std::clamp(gain*sample,0.f,1.f);
            v+=(target-v)*(1-std::exp(-dt*(target>v?38.f:8.f)));
        };
        for(int i=0;i<32;++i)smooth(bands[i],data.bands[i]);
        smooth(energy,data.energy);smooth(beat,data.beat);
        if(!live)traces={};
        else if(view==2){
            for(int i=3;i>0;--i)traces[i]=traces[i-1];
            for(int i=0;i<128;++i)traces[0][i]=std::tanh(data.wave[i]*gain*2);
        }
    }
    float level(float t)const{
        float f=std::clamp(t,0.f,1.f)*31;
        int i=int(f);
        return std::lerp(bands[i],bands[std::min(i+1,31)],f-i);
    }
};
inline uint32_t alpha(uint32_t rgb,float a=1){
    return (rgb&0xffffff)|(uint32_t(std::clamp(a,0.f,1.f)*255)<<24);
}
inline uint32_t blend(uint32_t a,uint32_t b,float t){
    auto channel=[&](int shift){return uint32_t(std::lerp(float((a>>shift)&255),float((b>>shift)&255),t))<<shift;};
    return channel(16)|channel(8)|channel(0);
}
struct Stage {
    Event e;
    const Scene& s;
    float w,h,x,y,r;
    uint32_t tint(float t)const{
        return t<.5f?blend(s.left,s.center,t*2):blend(s.center,s.right,t*2-1);
    }
    void box(float l,float top,float width,float height,float radius,uint32_t color)const{
        e.e->draw(e.e->context,nullptr,l,top,width,height,radius,color);
    }
    void label(const char* text,float cx,float cy,float width,float font,uint32_t color)const{
        e.e->draw(e.e->context,text,cx-width/2,cy-11,width,22,font,color);
    }
    void line(float a,float b,float c,float d,float size,uint32_t color)const{
        e.shape(YADA_LINE,a,b,c-a,d-b,size,color);
    }
    void glow(float cx,float cy,float rad,uint32_t color)const{
        e.shape(YADA_GLOW,cx-rad,cy-rad,2*rad,2*rad,0,color);
    }
    void dot(float a,float b,float rad,uint32_t color)const{box(a-rad,b-rad,2*rad,2*rad,rad,color);}
    void artwork(float base,bool preview=false)const{
        dot(x,y,base+std::min(2.f,base*.08f),alpha(0xe6e4ff,.85f));
        dot(x,y,base,alpha(0x10132b));
        if(preview||!e.shape(YADA_COVER,x-base,y-base,base*2,base*2,base)){
            for(int i=-2;i<=2;++i){
                float length=base*(i==0?.88f:std::abs(i)==1?.61f:.34f);
                box(x+(i*.2f-.057f)*base,y-length/2,base*.114f,length,base*.057f,alpha(tint(.5f+i*.25f)));
            }
        }
    }
    void orbit(bool preview=false)const{
        float base=r*(.57f+.035f*s.beat);
        glow(x,y,base*1.72f,alpha(s.center,.40f+.15f*s.energy));
        int count=preview?48:144;
        for(int i=0;i<count;++i){
            float t=float(i)/count,ang=(t-.25f)*tau;
            float dx=std::cos(ang),dy=std::sin(ang);
            float v=s.level(std::abs(2*t-1));
            float inner=base+std::min(7.f,r*.07f),outer=inner+r*(.03f+.28f*v);
            auto color=tint(.5f+dx*.5f);
            line(x+dx*inner,y+dy*inner,x+dx*outer,y+dy*outer,std::clamp(base*.028f,1.f,3.6f),alpha(color,.78f+.22f*v));
            if(!preview&&i%3==0)dot(x+dx*(outer+4),y+dy*(outer+4),1,alpha(color,.4f+.6f*v));
        }
        artwork(base,preview);
    }
    void spectrum()const{
        float stride=w*.88f/64,base=y+r*.55f;
        for(int i=0;i<64;++i){
            float t=i/63.f,v=s.level(t);
            float a=w*.06f+i*stride,b=base-(3+v*r*1.42f),width=stride*.67f;
            auto color=tint(t);
            box(a,b,width,base-b,width*.5f,alpha(color));
            box(a,base+4,width,(base-b)*.24f,width*.5f,alpha(color,.24f));
            dot(a+width/2,b-5,std::min(1.7f,width/2),alpha(0xffffff,.3f+.7f*v));
        }
    }
    void waveform()const{
        for(int k=-3;k<=3;++k)line(.055f*w,y+k*r*.25f,.945f*w,y+k*r*.25f,1,alpha(0xffffff,.06f));
        for(int j=3;j>=0;--j){
            auto& samples=s.traces[j];
            float px=w*.055f,py=y;
            for(int i=1;i<128;++i){
                float t=i/127.f,a=w*(.055f+.89f*t);
                float b=y-r*.86f*samples[i]*std::sin(t*tau*.5f);
                line(px,py,a,b,j?1.5f:2.6f,alpha(tint(t),j?.4f/j:1.f));
                px=a;py=b;
            }
        }
    }
    void stars(bool field,bool sleeve=false)const{
        float clock=float(std::fmod(s.time,1000.));
        int count=field?(r<40?100:440):96;
        for(int i=0;i<count;++i){
            float t=(i%32)/31.f,v=s.level(t);
            float phase=std::fmod(.75487766f*i+.095f*clock,1.f);
            float angle=field?(i%3)*tau/3.f+clock*.24f+phase*4.25f+std::sin(i*23.47f)*.42f:i*2.39996f+clock*.06f;
            float distance=field?(sleeve?.54f+.38f*phase+.08f*v:.08f+.85f*phase+.11f*v):(.52f+.68f*phase);
            float a=x+std::cos(angle)*distance*w*.48f,b=y+std::sin(angle)*distance*r;
            float intensity=std::sin(phase*tau*.5f);
            if(sleeve||(b<h-45&&b>9))dot(a,b,field?std::min(1.f,r/90.f)*(.8f+v*3+phase):.85f,
                alpha(tint(t),intensity*(field?.68f+.3f*v:.5f)));
        }
        if(field)glow(x,y,r*(.5f+.4f*s.beat),alpha(s.center,.5f));
    }
    // Room views keep the clickable cover in the center. The player owns the
    // background, title, singing controls and transition masks.
    void room(int mode,bool preview)const{
        if(preview)e.shape(YADA_GRADIENT,0,0,w,h,0,0xff202442,0xff0d1024);
        if(mode==0){orbit(preview);return;}
        float base=r*(.55f+.035f*s.beat);
        glow(x,y,r,alpha(s.center,.42f));
        if(mode==1){
            int n=preview?11:24;
            for(int i=0;i<n;++i){
                float t=(i+.5f)/n;
                float cy=y+(t-.5f)*r*1.65f;
                float start=std::sqrt(std::max(0.f,base*base-(cy-y)*(cy-y)))+r*.07f;
                float length=(r*.95f-start)*(.13f+.87f*s.level(std::abs(2*t-1)));
                for(float side:{-1.f,1.f})
                    line(x+side*start,cy,x+side*(start+length),cy,r*1.05f/n,alpha(tint(t)));
            }
        }else if(mode==2){
            for(int layer=2;layer>=0;--layer){
                float px{},py{};
                for(int i=0;i<=128;++i){
                    float t=i/128.f,ang=t*tau;
                    float sample=s.traces[layer][i%128];
                    float radius=r*(.765f+.14f*sample+.048f*layer);
                    float a=x+std::cos(ang)*radius,b=y+std::sin(ang)*radius;
                    if(i)line(px,py,a,b,std::max(1.f,r*.018f),alpha(tint(.5f+.5f*std::sin(ang)),layer?.36f:1.f));
                    px=a;py=b;
                }
            }
        }else if(mode==3)stars(true,true);
        else if(e.get("layout")=="apple"){
            float side=r*1.55f;
            box(x-side/2,y-side/2,side,side,side*.13f,0xff474d67);
            for(int i=-2;i<=2;++i){
                float height=r*(.83f-.24f*std::abs(i));
                box(x+(i*.19f-.045f)*r,y-height/2,.09f*r,height,.05f*r,0xffc7cae1);
            }
            return;
        }else{
            // A neutral preview for the host's layout-dependent System choice.
            dot(x,y,r*.85f,0x405794ff);
            dot(x,y,r*.76f,0x705794ff);
            base=r*.67f;
        }
        artwork(base,preview);
    }
    void paint(const YadaLiveV1& data,bool live,bool reduced)const{
        e.shape(YADA_GRADIENT,0,0,w,h,20,0xff13182f,0xff080919);
        glow(x-w*.21f,y,r*1.1f,alpha(s.left,.13f+.07f*s.energy));
        glow(x+w*.21f,y,r*1.1f,alpha(s.right,.15f+.07f*s.energy));
        stars(s.view==3);
        if(s.view==0)orbit();
        if(s.view==1)spectrum();
        if(s.view==2)waveform();
        if(!live){
            label(reduced?"Reduce Motion is on":"Play music to start",x,h-24,w-12,13,0xffced3ef);
            return;
        }
        const float values[]={data.bass,data.mid,data.high};
        constexpr const char* labels[]={"Bass","Mid","High"};
        float width=std::min(146.f,w*.30f);
        for(int i=0;i<3;++i){
            float a=x+width*(i-1.5f);
            label(labels[i],a+20,h-24,40,12,0xffd9dcee);
            if(width<=56)continue;
            float span=width-54;
            box(a+42,h-26,span,4,2,0x35ffffff);
            box(a+42,h-26,std::max(2.f,span*std::min(1.f,values[i]*s.gain)),4,2,alpha(tint(.5f*i)));
        }
    }
};
inline void handle(const YadaEventV1* raw){
    Event e{raw};if(!e.valid())return;
    static Scene scene,roomScene;
    auto event=e.name();
    if(event=="startup"){
        scene={};scene.configure(e);roomScene=scene;
        e.roomVisualizer("listen","listen");e.roomVisualizer("karaoke","karaoke");
    }
    else if(event=="views"){
        if(!e.sidebar("visualizer","Visualizer","wave",e.get("panel")=="1"))e.send("panel.available");
    }else if(event=="activate"&&e.target()=="visualizer")e.send("panel.open");
    else if(event=="panel"){
        auto track=e.get("track.title"),artist=e.get("track.artist");
        if(!artist.empty())track+="  ·  "+artist;
        e.send("track.header","Yada Visualizer",track);
        e.tool(5,"Visualizer settings","settings");
        for(int i=0;i<4;++i)e.tab(i+1,names[i],scene.view==i);
        e.region("stage",std::clamp(int(raw->height)-325,235,600));
    }else if(event=="panel.action"){
        if(e.target()=="5")e.send("settings");
        else for(int i=0;i<4;++i)if(e.target()==std::to_string(i+1))scene.view=i;
    }else if(event=="paint"&&e.target().starts_with("preview.")){
        Scene thumb=scene;
        for(int i=0;i<32;++i)thumb.bands[i]=.45f+.36f*std::sin(1.2f*i);
        for(int i=0;i<128;++i)for(int j=0;j<3;++j)thumb.traces[j][i]=.85f*std::sin(i*tau/16+j*.8f);
        float w=raw->width,h=raw->height;
        Stage{e,thumb,w,h,w/2,h/2,std::min(w,h)*.47f}.room(e.target().back()-'1',true);
    }else if(event=="paint"&&(e.target()=="stage"||e.target()=="room.listen"||e.target()=="room.karaoke")){
        bool room=e.target()!="stage";
        auto& state=room?roomScene:scene;
        if(room)state.view=e.target()=="room.listen"?state.listen:state.karaoke;
        bool reduced=e.get("reduced")=="1",live=!reduced&&e.get("playing")=="1";
        YadaLiveV1 data{};
        e.snapshot((live?YADA_AUDIO:0)|(state.follow?YADA_PALETTE:0),data);
        if(state.follow){
            state.left=blend(data.accent,0xffffff,.45f);state.center=data.accent;
            state.right=blend(data.seed,0xffffff,.32f);
        }
        state.step(data,raw->seconds,live);
        float w=raw->width,h=raw->height;
        if(room)Stage{e,state,w,h,w/2,h/2,std::min(w,h)*.49f}.room(state.view,false);
        else Stage{e,state,w,h,w/2,(h-34)/2,std::max(1.f,std::min(w-16,h-56)/2)}.paint(data,live,reduced);
        if(live)e.send("animate");
    }
}
}
