#include "ui/identity.h"

namespace pm::yada {
// No frame sequence or full-window offscreen texture. All coordinates below
// are DIPs and every layer is clipped to the same rounded card by its caller.
void record(Canvas& c,Rect card,Rect disc,const Motion& motion,float entrance,float phase){
    constexpr float tau=2*std::numbers::pi_v<float>;
    const auto orange=Color::rgb(0xff913e),rose=Color::rgb(0xff3989),violet=Color::rgb(0x9424f9);
    const auto ice=Color::rgb(0xffedf9);
    float focus=motion.focus.unit(),level=motion.level.unit();
    float dx=motion.x.get(),dy=motion.y.get();
    float r=disc.w*.5f,x=disc.cx()+dx*r*.042f,y=disc.cy()+dy*r*.048f;
    float lightX=card.cx()+dx*card.w*.43f,lightY=card.cy()+dy*card.h*.44f;
    // Keep the left edge dark so white text stays legible over any album theme.
    c.gradient(card,0,Color::rgb(0x180f28),Color::rgb(0x3d185a));
    c.glow({x-2.86f*r,y-.54f*r,3.6f*r,2.2f*r},rose.alpha(.32f+.11f*level));
    c.glow({x-1.84f*r,y-1.52f*r,3.2f*r,3.04f*r},violet.alpha(.24f+.11f*level));
    c.glow({lightX-r,lightY-r,2*r,2*r},rose.alpha(.18f*focus));
    // Offset the strands independently. They emerge under the disc, keeping
    // the text column clear when the window shrinks.
    float start=card.x+card.w*.47f,span=x-start;
    for(int j=0;j<12&&span>5;++j){
        float t=j/11.f;
        std::array<shape::P,8> points{};
        for(int k=0;k<8;++k){
            float u=k/7.f;
            float px=start+span*u;
            float wave=std::sin(7.35f*u+1.9f*t+phase+.5f*dx);
            float envelope=std::sin(u*3.14159265f);
            float pull=std::max(0.f,1-std::abs(px-lightX)/(.58f*r));
            float py=card.cy()+card.h*((t-.5f)*.26f+envelope*((.105f+.052f*level)*wave+dy*.095f*pull));
            points[k]={px,py};
        }
        c.curve(points,1.f,mix(orange,Color::rgb(0xcb79ff),t).alpha(.33f+.15f*focus));
    }
    // Orbiting cue lights move with the media clock and freeze on pause.
    c.arc(x,y,r*1.105f,0,tau,.9f,ice.alpha(.26f));
    for(int i=0;i<3;++i){
        float a=phase+i*tau/3.f-.38f+dx*.22f;
        auto ink=i==0?orange:i==1?rose:ice;
        float px=x+r*1.105f*std::cos(a),py=y+r*1.105f*std::sin(a);
        c.glow({px-8,py-8,16,16},ink.alpha(.34f));
        c.circle(px,py,1.8f+.8f*focus,ink);
    }
    c.circle(x,y,r+1.4f,mix(rose,violet,.5f+.39f*dy));
    c.circle(x,y,r,Color::rgb(0x170f26));
    for(int i=0;i<17;++i)c.arc(x,y,r*(.5f+i*.029f),0,tau,.84f,ice.alpha(i%4?.085f:.18f));
    // Two soft highlights move across the grooves independently of the label.
    float tilt=.18f*std::sin(phase)+dx*.53f+dy*.24f+.35f*(1-entrance);
    for(int i=0;i<2;++i){
        float a=-1.05f+i*tau*.5f+tilt;
        for(int j=-12;j<=12;++j){
            float angle=a+j*.022f,cs=std::cos(angle),sn=std::sin(angle);
            c.line(x+.5f*r*cs,y+.5f*r*sn,x+.97f*r*cs,y+.97f*r*sn,
                .022f*r,ice.alpha(.105f*(1-std::abs(j)/13.f)));
        }
    }
    // RMS controls the ring's height. During silence the radial ticks still
    // follow the direction of the pointer without polling the audio thread.
    for(int i=0;i<64;++i){
        float a=tau*i/64.f,cs=std::cos(a),sn=std::sin(a);
        float lobe=std::max(0.f,dx*cs+dy*sn);
        float sample=.5f+.5f*std::sin(5*a+phase)*std::cos(7*a-2*phase);
        float end=.601f+.071f*sample+.113f*lobe+.14f*level*sample;
        Color ink=mix(orange,mix(rose,violet,.5f+.5f*cs),.5f+.5f*sn);
        c.line(x+.55f*r*cs,y+.55f*r*sn,x+end*r*cs,y+end*r*sn,
            std::max(1.2f,r*.018f),ink.alpha(.82f));
    }
    c.circle(x,y,.48f*r,Color::rgb(0x2c1634));
    c.arc(x,y,.48f*r,0,tau,.85f,ice.alpha(.32f));
    c.glow({x-.51f*r,y-.51f*r,1.02f*r,1.02f*r},violet.alpha(.3f+.18f*level));
    float d=r*(.78f+.027f*level+.035f*focus);
    Rect mark{x-d*.5f+dx*.026f*r,y-d*.5f+dy*.022f*r,d,d};
    float shine=entrance<1?entrance:focus*(.51f+.22f*dx-.09f*dy);
    c.logo(mark,shine);
}

void badge(Canvas& c,Rect box,float dx,float dy,float hover,float drawer,float pressure){
    float active=hover*(1-drawer);
    Rect mark=box.move(dx*2.4f,dy*1.9f).inset(.8f*pressure);
    if(active>.01f){
        c.glow(box.move(dx*5,dy*4),Color::rgb(0xe73a9c).alpha(.21f*active));
        c.glow(box.inset(5).move(-dx*4+3,dy*2),Color::rgb(0xfd963f).alpha(.16f*active));
    }
    float phase=drawer>0?drawer:active*(.53f+.23f*dx-.10f*dy);
    c.logo(mark,phase);
}

// The existing cover parallax, the highlight and the moving crest share
// the same spring. The waveform is decorative and follows playback level.
void coverLight(Canvas& c,Rect bounds,float dx,float dy,float amount,float level,float phase){
    if(amount<.01f||bounds.w<160||bounds.h<160)return;
    float x=bounds.cx()+dx*bounds.w*.48f,y=bounds.cy()+dy*bounds.h*.48f;
    float d=std::min(bounds.w,bounds.h);
    auto warm=Color::rgb(0xffcd8f),cool=Color::rgb(0xe1b6ff);
    auto white=Color::rgb(0xfffbff);
    c.glow({x-.36f*d,y-.36f*d,.72f*d,.72f*d},white.alpha(.14f*amount));
    c.glow({x-.19f*d,y-.18f*d,.38f*d,.36f*d},mix(warm,cool,.5f+.48f*dx).alpha(.11f*amount));
    float width=std::min(184.f,bounds.w*.51f);
    float middle=bounds.cx()+dx*(bounds.w-width)*.19f;
    float baseline=bounds.b()-std::min(28.f,d*.09f)+dy*4;
    c.glow({middle-.69f*width,baseline-32,1.38f*width,67},Color::rgb(0x180a2e).alpha(.34f*amount));
    for(int i=-16;i<=16;++i){
        float t=i/16.f,delta=t-.69f*dx;
        float crest=std::exp(-11.f*delta*delta);
        float drive=.5f+.5f*std::sin(phase+i*.65f+dy*2)*std::cos(phase*.38f+i*1.3f);
        float h=.3f+amount*(1-t*t)*(.8f+drive*(2.6f+crest*(4+5*level)));
        float px=middle+t*width*.5f;
        auto tint=mix(warm,cool,.5f+.5f*t);
        c.line(px,baseline-h,px,baseline+h,std::min(2.35f,width/56.f),
               mix(tint,white,.43f+.5f*crest).alpha(amount*(.76f-.48f*t*t)));
    }
}
}
