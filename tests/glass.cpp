// Exercise the real D3D11 shader against a high-contrast, nonuniform scene.
// Capture only in tests; no pixel readback or reference images are used at runtime.
#include "canvas.h"
#include "frame.h"
#include <cstdio>
using namespace pm;
using test::Frame;
int main()try{
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto file=fs::temp_directory_path()/std::format(L"pixel-glass-test-{}.png",GetCurrentProcessId());
    auto window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,960,580,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!window)return 2;
    Canvas c;c.init(window);
    uint64_t examined=0,outerChanges=0,refracted=0,highlights=0,dispersion=0,clearSamples=0,filtered=0;
    uint64_t broad=0,rimSamples=0,foldSamples=0,foldMismatch=0,readSamples=0,contrastFailures=0;
    // Inverse sRGB transfer for contrast between the label and the glass.
    auto linear=[](float c){return c<=.04045f?c/12.92f:std::pow((c+.055f)/1.055f,2.4f);};
    auto luminance=[&](Color c){return .2126f*linear(c.r)+.7152f*linear(c.g)+.0722f*linear(c.b);};
    unsigned peak=0;
    for(float scale:{1.f,1.25f,1.5f}){
        c.resize(960,580,96*scale);
        for(bool dark:{false,true}){
            Color bg=Color::rgb(dark?0x141920:0xf3faff);
            auto theme=Theme::make(0x5268bd,dark);
            float label=luminance(mix(theme.sub,theme.ink,.54f));
            for(float amount:{0.f,.37f,1.f}){
                Rect r{54.37f,35.45f,509.7f+amount*26,46+amount*295};
                float radius=23+9*amount;
                auto draw=[&](int pass){
                    bool record=amount>.3f;
                    c.begin(bg,record);
                    for(int j=0;j<58;j++){
                        Color stripe=Color::rgb(j%2?0x152034:0xf4f8fc);
                        c.box({0,j*8.f,300,8},0,stripe);
                    }
                    // Alternating single physical pixel lines reveal even a small blur.
                    for(int j=0;j<152;j++)
                        c.box({320, (68.f+j)/scale, 170,1.f/scale},0,Color::rgb(j%2?0:0xffffff));
                    if(pass)c.glass(r,bg.alpha(pass==3?0.f:.56f),
                        {radius,.15f+amount*.6f,.3f,0,pass==1?-400.f:416.f,pass==1?-400.f:38.f});
                    if(record)c.replay(false);
                    c.capture(file);check(c.end());return Frame(file);
                };
                auto base=draw(0),out=draw(1),pointer=draw(2),clear=draw(3);
                for(UINT y=0;y<out.h;y++)for(UINT x=0;x<out.w;x++){
                    float cx=(x+.5f)/scale,cy=(y+.5f)/scale;
                    float qx=std::abs(cx-r.cx())+radius-r.w*.5f;
                    float qy=std::abs(cy-r.cy())+radius-r.h*.5f;
                    float d=std::hypot(std::max(qx,0.f),std::max(qy,0.f))+std::min(std::max(qx,qy),0.f)-radius;
                    int n=y*out.w+x;
                    auto source=base.pixels[n],lens=out.pixels[n],interactive=pointer.pixels[n];
                    if(amount==1&&dark){
                        unsigned difference=std::abs(int(clear.pixels[n]&255)-int(source&255));
                        // High-contrast stripes deeper than the old 22 DIP shoulder.
                        if(cx>100&&cx<258&&d< -24&&d> -33&&difference>100)++broad;
                        // Sample the top rim against an entirely uniform background.
                        if(cx>496&&cx<533&&cy<r.cy()&&d< -1&&d> -13){
                            ++rimSamples;
                            peak=std::max(peak,difference);
                        }
                    }
                    if(d*scale>.51f){
                        ++examined;
                        outerChanges+=((source^lens)&0xffffff)!=0||((source^interactive)&0xffffff)!=0;
                    }
                    float size=std::min(r.w/283.f,r.h/389.f);
                    // The clear preset adds a 2.1% veil even on the flat
                    // centre. A single black line must still be near-black,
                    // and a single white line must retain its original phase.
                    if(d< -107*size && cx>325 && cx<484 && y>72 && y<215){
                        ++clearSamples;
                        int channel=clear.pixels[n]&255;
                        if(std::abs(channel-int(source&255))>7)++filtered;
                    }
                    if(d< -22&&amount>.3f&&((x+y)%5)==0){
                        ++readSamples;
                        float l=luminance(Color::rgb(lens));
                        if((std::max(l,label)+.05f)/(std::min(l,label)+.05f)<4.5f)++contrastFailures;
                    }
                    // Analytic centre of the straight top edge. The green
                    // channel has no dispersion. Compare against the reference
                    // fold, sampling at the exact fractional pixel location.
                    if(amount==1&&cx>170&&cx<255&&cy>r.y+2&&cy<r.y+84){
                        float dx=416-cx,dy=38-cy;
                        float bend=1+.75f*.086f*std::exp2(-(dx*dx+dy*dy)/9300);
                        float depth=cy-r.y;
                        float fold=std::pow(std::max(0.f,1.f-depth/(107*size)),4.44f);
                        float sample=y+77.75f*size*scale*bend*fold;
                        auto green=[&](int j){return float((base.pixels[j*out.w+x]>>8)&255)/255;};
                        float want=std::lerp(green(int(sample)),green(int(sample)+1),sample-std::floor(sample));
                        float edge=depth/size;
                        want=std::lerp(want,.94f,.021f+.011f*std::exp(-edge/16))*(1-.038f*std::exp(-edge/17));
                        ++foldSamples;
                        if(std::abs(int((clear.pixels[n]>>8)&255)-255*want)>3)++foldMismatch;
                    }
                    if(d< -1&&d> -7&&cx>96&&cx<276){
                        int diff=int(lens&255)-int(source&255);
                        if(std::abs(int((lens>>16)&255)-int(lens&255))>76)++dispersion;
                        if((dark&&diff>100)||(!dark&&diff< -100))++refracted;
                    }
                    if(d< -1&&cx>330&&std::abs(int(lens&255)-int(interactive&255))>3)++highlights;
                }
            }
        }
    }
    // Covers can be bright and nearly monochromatic. Encoded RGB intensity
    // can underestimate the luminance of a saturated primary behind a label.
    c.resize(960,580,96);
    uint64_t colourSamples=0,colourFailures=0;
    float worst=21;
    for(bool dark:{false,true})for(auto seed:{0x253ed5,0xd45417,0x05c071}){
        auto t=Theme::make(seed,dark);
        c.begin(t.bg,false);
        for(int j=0;j<16;j++)for(int i=0;i<32;i++){
            unsigned index=i+j*32;
            Color colour{float(index&7)/7,float(index>>3&7)/7,float(index>>6)/7,1};
            c.box({i*30.f,j*37.f,30,37},0,colour);
        }
        // Match full-frame surfaces, including small subheadings in a
        // dialog, the compact player, and an expanded suggestions field.
        Rect rects[]={{8,6,458,386},{481,6,469,386},{8,407,942,86},{8,510,638,56}};
        c.glass(rects[0],t.surface.alpha(.54f),{32});
        c.glass(rects[1],t.surface.alpha(.57f),{32});
        c.glass(rects[2],t.surface.alpha(.51f),{34});
        c.glass(rects[3],t.surface.alpha(.26f),{28});
        c.capture(file);check(c.end());Frame pixels(file);
        float labels[]={luminance(t.sub),luminance(mix(t.sub,t.ink,.54f)),
            luminance(mix(t.sub,t.onTint,.42f)),luminance(t.sub)};
        for(int i=0;i<4;i++){
            auto r=rects[i].inset(i==3?14.f:21.f);
            for(int y=int(r.y);y<r.b();y+=2)for(int x=int(r.x)+14;x<r.r()-14;x+=2){
                auto l=luminance(Color::rgb(pixels.pixels[size_t(y)*pixels.w+x]));
                float ratio=(std::max(l,labels[i])+.05f)/(std::min(l,labels[i])+.05f);
                worst=std::min(worst,ratio);++colourSamples;
                if(ratio<4.5f)++colourFailures;
            }
        }
    }
    DestroyWindow(window);fs::remove(file);
    printf("Saturated colours, minimum contrast %.3f:1, below 4.5:1 at %llu of %llu\n",worst,colourFailures,colourSamples);
    printf("Exterior pixels %llu changed %llu, refracted edges %llu, pointer response %llu\n",examined,outerChanges,refracted,highlights);
    printf("Dispersed edge pixels %llu\n",dispersion);
    printf("Refracted at 24-33 DIP %llu, peak rim brightness delta %u/255 across %llu samples\n",broad,peak,rimSamples);
    printf("One-pixel stripe samples %llu, filtered %llu\n",clearSamples,filtered);
    printf("Fold reference %llu mismatches of %llu, contrast below 4.5:1 at %llu of %llu\n",foldMismatch,foldSamples,contrastFailures,readSamples);
    if(foldSamples<20000||foldMismatch>foldSamples/100||readSamples<50000||contrastFailures||colourFailures)return 1;
    return outerChanges||clearSamples<10000||filtered||refracted<64||highlights<250||dispersion<32||
           broad<500||peak>34||rimSamples<100?1:0;
}catch(const std::exception& e){puts(e.what());return 2;}
