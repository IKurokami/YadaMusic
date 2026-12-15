// Verify the final composited pixels as well as UI Automation. A seek bar
// leaked from the cached animation pass even when every hit target was hidden.
#include "frame.h"
#include <cstdio>

using namespace pm;
namespace {
struct Profile {
    fs::path root=fs::temp_directory_path()/std::format(L"PixelSurface-{}-{}",GetCurrentProcessId(),GetTickCount64());
    Profile(){if(!fs::create_directory(root))throw std::runtime_error("Could not create profile");}
    ~Profile(){std::error_code ec;fs::remove_all(root,ec);}
};
test::Frame render(const wchar_t* app,const Profile& profile,View options){
    auto file=profile.root/L"sample.png";
    fs::remove(file);
    auto args=std::format(L"\"{}\" --snapshot \"{}\" --profile \"{}\" --seconds 10 "
        L"--page library --size 1330x858 --track 1 --dark {}",app,file.wstring(),profile.root.wstring(),options);
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if(!CreateProcessW(app,args.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi))
        throw std::runtime_error("Could not start renderer");
    Handle process(pi.hProcess),thread(pi.hThread);
    DWORD status=1;
    if(WaitForSingleObject(process,14000)!=WAIT_OBJECT_0||!GetExitCodeProcess(process,&status)||status)
        throw std::runtime_error("Capture failed");
    return test::Frame(file);
}
unsigned changes(const test::Frame& a,const test::Frame& b,int x,int y,int w,int h){
    if(a.w!=b.w||a.h!=b.h)throw std::runtime_error("Inconsistent snapshot size");
    unsigned count=0;
    auto sx=[&](int v){return unsigned(v*a.w/1330);};
    auto sy=[&](int v){return unsigned(v*a.h/858);};
    for(auto j=sy(y);j<sy(y+h);++j)for(auto i=sx(x);i<sx(x+w);++i){
        auto pos=j*a.w+i;
        count+=((a.pixels[pos]^b.pixels[pos])&0x00ffffff)!=0;
    }
    return count;
}
}
int wmain(int argc,wchar_t** argv)try{
    if(argc!=2)return 2;
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    Profile profile;
    render(argv[1],profile,std::format(L"--dpi 96 \"{}\"",(exeDir()/L"test-signals").wstring()));
    for(auto dpi:{96,120,144}){
        auto shot=[&](View flags){return render(argv[1],profile,std::format(L"--dpi {} {}",dpi,flags));};
        auto idle=shot(L""),over=shot(L"--pointer 1101 816");
        auto large=shot(L"--pointer 1281 297");
        auto lip=changes(idle,over,920,770,392,69);
        auto art=changes(idle,large,960,177,269,242);
        auto volume=changes(idle,large,1269,220,25,170);
        printf("%d DPI: %u Up next changes, %u cover changes, %u fader changes\n",dpi,lip,art,volume);
        if(lip||art||volume<900)throw std::runtime_error("Hover escaped control or fader did not expand");
        if(dpi==120)continue;
        auto early=shot(L"--play --up-next --at 5");
        auto late=shot(L"--play --up-next --at 46");
        auto under=changes(early,late,938,539,344,79);
        printf("%d DPI: %u changed pixels in the covered time bar\n",dpi,under);
        if(under||changes(idle,late,938,530,350,150)<3000)
            throw std::runtime_error("The time bar leaked through Up next");
    }
    return 0;
}catch(const std::exception& e){puts(e.what());return 2;}
