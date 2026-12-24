// Verify the final composited pixels as well as UI Automation. A seek bar
// leaked from the cached animation pass even when every hit target was hidden.
#include "frame.h"
#include <cstdio>

using namespace pm;
namespace {
struct Profile {
    fs::path root=fs::temp_directory_path()/std::format(L"YadaSurface-{}-{}",GetCurrentProcessId(),GetTickCount64());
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
// The 1330x858 and 784x662 fixtures both have a 16-DIP bottom margin.
// Use actual bitmap dimensions because the renderer truncates fractional pixels.
void panelEdges(const test::Frame& frame,int dpi){
    const float s=dpi/96.f,w=frame.w/s,h=frame.h/s,bottom=h-16;
    auto at=[&](float x,float y){return frame.pixels.at(unsigned(y*s)*frame.w+unsigned(x*s))&0xffffff;};
    auto bg=at(w/2-90,h-2);
    auto handle=at(w/2,h-8);
    if(handle==bg||at(w/2,h-6)!=handle||at(w/2,h-10)!=handle||
       at(w/2,h-4)!=bg||at(w/2,h-12)!=bg||at(w/2,h-1)!=bg)
        throw std::runtime_error("Navigation handle changed thickness or touches the window edge");
    for(float sign:{-1.f,1.f})
        if(at(w/2+60*sign,h-8)!=handle||at(w/2+65*sign,h-8)!=bg)
            throw std::runtime_error("Unexpected navigation handle length");
    for(float x:{102.f,w-20}){
        if(at(x,80)!=bg||at(x,bottom-4)!=bg)
            throw std::runtime_error("Outer panel corners lost their rounding");
        if(w<1030){
            auto dock=bottom-96;
            if(at(x,dock-8)==bg||at(x,dock-2)!=bg||at(x,dock+4)==bg)
                throw std::runtime_error("Compact page and player lost their shared edge");
        }
    }
    if(w<1030)return;
    // The large panel has a vertical gradient with no glass rim. Sample
    // its straight edge below the corner and outside the header buttons.
    if(at(w-16.5f,120)!=at(w-28,120))
        throw std::runtime_error(std::format("{} DPI: unexpected rim on Now playing",dpi));
    float left=w-16-w*.298f;
    for(float y:{80.f,bottom-4})
        if(at(left-8,y)==bg||at(left-2,y)!=bg||at(left+4,y)==bg)
            throw std::runtime_error("Split page and player lost their shared edge");
    // Sample the entire inside of the lower-left curve, excluding only
    // its one-pixel antialias fringe. A second, rounder cut reveals the player.
    auto sheet=at(left+19,bottom-6);
    unsigned samples=0;
    for(auto y=unsigned((bottom-15)*s);y<bottom*s;++y)
        for(auto x=unsigned(left*s);x<(left+12)*s;++x){
            float dx=std::max(0.f,(left+8)*s-(x+.5f));
            float dy=std::max(0.f,(y+.5f)-(bottom-8)*s);
            if(std::hypot(dx,dy)>8*s-1)continue;
            if((frame.pixels[y*frame.w+x]&0xffffff)!=sheet)
                throw std::runtime_error(std::format("{} DPI: gap under Up next at {},{}",dpi,x,y));
            ++samples;
        }
    printf("%d DPI: %u pixels flush with the player at the lower-left drawer corner\n",dpi,samples);
}
// Make a bright, asymmetric, lossless cover in memory. Unlike a comparison
// between two player frames, this catches a constant dark veil or a zoom.
void testArt(const fs::path& output,UINT w,UINT h){
    ComPtr<IWICImagingFactory> factory;
    check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)));
    ComPtr<IWICStream> stream;check(factory->CreateStream(&stream));
    check(stream->InitializeFromFilename(output.c_str(),GENERIC_WRITE));
    ComPtr<IWICBitmapEncoder> encoder;check(factory->CreateEncoder(GUID_ContainerFormatPng,nullptr,&encoder));
    check(encoder->Initialize(stream.Get(),WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;check(encoder->CreateNewFrame(&frame,nullptr));
    check(frame->Initialize(nullptr));check(frame->SetSize(w,h));
    auto format=GUID_WICPixelFormat32bppBGRA;
    check(frame->SetPixelFormat(&format));
    if(format!=GUID_WICPixelFormat32bppBGRA)throw std::runtime_error("Missing BGRA encoder");
    std::vector<uint32_t> pixels(size_t(w)*h);
    for(unsigned j=0;j<h;++j)for(unsigned i=0;i<w;++i)
        pixels[j*w+i]=j<72?0xffe05423:i<w/3?0xffb4efe1:0xfff8f6ee;
    check(frame->WritePixels(h,w*4,w*h*4,reinterpret_cast<BYTE*>(pixels.data())));
    check(frame->Commit());check(encoder->Commit());
}
void coverGeometry(const wchar_t* app,bool wide){
    Profile profile;
    auto path=profile.root/L"music";
    fs::create_directory(path);
    for(auto file:{L"Pulse.m4a",L"Pulse.lrc"})
        fs::copy_file(exeDir()/L"test-signals"/file,path/file);
    unsigned w=wide?1280:720,left=(1280-w)/2;
    testArt(path/L"Pulse.png",w,720);
    render(app,profile,std::format(L"--dpi 96 \"{}\"",path.wstring()));
    auto shot=[&](View args){return render(app,profile,L"--dpi 96 --size 1280x720 --cover-lyrics "+Str(args));};
    auto singing=shot(L"--at 0.9");
    auto idle=shot(L"--at 10");
    if(singing.w!=1280||singing.h!=720)throw std::runtime_error("Incorrect window size");
    // A 6-DIP clear lens surrounds the photo. A landscape cover reserves
    // room for the external volume control. The glass must reach the very
    // first and last scanlines, including while the lyrics are changing.
    const auto outer=wide?1242u:720u,right=left+outer;
    unsigned lines=0;
    for(auto frame:{&singing,&idle}){
        auto pixel=[&](unsigned x,unsigned y){return frame->pixels[y*frame->w+x]&0xffffff;};
        for(unsigned y:{21u,37u,57u})for(unsigned x=left+48;x<right-48;++x)
            if(pixel(x,y)!=0xe05423u)throw std::runtime_error("Title bar covered the image");
        auto edge=[&](unsigned x,unsigned y,unsigned source){
            if(pixel(x,y)==0||pixel(x,y)==source)
                throw std::runtime_error(std::format("Uncovered or missing glass rim at {},{}: {:06x}",x,y,pixel(x,y)));
        };
        for(unsigned x=left+55;x<right-55;x+=29){
            edge(x,0,0xe05423u);
            edge(x,719,x<left+outer/3?0xb4efe1u:0xf8f6eeu);
        }
        edge(left,170,0xb4efe1u);
        edge(right-1,170,0xf8f6eeu);
        if(pixel(left,0)||pixel(right-1,0)||pixel(left,719)||pixel(right-1,719))
            throw std::runtime_error("Glass crossed a rounded corner");
        for(unsigned y=90;y<550;y+=13){
            if(pixel(left+22,y)!=0xb4efe1||pixel(right-60,y)!=0xf8f6ee)
                throw std::runtime_error(std::format("Cover margin changed on {}x720 at y={} (left {:06x}, right {:06x})",
                    w,y,pixel(left+22,y),pixel(right-60,y)));
        }
        auto split=left+6+(outer-12)/3;
        if(pixel(split-3,100)!=0xb4efe1||pixel(split+3,100)!=0xf8f6ee)
            throw std::runtime_error("Incorrect cover crop or aspect ratio");
        for(unsigned y=0;y<24;++y)if((pixel(left+outer/2,y)>>16)<165)
            throw std::runtime_error("The upper lens sampled a black gap");
        for(unsigned y=wide?697u:710u;y<720;++y)if((pixel(right-52,y)>>16)<180)
            throw std::runtime_error("The lower lens sampled a black gap");
    }
    for(unsigned y=100;y<560;++y)for(unsigned x=left+32;x<right-68;++x){
        unsigned index=y*1280+x;
        if(singing.pixels[index]!=idle.pixels[index])++lines;
    }
    if(lines<500||lines>w*720/3)throw std::runtime_error("Lyrics too faint or cover-wide filter present");
    // Only the right shoulder can respond to hover. The rest of the
    // cover, including the continuous bevel, must stay pixel-identical.
    int center=int(right)+13;
    auto hover=shot(std::format(L"--at 10 --pointer {} 360",center));
    unsigned changed=0,escaped=0;
    for(int y=0;y<720;++y)for(int x=0;x<1280;++x){
        auto index=y*1280+x;
        if(((idle.pixels[index]^hover.pixels[index])&0xffffff)==0)continue;
        if(x<center-27||x>center+19||std::abs(y-360)>136){
            if(escaped<6)printf("Outside shoulder (%d,%d): %06X -> %06X\n",x,y,
                idle.pixels[index]&0xffffff,hover.pixels[index]&0xffffff);
            ++escaped;
        }
        ++changed;
    }
    auto glass=idle.pixels[360*1280+center-9]&0xffffff;
    printf("%ux720 art, full glass rim and clean title area, %u changed lyric pixels, glass %06X, hover %u, outside %u\n",
           w,lines,glass,changed,escaped);
    if(glass==0||glass==0xf8f6ee||changed<2200||escaped)
        throw std::runtime_error("The volume glass failed to refract, expand, or stay in its shoulder");
    // Move across the same control at fractional scale. A fixed, lossless
    // cover keeps shell thumbnail timing out of the pointer comparison.
    if(!wide){
        auto leftFrame=render(app,profile,L"--dpi 120 --at 10 --pointer 1005 210");
        auto rightFrame=render(app,profile,L"--dpi 120 --at 10 --pointer 1195 390");
        auto wave=changes(leftFrame,rightFrame,1058,422,148,34);
        auto library=changes(leftFrame,rightFrame,200,140,550,390);
        printf("120 DPI: %u waveform area changes, %u library changes\n",wave,library);
        if(wave<400||library)throw std::runtime_error("Cover light did not track the pointer cleanly");
    }
    // A square photo in a square window has less vertical slack than in
    // the usual wide window. Check the entire gap, not just the outer lip.
    if(!wide)for(int dpi:{96,120,144}){
        auto frame=render(app,profile,std::format(L"--dpi {} --size 720x720 --cover-lyrics --at 10",dpi));
        if(frame.w!=unsigned(720*dpi/96)||frame.h!=frame.w)throw std::runtime_error("Expected a square window");
        auto at=[&](unsigned x,unsigned y){return frame.pixels[y*frame.w+x]&0xffffff;};
        auto px=[&](int n){return unsigned(std::round(n*dpi/96.f));};
        for(auto x=px(58);x<px(624);x+=17){
            for(unsigned j=0;j<px(32);++j){
                if((at(x,j)>>16)<155)throw std::runtime_error(std::format("{} DPI: gap above square art at {},{}",dpi,x,j));
                if(j<px(9)&&(at(x,frame.h-j-1)>>16)<145)
                    throw std::runtime_error(std::format("{} DPI: gap below square art at {},{}",dpi,x,j));
            }
        }
        auto split=px(6+670/3);
        if(at(split-px(3),px(105))!=0xb4efe1||at(split+px(3),px(105))!=0xf8f6ee)
            throw std::runtime_error("Square artwork was stretched to close the gap");
        printf("%d DPI: square window, square art, complete upper and lower glass\n",dpi);
    }
}
void scrollingEdges(const wchar_t* app){
    Profile profile;
    auto library=profile.root/L"rows";
    fs::create_directory(library);
    for(int k=0;k<14;++k)fs::copy_file(exeDir()/L"test-signals"/L"Pulse.m4a",library/std::format(L"row-{:02}.m4a",k));
    render(app,profile,std::format(L"--dpi 96 \"{}\"",library.wstring()));
    for(int dpi:{96,120,144}){
        // 34 DIPs into a row, both ends of the viewport bisect a song.
        // The old page inset cut off the last 14 DIPs of the bottom song.
        auto frame=render(app,profile,std::format(L"--dpi {} --scroll 34",dpi));
        auto at=[&](unsigned x,unsigned y){return frame.pixels[y*frame.w+x]&0xffffff;};
        auto px=[&](int v){return unsigned(std::ceil(v*dpi/96.));};
        auto first=px(270),last=frame.h-px(16)-1;
        unsigned samples=0;
        for(auto x=px(384);x<px(434);x+=3){
            auto base=at(x,px(82));
            for(unsigned j=0;j<px(8);++j){
                if(at(x,first+j)==base||at(x,last-j)==base)
                    throw std::runtime_error(std::format("{} DPI: inset at x={}, distance {} from scroll edge",dpi,x,j));
                samples+=2;
            }
        }
        printf("%d DPI: %u visible pixels checked on the two scroll edges\n",dpi,samples);
    }
}
}
int wmain(int argc,wchar_t** argv)try{
    if(argc!=2)return 2;
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    coverGeometry(argv[1],true);
    coverGeometry(argv[1],false);
    scrollingEdges(argv[1]);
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
        panelEdges(idle,dpi);
        panelEdges(shot(L"--size 784x662"),dpi);
        auto early=shot(L"--play --up-next --at 5");
        panelEdges(early,dpi);
        if(dpi==120)continue;
        auto late=shot(L"--play --up-next --at 46");
        auto under=changes(early,late,938,539,344,79);
        printf("%d DPI: %u changed pixels in the covered time bar\n",dpi,under);
        if(under||changes(idle,late,938,530,350,150)<3000)
            throw std::runtime_error("The time bar leaked through Up next");
        if(dpi!=96)continue;
#if YADA_LYRIC_EFFECTS
        // Pulse.lrc starts with "Start" at 0 s and the next line is at 22 s.
        // Nothing should paint in the central cover during the long interlude.
        // Sample during the first word's 330 ms fade and again after it
        // settles. A still hold is a valid automatic choice for this line.
        auto first=shot(L"--cover-lyrics --at 0.035");
        auto second=shot(L"--cover-lyrics --at 1.06");
#else
        // Pulse.lrc supplies word timings for "Second marker". The highlight
        // should advance even though there is no entrance animation.
        auto first=shot(L"--cover-lyrics --at 22.12");
        auto second=shot(L"--cover-lyrics --at 22.93");
#endif
        auto rest=shot(L"--cover-lyrics --at 7");
        auto later=shot(L"--cover-lyrics --at 14");
        auto motion=changes(first,second,395,238,506,311);
        auto voice=changes(second,rest,395,238,506,311);
        auto instrumental=changes(rest,later,395,238,506,311);
        printf("Cover motion %u, voice %u, interlude %u changed pixels\n",motion,voice,instrumental);
        if(motion<80||voice<2500||instrumental||changes(rest,later,105,742,1136,90)<60)
            throw std::runtime_error("Cover timing, motion, or interlude regression");
        auto queued=shot(L"--cover-lyrics --up-next --at 0.42");
        auto queuedLater=shot(L"--cover-lyrics --up-next --at 46");
        auto leaked=changes(queued,queuedLater,80,300,1160,535);
        printf("Cover queue leakage %u pixels\n",leaked);
        if(leaked||changes(queued,first,105,742,1136,90)<2000)
            throw std::runtime_error("The expanded queue leaked cover lyrics or the timeline");
    }
    return 0;
}catch(const std::exception& e){puts(e.what());return 2;}
