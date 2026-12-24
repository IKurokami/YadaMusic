// Render the real layers into a hidden window. Compare frames from the same
// device so the checks need no golden images or particular GPU rasterizer.
#include "ui/identity.h"
#include "frame.h"
#include <cstdio>
using namespace pm;
using test::Frame;

static unsigned changed(const Frame& a,const Frame& b,Rect bounds){
    if(a.w!=b.w||a.h!=b.h||bounds.x<0||bounds.y<0||bounds.r()>a.w||bounds.b()>a.h)
        throw std::runtime_error("Inconsistent test frame");
    unsigned count=0;
    for(unsigned y=unsigned(bounds.y);y<bounds.b();++y)
        for(unsigned x=unsigned(bounds.x);x<bounds.r();++x){
            size_t i=size_t(y)*a.w+x;
            count+=((a.pixels[i]^b.pixels[i])&0xffffff)!=0;
        }
    return count;
}

int main()try{
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,800,320,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!window)return 2;
    const auto file=fs::temp_directory_path()/std::format(L"yada-motion-{}-{}.png",GetCurrentProcessId(),GetTickCount64());
    Canvas canvas;canvas.init(window);canvas.resize(800,320,96);
    const Rect card{16,16,466,148},disc{298,5,178,178},badge{24,208,64,64},cover{508,32,256,256};
    auto render=[&](float mx,float my,float rms,bool reduce,double position=0.){
        yada::Motion motion;
        for(int i=0;i<120;++i)motion.update(card,mx,my,true,rms,1./60,reduce);
        auto x=motion.x.get(),y=motion.y.get(),hover=motion.focus.unit();
        canvas.begin(Color::rgb(0x16111d),false);
        canvas.mask(card,23);
        yada::record(canvas,card,disc,motion,1,0);
        canvas.unmask();
        yada::Badge{badge,x,y,hover,0}.draw(canvas,reduce?0:yada::recordPhase(position));
        canvas.mask(cover,26);
        yada::coverLight(canvas,cover,x,y,hover,motion.level.unit(),0);
        canvas.unmask();
        canvas.capture(file);check(canvas.end());
        return Frame(file);
    };
    auto left=render(48,49,0,false),right=render(422,130,0,false),loud=render(422,130,.4f,false);
    auto quiet=render(48,49,0,true),quietLoud=render(422,130,.4f,true,.6);
    auto spinning=render(-1,-1,0,false,.6),paused=render(-1,-1,0,false,.6);
    unsigned vinyl=changed(left,right,card),logo=changed(left,right,badge),light=changed(left,right,cover);
    unsigned beat=changed(right,loud,card),wave=changed(right,loud,cover);
    unsigned outside=changed(left,right,{0,0,800,320})-vinyl-logo-light;
    unsigned still=changed(quiet,quietLoud,{0,0,800,320});
    // At rest only the grooves and lights should turn with playback.
    unsigned turn=changed(quiet,spinning,badge);
    unsigned centre=changed(quiet,spinning,badge.center(18,18));
    unsigned stopped=changed(spinning,paused,badge);
    printf("Moving pixels: record %u, badge %u, cover %u, audio %u/%u, outside %u, reduced %u, spin %u, centre %u, paused %u\n",
        vinyl,logo,light,beat,wave,outside,still,turn,centre,stopped);
    DestroyWindow(window);fs::remove(file);
    return vinyl<1000||logo<100||light<1000||beat<500||wave<8||outside||still||turn<100||centre||stopped?1:0;
}catch(const std::exception& e){puts(e.what());return 2;}
