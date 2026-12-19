// SPDX-License-Identifier: GPL-3.0-only
// Numeric fixtures sampled from the unmodified JIZURA 0.14.0 implementation
// at 46a33b7efda08eab72c14e458394f6350959a798. Device-independent. The native
// tests need neither a browser nor the upstream development checkout.
#include "kinetic/values.h"
#include "kinetic/screen.h"
#include <cstdio>
using namespace pm::kinetic::expr;
namespace {
void reference(const char* field,V actual,double expected){
    const auto value=actual.number();
    if(!std::isfinite(value)||std::abs(value-expected)>1e-6){
        std::fprintf(stderr,"%s  expected %.12g  actual %.12g\n",field,expected,value);
        throw std::runtime_error("JIZURA reference mismatch");
    }
}
void screenEvents(V engine){
    // 09_render.js post() at 268 ms, 1920 x 1080. Chroma and shake are
    // evaluated in the camera pass immediately before those post effects.
    auto event=[&](Text id){return eventAt(engine,id,1920,1080,.268,.268/1.05,.74,.268);};
    auto chroma=event(L"chroma"),shake=event(L"shake");
    reference("chroma B x",chroma.dx,-2.417654899742496);
    reference("chroma B y",chroma.dy,-.9243974616662485);
    reference("chroma A x",chroma.dx2,2.2754399056399963);
    reference("chroma A y",chroma.dy2,1.3510424439737476);
    reference("chroma on beat",eventAt(engine,L"chroma",1920,1080,0,0,.74,0).dx,-6.2832);
    reference("shake x",shake.dx,-.47695084056688364);
    reference("shake y",shake.dy,-.34468622930659554);
    reference("shake decay",eventAt(engine,L"shake",1920,1080,.6,.6,.74,.1).dx,0);
    auto slice=event(L"slice");
    reference("slice count",slice.count,5);
    reference("slice height",slice.patches[0].h,91.8987445257604);
    reference("slice 2 x",slice.patches[1].x,81.3056874357462);
    reference("slice 5 y",slice.patches[4].y,734.9390343750827);
    auto block=event(L"block");
    reference("block count",block.count,9);
    reference("block source x",block.patches[0].sx,224.21069348921847);
    reference("block destination y",block.patches[0].y,1021.902736358504);
    reference("block last width",block.patches[8].w,569.195822685957);
    for(int i=0;i<9;++i)reference("block color difference",block.patches[i].difference,i==8?1:0);
    reference("invert",event(L"invert").invert,1);
    reference("flash alpha",event(L"flash").opacity,.5913083452572682);
    auto zoom=event(L"zoom");
    reference("zoom layers",zoom.count,6);
    reference("zoom offset",zoom.patches[0].x,-11.639734857142912);
    reference("zoom width",zoom.patches[5].scale*1920,2059.6768182857145);
    reference("zoom opacity",zoom.patches[5].opacity,.020470312925170073);
    auto mosaic=event(L"mosaic");
    reference("mosaic columns",mosaic.columns,46);
    reference("mosaic rows",mosaic.rows,26);
    reference("mosaic alpha",mosaic.opacity,.633047619047619);
    reference("mosaic minimum",eventAt(engine,L"mosaic",192,108,.1,.1,.74,.1).rows,8);
}
}
int main()try{
    Pool scratch;scratch.clear();Scope scope(scratch);
    V engine=record();registerPacks(engine);
    screenEvents(engine);
    constexpr int seed=6741258;
    auto rng=engine[L"rng"_k]({seed});
    reference("hash",engine[L"h"_k]({22,43,98,2,1}),1036180810);
    reference("random[0]",rng(),.758663706947118);
    reference("random[1]",rng(),.9811919727362692);
    reference("random[2]",rng(),.07123761647380888);
    auto env=record({{L"lt"_k,1.47},{L"fx"_k,record({{L"motion"_k,.74}})},{L"W"_k,1920},{L"H"_k,1080},
        {L"cut"_k,record({{L"dur"_k,3.2}})}});
    auto item=record({{L"seed"_k,seed},{L"size"_k,120},{L"track"_k,.03},{L"charFns"_k,list()},{L"pieceFns"_k,list()}});
    engine[L"ENTER"_k][L"pop"_k][L"apply"_k]({env,item,.43});
    auto glyph=item[L"charFns"_k][0u]({2,record(),9});
    reference("pop scale",glyph[L"s"_k],1.1926693087903832);
    reference("pop rotation",glyph[L"rot"_k],.9949161211312194);
    engine[L"HOLD"_k][L"breathe"_k][L"apply"_k]({env,item,.81});
    reference("breathe size",item[L"size"_k],123.05037280714336);
    reference("breathe tracking",item[L"track"_k],.013589412762659084);
    item.at(L"size"_k)=120;env.at(L"lt"_k)=3.02;
    auto timings=record({{L"dur"_k,3.2},{L"outDur"_k,.32}});
    engine[L"EXIT"_k][L"drift"_k][L"apply"_k]({env,item,.4375,timings});
    auto piece=item[L"pieceFns"_k][0u]({3,2});
    reference("drift x",piece[L"dx"_k],-4.4739878025360325);
    reference("drift y",piece[L"dy"_k],-5.0354690766033015);
    reference("drift rotation",piece[L"rot"_k],-1.7975511610102768);
    reference("drift scale",piece[L"s"_k],.9826457087586267);
    reference("drift stretch",piece[L"st"_k],1.0396669514088532);
    reference("drift angle",piece[L"sdir"_k],215.99927793256938);
    reference("drift alpha",piece[L"a"_k],.997541457759262);
    reference("camera",engine[L"CAMERA"_k][L"push"_k][L"get"_k]({env})[L"s"_k],1.02095125);
    auto lines=engine[L"splitLines"_k]({L"Nghe nhịp tim khi phố lên đèn"_v,11});
    if(lines!=L"Nghe nhịp\ntim khi\nphố lên đèn"_v)throw std::runtime_error("Vietnamese word boundaries");
    engine.at(L"lang"_k)=L"ja"_v;
    auto checkChunks=[&](V line,std::initializer_list<Text> expected){
        auto words=engine[L"chunkText"_k]({line});
        if(words.size()!=expected.size())throw std::runtime_error("Incorrect phrase count");
        unsigned index=0;
        for(auto word:expected)if(words[index++].label()!=word)throw std::runtime_error("Incorrect lyric phrase");
    };
    checkChunks(L"東京の夜を歩こう"_v,{L"東京の",L"夜を",L"歩こう"});
    checkChunks(L"夜を歩こう！"_v,{L"夜を",L"歩こう！"});
    engine.at(L"lang"_k)=L"en"_v;
    checkChunks(L"Một đêm nay, ta trở về"_v,{L"Một",L"đêm",L"nay,",L"ta",L"trở",L"về"});
    engine.at(L"metrics"_k)=record({{L"adv"_k,formula([](Arguments a)->V{return a[1]==L"A"_v?.6:1.;})}});
    auto layout=engine[L"layoutText"_k]({record({{L"text"_k,L"A月\n波"_v},{L"size"_k,120},{L"track"_k,.03}})});
    reference("layout width",layout[L"W"_k],195.6);
    reference("layout height",layout[L"H"_k],276);
    reference("layout count",layout[L"N"_k],3);
    reference("initial position",layout[0u][L"x"_k],-61.8);
    reference("first row",layout[1u][L"y"_k],-78);
    reference("last glyph position",layout[2u][L"y"_k],78);
    std::puts("JIZURA 0.14.0 reference checks passed");
    return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
