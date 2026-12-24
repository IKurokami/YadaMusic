// SPDX-License-Identifier: GPL-3.0-only
// Render with the same DirectWrite and Direct2D pipeline as the Windows player.
// Readback is confined to tests. No network, playback or user profile required.
#include "kinetic/draw.h"
#include "lyric_regions.h"
#include "frame.h"
#include <cstdio>
#include <map>
#include <unordered_set>

using namespace pm;
using namespace pm::kinetic;
namespace {
void require(bool ok,const char* why){
    if(!ok)throw std::runtime_error(why);
}
constexpr int width=320,height=180,cols=5,rows=5;
constexpr unsigned background=0x171425;
constexpr View words=L"東京の窓に光が咲く";
constexpr View latin=L"Ngày trong veo";
Frame scene(){
    Frame f;
    f.text=words;f.japanese=true;
    f.artist=L"YadaMusic";f.title=L"Rhythm";f.language=L"ja";
    f.time=1.42;f.duration=3.2;f.index=1;
    f.accent=Color::rgb(0xffcb82);
    f.previous=L"さよなら";f.previousDuration=3.8;
    f.arrangement.seed=6741258;
    f.arrangement.energy=.74f;
    f.previousArrangement.seed=32019;
    return f;
}
struct Stats {
    uint64_t hash=14695981039346656037ull;
    unsigned visible=0,bright=0,warm=0;
    void sample(const test::Frame& image,Rect rect){
        for(int y=int(rect.y);y<rect.b();++y)for(int x=int(rect.x);x<rect.r();++x){
            auto pixel=image.pixels[y*image.w+x]&0xffffff;
            hash=(hash^pixel)*1099511628211ull;
            auto r=int(pixel>>16),g=int(pixel>>8)&255,b=int(pixel)&255;
            if(std::abs(r-23)+std::abs(g-20)+std::abs(b-37)>24)++visible;
            if(r+g+b>390)++bright;
            if(r-b>40&&r>160)++warm;
        }
    }
};
struct Fixture {
    Canvas canvas;
    Renderer renderer;
    fs::path path=fs::temp_directory_path()/std::format(L"yada-kinetic-{}.png",GetCurrentProcessId());
    Fixture(){
        auto window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,width*cols,height*rows,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
        require(window!=nullptr,"test window");
        canvas.init(window);
        canvas.resize(width*cols,height*rows,96);
    }
    ~Fixture(){std::error_code ec;fs::remove(path,ec);}
    Stats sample(Frame frame,Rect area={0,0,width,height},bool lyricsOnly=false){
        canvas.begin(Color::rgb(background));
        auto report=lyricsOnly?renderer.drawLyrics(canvas,area,frame):renderer.draw(canvas,area,frame);
        canvas.capture(path);
        check(canvas.end());
        require(report.drawn,"renderer rejected a valid frame");
        require(report.glyphs>0&&report.commands>0,"no glyphs");
        Stats stats;
        stats.sample(test::Frame(path),area);
        require(stats.visible>60,"empty frame");
        return stats;
    }
};
void readings(Fixture& f){
    using namespace pm::kinetic::expr;
    Pool arena;arena.clear();Scope scope(arena);
    Resources assets(f.canvas.context());
    Painter paint(f.canvas,assets,record());
    auto line=scene();paint.setLine(line);
    for(auto s:{View(L"今日の青空"),View(L"東京の夜を歩こう"),View(L"昨日も明日も")}) {
        auto layout=f.canvas.typeset(s,75000,300,100,725,Left,FuriganaFace);
        for(unsigned i=0;i<s.size();++i){
            float x,y;DWRITE_HIT_TEST_METRICS hit{};
            layout->HitTestTextPosition(i,false,&x,&y,&hit);
            auto glyph=paint.outline(s,L"gothic_bold"_v,i);
            D2D1_RECT_F rect{};
            if(glyph.geometry)glyph.geometry->GetBounds(nullptr,&rect);
            require(glyph.geometry&&rect.right>rect.left,"Japanese outline missing");
            if(hit.length>1){
                require(glyph.cluster&&glyph.length==hit.length,"lost compound reading");
                require(rect.left>=-50.1f&&rect.right<=50.1f,"duplicated Japanese cluster");
            }
        }
    }
}
void strokePieces(Fixture& f){
    using namespace pm::kinetic::expr;
    Pool arena;arena.clear();Scope scope(arena);
    Resources assets(f.canvas.context());
    auto root=record();registerPacks(root);
    Painter paint(f.canvas,assets,root);
    auto line=scene();
    line.font=2;line.japanese=false;paint.setLine(line);
    auto get=[&](View text){return paint.outline(text,L"gothic_bold"_v).geometry;};
    auto area=[](const Geometry& g){
        float sum=0;check(g->ComputeArea(nullptr,.04f,&sum));return sum;
    };
    for(auto text:{L"O",L"i",L"ế",L"日",L"語"}){
        auto letter=get(text);
        auto parts=assets.pieces(letter,root,0);
        auto n=parts.size();
        require(n>0,"empty outline");
        if(View(text)==L"O"||View(text)==L"日")require(n==1,"holes must stay inside a stroke");
        if(View(text)==L"i"||View(text)==L"ế")require(n>=2,"lost dot or tone mark");
        if(View(text)==L"語")require(n>1,"independent kanji strokes merged");
        auto total=area(letter);
        for(unsigned pass=0;pass<2;++pass){
            auto pieces=assets.pieces(letter,root,pass?6741258:0);
            float sum=0;
            for(auto& p:pieces)sum+=area(p.shape);
            require(std::abs(sum-total)<total*.003f,"fragmentation changed glyph ink or filled a counter");
            if(pass&&View(text)==L"O")require(pieces.size()==4,"JIZURA shatter must split the large ring twice");
        }
    }
    line.japanese=true;line.font=1;paint.setLine(line);
    // 今日 is one reading spanning both characters in the supplied font.
    // The upper kana and the lower base characters must both survive.
    auto word=paint.outline(L"今日の青空",L"gothic_bold"_v,0);
    require(word.cluster&&word.length==2,"Furifont lost its contextual reading");
    for(auto seed:{0u,6741258u}){
        auto parts=assets.pieces(word.cluster,root,seed);
        bool kana=false,kanji=false;
        for(auto& part:parts){
            if(part.center.y<-40)kana=true;
            if(part.center.y>0)kanji=true;
        }
        require(kana&&kanji,"ruby and base must survive fragmentation");
    }
}
void repeats(Fixture& f){
    auto a=scene();a.japanese=false;a.text=L"la la la";a.language=L"vi";a.wordTimed=true;
    a.arrangement.keys[Layout]=L"wave";
    a.progress=0;auto initial=f.sample(a);
    a.progress=2;auto one=f.sample(a);
    a.progress=5;auto two=f.sample(a);
    a.progress=8;auto all=f.sample(a);
    require(initial.warm<one.warm&&one.warm<two.warm&&two.warm<all.warm,
        "a repeated syllable was highlighted before its own time");
    a.progress=2;
    require(f.sample(a).hash==one.hash,"repeated syllables changed after seek");
}
// Check the pixel math independently of the animation parameter fixtures.
// The upper row uses vector shapes and the lower row uses a raster source.
void compositing(Fixture& f){
    using namespace pm::kinetic::expr;
    Pool arena;arena.clear();Scope scope(arena);
    Resources assets(f.canvas.context());
    Painter paint(f.canvas,assets,record());
    auto line=scene();paint.setLine(line);
    constexpr View modes[]{L"source-over",L"screen",L"multiply",L"difference",L"lighten",L"darken",L"destination-out"};
    constexpr unsigned result[]{0x804020,0x907090,0x101010,0x600060,0x804080,0x204020,background};
    auto& src=paint.newSurface(20,20);
    src.ctx.at(L"fillStyle"_k)=L"#804020"_v;
    src.ctx.invoke(L"fillRect"_k,{0,0,20,20});
    check(src.end());
    auto& dst=paint.newSurface(200,40);
    dst.ctx.at(L"fillStyle"_k)=L"#204080"_v;
    dst.ctx.invoke(L"fillRect"_k,{0,0,200,40});
    dst.ctx.at(L"fillStyle"_k)=L"#804020"_v;
    for(int i=0;i<int(std::size(modes));++i){
        dst.ctx.at(L"globalCompositeOperation"_k)=V(modes[i]);
        dst.ctx.invoke(L"fillRect"_k,{20*i,0,20,20});
        dst.ctx.invoke(L"drawImage"_k,{src.bitmap,i*20,20});
    }
    dst.ctx.at(L"globalCompositeOperation"_k)=L"source-over"_v;
    dst.ctx.at(L"filter"_k)=L"saturate(0)"_v;
    dst.ctx.invoke(L"drawImage"_k,{src.bitmap,140,20});
    dst.ctx.at(L"filter"_k)=L"contrast(60)"_v;
    dst.ctx.invoke(L"drawImage"_k,{src.bitmap,160,20});
    dst.ctx.at(L"filter"_k)=L"none"_v;
    dst.ctx.at(L"font"_k)=record({{L"size"_k,100},{L"face"_k,L"gothic_bold"_v}});
    dst.ctx.at(L"textAlign"_k)=L"center"_v;dst.ctx.at(L"textBaseline"_k)=L"middle"_v;
    auto m=dst.ctx.invoke(L"measureText"_k,{L"O"_v});
    for(auto key:{L"actualBoundingBoxLeft"_k,L"actualBoundingBoxRight"_k,L"actualBoundingBoxAscent"_k,L"actualBoundingBoxDescent"_k})
        require(value(m,key)>10,"missing ink bounds");
    check(dst.end());
    f.canvas.begin(Color::rgb(background));
    f.canvas.context()->DrawImage(dst.layer->bitmap.Get());
    f.canvas.capture(f.path);check(f.canvas.end());
    test::Frame image(f.path);
    auto pixel=[&](unsigned x,unsigned y){return image.pixels[y*image.w+x]&0xffffff;};
    for(unsigned i=0;i<std::size(modes);++i)for(auto y:{10,30}){
        auto actual=pixel(10+20*i,y);
        for(int shift:{0,8,16})if(std::abs(int((actual>>shift)&255)-int((result[i]>>shift)&255))>2){
            fprintf(stderr,"Blend %s, y=%d, got #%06x, expected #%06x\n",utf8(modes[i]).c_str(),y,actual,result[i]);
            throw std::runtime_error("incorrect effect blending");
        }
    }
    auto gray=pixel(150,30);
    require((gray&255)==(gray>>8&255)&&(gray&255)==(gray>>16),"desaturation filter did not run");
    require(!(pixel(170,30)&65535),"contrast filter did not run");
}
void lettering(Fixture& f){
    Request query{words,3.2,1970,true,true,true,true,Experimental};
    query.pins.fill(1);
    auto plan=arrangeLyrics(query);
    int slot=Layout,count=0;
    for(auto group:textGroups){
        require(slot==group&&plan.keys[group]==catalog[group][0].key,"missing lyric group");
        slot=adjacentTextGroup(slot,+1);
        count+=int(lyricParts(group).size());
    }
    require(slot==Layout&&adjacentTextGroup(slot,-1)==Treatment&&count==1035,"unexpected player catalog");
    for(int i=0;i<kinetic::groups;++i)if(!textGroup(i))require(plan.keys[i].empty(),"scene FX selected for lyrics");
    for(auto t:{.138,.447,1.2,2.85}){
        auto a=scene();a.time=t;
        a.arrangement.keys[Treatment]=L"softShadow";
        Rect area{0,0,576,324};
        auto only=f.sample(a,area,true);
        a.arrangement.keys[Decor]=L"twinkle";
        a.arrangement.keys[Background]=L"seigaiha";
        a.arrangement.keys[Camera]=L"push";
        a.arrangement.keys[Effect]=L"invert";
        a.arrangement.keys[Transition]=L"wipe";
        auto legacy=f.sample(a,area,true);
        require(only.hash==legacy.hash,"old pins changed the video or lettering");
        test::Frame frame(f.path);
        for(int y=0;y<324;++y)for(int x=0;x<576;++x)
            if(x<10||x>=566||y<20||y>=304)
                require((frame.pixels[y*frame.w+x]&0xffffff)==background,"non-text pixels reached the player");
    }
    auto a=scene();
    auto start=f.sample(a,{0,0,320,180},true);
    a.time+=1.;
    require(start.hash==f.sample(a,{0,0,320,180},true).hash,"implicit camera moved the lyrics");
    a.arrangement.keys[Hold]=L"sway";
    require(start.hash!=f.sample(a,{0,0,320,180},true).hash,"letter movement was disabled");
    printf("Player verified %d text effects in %zu groups, scene and camera pins ignored.\n",count,textGroups.size());
}
// The bitmap and the shadow are composited by separate Direct2D methods.
// Measure the added halo against the same glyph run with no treatment,
// including the nonzero scene origin used over a real cover.
void haloAlignment(Fixture& f){
    constexpr unsigned gray=0x808080;
    Rect area{44,31,704,396};
    auto a=scene();a.text=L"今日の青空";a.font=1;
    for(View treatment:{L"softShadow",L"glow"}){
        double referenceX=0,referenceY=0;
        for(int dpi:{96,120,144,192}){
            f.canvas.resize(800*dpi/96,460*dpi/96,float(dpi));
            auto draw=[&](View key){
                a.arrangement.keys[Treatment]=key;
                f.canvas.begin(Color::rgb(gray));
                auto report=f.renderer.drawLyrics(f.canvas,area,a);
                require(report.drawn,"missing text in DPI test");
                f.canvas.capture(f.path);check(f.canvas.end());
                return test::Frame(f.path);
            };
            auto plain=draw(L"none"),styled=draw(treatment);
            double weight=0,cx=0,cy=0;
            for(unsigned y=0;y<plain.h;++y)for(unsigned x=0;x<plain.w;++x){
                auto k=y*plain.w+x;
                if((plain.pixels[k]&0xffffff)!=gray)continue;
                auto pixel=styled.pixels[k];
                int change=0;
                for(auto shift:{0,8,16})change+=std::abs(int((pixel>>shift)&255)-128);
                if(change<9)continue;
                cx+=change*(x+.5);cy+=change*(y+.5);weight+=change;
            }
            require(weight>5000,"missing lyric shadow or glow");
            cx=cx*96/(dpi*weight);cy=cy*96/(dpi*weight);
            if(dpi==96){referenceX=cx;referenceY=cy;}
            printf("Text %s %d DPI, halo centre %.2f, %.2f DIP\n",utf8(treatment).c_str(),dpi,cx,cy);
            require(std::hypot(cx-referenceX,cy-referenceY)<8,"lyric halo separated from its glyphs at high DPI");
        }
    }
    f.canvas.resize(width*cols,height*rows,96);
}
void timeScene(Fixture& f,Frame frame){
    std::vector<double> elapsed;
    size_t peak=0;
    unsigned operations=0;
    printf("%s",f.canvas.software?"WARP":"GPU");
    for(auto id:frame.arrangement.keys)if(!id.empty())printf(" %s",utf8(id).c_str());
    printf("\n");fflush(stdout);
    for(int i=0;i<130;++i){
        frame.time=i*.024;
        frame.progress=frame.text.size()*frame.time/frame.duration;
        f.canvas.begin(Color::rgb(background));
        auto start=now();
        auto report=f.renderer.drawLyrics(f.canvas,{0,0,1280,720},frame);
        check(f.canvas.context()->Flush());
        auto e=(now()-start)*1000;
        check(f.canvas.end());
        require(report.drawn,"performance sample failed");
        peak=std::max(peak,report.bytes);
        operations=std::max(operations,report.commands);
        if(i>=10)elapsed.push_back(e);
    }
    std::sort(elapsed.begin(),elapsed.end());
    printf("1280x720 median %.3f ms  p95 %.3f ms  peak arena %.2f MiB, %u commands\n",
        elapsed[60],elapsed[114],peak/1048576.,operations);fflush(stdout);
}
void benchmark(Fixture& f,bool trace){
    auto frame=scene();
    frame.arrangement=arrangeLyrics({frame.text,frame.duration,3976,true,true,true,true,Auto});
    frame.wordTimed=true;
    timeScene(f,frame);
    if(trace){
        for(auto group:{Background,Decor,Treatment,Layout}){
            auto& id=frame.arrangement.keys[group];
            if(id.empty()||id==L"none"||id==L"center")continue;
            id={};timeScene(f,frame);
        }
        frame.arrangement={};timeScene(f,frame);
        frame.text=latin;frame.japanese=false;
        frame.arrangement=arrangeLyrics({frame.text,frame.duration,3976,false,true,true,true,Auto});
        timeScene(f,frame);
    }
}
// Small, labelled review sheet rendered by the player itself. Time and seed
// are fixed so a person reviewing two builds can compare the same frames.
void preview(Fixture& f,const fs::path& file){
    struct Example{
        View name,lyric;
        int font;
        unsigned color,background;
        View layout,enter,hold,exit,decor,treat,bg;
    };
    constexpr Example rowsOfText[]{
        {L"Furifont",L"今日の青空",1,0xffcf88,0x3f3160,L"center",L"riseMask",L"breathe",L"drift",L"twinkle",L"softShadow",L"asanoha"},
        {L"Dela Gothic One",L"Đêm dịu êm",2,0xff8db7,0x67213d,L"center",L"pop",L"hWave",L"shrink",L"heartsStars",L"softShadow",L"none"},
        {L"Klee One",L"風に乗って",9,0x73e4d7,0x084c51,L"wave",L"waveIn",L"float",L"wipe",L"starField",L"none",L"seigaiha"},
        {L"DirectWrite",L"نلتقي في المساء",0,0xd3baff,0x363676,L"center",L"slideWhole",L"still",L"shrink",L"twinkle",L"none",L"nightMoon"}
    };
    constexpr double moments[]{.213,1.55,3.03};
    constexpr View labelsOfTime[]{L"Entrance     0.213 s",L"Hold     1.550 s",L"Exit     3.030 s"};
    auto& c=f.canvas;
    auto white=Color::rgb(0xfff9ff);
    c.begin(Color::rgb(0x101014));
    c.text(L"YadaMusic",{32,12,237,43},26,white,760);
    for(int column=0;column<3;++column)
        c.text(labelsOfTime[column],{272.f+434*column,14,422,42},17,white.alpha(.84f),610,Mid);
    for(int row=0;row<4;++row){
        auto& ex=rowsOfText[row];
        float top=65+208.f*row;
        auto accent=Color::rgb(ex.color);
        c.box({32,top+26,32,5},3,accent);
        c.text(ex.name,{32,top+40,235,38},21,white,700);
        c.text(ex.enter,{32,top+83,224,24},16,accent,610);
        c.text(ex.hold,{32,top+108,224,24},16,accent,610);
        c.text(ex.exit,{32,top+133,224,24},16,accent,610);
        for(int column=0;column<3;++column){
            Rect area{272.f+434*column,top,422,196};
            c.mask(area,24);
            c.gradient(area,0,Color::rgb(ex.background),Color::rgb(0x15141f),true);
            auto line=scene();
            line.font=ex.font;line.text=ex.lyric;line.japanese=row==0||row==2;
            line.language=line.japanese?L"ja":row==1?L"vi":L"ar";
            line.accent=accent;line.time=moments[column];line.progress=line.time*line.text.size()/line.duration;
            line.arrangement.keys={ex.layout,ex.enter,ex.hold,ex.exit,ex.decor,ex.treat,ex.bg,L"push"};
            auto result=f.renderer.drawLyrics(c,area,line);
            c.unmask();
            require(result.drawn,"review frame failed");
        }
    }
    c.capture(file);check(c.end());
    printf("Wrote native motion review sheet\n");
}
void timedInk(Fixture& f){
    // Keep the effect time fixed. Only the vocal clock changes. Repeated
    // words must not share a highlight, and a rest has no moving edge.
    auto frame=scene();
    frame.japanese=false;frame.language=L"vi";frame.text=L"mưa mưa";
    frame.wordTimed=true;
    LyricCue cues[]={{1,1.4,0,3},{2,2.2,4,7}};
    frame.karaoke={cues};
    auto at=[&](double t){
        frame.karaoke.seconds=t;
        return f.sample(frame,{0,0,640,360},true);
    };
    auto start=at(.99),half=at(1.2),held=at(1.6),pause=at(1.99),both=at(2.3);
    require(half.warm>start.warm+60&&held.warm>half.warm+60&&both.warm>held.warm+60,
            "word mask did not advance independently");
    require(held.hash==pause.hash&&half.hash==at(1.2).hash,"a pause or seek moved the word mask");
    frame.arrangement.keys[Treatment]=L"outline";
    require(at(2.3).warm>at(.99).warm+60,"hollow letters hid the vocal timing");
    frame.arrangement.keys[Treatment]={};
    cues[1]={1.1,1.3,4,7,true};
    auto duet=at(1.2);
    require(duet.warm>half.warm+60,"overlapping voice did not light independently");
    frame.language=L"ar";frame.text=L"قمر قمر";
    cues[1]={2,2.2,4,7};
    start=at(.99);half=at(1.2);held=at(1.6);both=at(2.3);
    require(half.warm>start.warm&&held.warm>half.warm&&held.warm<both.warm&&held.hash==at(1.99).hash,
            "a joined word lost its timing or kept sweeping across a rest");
    auto layout=f.canvas.typeset(L"Mi",440,120,90,700,Left);
    float advances[2]{};
    unsigned count=0;
    auto inspect=[&](Rect box,bool rtl,WordInk ink){
        require(count<2&&!rtl&&ink.visible(),"unexpected gradient run");
        advances[count++]=box.w;
    };
    require(karaokeLetters(layout,{},LyricCue{1,2,0,2},{.4f,.5f,1},inspect)&&count==1,
            "at halfway only the first letter can be lit");
    count=0;
    require(karaokeLetters(layout,{},LyricCue{1,2,0,2},{.5f,.6f,1},inspect)&&count==2&&advances[0]>advances[1],
            "the letter clock must be independent of glyph width");
}
void vietnameseFonts(Fixture& f){
    auto line=scene();
    line.japanese=false;
    line.language={};
    constexpr int dot=5,mono=4;
    static_assert(lyricFonts[dot-2].role==L"dot"&&lyricFonts[mono-2].role==L"mono");
    require(f.canvas.lyricFace(L"La la",L"VI-VN",0,false)==VietnameseFace,"ignored Vietnamese locale");
    require(f.canvas.lyricFace(L"La la",L"en",0,false)==0,"overrode an unrelated automatic font");
    for(View text:{L"Đường về, phố ấy vẫn đợi",L"Đu\u031bo\u031b\u0300ng ve\u0302\u0300"}){
        line.text=text;
        require(f.canvas.lyricFace(text,{},0,false)==VietnameseFace,"untagged Vietnamese lyrics");
        require(f.canvas.lyricFace(text,{},dot,false)==VietnameseFace,"missing accent did not switch the whole line");
        require(f.canvas.lyricFace(text,{},mono,false)==FirstLyricFace+mono-2,"lost supported manual font");
        line.font=0;
        auto automatic=f.sample(line,{0,0,640,360},true);
        line.font=dot;
        require(f.sample(line,{0,0,640,360},true).hash==automatic.hash,"inconsistent Vietnamese lyric rendering");
    }
}
void lyricVariety(){
    Request q{L"Đường về phố ấy",3.3,65873,false,true,true};
    std::array<std::unordered_set<View>,kinetic::groups> used;
    std::array<Arrangement,64> chorus;
    for(unsigned i=0;i<chorus.size();++i){
        auto& plan=chorus[i];
        plan=arrangeLyrics(q,i);
        for(auto group:textGroups){
            auto key=plan.keys[group];
            require(!key.empty(),"missing automatic text effect");
            if(i)require(key!=chorus[i-1].keys[group],"consecutive chorus effects repeated");
            used[group].insert(key);
        }
    }
    for(auto group:textGroups)require(used[group].size()>=12,"too few word-timed lyric effects");
    for(unsigned i:{37u,2u,63u,0u}){
        auto replay=arrangeLyrics(q,i);
        require(replay.keys==chorus[i].keys&&replay.seed==chorus[i].seed,"seek reshuffled a chorus");
    }
    q.pins[Hold]=1;
    require(arrangeLyrics(q,17).keys[Hold]==lyricParts(Hold)[0].key,"rotation overrode a pinned motion");
    q.text=L"Con đường mùa thu lá vàng bay xa";
    std::unordered_set<View> wrapped;
    for(unsigned i=0;i<16;++i)wrapped.insert(arrangeLyrics(q,i).keys[Layout]);
    require(wrapped.size()>=3,"long Vietnamese lines always used the same layout");
    q.pins={};q.duration=.6;
    auto brief=arrangeLyrics(q,18);
    require(brief.keys[Layout]==L"center"&&brief.keys[Hold]==L"still"&&brief.keys[Enter]==L"cut"&&
            brief.keys[Exit]==L"cut","short syllable obscured by effects");
    q.style=Plain;
    require(arrangeLyrics(q,19).still,"plain lyrics moved");
}
void smoke(Fixture& f){
    lyricVariety();
    vietnameseFonts(f);
    timedInk(f);
    readings(f);
    strokePieces(f);
    repeats(f);
    compositing(f);
    lettering(f);
    haloAlignment(f);
    auto a=scene();
    for(int i=1;i<lyricFontCount;++i){
        if(!f.canvas.hasLyricFont(i))throw std::runtime_error("Font was not loaded: "+utf8(lyricFontName(i)));
    }
    auto base=f.sample(a);
    auto at=a;
    at.arrangement.keys[Enter]=L"riseMask";at.time=.18;
    auto first=f.sample(at);
    at.time=.32;
    auto second=f.sample(at);
    require(first.hash!=second.hash&&first.hash!=base.hash,"entrance does not animate");
    at.time=.18;
    require(first.hash==f.sample(at).hash,"seek changed the composition");
    for(auto id:{L"seigaiha",L"asanoha"}){
        auto pattern=a;
        pattern.arrangement.keys[Background]=id;
        pattern.arrangement.keys[Treatment]=L"softShadow";
        auto before=f.sample(pattern);
        f.sample(pattern,{0,0,324,324});
        auto after=f.sample(pattern);
        require(before.hash==after.hash,"background changed when reusing a cached texture");
        require(after.hash!=base.hash,"background and shadow missing");
    }
    f.renderer.clear();
    require(f.sample(a).hash==base.hash,"resource reset changed a glyph outline");
    at=a;at.progress=5;
    require(f.sample(at).warm>base.warm+80,"timing did not color the glyphs");
    at.text=latin;at.language=L"vi";at.japanese=false;
    auto vi=f.sample(at,{0,0,384,384});
    std::unordered_set<uint64_t> shapes{vi.hash};
    for(int i=1;i<lyricFontCount;++i){
        at.font=i;
        shapes.insert(f.sample(at,{0,0,384,384}).hash);
    }
    require(shapes.size()>=7,"font selection produced identical outlines");
    auto reading=scene();reading.text=L"今日の青空";reading.font=1;
    auto kana=f.sample(reading);
    reading.font=romajiFont;
    auto latinRuby=f.sample(reading);
    require(kana.hash!=latinRuby.hash,"kana and romaji readings must render differently");
    auto q=Request{latin,2.8,809,false,true,true,true,Auto};
    auto pick=arrange(q);
    require(pick.keys==arrange(q).keys,"seek changed effect selection");
    q.pins[Layout]=2;
    require(arrange(q).keys[Layout]==catalog[Layout][1].key,"pinned layout ignored");
    q.style=Plain;
    require(arrange(q).still,"plain lyrics moved");
    for(auto s:{L"أغنية",L"ภาษาไทย",L"दिल",L"🌠",L"e\u0301te\u0301",L"يا ليل 2026",L"नमस्ते दुनिया"}){
        at=a;at.text=s;at.japanese=false;at.progress=0;
        auto clean=f.sample(at);
        at.arrangement.keys[Background]=L"seigaiha";
        require(f.sample(at).hash!=clean.hash,"background missing under a shaped line");
        if(at.text.size()>=3){
            at.arrangement={};at.arrangement.seed=a.arrangement.seed;
            at.progress=at.text.size()*.78;
            auto filled=f.sample(at);
            require(filled.warm>clean.warm,"shaped run lost its vocal sweep");
        }
    }
    auto rtl=f.canvas.typeset(L"أغنية 2026",500,150,60,740,Mid,0,true);
    require(rtl->GetReadingDirection()==DWRITE_READING_DIRECTION_RIGHT_TO_LEFT,"RTL paragraph direction");
    Rect piece{};sungRegions(rtl,{0,0,500,150},.5,[&](Rect clip){piece=clip;});
    require(piece.w>0&&piece.x>250,"Arabic highlight started on the wrong side");
    // A cover can have exactly the same colour as the completed syllables.
    // The edge should still outline the joined letters on that surface.
    auto same=a;
    same.text=L"نور القمر فوق المدينة";same.japanese=false;same.language=L"ar";
    same.progress=double(same.text.size());
    f.canvas.begin(same.accent);
    require(f.renderer.drawLyrics(f.canvas,{0,0,640,360},same).drawn,"joined line rejected");
    f.canvas.capture(f.path);check(f.canvas.end());
    test::Frame legibility(f.path);
    unsigned dark=0;
    for(unsigned y=0;y<360;++y)for(unsigned x=0;x<640;++x){
        auto pixel=legibility.pixels[y*legibility.w+x];
        if(((pixel>>16)&255)<84)++dark;
    }
    require(dark>240&&dark<640*360/6,"lost joined letter edges or dimmed the whole cover");
    printf("DirectWrite checks passed. %zu Latin shapes, %d font options and two Japanese readings.\n",shapes.size(),lyricFontCount);
}
constexpr double times[kinetic::groups]{1.21,.146,1.47,3.02,1.28,1.15,1.2,1.92,.218,.177};
constexpr double alternate[kinetic::groups]{2.38,.339,1.07,2.97,.729,.88,1.73,.819,.465,.296};
struct Check {
    View key;
    Rect area;
    Report report;
    View lyric;
};
bool isDefault(int group,View key){
    constexpr View neutral[kinetic::groups]{L"center",L"cut",L"still",L"cut",L"",L"none",L"none",L"push",L"",L""};
    return key==neutral[group];
}
// Some effects intentionally do nothing for many frames. Compare a synchronized
// pair with the same camera, layout and seed. Only the tested slot can differ.
bool conditional(Fixture& f,int group,View key,Frame control,Rect region,bool trace,bool lyricsOnly){
    // Kana-specific treatments need a kana run. Margin decorations need room
    // around the line. Use a short word so there actually is a margin.
    if(group==Decor)control.text=control.japanese?View(L"月"):View(L"Mơ");
    if(key==L"tzKanaSmall"){control.text=words;control.japanese=true;control.language=L"ja";}
    control.arrangement.energy=1;
    // Exercise a known active beat first, before trying alternate phases.
    constexpr int beats[]{0,2,17,50,9,8,4,6,11,1,3,5,7,10,21,27,31,39,47,63};
    for(int j:beats){
        control.arrangement.seed=6741258u+(j/12)*7919u;
        // Some masks only touch letters during a small part of the reveal.
        // Sweep both time and seed, including the last 25 ms of an exit.
        auto phase=(j%12+.5)/12.;
        control.time=group==Hold?.8+double(j%12)/24:group==Enter?phase*(lyricsOnly?.28:.58):
            group==Exit?control.duration-phase*(lyricsOnly?.20:.38):
            group==Transition||group==Effect?.126:.49+(j%12)*.165;
        auto tested=control;tested.arrangement.keys[group]=key;
        Rect other=region.move(width,0);
        f.canvas.begin(Color::rgb(background));
        auto a=lyricsOnly?f.renderer.drawLyrics(f.canvas,region,control):f.renderer.draw(f.canvas,region,control);
        auto b=lyricsOnly?f.renderer.drawLyrics(f.canvas,other,tested):f.renderer.draw(f.canvas,other,tested);
        f.canvas.capture(f.path);check(f.canvas.end());
        test::Frame pair(f.path);
        Stats x,y;x.sample(pair,region);y.sample(pair,other);
        if(a.drawn&&b.drawn&&x.hash!=y.hash){
            if(trace)printf("TRIGGER %d %s, seed %u, t %.6f\n",group,utf8(key).c_str(),control.arrangement.seed,control.time);
            return true;
        }
    }
    return false;
}
void sweep(Fixture& f,int only,const fs::path& dump,int offset,bool trace,bool vietnamese,bool lyricsOnly){
    auto start=now();
    unsigned total=0,failed=0;
    size_t highWater=0;
    if(!dump.empty())fs::create_directories(dump);
    for(int group=0;group<kinetic::groups;++group){
        if(only>=0&&group!=only)continue;
        if(lyricsOnly&&!textGroup(group))continue;
        std::unordered_set<uint64_t> fingerprints;
        unsigned changing=0,signals=0,defaults=0;
        auto control=scene();
        if(vietnamese){control.text=latin;control.language=L"vi";control.japanese=false;}
        control.time=times[group];
        Rect region{0,0,float(vietnamese?height:width),height};
        std::map<View,std::array<uint64_t,2>> controls;
        auto baseline=[&](View text){
            auto it=controls.find(text);
            if(it!=controls.end())return it->second;
            auto sample=control;sample.text=text;
            sample.time=times[group];
            auto phaseA=f.sample(sample,region,lyricsOnly).hash;
            sample.time=alternate[group];
            auto phaseB=f.sample(sample,region,lyricsOnly).hash;
            return controls[text]={phaseA,phaseB};
        };
        auto defs=lyricsOnly?lyricParts(group):catalog[group];
        for(size_t begin=offset;begin<defs.size();begin+=cols*rows){
          std::array<Stats,rows*cols> initial{};
          for(int pass=0;pass<2;++pass){
            f.canvas.begin(Color::rgb(background));
            std::vector<Check> checks;
            for(size_t k=0;k<cols*rows&&begin+k<defs.size();++k){
                auto& p=defs[begin+k];
                if(trace){printf("%d/%zu %s\n",group,begin+k,utf8(p.key).c_str());fflush(stdout);}
                auto line=control;line.arrangement.keys[group]=p.key;
                line.time=pass?alternate[group]:times[group];
                if(p.maximum&&p.maximum<int(control.text.size()))line.text=control.text.substr(0,p.maximum);
                if(p.minimum>int(control.text.size()))line.text=vietnamese?View(L"Một ngày bình yên trên đường về"):
                    View(L"朝の風が静かに街を抜けて雲の向こうに光を見つける");
                Rect area{float(k%cols*width),float(k/cols*height),region.w,region.h};
                auto report=lyricsOnly?f.renderer.drawLyrics(f.canvas,area,line):f.renderer.draw(f.canvas,area,line);
                highWater=std::max(highWater,report.bytes);
                checks.push_back({p.key,area,report,line.text});
            }
            auto file=dump.empty()?f.path:dump/std::format(L"{}-{:03}-{}.png",group,begin,pass);
            f.canvas.capture(file);check(f.canvas.end());
            test::Frame image(file);
            for(size_t ix=0;ix<checks.size();++ix){
                auto& c=checks[ix];
                Stats s;s.sample(image,c.area);
                ++total;
                // A blinking, staggered or clipped entrance is allowed to
                // hide every letter at one instant. A failed draw is never OK.
                bool blank=pass&&s.visible<12&&initial[ix].visible<12;
                bool covered=group==Effect&&s.visible>c.area.w*c.area.h*.72f;
                if(!c.report.drawn||blank||covered){
                    fprintf(stderr,"FAIL %d %s drawn=%d glyphs=%u commands=%u pixels=%u\n",
                        group,utf8(c.key).c_str(),c.report.drawn,c.report.glyphs,c.report.commands,s.visible);
                    ++failed;
                }
                if(pass){
                    if(initial[ix].hash!=s.hash)++changing;
                    auto [phaseA,phaseB]=baseline(c.lyric);
                    bool differs=phaseA!=initial[ix].hash||phaseB!=s.hash;
                    if(isDefault(group,c.key)){
                        ++defaults;
                        if(differs){
                            fprintf(stderr,"FAIL unexpected default %d %s\n",group,utf8(c.key).c_str());
                            ++failed;
                        }
                    }else if(differs||conditional(f,group,c.key,control,region,trace,lyricsOnly))++signals;
                    else{
                        fprintf(stderr,"FAIL no visual difference from control %d %s\n",group,utf8(c.key).c_str());
                        ++failed;
                    }
                    fingerprints.insert((initial[ix].hash*31)^s.hash);
                }else initial[ix]=s;
            }
            }
        }
        printf("Group %d, %zu effects, %zu distinct pairs, %u moving, %u changed from control, %u defaults\n",
            group,defs.size(),fingerprints.size(),changing,signals,defaults);fflush(stdout);
    }
    printf("%u renders, %u failed, peak scratch %.2f MiB, elapsed %.3f s\n",total,failed,highWater/1048576.,now()-start);
    require(!failed,"one or more effect frames failed");
}
// Use the same upper bound as a 4K display. The small preview grid cannot
// reveal a texture limit being hit by a filter or two overlapping lyrics.
void fullSize(Fixture& f,bool trace){
    unsigned failed=0,total=0;
    auto start=now();
    f.canvas.resize(1920,1920,96);
    for(auto h:{1080,1920}){
        for(int pass=0;pass<3;++pass){
            auto group=pass==1?Transition:Effect;
            auto line=scene();
            line.time=times[group];
            if(group==Transition)line.arrangement.keys[Effect]=L"starGlint";
            for(auto& def:catalog[group]){
                line.arrangement.keys[group]=def.key;
                if(pass==2)line.arrangement.keys[Transition]=catalog[Transition][total%catalog[Transition].size()].key;
                if(trace){printf("%d %d %s\n",h,group,utf8(def.key).c_str());fflush(stdout);}
                f.canvas.begin(Color::rgb(background));
                auto report=f.renderer.draw(f.canvas,{0,0,1920,float(h)},line);
                check(f.canvas.context()->Flush());
                check(f.canvas.end());
                ++total;
                if(!report.drawn||!report.glyphs){
                    fprintf(stderr,"FAIL hd %d %d %s %s\n",h,group,utf8(def.key).c_str(),
                        utf8(line.arrangement.keys[Transition]).c_str());
                    ++failed;
                }
            }
        }
    }
    f.canvas.resize(width*cols,height*rows,96);
    printf("%u full size frames, %u failed, elapsed %.3f s\n",total,failed,now()-start);
    require(!failed,"full resolution rendering failed");
}
// Verify the selection algorithm, too. Combining a foreground, background and
// transition exercises different code paths than a contact sheet of solo parts.
void combinations(Fixture& f,bool trace,bool lyricsOnly){
    constexpr View phrases[]{
        L"きょうの小さな地図",L"なつかしい風の音",L"今日も明日も",L"明け方の東京駅を歩いていた",
        L"Đêm!",L"Em ơi em ơi em ơi",L"Nhịp chân trên con phố dài khi mùa đông đã về",
        L"Buổi sáng mơ màng",L"Can you hear me?",L"Une histoire d’amour",L"도시의 작은 별빛",
        L"星光下的夜晚",L"نلتقي في المساء",L"नदिया के पार",L"เพลงของเรา",L"Ơi 👩‍🎤"
    };
    constexpr double durations[]{.61,1.23,2.25,3.8,5.2};
    unsigned failed=0,rendered=0,joined=0;
    size_t highWater=0;
    const auto previous=arrange({words,3.8,603,true,true,true,false,Gentle});
    for(int batch=0;batch<24;++batch){
        f.canvas.begin(Color::rgb(background));
        std::array<Check,cols*rows> samples{};
        for(int slot=0;slot<cols*rows;++slot){
            int n=batch*cols*rows+slot;
            auto index=n%std::size(phrases);
            auto line=scene();
            line.text=phrases[index];line.japanese=index<4;line.language=line.japanese?L"ja":L"";
            line.index=n+1;line.previous=words;line.previousArrangement=previous;
            line.duration=durations[(n/4+index)%std::size(durations)];
            line.wordTimed=n%3!=0;
            bool wide=(n/5)%2==0;
            auto style=Style((n/7)%5);
            auto query=Request{line.text,line.duration,11361u+unsigned(n)*83,line.japanese,line.wordTimed,wide,true,style};
            line.arrangement=lyricsOnly?arrangeLyrics(query,n):arrange(query);
            auto& chosen=line.arrangement.keys;
            if(lyricsOnly){
                for(int i=0;i<kinetic::groups;++i)if(!textGroup(i))require(chosen[i].empty(),"unexpected non-text layer");
            }else if(n%8==0&&line.duration>1){
                chosen[Transition]=catalog[Transition][(n/8)%catalog[Transition].size()].key;
            }
            bool crossing=!chosen[Transition].empty();
            if(crossing)++joined;
            line.time=crossing?std::min(.196,line.duration*.125):line.duration*(.32+(n%5)*.088);
            line.progress=line.text.size()*line.time/line.duration;
            line.font=n%9==0?int((n/9)%lyricFontCount):0;
            if(trace){
                printf("Mix %d:",n);for(auto key:chosen)printf(" %s",utf8(key).c_str());
                printf("\n");fflush(stdout);
            }
            Rect area{float(slot%cols*width),float(slot/cols*height),wide?float(width):float(height),height};
            auto result=lyricsOnly?f.renderer.drawLyrics(f.canvas,area,line):f.renderer.draw(f.canvas,area,line);
            highWater=std::max(highWater,result.bytes);
            samples[slot]={chosen[Layout],area,result,line.text};
        }
        f.canvas.capture(f.path);check(f.canvas.end());
        test::Frame image(f.path);
        for(int i=0;i<cols*rows;++i){
            auto& entry=samples[i];Stats stats;stats.sample(image,entry.area);
            ++rendered;
            if(!entry.report.drawn||stats.visible<12){
                fprintf(stderr,"FAIL mix %d %s, drawn %d, pixels %u, glyphs %u, commands %u\n",
                    batch*cols*rows+i,utf8(entry.key).c_str(),entry.report.drawn,stats.visible,entry.report.glyphs,entry.report.commands);
                ++failed;
            }
        }
    }
    printf("%u compositions, %u transitions, %u failed, peak scratch %.2f MiB\n",rendered,joined,failed,highWater/1048576.);
    require(!failed&&(lyricsOnly?joined==0:joined>40),"combined arrangements failed");
}
}
int wmain(int argc,wchar_t** argv)try{
    check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    bool all=false,onlyRegistry=false,lyricsOnly=false;
    int only=-1,offset=0;
    bool trace=false,vietnamese=false,bench=false,mixed=false,hd=false;
    fs::path dump,sheet;
    for(int i=1;i<argc;++i){
        View option(argv[i]);
        if(option==L"--all")all=true;
        if(option==L"--lyrics-only")all=lyricsOnly=true;
        if(option==L"--trace")trace=true;
        if(option==L"--bench")bench=true;
        if(option==L"--mixed")mixed=true;
        if(option==L"--hd")hd=true;
        if(option==L"--latin")vietnamese=true;
        if(option==L"--start"&&i+1<argc)offset=std::max(0,_wtoi(argv[++i]));
        if(option==L"--registry")onlyRegistry=true;
        if(option==L"--group"&&i+1<argc){all=true;only=_wtoi(argv[++i]);}
        if(option==L"--dump"&&i+1<argc)dump=argv[++i];
        if(option==L"--preview"&&i+1<argc)sheet=argv[++i];
    }
    size_t count=0;
    for(auto row:catalog)count+=row.size();
    require(count==1715,"JIZURA v0.14.0 catalog count changed");
    auto missing=missingEffects();
    for(auto& name:missing)fprintf(stderr,"Missing %s\n",utf8(name).c_str());
    require(missing.empty(),"unimplemented effect");
    printf("%zu registered native effects\n",count);fflush(stdout);
    if(onlyRegistry)return 0;
    Fixture fixture;
    if(!sheet.empty())preview(fixture,sheet);
    if(bench)benchmark(fixture,trace);
    if(hd)fullSize(fixture,trace);
    else if(mixed)combinations(fixture,trace,lyricsOnly);
    else if(all)sweep(fixture,only,dump,offset,trace,vietnamese,lyricsOnly);
    else smoke(fixture);
    return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
