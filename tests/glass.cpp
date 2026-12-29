// Exercise the real D3D11 shader against a high-contrast, nonuniform scene.
// Capture only in tests; no pixel readback or reference images are used at runtime.
#include "canvas.h"
#include "ui/popover.h"
#include "frame.h"
#include <cstdio>
using namespace pm;
using test::Frame;
int main()try{
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto file=fs::temp_directory_path()/std::format(L"yada-glass-test-{}.png",GetCurrentProcessId());
    auto window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,960,580,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!window)return 2;
    Canvas c;c.init(window);
    uint64_t examined=0,outerChanges=0,refracted=0,highlights=0,dispersion=0,clearSamples=0,filtered=0;
    uint64_t broad=0,rimSamples=0,foldSamples=0,foldMismatch=0,readSamples=0,contrastFailures=0;
    // Inverse sRGB transfer for contrast between the label and the glass.
    auto linear=[](float c){return c<=.04045f?c/12.92f:std::pow((c+.055f)/1.055f,2.4f);};
    auto luminance=[&](Color c){return .2126f*linear(c.r)+.7152f*linear(c.g)+.0722f*linear(c.b);};
    unsigned peak=0;
    // Use identical pixels to check the opposing exposure curves. The
    // colour outside the panel, the highlight and the setting survive a
    // nested menu. Zero restores the exact unmodified frame.
    c.resize(960,580,96);
    // Interrupt a dissolve at a nontrivial opacity. Flattening the previous
    // two pages must leave the exact same pixels before the next fade starts.
    {
        Rect pane{120,24,800,480};
        c.begin(Color::rgb(0),false);
        c.beginPage(pane,Color::rgb(0xd12a50));
        c.box({159,63,91,64},12,Color::rgb(0xffffff));
        c.endPage();
        c.turnPage();
        c.beginPage(pane,Color::rgb(0x2483de));
        c.box({305,94,30,110},6,Color::rgb(0));
        c.endPage();
        c.drawPage(pane);
        c.drawPage(pane,true,.63f);
        c.capture(file);check(c.end());
        Frame before(file);
        c.turnPage();
        c.begin(Color::rgb(0),false);
        c.blendPrevious(.63f);
        c.beginPage(pane,Color::rgb(0x31ff58));
        c.endPage();
        c.drawPage(pane);
        c.drawPage(pane,true);
        c.capture(file);check(c.end());
        Frame after(file);
        auto sample=before.pixels[300*before.w+500];
        if((sample&255)<60||((sample>>16)&255)<100||before.pixels!=after.pixels)
            throw std::runtime_error("Interrupted page dissolve changed the visible frame");
    }
    // Exercise the final composited pixels, including a bright stroke
    // inside the pill. The adjacent toolbar must remain pixel identical.
    for(bool solid:{false,true}){
        c.solidMaterials=solid;
        auto squeeze=[&](float x,float pressure,float core){
            c.begin(Color::rgb(0),false);
            Rect pill{140,50,560,48};
            c.box(pill,24,Color::rgb(0xffffff));
            c.box({200,70,440,8},0,Color::rgb(0xff0000));
            c.box({704,47,36,53},9,Color::rgb(0x26fa53));
            c.squeezeIsland(pill,24,x,pill.cy(),pressure,core);
            c.capture(file);check(c.end());return Frame(file);
        };
        auto idle=squeeze(420,0,0),tap=squeeze(420,1,0),deep=squeeze(420,1,1),left=squeeze(230,1,1);
        auto height=[](const Frame& image,int x,unsigned channel=16){
            int count=0;
            for(int y=36;y<112;++y)count+=((image.pixels[y*image.w+x]>>channel)&255)>127;
            return count;
        };
        if(height(idle,420)!=48||height(tap,420)>=48||height(deep,420)>=height(tap,420)||
           height(deep,420)<20||height(deep,420)>28||height(deep,296)<54||height(deep,544)<54||
           height(left,230)>28||height(left,420)<46)
            throw std::runtime_error("Island pressure did not follow the contact");
        if(height(deep,420)-height(deep,420,8)>=8)
            throw std::runtime_error("Island content did not compress with the shell");
        for(int y=30;y<120;++y)for(int x=702;x<746;++x){
            auto idx=y*idle.w+x;
            if(idle.pixels[idx]!=deep.pixels[idx]||idle.pixels[idx]!=left.pixels[idx])
                throw std::runtime_error("Island distorted neighboring toolbar");
        }
    }
    c.solidMaterials=false;
    {
        // Full-window blur must cover the toolbar and both sides of
        // the app, and closing must restore the original pixels.
        auto backdrop=[&](float amount){
            c.begin(Color::rgb(0),false);
            for(int x=0;x<960;x+=8)c.box({float(x),0,4,580},0,Color::rgb(0xffffff));
            Lens lens{};
            lens.material=Lens::Material::FolderBackdrop;
            lens.opacity=amount;
            if(amount>0)c.glass({0,0,960,580},Color::rgb(0).alpha(.5f),lens);
            c.capture(file);check(c.end());return Frame(file);
        };
        auto clear=backdrop(0),soft=backdrop(1),restored=backdrop(0);
        if(clear.pixels!=restored.pixels)throw std::runtime_error("Folder backdrop remained after close");
        for(int y:{12,267,555})for(int x:{32,456,904}){
            auto l=int(soft.pixels[y*soft.w+x]&255);
            auto r=int(soft.pixels[y*soft.w+x+4]&255);
            if(l<30||l>100||std::abs(l-r)>12)throw std::runtime_error("Folder backdrop left sharp stripes");
        }
    }
    // The first nonzero shoulder must not move the entire right rim.
    auto cover=[&](float energy){
        c.begin(Color::rgb(0x192234),false);
        for(int x=120;x<476;x+=4)c.box({float(x),90,2,338},0,Color::rgb(0xffe448));
        Lens l{28,energy,0,0,-500,-500,{475,155,28,209},26,Lens::Material::Cover};
        if(!energy)l.softness=0;
        c.glass({120,90,356,338},Color::rgb(0x577994),l);
        c.capture(file);check(c.end());return Frame(file);
    };
    {
        auto idle=cover(0),first=cover(.0001f),shown=cover(1),again=cover(0);
        unsigned pulse=0,extent=0;
        for(unsigned y=90;y<428;++y)for(unsigned x=450;x<510;++x){
            auto i=y*idle.w+x;
            pulse+=idle.pixels[i]!=first.pixels[i];extent+=idle.pixels[i]!=shown.pixels[i];
            if(idle.pixels[i]!=again.pixels[i])throw std::runtime_error("Unstable volume rim");
        }
        if(pulse>32||extent<2000)throw std::runtime_error(std::format("Volume shoulder pulse {}, extent {}",pulse,extent));
    }
    auto itemFrame=[&](int dim,bool solid=false){
        c.glassDim=dim;c.solidMaterials=solid;
        auto palette=Theme::make(0x497aba,true);
        auto item=Color::rgb(0x5684b8);
        c.begin(Color::rgb(0xd0d0d0),false);
        c.panelGlass({110,36,600,460},36,palette,-500,-500);
        {
            Canvas::GlassItems light(c);
            c.box({202,181,60,60},12,item);
            {
                Canvas::GlassItems nested(c);
                c.box({282,181,60,60},12,item);
            }
            c.box({362,181,60,60},12,item);
            c.box({442,181,60,60},12,Color::rgb(0xffffff));
            c.box({193,278,220,74},6,Color::rgb(0));
            c.text(L"Glass",{200,280,200,66},48,Color::rgb(0xffffff).alpha(.60f),770);
        }
        c.box({764,181,60,60},12,item);
        c.capture(file);check(c.end());return Frame(file);
    };
    {
        unsigned lastInk=0,lastBack=256,lastType=0;
        for(int dim:{0,25,50,75,100}){
            auto frame=itemFrame(dim);
            auto rgb=[&](int x,int y){return frame.pixels[size_t(y)*frame.w+x]&0xffffffu;};
            auto ink=rgb(224,205),back=rgb(534,288)&255;
            if(rgb(794,205)!=0x5684b8u||(!dim&&ink!=0x5684b8u)||ink!=rgb(304,205)||
               ink!=rgb(384,205)||rgb(464,205)!=0xffffffu||c.glassDim!=dim)
                throw std::runtime_error("Glass item light escaped, stacked or clipped a highlight");
            unsigned type=0;
            for(int y=281;y<345;y++)for(int x=202;x<390;x++)type=std::max(type,rgb(x,y)&255u);
            if(back>=lastBack||ink<=lastInk||type<=lastType)
                throw std::runtime_error("Dimming did not separate the glass items from the backdrop");
            lastBack=back;lastInk=ink;lastType=type;
        }
        auto solid=itemFrame(100,true);
        if((solid.pixels[205*solid.w+224]&0xffffffu)!=0x5684b8u)
            throw std::runtime_error("Solid accessibility mode changed colour");
        c.solidMaterials=false;c.glassDim=0;
    }
    for(float scale:{1.f,1.25f,1.5f}){
        c.resize(960,580,96*scale);
        // The portrait must fade into the exact page colour, including
        // after scroll translation. A preview fades out onto the live
        // scene instead. Check both axes at physical pixel centres.
        {
            Rect pane{24,24,280,336};
            auto dark=Color::rgb(0x160e20),light=Color::rgb(0xffffff);
            c.begin(dark,false);
            c.beginPage(pane,dark);
            c.translate(0,-36);
            c.fadeMask({pane.x,pane.y+96,pane.w,200});
            c.box({pane.x,pane.y,pane.w,296},0,light);
            c.unmask();
            c.endPage();
            c.drawPage(pane);
            c.fadeMask({360,48,200,96},true);
            c.box({320,48,260,96},0,light);
            c.unmask();
            c.capture(file);check(c.end());Frame fade(file);
            for(bool vertical:{true,false}){
                int last=255;
                for(unsigned px=0;px<unsigned(245*scale);++px){
                    int x=vertical?int(88*scale):int(336*scale)+px;
                    int y=vertical?int(60*scale)+px:int(96*scale);
                    auto pixel=fade.pixels[size_t(y)*fade.w+x]&0xffffff;
                    int value=int((pixel>>8)&255);
                    float t=std::clamp(((px+.5f)/scale-24)/200.f,0.f,1.f);
                    float expected=std::lerp(255.f,14.f,t*t*(3-2*t));
                    if(value>last+1||last-value>4||std::abs(value-expected)>5)
                        throw std::runtime_error("Artist fade jumped, shifted during scroll or lost its easing");
                    if(t>=1&&pixel!=0x160e20)
                        throw std::runtime_error("Artist artwork left a seam above the song list");
                    last=value;
                }
            }
        }
        // The player's shared edge moves from the left to the top when
        // docked. The glass and the solid fallback must agree at all four corners.
        for(bool solid:{true,false}){
            c.solidMaterials=solid;
            c.begin(Color::rgb(0xffffff),false);
            Lens side{34},dock{34};
            side.leftRadius=dock.topRadius=8;
            auto ink=Color::rgb(0x182025);
            c.glass({40,40,240,160},ink,side);
            c.glass({320,40,240,160},ink,dock);
            c.capture(file);check(c.end());Frame panes(file);
            auto filled=[&](float x,float y){
                return (panes.pixels[unsigned(y*scale)*panes.w+unsigned(x*scale)]&0xffffff)!=0xffffff;
            };
            for(float y:{45.f,195.f})
                if(!filled(45,y)||filled(275,y))throw std::runtime_error("Incorrect glass side corners");
            for(float x:{325.f,555.f})
                if(!filled(x,45)||filled(x,195))throw std::runtime_error("Incorrect glass dock corners");
        }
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
                if(amount==1 && scale==1){
                    // Compare adjacent black and white lines away from the refracted rim.
                    auto contrast=[](const Frame& frame){
                        auto green=[&](int y){return int((frame.pixels[y*frame.w+365]>>8)&255);};
                        return std::abs(green(176)-green(177));
                    };
                    c.glassDim=50;
                    auto half=draw(3);
                    c.glassDim=100;
                    auto full=draw(3);
                    c.glassDim=0;
                    if(contrast(clear)!=255||std::abs(contrast(half)-179)>1||std::abs(contrast(full)-102)>1||
                       (half.pixels[177*half.w+365]&0xffffff)||(full.pixels[177*full.w+365]&0xffffff)||
                       full.pixels[0]!=clear.pixels[0])
                        throw std::runtime_error("Glass dimming bled across adjacent one-pixel lines");
                }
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
                    // Even a small uniform veil changes these single-pixel lines.
                    if(d< -107*size && cx>325 && cx<484 && y>72 && y<215){
                        ++clearSamples;
                        if(clear.pixels[n]!=source)++filtered;
                    }
                    if(dark&&d< -22&&amount>.3f&&((x+y)%5)==0){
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
    // The final spring frame when leaving Listen together used to
    // quantize a small, positive icon size to zero in CreateTextFormat.
    c.begin(Color::rgb(0x121212),false);
    for(float progress:{.01f,.003f,.002f,.0001f,0.f})
        c.rotatingIcon(0xe310,{20,20,44,44},43*progress,Color::rgb(0xffffff),180*progress,true);
    check(c.end());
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
                auto pixel=Color::rgb(pixels.pixels[size_t(y)*pixels.w+x]);
                // Light glass must reproduce the source in the flat centre.
                // Dark glass still provides a contrast floor for pale labels.
                if(!dark){
                    if(!rects[i].inset(rects[i].h*.32f).has(x,y))continue;
                    unsigned k=x/30+32*(y/37);
                    if(std::abs(pixel.r-(k&7)/7.f)>.003f||
                       std::abs(pixel.g-((k>>3)&7)/7.f)>.003f||
                       std::abs(pixel.b-(k>>6)/7.f)>.003f)
                        throw std::runtime_error("Light glass changed backdrop colour");
                    continue;
                }
                auto l=luminance(pixel);
                float ratio=(std::max(l,labels[i])+.05f)/(std::min(l,labels[i])+.05f);
                worst=std::min(worst,ratio);++colourSamples;
                if(ratio<4.5f)++colourFailures;
            }
        }
    }
    uint64_t outside=0,leaked=0,plateChanges=0,trayChanges=0,tracking=0,flat=0,recoloured=0,bandSamples=0;
    unsigned seam=0;
    uint64_t panelChecked=0,panelChanged=0,panelLines=0,softened=0;
    for(float dpi:{96.f,120.f,144.f})for(bool dark:{true,false}){
        c.resize(960,580,dpi);
        auto t=Theme::make(0x486fc5,dark);
        Rect plate{37,36,534,167},tray{51,204,506,147};
        Rect whole{plate.x,plate.y,plate.w,tray.b()+14-plate.y};
        auto lift=[&](int pass){
            c.begin(t.bg,false);
            for(int i=0;i<50;++i)
                c.box({i*16.f,0,16,575},0,Color::rgb(i%2?0xf4763b:0x0829f4));
            // Vertical stripes alone hide vertical refraction. Cross the
            // upper and lower folds with alternating physical scanlines,
            // leaving the central seam test on a vertically constant scene.
            float px=96.f/dpi;
            for(int i=0;i<580;i++){
                float y=i*px;
                if(y<whole.y+86||y>whole.b()-86)
                    c.box({0,y,960*px,px},0,Color::rgb(i%2?0x162b6e:0xffcd61));
            }
            // A uniform patch checks for a colour shift at different exposures.
            c.box({432,128,96,144},0,Color::rgb(dark?0x375284:0xffce92));
            // Compare the shared panel path with an untinted lens.
            if(pass==7){
                popover::Placement placement{whole,popover::Side::Right,5,100,whole.x,100};
                popover::surface(c,t,placement,whole,34,1,-500,-500,true);
            }else if(pass==8)c.previewGlass(whole.move(9.5f,7.25f),34,t,-500,-500);
            else if(pass==6)c.previewGlass(whole,34,t,-500,-500);
            else if(pass==3)c.glass(whole,{},{34,.08f,0,0,-500,-500});
            else if(pass==5)c.panelGlass(whole,34,t,64,38,.65f,{380,5,52,26},36);
            else if(pass)c.panelGlass(whole,34,t,pass==1?-500.f:64.f,pass==1?-500.f:38.f,pass==4?0.f:1.f);
            c.capture(file);check(c.end());return Frame(file);
        };
        auto original=lift(0),image=lift(1),pointer=lift(2);
        auto control=lift(3),released=lift(4),joined=lift(5);
        auto previewAt=[&](int strength){
            c.glassDim=strength;
            auto frame=lift(6);
            if(lift(7).pixels!=frame.pixels)
                throw std::runtime_error("Preview and submenu glass do not match at the same dimming level");
            if(c.glassDim!=strength)
                throw std::runtime_error("Preview glass changed the global dimming setting");
            return frame;
        };
        auto preview=previewAt(0),half=previewAt(50),full=previewAt(100);
        if(preview.pixels==original.pixels)
            throw std::runtime_error("Clear preview lost its refracted edge");
        // Every interior pixel must match the original at reduced brightness,
        // including abrupt stripe boundaries and individual physical lines.
        auto dimmed=[](uint32_t source,uint32_t actual,int strength){
            for(int shift:{0,8,16}){
                auto expected=int((source>>shift)&255)*(1.-.006*strength);
                if(std::abs(int((actual>>shift)&255)-expected)>1.)return false;
            }
            return true;
        };
        // A page turn moves the rim. Its background stays in window space.
        auto moved=lift(8);
        c.solidMaterials=true;
        auto fallback=lift(6);
        c.solidMaterials=false;
        c.glassDim=0;
        if(lift(6).pixels!=preview.pixels)
            throw std::runtime_error("Returning to zero dimming did not restore clear glass");
        if(released.pixels!=original.pixels)throw std::runtime_error("The fully released frame did not restore the page");
        for(UINT y=0;y<image.h;y++)for(UINT x=0;x<image.w;x++){
            float a=(x+.5f)*96/dpi,b=(y+.5f)*96/dpi;
            auto n=size_t(y)*image.w+x;
            if(whole.has(a,b)){
                ++panelChecked;
                if(control.pixels[n]!=image.pixels[n])++panelChanged;
            }
            bool changed=image.pixels[n]!=original.pixels[n];
            if(whole.inset(21).has(a,b)&&preview.pixels[n]!=original.pixels[n])
                throw std::runtime_error("Zero dimming changed the preview interior");
            if(whole.inset(48).has(a,b)&&moved.pixels[n]!=full.pixels[n])
                throw std::runtime_error("Preview background moved with the glass during a page turn");
            if(whole.inset(21).has(a,b)&&
               (!dimmed(original.pixels[n],half.pixels[n],50)||!dimmed(original.pixels[n],full.pixels[n],100)))
                throw std::runtime_error("Preview dimming changed sharpness or colour balance");
            if(whole.inset(12).has(a,b)&&fallback.pixels[n]!=original.pixels[n])
                throw std::runtime_error("Preview fallback painted an opaque background");
            if(!whole.inset(-2).has(a,b)){
                if(preview.pixels[n]!=original.pixels[n]||half.pixels[n]!=original.pixels[n]||
                   full.pixels[n]!=original.pixels[n])
                    throw std::runtime_error("Preview glass changed the surrounding page");
                ++outside;leaked+=changed;
            }
            if(plate.inset(8).has(a,b))plateChanges+=changed;
            if(tray.inset(8).has(a,b))trayChanges+=changed;
            // No colour mapping in the flat interior, including a joined
            // panel mid-transition with its pointer near the rim.
            if(whole.inset(107*std::min(whole.w/283,whole.h/389)).has(a,b)){
                ++flat;
                if(image.pixels[n]!=original.pixels[n]||pointer.pixels[n]!=original.pixels[n]||
                   joined.pixels[n]!=original.pixels[n])++recoloured;
            }
            // The scene is constant vertically. Across the former join the
            // shader must not introduce a horizontal ridge or a double rim.
            if(a>plate.x+110&&a<plate.r()-110&&std::abs(b-plate.b())<18){
                auto sample=image.pixels[n],ref=image.pixels[n-unsigned(26*dpi/96)*image.w];
                for(int shift:{0,8,16}){
                    auto diff=std::abs(int((sample>>shift)&255)-int((ref>>shift)&255));
                    seam=std::max(seam,unsigned(diff));
                    ++bandSamples;
                }
            }
            tracking+=image.pixels[n]!=pointer.pixels[n];
        }
        // A one-pixel pattern must survive the shared panel path at fractional DPI.
        c.begin(t.bg,false);
        float px=96.f/dpi;
        for(int j=0;j<580;++j)
            c.box({0,j*px,960*px,px},0,Color::rgb(j%2?0:0xffffff));
        // Both greys used to collapse to the same brightness on light glass.
        if(!dark){
            c.box({whole.cx()-155,whole.cy()-20,30,20},0,Color::rgb(0x555555));
            c.box({whole.cx()-155,whole.cy(),30,20},0,Color::rgb(0xaaaaaa));
        }
        c.panelGlass(whole,34,t,whole.cx(),whole.cy());
        c.capture(file);check(c.end());Frame lines(file);
        if(!dark){
            auto greenAt=[&](float dy){
                auto n=size_t((whole.cy()+dy)/px)*lines.w+size_t((whole.cx()-140)/px);
                return int((lines.pixels[n]>>8)&255);
            };
            if(greenAt(10)!=170||greenAt(-10)!=85)throw std::runtime_error("Light glass lost midtone detail");
        }
        for(UINT y=0;y+1<lines.h;y+=2)for(UINT x=0;x<lines.w;x++){
            if(std::abs((x+.5f)*px-whole.cx())>120||std::abs((y+1)*px-whole.cy())>45)continue;
            auto n=size_t(y)*lines.w+x;
            auto green=[](uint32_t c){return int((c>>8)&255);};
            ++panelLines;
            if(green(lines.pixels[n])-green(lines.pixels[n+lines.w])!=255)++softened;
        }
    }
    // A smaller menu reuses the previous texture. Check fractional exposure
    // at its right/bottom edges and sharp controls drawn afterwards.
    c.resize(957,577,120);
    for(int strength:{1,37,85,100}){
        c.glassDim=strength;
        auto t=Theme::make(0x486fc5,true);
        auto colour=Color::rgb(0x497aba);
        c.begin(colour,true);
        c.previewGlass({423,199,344,267},0,t,-500,-500);
        c.box({521.6f,256,.8f,128},0,Color::rgb(0xffffff));
        c.replay(false);
        c.capture(file);check(c.end());Frame frame(file);
        for(UINT y=320;y<frame.h;++y)for(UINT x=620;x<frame.w;++x){
            auto pixel=frame.pixels[size_t(y)*frame.w+x];
            bool foreground=x==652&&y<480;
            for(int shift:{0,8,16}){
                double expected=foreground?255.:((0x497abau>>shift)&255)*(1.-.006*strength);
                if(std::abs(int((pixel>>shift)&255)-expected)>1.)
                    throw std::runtime_error("Preview sampled stale pixels or dimmed its foreground");
            }
        }
    }
    c.glassDim=0;
    // Verify rotated panelGlass follows the card angle without leaking outside
    // its rotated rounded silhouette.
    uint64_t rotInside=0,rotOutside=0,rotLeaked=0;
    {
        c.resize(960,580,96);
        auto t=Theme::make(0x486fc5,true);
        Rect card{280,140,400,260};
        constexpr float angle=-18.f,rad=angle*.017453292519943295f;
        const float cs=std::cos(rad),sn=std::sin(rad);
        auto paint=[&](bool drawGlass){
            c.begin(t.bg,false);
            for(int i=0;i<60;++i)c.box({i*16.f,0,16,580},0,Color::rgb(i%2?0xf4763b:0x0829f4));
            if(drawGlass)c.panelGlass(card,32,t,card.cx()-120,card.y+30,1,{},0,angle);
            c.capture(file);check(c.end());return Frame(file);
        };
        auto baseRot=paint(false),tilted=paint(true);
        for(UINT y=0;y<tilted.h;y++)for(UINT x=0;x<tilted.w;x++){
            float px=(x+.5f)-card.cx(),py=(y+.5f)-card.cy();
            float lx=px*cs+py*sn,ly=-px*sn+py*cs;
            float qx=std::abs(lx)+32-card.w*.5f,qy=std::abs(ly)+32-card.h*.5f;
            float d=std::hypot(std::max(qx,0.f),std::max(qy,0.f))+std::min(std::max(qx,qy),0.f)-32;
            auto n=size_t(y)*tilted.w+x;
            bool changed=tilted.pixels[n]!=baseRot.pixels[n];
            if(d>2.f){++rotOutside;if(changed)++rotLeaked;}
            else if(d<-2.f&&d>-18.f&&changed)++rotInside;
        }
    }
    printf("Rotated glass (-18 deg): %llu exterior pixels, %llu leaks, %llu refracted rim pixels.\n",
        rotOutside,rotLeaked,rotInside);
    printf("Lifted glass: %llu exterior pixels, %llu leaks, %llu plate and %llu tray pixels changed, %llu pointer responses.\n",
        outside,leaked,plateChanges,trayChanges,tracking);
    printf("Flat interior: %llu pixels, %llu colour changes.\n",flat,recoloured);
    printf("Action boundary: %llu colour samples, maximum discontinuity %u of 255.\n",bandSamples,seam);
    printf("Control center vs UI panel: %llu pixel comparisons, %llu differences. Full frame restored on release.\n",panelChecked,panelChanged);
    printf("Clear glass, one-pixel line pairs: %llu, softened or inverted: %llu.\n",panelLines,softened);
    DestroyWindow(window);fs::remove(file);
    if(rotOutside<200000||rotLeaked||rotInside<5000)return 1;
    if(panelChecked<1500000||panelChanged||panelLines<90000||softened)return 1;
    if(flat<450000||recoloured||leaked||outside<500000||plateChanges<250000||trayChanges<150000||tracking<1000||bandSamples<100000||seam>1)return 1;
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
