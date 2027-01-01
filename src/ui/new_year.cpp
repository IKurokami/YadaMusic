#include "ui/flow.h"
#include "ui/rail.h"
#include "ui/new_year.h"
#include <numbers>

namespace pm::newyear {
namespace {
constexpr float tau=2*std::numbers::pi_v<float>;
using flow::smooth;
// Stable per-spark variation. Scrolling and resizing never reseed a shell.
float noise(unsigned n){
    n=(n^61u)^(n>>16);n*=9;n^=n>>4;n*=0x27d4eb2du;n^=n>>15;
    return float(n&65535)/65535;
}
void sparkle(Canvas& c,float x,float y,float r,Color ink){
    c.line(x-r*.7f,y,x+r*.7f,y,.85f,ink);
    c.line(x,y-r,x,y+r,.85f,ink);
    c.circle(x,y,r*.28f,ink);
}
}
// Drag slows each ember radially while its falling trail continues to bend.
// Small icons get a single stroke per spoke. Large shells have fading tails.
void burst(Canvas& c,float x,float y,float radius,float phase,Color ink,int spokes,float turn){
    if(phase<=0||phase>=1||radius<2||ink.a<.005f)return;
    float light=smooth(phase*16)*(1-smooth((phase-.51f)*2.05f));
    bool large=radius>=32;
    if(large)c.glow({x-radius,y-radius,2*radius,2*radius},ink.alpha(light*.16f));
    auto travel=[](float t){return t*(3+t*(t-3));};
    float head=travel(phase);
    float trail=std::max(.0f,phase-.24f);
    float tail=travel(trail);
    float drop=radius*(large?.38f:.10f);
    for(int i=0;i<spokes;i++){
        float seed=noise(i+spokes*19);
        float a=tau*(i+.25f*seed)/spokes+turn;
        float extent=radius*(i%3==1?.62f:1.f)*(.84f+.16f*seed);
        float vx=extent*std::cos(a),vy=extent*std::sin(a);
        auto color=ink.alpha(light*(.50f+.5f*seed));
        float px=x+vx*head,py=y+vy*head+drop*phase*phase;
        if(large){
            float tx=x+vx*tail,ty=y+vy*tail+drop*trail*trail;
            float early=std::max(.0f,trail-.16f);
            c.line(x+vx*travel(early),y+vy*travel(early)+drop*early*early,tx,ty,.85f,color.alpha(.35f));
            c.line(tx,ty,px,py,1.1f,color);
            if(i%9==0)sparkle(c,px,py,2.3f,color);
            else c.circle(px,py,.75f+.55f*seed,color);
        }else{
            float start=tail*(.64f+.28f*seed);
            c.line(x+vx*start,y+vy*start,px,py,1.25f,color);
        }
    }
    sparkle(c,x,y,std::min(5.f,radius*.19f),ink.alpha(light));
}
void header(Canvas& c,Rect gap,float entrance,bool dark){
    if(gap.w<53||entrance<=0)return;
    auto ink=Color::rgb(dark?0xffcc70:0x996213).alpha(entrance);
    int count=gap.w>175?3:1;
    float radius=std::min(39.f,gap.w*.45f);
    for(int i=0;i<count;i++){
        float px=gap.cx()+i*(i==1?-1.f:.5f)*std::min(89.f,gap.w*.33f);
        float py=gap.cy()+(i==0?-3:i==1?11:-10);
        float age=smooth((entrance-.13f*i)/(.99f-.13f*i));
        burst(c,px,py,radius*(i==0?1.f:.56f),age*(.43f+.04f*i),ink.alpha(i==0?.9f:.6f),i==0?36:18);
    }
    for(int i=1;i<gap.w/18;i++)
        sparkle(c,gap.x+gap.w*noise(i)*.94f+3,gap.y+9+56*noise(i+91),1+1.7f*noise(i+34),ink.alpha(.6f));
}
void hover(Canvas& c,Rect icon,Color ink,float age,float retreat,float room){
    if(age<0){
        float t=smooth(1+age/rail::Splash::flight);
        sparkle(c,icon.cx()+27-9*t,icon.cy()+11-20*t,3*t,ink.alpha(t));
        return;
    }
    auto color=ink.alpha(1-retreat);
    for(int side:{-1,1}){
        float x=icon.cx()+21*side,y=icon.cy()-6-3*room;
        burst(c,x,y,10+2*room,(age-(side==1?0:.06f))/.59f,color,11);
        sparkle(c,x,y,2.7f,color.alpha(smooth((age-.34f)*4)));
    }
}
void loading(Canvas& c,Rect photo,Color ink,double time,size_t order,bool reduced){
    float d=std::min(photo.w,photo.h);
    if(d<8)return;
    float t=reduced?.43f:float(std::fmod(time*.69+noise(unsigned(order)),1.));
    float r=std::min(55.f,d*.38f);
    burst(c,photo.cx(),photo.cy()-r*.12f,r,t,ink.alpha(.69f),d<72?12:25);
    if(d>76)burst(c,photo.cx()+r*.57f,photo.cy()+r*.35f,r*.36f,
                  std::fmod(t+.65f,1.f),ink.alpha(.6f),12);
}
#if YADA_FULL
void sky(Canvas& c,Rect sky,float pull,float elapsed,float fade){
    if(sky.h<1)return;
    c.clip(sky);
    auto gold=Color::rgb(0xffcf72),white=Color::rgb(0xfff4cf);
    c.gradient(sky,0,Color::rgb(0x040a20),Color::rgb(0x193967),true);
    float time=std::max(0.f,elapsed);
    c.glow(sky.center(sky.w*.75f,sky.h*1.45f).move(0,sky.h*.62f),Color::rgb(0x739ffc).alpha(.19f));
    for(unsigned i=0;i<86;i++){
        float x=sky.x+sky.w*noise(i+43),y=sky.y+sky.h*noise(i+147);
        float a=.44f+.24f*std::sin(time*3+i*7.f);
        if(i%11==0)sparkle(c,x,y,2.2f,white.alpha(a));
        else c.circle(x,y,.45f+.48f*noise(i),white.alpha(a));
    }
    // Crossing the arming threshold lights the fuse. Its tip stays on the
    // same path when the pointer lets go and the first shell detonates.
    float r=std::min(sky.h*.43f,sky.w*.15f);
    int pairs=sky.w>=610?2:1;
    for(int i=0;i<1+2*pairs;i++){
        float delay=i==0?0.f:.12f*i;
        float t=std::fmod(time,1.94f)-delay;
        int side=i==0?0:(i%2?-1:1);
        float x=sky.cx()+side*sky.w*(i<3?.22f:.395f);
        float y=sky.y+sky.h*(i==0?.415f:i<3?.54f:.33f);
        float size=r*(i==0?1.f:i<3?.75f:.52f);
        float lead=i==0&&time<1.94f?.68f*pull:0.f;
        float u=std::clamp(lead+t*3.3f,0.f,1.f);
        float phase=(t-(1-lead)/3.3f)/1.03f;
        if(u>0&&phase<.18f){
            for(int j=0;j<11;j++){
                float k=std::max(0.f,u-.03f*j);
                float px=x-side*size*.53f*(1-k);
                float py=std::lerp(sky.b(),y,k*(2-k));
                float dim=fade*(1-smooth(phase/.18f))*(1-j/11.f);
                if(!j)sparkle(c,px,py,4,white.alpha(dim));
                else c.circle(px,py,1.4f-j*.09f,gold.alpha(dim));
            }
        }
        burst(c,x,y,size,phase,gold.alpha(fade),i==0?58:38,i*.55f);
        burst(c,x,y,size*.61f,phase-.075f,white.alpha(fade*.84f),24,.31f);
    }
    c.unclip();
}
#endif
}
