// SPDX-License-Identifier: GPL-3.0-only
// Offline by default. Pass a prepared model directory explicitly to run inference.
#include "audio/speed.h"
#include "audio/auto_remix.h"
#include <cstdio>
#include <fstream>
#include <cmath>
#include <thread>
#include <stdexcept>
using namespace pm;
using namespace std::chrono_literals;
namespace v=pm::vocals;
#define REQUIRE(c) do {if(!(c)) throw std::runtime_error("check failed at " + std::to_string(__LINE__));}while(false)
template<class F> void awaitResult(F fn){
    auto until=std::chrono::steady_clock::now()+90s;
    while(!fn()){
        REQUIRE(std::chrono::steady_clock::now()<until);
        std::this_thread::sleep_for(25ms);
    }
}
struct TestFile {
    fs::path file=fs::temp_directory_path()/std::format(L"yada-vocal-{}.wav",GetCurrentProcessId());
    TestFile(){
        std::ofstream f(file,std::ios::binary);
        auto le=[&](uint32_t value,int bytes=4){f.write(reinterpret_cast<char*>(&value),bytes);};
        constexpr int bytes=48000*13*4;
        f.write("RIFF",4);le(bytes+36);f.write("WAVEfmt ",8);
        le(16);le(1,2);le(2,2);le(48000);le(192000);le(4,2);le(16,2);
        f.write("data",4);le(bytes);
        for(int i=0;i<bytes/4;i++){
            auto x=short(10000*std::sin(i*2*3.141592654*246/48000.));
            le(uint16_t(x),2);le(uint16_t(x),2);
        }
        REQUIRE(bool(f));
    }
    ~TestFile(){std::error_code ec;fs::remove(file,ec);}
};
void checkModel(v::Engine& engine,v::Mode mode,const fs::path& wav){
    engine.select(mode);
    awaitResult([&]{return engine.session()||v::failed(engine.status());});
    REQUIRE(engine.session());
    auto version=engine.session();
    std::vector<float> signal(v::frames*2);
    for(size_t i=0;i<signal.size();++i)signal[i]=.18f*std::sin(float((i/2)*.0322));
    v::Track track;track.cue(engine,signal);
    awaitResult([&]{return track.ready()||v::failed(engine.status());});
    REQUIRE(track.ready());
    auto data=signal;track.apply(data.data(),v::frames,0,1);
    double energy=0;
    for(size_t i=0;i<data.size();++i){
        REQUIRE(std::isfinite(data[i]));
        energy+=std::abs(data[i]-signal[i]);
    }
    REQUIRE(energy>1e-3);
    data=signal;
    track.apply(data.data(),2048,0,1);
    REQUIRE(track.audible());
    track.apply(data.data()+4096,2048,2048,0);
    REQUIRE(!track.audible());
    REQUIRE(std::equal(data.begin()+2*3100,data.end(),signal.begin()+2*3100));
    auto mix=signal;
    automix::Part incoming;
    incoming.cue=signal;incoming.map.view.bpm=120;
    incoming.separatedCue=std::make_shared<v::Track>();
    incoming.separatedCue->cue(engine,signal);
    awaitResult([&]{return incoming.separatedCue->ready();});
    for(auto choice:{AutoRemix::Mashup,AutoRemix::Vinahouse}){
        AutoRemix options;options.mode=choice;
        automix::Layer layer;
        layer.part.map.view.bpm=120;
        layer.part.map.view.drop=0;layer.part.map.drops={0};
        REQUIRE(layer.render(mix.data(),4096,0,1,options,&incoming));
        REQUIRE(layer.cueMix>.99f);
        for(size_t i=0;i<8192;++i)REQUIRE(std::isfinite(mix[i]));
    }
    for(double start:{0.,7.75}){
        PlaybackReader reader({1,wav.wstring()},start),original({1,wav.wstring()},start);
        reader.separated=std::make_shared<v::Track>();
        for(int i=0;i<100;++i)reader.separated->prepare(engine,reader,false);
        awaitResult([&]{return reader.separated->ready();});
        std::array<float,2048> a{},b{};
        int blocks=0;
        for(;;){
            auto na=reader.pull(a.data(),1024,{}),nb=original.pull(b.data(),1024,{});
            REQUIRE(na==nb&&reader.cursor==original.cursor);
            if(!na)break;
            REQUIRE(std::equal(a.begin(),a.begin()+2*na,b.begin()));
            if(++blocks==3)reader.separated.reset();
        }
        REQUIRE(blocks>100);
    }
    engine.select(v::Mode::Off);
    REQUIRE(!engine.session()&&engine.status()==v::Status::Off);
    REQUIRE(!engine.submit(std::make_shared<v::Segment>(),version));
    printf("mode %u: audio delta %.6f, replay and seek passed\n",unsigned(mode),energy/data.size());
}
int wmain(int argc,wchar_t** argv)try{
    v::Engine engine(argc>1?fs::path(argv[1]):fs::path{},[]{});
    REQUIRE(!engine.session()&&engine.status()==v::Status::Off);
    v::Track bypass;
    float stereo[]{.25f,-.8f};bypass.apply(stereo,1,0,1);
    REQUIRE(stereo[0]==.25f&&stereo[1]==-.8f);
    if(argc==1)return 0;
    for(auto file:{L"Kim_Vocal_2.onnx",L"UVR_MDXNET_KARA_2.onnx",L"DirectML.dll",L"onnxruntime.dll"})
        REQUIRE(fs::is_regular_file(fs::path(argv[1])/file));
    REQUIRE(SUCCEEDED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)));
    REQUIRE(SUCCEEDED(MFStartup(MF_VERSION)));
    TestFile wav;
    checkModel(engine,v::Mode::All,wav.file);
    checkModel(engine,v::Mode::Lead,wav.file);
    engine.select(v::Mode::All);engine.select(v::Mode::Off);
    MFShutdown();CoUninitialize();
    return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
