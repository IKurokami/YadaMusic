// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <memory>
#include <thread>
#include <vector>

namespace pm::performance {
// Single writer (audio device), single consumer (disk thread). Don't lock,
// allocate, signal the OS, or wait on a file from the device callback.
struct Tape {
    static constexpr unsigned capacity=1u<<18;
    std::vector<float> ring=std::vector<float>(capacity*2);
    std::atomic<unsigned long long> head{},tail{};
    std::atomic<bool> failed{},finish{};
    std::ofstream file;
    std::jthread writer;
    explicit Tape(const std::filesystem::path& path,bool wav=false):file(path,std::ios::binary){
        if(!file)throw std::runtime_error("Cannot open recording");
        writer=std::jthread([this,wav]{
            auto header=[this](uint32_t size){
                auto le=[this](uint32_t n,int bytes=4){while(bytes--){file.put(char(n&255));n>>=8;}};
                file.seekp(0);file.write("RIFF",4);le(size+36);file.write("WAVEfmt ",8);
                le(16);le(3,2);le(2,2);le(48000);le(48000*8);le(8,2);le(32,2);
                file.write("data",4);le(size);
            };
            if(wav)header(0);
            for(;;){
                bool last=finish.load();
                auto first=tail.load(),end=head.load();
                if(first==end){
                    if(last)break;
                    std::this_thread::sleep_for(std::chrono::milliseconds(12));continue;
                }
                unsigned offset=unsigned(first)&(capacity-1);
                auto n=std::min<unsigned long long>(end-first,capacity-offset);
                if(wav&&first+n>(UINT32_MAX-36)/8){failed=true;break;}
                if(!file.write(reinterpret_cast<char*>(ring.data()+2*offset),8*n)){failed=true;break;}
                tail=first+n;
            }
            if(wav)header(uint32_t(tail.load()*8));
            file.close();if(!file)failed=true;
        });
    }
    void push(const float* src,unsigned n)noexcept{
        if(failed.load())return;
        auto first=head.load();
        if(first-tail.load()+n>capacity){failed=true;return;}
        unsigned index=unsigned(first)&(capacity-1),a=std::min(n,capacity-index);
        std::copy_n(src,2*a,ring.data()+2*index);
        if(a<n)std::copy_n(src+2*a,2*(n-a),ring.data());
        head=first+n;
    }
    ~Tape(){finish=true;}
};
struct Capture {
    std::atomic<Tape*> live{};
    std::atomic<unsigned> reading{};
    void submit(const float* src,unsigned n)noexcept{
        if(!live.load(std::memory_order_relaxed))return;
        ++reading;
        if(auto* p=live.load())p->push(src,n);
        --reading;
    }
    void detach(){
        live=nullptr;
        while(reading.load())std::this_thread::yield();
    }
};
struct Controls {
    std::filesystem::path file;
    std::array<int,4> gain{100,100,100,100};
    int solo=-1,fx{},slice{},duck{},send=-1;
    unsigned pulse{};
    int echo=-1;
    std::array<int,4> tone{};
    double bpm=120;
    float level(int i)const{return solo<0||solo==i?gain[i]*.01f:0.f;}
};

// Runs on the decode producer before pitch and tempo processing. Only read
// the current window. Stem 4 includes the separation residual for unity sum.
class Parts {
    std::ifstream stream;
    std::filesystem::path path;
    std::vector<float> block;
    long long next=-1;
    float gain[4]{1,1,1,1},duck{},low[4][2]{},tone[4]{},gate=1;
    std::vector<float> echo;
    unsigned echoCursor{};
    unsigned last{};
    std::vector<float> history;
    static constexpr int limit=48000*6;
    int index{},held{},age{},period=24000,effect{},start{};
    void perform(float* data,unsigned n,const Controls& c){
        if(c.pulse!=last&&c.fx>0){
            last=c.pulse;effect=c.fx;age=0;
            period=std::clamp(int(48000*60/c.bpm),4000,60000);
            int needed=effect==1?period*4:effect==2?period/4:period;
            if(held<needed)effect=0;
            start=index-needed+(effect==1?c.slice*period/2:0);
        }
        if(history.empty())return;
        for(unsigned k=0;k<n;++k,++index){
            index%=limit;
            int span=effect==1?period/2:effect==2?period/4:period;
            int length=effect==1||effect==2?period*2:period;
            if(age>=length)effect=0;
            for(int j=0;j<2;++j){
                auto& x=data[2*k+j];
                history[2*index+j]=x;
                if(!effect)continue;
                float t=float(age)/length;
                double pos=effect==3?start+span-1-age:effect==4?start+span+age*(1.-.5*t):start+age%span;
                auto p=(int(pos)+limit)%limit;
                float sample=std::lerp(history[2*p+j],history[2*((p+1)%limit)+j],float(pos-std::floor(pos)));
                float mix=std::min({1.f,age/180.f,(length-age)/240.f});
                if(effect==4)sample*=1-t;
                if(effect==5)sample=x*.58f+sample*.52f;
                if(effect==6)sample=(age%(period/2)<period/4?x:.08f*x)+sample*.38f;
                x=std::lerp(x,sample,mix);
            }
            ++held;held=std::min(held,limit);
            if(effect)++age;
        }
    }
public:
    void apply(float* data,unsigned n,long long frame,const Controls& c){
        if(frame!=next&&next>=0){
            held=effect=0;echo.clear();duck=0;
        }
        if(path!=c.file){
            path=c.file;stream=std::ifstream{};next=-1;
            if(!path.empty())stream.open(path,std::ios::binary);
        }
        if(c.fx==-1&&effect){effect=0;last=c.pulse;}
        if(!path.empty()&&stream.is_open()&&frame>=0){
            if(frame!=next){stream.clear();stream.seekg(frame*32);held=0;effect=0;}
            block.resize(size_t(n)*8);
            stream.read(reinterpret_cast<char*>(block.data()),n*32LL);
            auto count=unsigned(stream.gcount()/32);
            next=frame+count;
            if(c.echo>=0&&echo.empty())echo.resize(120000);
            auto delay=2*std::clamp(int(48000*30/c.bpm),1,60000);
            for(unsigned k=0;k<count;++k){
                auto v=block.data()+8*k;
                duck=std::max(duck*.99984f,std::min(1.f,2.6f*std::max(std::abs(v[2]),std::abs(v[3]))));
                for(int i=0;i<4;++i){
                    gain[i]+=std::clamp(c.level(i)-gain[i],-.003f,.003f);
                    tone[i]+=std::clamp(c.tone[i]*.01f-tone[i],-.003f,.003f);
                }
                float target=c.send==0&&(frame+k)%int(48000*30/c.bpm)>=int(48000*15/c.bpm)?.04f:1.f;
                gate+=std::clamp(target-gate,-.004f,.004f);
                for(int j=0;j<2;++j){
                    float y=0;
                    for(int i=0;i<4;++i){
                        float g=gain[i];
                        if(i>=2&&c.duck)g*=1-duck*.72f;
                        if(i==0)g*=gate;
                        float x=v[2*i+j];
                        auto& lo=low[i][j];lo+=.105f*(x-lo);
                        y+=(x+tone[i]*(x-2*lo))*g;
                    }
                    if(!echo.empty()){
                        echoCursor%=delay;
                        auto& tail=echo[echoCursor++];
                        y+=tail*.56f;
                        tail=tail*.48f+(c.echo>=0?v[2*c.echo+j]*gain[c.echo]:0.f);
                    }
                    data[2*k+j]=y;
                }
            }
        }
        next=frame+n;
        if(c.fx||!history.empty()){
            if(history.empty())history.resize(limit*2);
            perform(data,n,c);
        }
    }
};
}
