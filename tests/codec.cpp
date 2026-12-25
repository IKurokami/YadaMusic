// Validate the signal after seeking against uninterrupted decoding. A moving
// playhead alone does not establish that the requested part of a song is playing.
#include "stream_origin.h"
#include "audio/speed.h"
#include <cstdio>
#include <cmath>
using namespace pm;
#define VERIFY(condition) do{if(!(condition)){std::printf("Failure line %d: %s\n",__LINE__,#condition);return 1;}}while(false)

int wmain(int argc,wchar_t** argv)try{
    if(argc>2)return 1;
    auto file=argc==1?exeDir()/L"test-signals"/L"Sweep.m4a":fs::absolute(argv[1]);
    StreamOrigin server(file);
    Source src{63,{},0,[&](std::stop_token){
        StreamLease lease{server.base+L"/audio.m4a",L"test",server.firstSize(),now()+120};
        lease.gainDb=-2.f;
        return lease;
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
        // Resuming a local file must deliver the same samples and timestamps
        // as the independently seeked byte stream, including decoder preroll.
        if(auto ext=lower(file.extension().wstring());ext==L".m4a"||ext==L".mp3"||ext==L".flac"){
            Reader local(Source{65,file.wstring()},seconds);
            std::vector<float> pcm(part.size());
            VERIFY(local.cursor==at&&local.pull(pcm.data(),window)==window&&pcm==part);
        }
        PlaybackReader bypass(src,seconds);
        std::vector<float> pcm(part.size());
        VERIFY(bypass.pull(pcm.data(),window,{})==window);
        VERIFY(!bypass.remix.process(pcm.data(),window,{})&&pcm==part);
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
    if(argc==1){
        // A clock can keep advancing even if the decoder repeats a fragment
        // after lease renewal. Compare the actual resampled stereo signal.
        std::atomic<unsigned> changes{},requests{};
        Source temporary{64,{},0,[&](std::stop_token){
            ++requests;
            StreamLease lease{server.base+(changes?L"/audio.m4a":L"/temporary.m4a"),L"mp4",server.firstSize(),now()+120};
            lease.onRefused=[&]{++changes;};
            return lease;
        }};
        Reader continuous(src),renewed(temporary);
        std::vector<float> sample(rate*2);
        double minimum=1;
        // The origin refuses requests starting at 320 KiB. At the fixture's
        // bitrate the first ranges alone can cover almost 20 seconds. Read
        // beyond them so a fast decoder cannot finish before the replacement.
        for(int i=0;i<30;++i){
            VERIFY(continuous.pull(scratch.data(),rate)==rate&&renewed.pull(sample.data(),rate)==rate);
            if(!i)server.expired=true;
            VERIFY(continuous.cursor==renewed.cursor);
            double sum=0,a=0,b=0;
            for(size_t j=0;j<sample.size();++j){
                double x=scratch[j],y=sample[j];
                sum+=x*y;a+=x*x;b+=y*y;
            }
            minimum=std::min(minimum,sum/std::sqrt(std::max(1.e-24,a*b)));
        }
        printf("Renewal during sweep: worst 1 s correlation %.6f, %u requests, %u renewals\n",
               minimum,requests.load(),changes.load());
        VERIFY(minimum>.99&&requests==2&&changes==1);
    }
    return 0;
}catch(const MediaError& e){printf("Media error %08x %ls\n",unsigned(e.code),e.reason.c_str());return 1;}
catch(const std::exception& e){puts(e.what());return 1;}
