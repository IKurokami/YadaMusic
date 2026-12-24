// SPDX-License-Identifier: GPL-3.0-only
// Device-independent comparisons with the upstream JIZURA 0.14.0 recipes
// (46a33b7efda08eab72c14e458394f6350959a798). Both engines were given the
// same fixed advances, palette, drawing target and random seed. This fixture
// observes recipe outputs before platform font rasterization or compositing.
// Compare count, absolute sum and position-weighted sum of numeric parameters.
// Empty registrations (including the eight screen events) are checked in the
// screen geometry reference and actual Direct2D readback tests separately.
#include "kinetic/values.h"
#include <cstdio>
using namespace pm::kinetic::expr;
// Substitute a deterministic scratch bitmap at the recipe boundary. This
// executable links only the recipe objects from the static library. Real
// textures, masking and filter passes are covered by kinetic_test.
namespace pm::kinetic::expr {
V makeCanvas(){
    auto image=record({{L"width"_k,1},{L"height"_k,1}});
    auto ctx=record({{L"canvas"_k,image},{L"measureText"_k,true},{L"roundRect"_k,true}});
    ctx.data->method=[](V self,Key op,Arguments args)->V{
        if(op.text==L"getTransform")return makeMatrix(list({1,0,0,1,0,0}));
        if(op.text==L"getImageData"||op.text==L"createImageData"){
            auto pixels=array(std::min(1<<20,4*args[args.size()-2].integer()*args[args.size()-1].integer()));
            std::ranges::fill(pixels.items(),V(0));
            return record({{L"data"_k,pixels}});
        }
        if(op.text==L"measureText")return record({{L"width"_k,57},{L"actualBoundingBoxRight"_k,55},
            {L"actualBoundingBoxLeft"_k,2},{L"actualBoundingBoxAscent"_k,78},{L"actualBoundingBoxDescent"_k,22}});
        if(op.text.starts_with(L"create"))return self;
        return {};
    };
    image.at(L"getContext"_k)=formula([ctx](Arguments){return ctx;});
    return image;
}
}
namespace {
std::vector<double> trace;
bool traceEnabled=false;
struct Signature {
    unsigned count=0;
    double absolute=0,weighted=0;
    void push(V v){
        if((v.kind==V::Number||v.kind==V::Flag)&&std::isfinite(v.scalar)){
            if(traceEnabled&&trace.size()<100)trace.push_back(v.scalar);
            absolute+=std::abs(v.scalar);weighted+=((count%97)+1)*v.scalar;
            ++count;
        }
    }
    void observe(V v,bool nested=false){
        if(v.kind==V::List){for(auto entry:v.items())observe(entry);return;}
        if(v.kind!=V::Group){push(v);return;}
        for(auto key:{L"x"_k,L"y"_k,L"dx"_k,L"dy"_k,L"size"_k,L"sx"_k,L"sy"_k,L"s"_k,L"a"_k,
                      L"alpha"_k,L"rot"_k,L"skew"_k,L"track"_k,L"lead"_k,L"blur"_k,L"stroke"_k,
                      L"w"_k,L"h"_k,L"n"_k,L"width"_k,L"height"_k,L"st"_k,L"sdir"_k,L"angle"_k,
                      L"radius"_k,L"fill"_k,L"outline"_k,L"hide"_k,L"r90"_k,L"skx"_k,L"sky"_k,
                      L"tilt"_k,L"weight"_k})push(v[key]);
        if(nested)for(auto key:{L"clip"_k,L"clipY"_k,L"bands"_k,L"vbands"_k,L"echo"_k,L"streak"_k,
            L"shadow"_k,L"extrude"_k,L"gradient"_k})observe(v[key]);
    }
    static bool near(double a,double b){return std::isfinite(a)&&std::abs(a-b)<=1e-7*std::max(1.,std::abs(b));}
    bool matches(const Signature& expected)const{
        return count==expected.count&&near(absolute,expected.absolute)&&near(weighted,expected.weighted);
    }
};
struct Fixture {Text group,id;Signature expected;};
constexpr Fixture samples[]{
#include "kinetic_samples.inc"
};
constexpr Text groupNames[]{L"layout",L"enter",L"hold",L"exit",L"decor",L"treat",L"bg",L"cam",L"fx",L"trans"};
constexpr Key registryNames[]{L"LAYOUTS"_k,L"ENTER"_k,L"HOLD"_k,L"EXIT"_k,L"DECOR"_k,L"TREAT"_k,
                              L"BG"_k,L"CAMERA"_k,L"FXE"_k,L"TRANS"_k};
constexpr int seed=6741258;
V blankImage(){
    return record({{L"width"_k,320},{L"height"_k,180}});
}
V bounds(){
    return record({{L"x0"_k,540},{L"y0"_k,414},{L"x1"_k,1380},{L"y1"_k,666},{L"cx"_k,960},{L"cy"_k,540},{L"boxes"_k,list()}});
}
V makeTarget(Signature& sig){
    auto ctx=record({{L"canvas"_k,blankImage()},{L"roundRect"_k,true},{L"createConicGradient"_k,true},{L"measureText"_k,true}});
    ctx.data->pointer=&sig;
    ctx.data->method=[](V self,Key op,Arguments args)->V{
        auto& out=*static_cast<Signature*>(self.data->pointer);
        out.push(1); // The command itself, including save, restore and clip.
        for(auto arg:args.values)out.push(arg);
        // Transforming a brush is not a transform of the destination.
        if(op.text==L"createPattern")return record();
        if(op.text.starts_with(L"create"))return self;
        if(op.text==L"measureText")return record({{L"width"_k,57}});
        if(op.text==L"getTransform")return makeMatrix(list({1,0,0,1,0,0}));
        return {};
    };
    return ctx;
}
Signature sample(const Fixture& f){
    Signature sig;
    auto ctx=makeTarget(sig);
    auto root=record();registerPacks(root);
    root.at(L"metrics"_k)=record({{L"adv"_k,formula([](Arguments)->V{return 1;})}});
    root.at(L"drawItem"_k)=formula([&sig](Arguments a)->V{sig.observe(a[1],true);return bounds();});
    root.at(L"lang"_k)=L"ja"_v;
    auto index=std::ranges::find(groupNames,f.group)-groupNames;
    if(index==std::size(groupNames))throw std::runtime_error("Unknown effect group");
    auto g=f.group;auto id=V(f.id);
    auto def=root[registryNames[index]][id];
    if(!def)throw std::runtime_error("Unknown effect");
    auto text=L"東京の夜を歩こう"_v;
    double t=g==L"enter"?.198:g==L"exit"?3.016:g==L"fx"||g==L"trans"?.268:g==L"hold"?.87:g==L"cam"?.12:1.47;
    auto fg=L"#fffdfa"_v;
    auto sc=record({{L"fg"_k,fg},{L"bg"_k,L"#182030"_v},{L"accent"_k,L"#ffcb82"_v},{L"accent2"_k,L"#87e5ff"_v},
        {L"ghostA"_k,L"#ff557d"_v},{L"ghostB"_k,L"#37eaff"_v},{L"sub"_k,L"#faefde"_v},{L"paper"_k,L"#fffbf1"_v},
        {L"ink"_k,L"#f8f4ff"_v},{L"dim"_k,L"#948c9e"_v},{L"grad"_k,list({L"#faefde"_v,L"#ffcb82"_v})}});
    auto sans=L"gothic_bold"_v,round=L"round"_v;
    auto fonts=record({{L"display"_k,list({sans,round,sans})},{L"body"_k,list({sans,round})},
        {L"serif"_k,list({L"mincho_bold"_v,L"mincho"_v})},{L"mono"_k,list({L"mono"_v})},
        {L"brush"_k,list({L"brush"_v})},{L"pixel"_k,list({L"dot"_v})},{L"hand"_k,list({L"brush"_v})},
        {L"round"_k,list({round})},{L"accent"_k,list({L"dela"_v})}});
    auto st=record({{L"fonts"_k,fonts},{L"schemes"_k,list({sc})},{L"texture"_k,.42},{L"useGrad"_k,true}});
    auto words=list();for(auto ch:text.each())words.push(ch);
    auto cut=record({{L"text"_k,text},{L"lineText"_k,text},{L"words"_k,words},{L"index"_k,1},{L"line"_k,1},
        {L"n"_k,8},{L"W"_k,1920},{L"H"_k,1080},{L"start"_k,0},{L"end"_k,3.2},{L"dur"_k,3.2},{L"seed"_k,seed},
        {L"scheme"_k,0},{L"stagger"_k,.012},{L"inDur"_k,.48},{L"outDur"_k,.32},{L"layout"_k,g==L"layout"?id:L"center"_v},
        {L"enter"_k,L"cut"_v},{L"hold"_k,L"still"_v},{L"exit"_k,L"cut"_v},{L"treat"_k,L"none"_v},
        {L"cam"_k,L"push"_v},{L"bg"_k,L"none"_v}});
    auto fx=record({{L"hideNo"_k,false},{L"hideTime"_k,false},{L"motion"_k,.74},{L"glitch"_k,.37}});
    auto plan=record({{L"W"_k,1920},{L"H"_k,1080},{L"style"_k,st},{L"fx"_k,fx},{L"fps"_k,60},{L"duration"_k,3.2},
        {L"beats"_k,list({0,.5,1,1.5,2,2.5,3})},{L"cuts"_k,list({cut})},{L"lines"_k,list({cut})},
        {L"title"_k,L"Rhythm"_v},{L"artist"_k,L"YadaMusic"_v}});
    auto beat=record({{L"len"_k,.5},{L"since"_k,std::fmod(t,.5)},{L"index"_k,std::floor(2*t)}});
    auto opt=record({{L"pass"_k,L"main"_v},{L"t"_k,t},{L"lt"_k,t},{L"ltb"_k,t},{L"step"_k,std::floor(t*24)},
        {L"allowFilter"_k,true},{L"energy"_k,.74},{L"beat"_k,beat},{L"scale"_k,1}});
    auto env=root[L"makeEnv"_k]({ctx,plan,cut,sc,opt});
    auto it=record({{L"text"_k,text},{L"size"_k,120},{L"x"_k,960},{L"y"_k,540},{L"font"_k,sans},{L"color"_k,fg},
        {L"seed"_k,seed},{L"mi"_k,0},{L"track"_k,.03},{L"alpha"_k,1},{L"charFns"_k,list()},{L"pieceFns"_k,list()}});
    auto rng=root[L"rng"_k]({seed});
    auto init=def[L"plan"_k];
    auto p=!init?record():g==L"layout"?init({rng,cut,st}):init({rng,st});
    cut.at(L"params"_k)=p;
    if(g==L"layout")def[L"render"_k]({env});
    else if(g==L"cam")sig.observe(def[L"get"_k]({env,p}),true);
    else if(g==L"bg")def[L"draw"_k]({env,p});
    else if(g==L"decor"){
        auto deco=record({{L"id"_k,id},{L"seed"_k,seed},{L"n"_k,3},{L"right"_k,true},{L"low"_k,false},{L"accent"_k,true},
            {L"corner"_k,false},{L"big"_k,true},{L"mode"_k,L"index"_v},{L"from"_k,4},{L"to"_k,84},{L"v"_k,1},{L"r"_k,.38}});
        def[L"draw"_k]({env,def[L"layer"_k]==L"back"_v?V(nullptr):bounds(),deco});
    }else if(g==L"fx"||g==L"trans"){
        auto img=blankImage();
        img.at(L"getContext"_k)=formula([ctx](Arguments){return ctx;});
        auto tmp=formula([img](Arguments){return img;});
        auto info=record({{L"cw"_k,320},{L"ch"_k,180},{L"S"_k,img},{L"sc"_k,sc},{L"scPrev"_k,sc},{L"st"_k,st},
            {L"step"_k,opt[L"step"_k]},{L"t"_k,t},{L"scale"_k,1./6},{L"seed"_k,seed},{L"allowFilter"_k,true},
            {L"transparent"_k,true},{L"opt"_k,record({{L"transparent"_k,true}})},{L"P"_k,p},{L"tmp"_k,tmp},{L"tmp2"_k,tmp}});
        if(g==L"trans")def[L"draw"_k]({ctx,img,img,.43,info});
        else if(!def[L"builtin"_k]){
            auto ev=record({{L"amp"_k,.74},{L"t"_k,0},{L"dur"_k,.62},{L"seed"_k,seed},{L"type"_k,id}});
            def[L"draw"_k]({ctx,ev,.43,info});
        }
    }else{
        auto span=record({{L"dur"_k,3.2},{L"inDur"_k,.48},{L"outDur"_k,.32}});
        def[L"apply"_k]({env,it,g==L"treat"?p:V(g==L"hold"?.81:.43),span});
        sig.observe(it,true);
        auto lay=root[L"layoutText"_k]({it});
        for(auto fn:it[L"charFns"_k].items())for(unsigned i=0;i<lay.size();++i)
            sig.observe(fn({i,lay[i],lay[L"N"_k]}),true);
        auto part=record({{L"cx"_k,.22},{L"cy"_k,.14},{L"w"_k,.19},{L"h"_k,.31}});
        for(auto fn:it[L"pieceFns"_k].items())for(unsigned i=0;i<8;++i)
            sig.observe(fn({i,2,part,82,46,lay[i]}),true);
    }
    return sig;
}
}
int main(int argc,char** argv)try{
    traceEnabled=argc==2&&std::string_view(argv[1])=="--trace";
    static_assert(std::size(samples)==1715);
    Pool arena;Scope scope(arena);
    unsigned errors=0,readings=0;
    for(auto& fixture:samples){
        arena.clear();
        trace.clear();
        auto actual=sample(fixture);auto expected=fixture.expected;
        if(!actual.matches(expected)){
            std::printf("FAIL %ls %ls  %u/%u  %.10g/%.10g  %.10g/%.10g\n",fixture.group.data(),fixture.id.data(),
                actual.count,expected.count,actual.absolute,expected.absolute,actual.weighted,expected.weighted);
            if(traceEnabled){
                std::printf("TRACE %ls/%ls",fixture.group.data(),fixture.id.data());
                for(double number:trace)std::printf(" %.12g",number);
                std::puts("");
            }
            ++errors;
        }
        readings+=actual.count;
    }
    std::printf("JIZURA signatures: %zu recipes, %u sampled values, %u mismatches\n",std::size(samples),readings,errors);
    return errors?1:0;
}catch(const std::exception& ex){std::fprintf(stderr,"%s\n",ex.what());return 1;}
