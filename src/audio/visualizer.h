// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>

namespace pm {
// Single audio producer shared by Listen Together and the Visualizer panel.
struct AudioScope {
    static constexpr size_t fftSize=1024;
    static constexpr size_t hopSize=512;
    static constexpr size_t bandCount=32;
    static constexpr size_t waveSize=128;

    std::atomic<bool> active{false};
    // A visible panel renews this independently of the room. The audio thread
    // stops analysis automatically when the window stops drawing.
    void requestPanel()noexcept{panelFrames.store(12000,std::memory_order_relaxed);}
    std::array<std::atomic<float>,waveSize> wave{};
    std::array<std::atomic<float>,bandCount> bands{};
    std::atomic<float> bass{},mid{},high{},energy{},beat{};

    void clear()noexcept{
        for(auto& s:wave)s.store(0.f,std::memory_order_relaxed);
        for(auto& b:bands)b.store(0.f,std::memory_order_relaxed);
        bass.store(0.f,std::memory_order_relaxed);
        mid.store(0.f,std::memory_order_relaxed);
        high.store(0.f,std::memory_order_relaxed);
        energy.store(0.f,std::memory_order_relaxed);
        beat.store(0.f,std::memory_order_relaxed);
    }

    void push(const float* stereo,unsigned frames)noexcept{
        auto remaining=panelFrames.load(std::memory_order_relaxed);
        if(remaining){
            // A concurrent renewal wins. Never spin in the device callback.
            panelFrames.compare_exchange_strong(remaining,remaining-std::min(frames,remaining),std::memory_order_relaxed);
        }else if(!active.load(std::memory_order_relaxed)){
            pending=0;reset=true;
            return;
        }
        if(reset){ring.fill(0);head=0;baseline=pulse=0;cooldown=0;reset=false;}
        for(unsigned i=0;i<frames;++i){
            float mono=.5f*(stereo[2*i]+stereo[2*i+1]);
            ring[head]=mono;
            head=(head+1)&(fftSize-1);
            if(++pending>=hopSize){
                pending=0;
                analyze(remaining!=0);
            }
        }
    }

private:
    std::atomic<unsigned> panelFrames{};
    bool reset{};
    float baseline{},pulse{};
    unsigned cooldown{};
    std::array<float,fftSize> ring{};
    std::array<float,fftSize> real{},imag{};
    std::array<float,fftSize/2> mag{};
    unsigned head{},pending{};

    static const std::array<float,fftSize>& window()noexcept{
        static const auto w=[]{
            std::array<float,fftSize> out{};
            constexpr double tau=6.28318530717958647692;
            for(size_t i=0;i<fftSize;++i)
                out[i]=float(.5*(1.-std::cos(tau*double(i)/double(fftSize-1))));
            return out;
        }();
        return w;
    }

    static float bandBin(size_t idx)noexcept{
        // Log-spaced from ~47 Hz (bin 1) to ~15 kHz (bin 320) at 48 kHz / 1024.
        return std::pow(320.f,(float(idx)+.5f)/float(bandCount));
    }

    void analyze(bool panel)noexcept{
        const auto& win=window();
        double sumSq=0.;
        for(size_t i=0;i<fftSize;++i){
            float s=ring[(head+i)&(fftSize-1)];
            sumSq+=double(s)*double(s);
            real[i]=s*win[i];
            imag[i]=0.f;
        }
        if(panel){
            // Average eight adjacent mono samples before downsampling.
            constexpr auto stride=fftSize/waveSize;
            for(size_t i=0;i<waveSize;++i){
                float sum=0;
                for(size_t j=0;j<stride;++j)sum+=ring[(head+i*stride+j)&(fftSize-1)];
                wave[i].store(sum/stride,std::memory_order_relaxed);
            }
        }
        // In-place radix-2 Cooley-Tukey FFT.
        for(size_t i=1,j=0;i<fftSize;++i){
            size_t bit=fftSize>>1;
            for(;j&bit;bit>>=1)j^=bit;
            j^=bit;
            if(i<j){std::swap(real[i],real[j]);std::swap(imag[i],imag[j]);}
        }
        constexpr double tau=-6.28318530717958647692;
        for(size_t len=2;len<=fftSize;len<<=1){
            double ang=tau/double(len);
            float wlenR=float(std::cos(ang)),wlenI=float(std::sin(ang));
            size_t half=len>>1;
            for(size_t i=0;i<fftSize;i+=len){
                float wr=1.f,wi=0.f;
                for(size_t j=0;j<half;++j){
                    size_t a=i+j,b=a+half;
                    float tr=real[b]*wr-imag[b]*wi;
                    float ti=real[b]*wi+imag[b]*wr;
                    real[b]=real[a]-tr;imag[b]=imag[a]-ti;
                    real[a]+=tr;imag[a]+=ti;
                    float nwr=wr*wlenR-wi*wlenI;
                    wi=wr*wlenI+wi*wlenR;
                    wr=nwr;
                }
            }
        }
        constexpr float invScale=2.f/float(fftSize);
        for(size_t i=0;i<fftSize/2;++i)
            mag[i]=std::hypot(real[i],imag[i])*invScale;

        auto sampleAt=[&](float f){
            f=std::clamp(f,1.f,float(fftSize/2-2));
            size_t lo=size_t(f);
            float t=f-float(lo);
            return std::lerp(mag[lo],mag[lo+1],t);
        };
        float bassSum=0.f,midSum=0.f,highSum=0.f;
        float bassMax=0.f,midMax=0.f,highMax=0.f;
        for(size_t i=0;i<bandCount;++i){
            float f=bandBin(i);
            float fLo=i?std::sqrt(bandBin(i-1)*f):std::max(1.f,f*.8f);
            float fHi=i+1<bandCount?std::sqrt(f*bandBin(i+1)):std::min(340.f,f*1.2f);
            float raw=sampleAt(f);
            if(fHi-fLo>1.5f){
                raw=std::max({raw,sampleAt((fLo+f)*.5f),sampleAt((f+fHi)*.5f)});
            }
            // Perceptual high-frequency lift + soft log compression.
            float tilt=.72f+.058f*float(i);
            float norm=std::clamp(std::log1p(raw*tilt*18.f)/2.7f,0.f,1.f);
            // Emphasize musical transients slightly for crisp NCS response.
            float shaped=std::pow(norm,.88f);
            bands[i].store(shaped,std::memory_order_relaxed);
            if(i<6){bassSum+=shaped;bassMax=std::max(bassMax,shaped);}
            else if(i<19){midSum+=shaped;midMax=std::max(midMax,shaped);}
            else{highSum+=shaped;highMax=std::max(highMax,shaped);}
        }
        float rms=float(std::clamp(std::sqrt(sumSq/double(fftSize))*3.1,0.,1.));
        bass.store(std::clamp(.55f*(bassSum/6.f)+.45f*bassMax,0.f,1.f),std::memory_order_relaxed);
        mid.store(std::clamp(.50f*(midSum/13.f)+.50f*midMax,0.f,1.f),std::memory_order_relaxed);
        high.store(std::clamp(.45f*(highSum/13.f)+.55f*highMax,0.f,1.f),std::memory_order_relaxed);
        energy.store(rms,std::memory_order_relaxed);
        // Bass onset with adaptive threshold, ~140 ms refractory period
        // and a short decay. This is a pulse, not a tempo estimate.
        float level=.65f*bassMax+.35f*rms;
        pulse*=.90f;
        if(cooldown)--cooldown;
        else if(level>.065f&&level>baseline*1.42f+.025f){
            pulse=std::min(1.f,(level-baseline)*3.f);
            cooldown=13;
        }
        baseline+=(level-baseline)*.11f;
        beat.store(pulse,std::memory_order_relaxed);
    }
};
}
