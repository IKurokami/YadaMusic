// Compare two unrelated pages in the installed renderer. The caption and
// card must change. The area around the card must be independent of the page.
#include "frame.h"
#include "overview.h"
#include <cstdio>
#include <fstream>
using namespace pm;

struct Card {
    float x,y,w,h,scale;
    bool compact{};
    bool covers(float px,float py)const{
        px/=scale;py/=scale;
        const bool panel=px>=x-10&&px<=x+w+10&&py>=y-1&&py<=y+h+20;
        const bool glow=px>=x-w*.12f-1&&px<=x+w*1.12f+1&&py>=y+h-76&&py<=y+h+81;
        // Stacked cards have a caption and icon 48 DIPs above the face.
        const bool heading=compact&&px>=x&&px<=x+w&&py>=y-59&&py<y;
        return panel||glow||heading;
    }
};
static test::Frame capture(const wchar_t* app,const fs::path& profile,View page,View layout,Card& card){
    auto path=profile/(Str(page)+L".png");
    auto args=std::format(L"\"{}\" --test-hidden --seconds 9 --profile \"{}\" --snapshot \"{}\" --overview --page {} {}",
        app,profile.wstring(),path.wstring(),page,layout);
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if(!CreateProcessW(app,args.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi))
        throw std::runtime_error("Couldn't start the overview capture");
    Handle process(pi.hProcess),thread(pi.hThread);
    DWORD status=1;
    if(WaitForSingleObject(process,14000)!=WAIT_OBJECT_0||!GetExitCodeProcess(process,&status)||status!=0)
        throw std::runtime_error("Overview capture failed");
    auto bounds=profile/L"overview-face.txt";
    std::ifstream stream(bounds);
    if(!(stream>>card.x>>card.y>>card.w>>card.h>>card.scale)||card.scale<=0||card.w<=0||card.h<=0)
        throw std::runtime_error("Missing overview geometry");
    test::Frame frame(path);
    card.compact=!overview::spread(frame.w/card.scale,frame.h/card.scale);
    stream.close();fs::remove(bounds);
    return frame;
}
int wmain(int argc,wchar_t** argv)try{
    if(argc!=2)return 2;
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto profile=fs::temp_directory_path()/std::format(L"yada-recents-{}-{}",GetCurrentProcessId(),GetTickCount64());
    if(!fs::create_directory(profile))return 2;
    bool ok=true;
    for(auto layout:{L"--dark --size 1330x858 --dpi 96",L"--light --size 620x565 --dpi 144"}){
        Card eq{},stats{};
        auto a=capture(argv[1],profile,L"eq",layout,eq);
        auto b=capture(argv[1],profile,L"stats",layout,stats);
        if(a.w!=b.w||a.h!=b.h)throw std::runtime_error("Inconsistent capture dimensions");
        unsigned backdrop=0,leaks=0,changed=0;
        for(UINT y=0;y<a.h;y++)for(UINT x=0;x<a.w;x++){
            auto i=x+y*a.w;
            bool different=((a.pixels[i]^b.pixels[i])&0xffffff)!=0;
            // Different content heights give the two cards different positions.
            if(!eq.covers(float(x),float(y))&&!stats.covers(float(x),float(y))){
                ++backdrop;
                leaks+=different;
            }else if(y>a.h*.30f&&y<a.h*.69f)changed+=different;
        }
        printf("%ux%u changed %u of %u backdrop pixels and %u inner pixels\n",a.w,a.h,leaks,backdrop,changed);
        ok&=backdrop>a.w*a.h/10&&leaks==0&&changed>a.w*a.h/20;
    }
    fs::remove_all(profile);
    return ok?0:1;
}catch(const std::exception& e){puts(e.what());return 2;}
