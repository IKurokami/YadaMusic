// Validate the signal after seeking against uninterrupted decoding. A moving
// playhead alone does not establish that the requested part of a song is playing.
#include "stream_origin.h"
#include "audio/decoder.h"
#include <cstdio>
#include <cmath>
using namespace pm;
#define VERIFY(condition) do{if(!(condition)){std::printf("Failure line %d: %s\n",__LINE__,#condition);return 1;}}while(false)

int wmain(int argc,wchar_t** argv)try{
    if(argc>2)return 1;
    StreamOrigin server(argc==1?fs::path(L"Sweep.m4a"):fs::absolute(argv[1]));
    Source src{63,{},0,[&](std::stop_token){
        return StreamLease{server.base+L"/audio.m4a",L"test",server.firstSize(),now()+120,0,0,-2.f};
    }};
    Reader reference(src);
    const auto info=reference.info;
    printf("Source %u Hz, %u channels, %.4f seconds\n",info.hz,info.channels,info.duration);
    VERIFY(info.hz>0&&info.channels>0&&info.duration>12&&reference.source.gainDb==-2.f);
    constexpr unsigned rate=Audio::rate,window=4096,margin=96;
    std::vector<float> scratch(rate*2),part(window*2),expected((window+2*margin)*2);
    for(double seconds:{.149,3.153,10.391,info.duration*.81}){
        int64_t at=int64_t(seconds*rate);
        while(reference.cursor<at-margin){
            auto n=unsigned(std::min<int64_t>(rate,at-margin-reference.cursor));
            VERIFY(reference.pull(scratch.data(),n)==n);
        }
        VERIFY(reference.pull(expected.data(),window+2*margin)==window+2*margin);
        Reader jumped(src,seconds);
        VERIFY(jumped.cursor==at&&jumped.pull(part.data(),window)==window);
        double similarity=-2;int delta=0;
        for(int i=-int(margin);i<=int(margin);++i){
            double sum=0,a=0,b=0;
            for(unsigned j=0;j<window*2;++j){
                double x=part[j],y=expected[(margin+i)*2+j];
                sum+=x*y;a+=x*x;b+=y*y;
            }
            double c=sum/std::sqrt(std::max(1.e-24,a*b));
            if(c>similarity){similarity=c;delta=i;}
        }
        printf("Seek %.3f seconds, correlation %.5f, offset %d frames\n",seconds,similarity,delta);
        VERIFY(similarity>.98&&std::abs(delta)<=48);
    }
    while(reference.pull(scratch.data(),rate))VERIFY(reference.cursor<(info.duration+2)*rate);
    printf("Source end at %.4f seconds\n",double(reference.cursor)/rate);
    VERIFY(std::abs(double(reference.cursor)/rate-info.duration)<.07);
    return 0;
}catch(const MediaError& e){printf("Media error %08x %ls\n",unsigned(e.code),e.reason.c_str());return 1;}
catch(const std::exception& e){puts(e.what());return 1;}
