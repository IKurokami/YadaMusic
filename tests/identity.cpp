// Render the real layers into a hidden window. Compare frames from the same
// device so the checks need no golden images or particular GPU rasterizer.
#include "ui/identity.h"
#if YADA_NEW_YEAR
#include "ui/new_year.h"
#include "ui/year_welcome.h"
#include "season.h"
#endif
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
    // Run the three setup transitions against opaque D2D layers on the same
    // device. Returning to D2D must not leave a stale shader input bound.
    {
        Canvas::Layer start,end;
        Rect bounds{0,0,800,320};
        using Reveal=Canvas::Reveal;
        auto setupFrame=[&](float progress,Reveal finish){
            canvas.begin(Color::rgb(0xff0000));
            if(!start.bitmap){
                canvas.beginLayer(start,Color::rgb(0xffffff));canvas.endLayer(start);
                canvas.beginLayer(end,Color::rgb(0x000000));canvas.endLayer(end);
            }
            if(!canvas.revealSetup(start,end,progress,finish,false))
                throw std::runtime_error("Unable to render the setup shader");
            canvas.capture(file);check(canvas.end());
            return Frame(file);
        };
        auto a=setupFrame(0,Reveal::Account),b=setupFrame(1,Reveal::Account);
        auto burn=setupFrame(.44f,Reveal::Account);
        if(changed(a,b,bounds)!=800*320||changed(a,burn,bounds)<10000||
           changed(b,burn,bounds)<10000)return 8;
        for(auto style:{Reveal::Material,Reveal::Music}){
            auto wave=setupFrame(.44f,style);
            if(changed(burn,wave,bounds)<10000||changed(a,setupFrame(0,style),bounds)||
               changed(b,setupFrame(1,style),bounds))return 8;
        }
    }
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
#if YADA_NEW_YEAR
    season::active=true;
#endif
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
#if YADA_NEW_YEAR
    auto fireworks=[&](float seconds,bool reduced){
        auto palette=Theme::make(0x5364b7,true);
        canvas.begin(palette.bg,false);
#if YADA_FULL
        if(!reduced)newyear::sky(canvas,{0,0,800,168},1,seconds,1);
#endif
        newyear::header(canvas,{16,210,320,80},1,true);
        newyear::loading(canvas,{440,180,128,128},palette.accent,seconds,2,reduced);
        newyear::loading(canvas,{580,180,128,128},palette.accent,seconds,3,reduced);
        canvas.capture(file);check(canvas.end());
        return Frame(file);
    };
    auto first=fireworks(.07f,false),last=fireworks(.72f,false),again=fireworks(.72f,false);
    auto stillA=fireworks(.07f,true),stillB=fireworks(.72f,true);
    auto loading=changed(first,last,{440,180,280,128}),repeat=changed(last,again,{0,0,800,320});
    auto frozen=changed(stillA,stillB,{0,0,800,320}),spill=changed(first,last,{0,168,800,12});
    printf("New Year pixels: loading %u, repeat %u, reduced %u, spill %u\n",loading,repeat,frozen,spill);
    // D2D can round antialiased edges differently across presents. Allow
    // a handful of low-intensity differences, never movement or a new spark.
    if(repeat>8)return 3;
    for(size_t i=0;i<last.pixels.size();++i)if(last.pixels[i]!=again.pixels[i]){
        for(int shift:{0,8,16})
            if(std::abs(int((last.pixels[i]>>shift)&255)-int((again.pixels[i]>>shift)&255))>10)return 3;
    }
    if(loading<100||frozen||spill)return 3;
#if YADA_FULL
    if(changed(first,last,{0,0,800,168})<1500)return 4;
#endif
    season::active=false;
    // Move both boundaries without touching the Windows clock.
    auto simulate=[&](WORD month,WORD day){
        SYSTEMTIME date{};date.wMonth=month;date.wDay=day;
        season::active=midnight::newYearsDay(date);
        return render(48,49,0,true);
    };
    auto normal=simulate(12,31);
    auto ordinaryAccent=Theme::make(0x5364b7,true).accent;
    auto holiday=simulate(1,1);
    auto gold=Theme::make(0x5364b7,true).accent;
    auto restored=simulate(1,2);
    unsigned themed=changed(normal,holiday,card),residue=changed(normal,restored,card);
    printf("Calendar: %u changed pixels, %u left after January 1\n",themed,residue);
    if(themed<1000||residue>8||gold.r!=1.f||gold.g!=210/255.f||
       ordinaryAccent.r==gold.r||Theme::make(0x5364b7,true).accent.r!=ordinaryAccent.r)return 5;
#endif
    printf("Moving pixels: record %u, badge %u, cover %u, audio %u/%u, outside %u, reduced %u, spin %u, centre %u, paused %u\n",
        vinyl,logo,light,beat,wave,outside,still,turn,centre,stopped);
    DestroyWindow(window);fs::remove(file);
    return vinyl<1000||logo<100||light<1000||beat<500||wave<8||outside||still||turn<100||centre||stopped?1:0;
}catch(const std::exception& e){puts(e.what());return 2;}
