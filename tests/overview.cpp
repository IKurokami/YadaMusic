// Compare two unrelated pages in the installed renderer. The caption and
// card must change. The area around the card must be independent of the page.
#include "frame.h"
#include <cstdio>
using namespace pm;

static test::Frame capture(const wchar_t* app,const fs::path& profile,View page,View layout){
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
    return test::Frame(path);
}
int wmain(int argc,wchar_t** argv)try{
    if(argc!=2)return 2;
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto profile=fs::temp_directory_path()/std::format(L"pixel-recents-{}-{}",GetCurrentProcessId(),GetTickCount64());
    if(!fs::create_directory(profile))return 2;
    bool ok=true;
    for(auto layout:{L"--dark --size 1330x858 --dpi 96",L"--light --size 620x565 --dpi 144"}){
        auto a=capture(argv[1],profile,L"eq",layout);
        auto b=capture(argv[1],profile,L"stats",layout);
        if(a.w!=b.w||a.h!=b.h)throw std::runtime_error("Inconsistent capture dimensions");
        unsigned backdrop=0,leaks=0,changed=0;
        for(UINT y=0;y<a.h;y++)for(UINT x=0;x<a.w;x++){
            auto i=x+y*a.w;
            bool different=((a.pixels[i]^b.pixels[i])&0xffffff)!=0;
            // Exclude the centred card and its heading. Include the side
            // margins and the footer where the live pane previously leaked.
            if(x<a.w*.145f||x>a.w*.855f||y<a.h*.10f||y>a.h*.875f){
                ++backdrop;
                leaks+=different;
            }else if(y>a.h*.30f&&y<a.h*.69f)changed+=different;
        }
        printf("%ux%u changed %u of %u backdrop pixels and %u inner pixels\n",a.w,a.h,leaks,backdrop,changed);
        ok&=leaks==0&&changed>a.w*a.h/20;
    }
    fs::remove_all(profile);
    return ok?0:1;
}catch(const std::exception& e){puts(e.what());return 2;}
