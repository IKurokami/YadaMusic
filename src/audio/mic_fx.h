#pragma once
#include "audio/mic.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace pm {
// Runs on the local 48 kHz playback buffer, after the broadcast tap.
// Tail, envelope and filter history belong to this capture session only.
class MicFx {
    static constexpr unsigned delay=7200; // 150 ms
    std::array<float,delay> line{};
    unsigned index{},valid{},hold{};
    float bass{},low{},duck{},eq{},echo{};
public:
    void reset()noexcept{
        index=valid=hold=0;
        bass=low=duck=eq=echo=0;
    }
    void mix(float* stereo,float sample,float level,unsigned flags)noexcept{
        if(!std::isfinite(sample))sample=0;
        // Use dry input for detection so echo cannot retrigger ducking.
        if((flags&Microphone::Talkover)&&std::abs(sample)>.018f)hold=10560;
        else if(!(flags&Microphone::Talkover))hold=0;
        float target=hold?.75f:0.f;
        duck+=std::clamp(target-duck,-.75f/15840,.75f/576);
        if(hold)--hold;
        // Cut rumble below 100 Hz and add a gentle presence shelf at 3 kHz.
        bass+=.013005f*(sample-bass);
        float voice=sample-bass;
        low+=.324768f*(voice-low);
        constexpr float step=1.f/240;
        eq=std::clamp(eq+(flags&Microphone::VoiceEq?step:-step),0.f,1.f);
        voice=std::lerp(sample,voice+.32f*(voice-low),eq);
        echo=std::clamp(echo+(flags&Microphone::Echo?step:-step),0.f,1.f);
        if(echo>0){
            float tap=valid==delay?line[index]:0;
            line[index]=voice+.28f*tap;
            if(++index==delay)index=0;
            if(valid<delay)++valid;
            voice+=tap*.32f*echo;
        }else valid=0;
        for(int ch=0;ch<2;++ch)stereo[ch]=stereo[ch]*(1-duck)+level*voice;
    }
};
}
