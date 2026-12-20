#include "audio/speed.h"
#include <SoundTouch.h>
#include <cmath>

namespace pm {
PlaybackReader::PlaybackReader(Source src,double from,std::stop_token token)
    :Reader(std::move(src),from,token){}
PlaybackReader::~PlaybackReader()=default;

void PlaybackReader::configure(PlaybackSpeed value){
    speed=value;
    if(speed.mode==SpeedMode::Normal){
        processor.reset();
        return;
    }
    if(!processor){
        processor=std::make_unique<soundtouch::SoundTouch>();
        processor->setChannels(2);
        processor->setSampleRate(Audio::rate);
    }
    processor->setRate(speed.mode==SpeedMode::Nightcore?speed.ratio():1.);
    processor->setTempo(speed.mode==SpeedMode::SpeedUp?speed.ratio():1.);
    processor->clear();
    if(!lookahead.empty())processor->putSamples(lookahead.data(),unsigned(lookahead.size()/2));
    if(eof)processor->flush();
}

unsigned PlaybackReader::render(float* dest,unsigned frames){
    // Keep a copy of only the unplayed source. A live change can reprocess
    // it without seeking the file, reopening a stream, or losing a syllable.
    while(!eof&&(processor?processor->numSamples():lookahead.size()/2)<frames){
        auto end=lookahead.size();
        // In Normal mode, drain exactly the retained frames before returning
        // to Reader's direct, unprocessed path.
        auto chunk=processor?1024u:frames-unsigned(end/2);
        lookahead.resize(end+2*chunk);
        auto count=Reader::pull(lookahead.data()+end,chunk);
        lookahead.resize(end+2*count);
        eof=count<chunk;
        if(processor){
            if(count)processor->putSamples(lookahead.data()+end,count);
            if(eof)processor->flush();
        }
    }
    if(processor)return processor->receiveSamples(dest,frames);
    auto count=std::min(frames,unsigned(lookahead.size()/2));
    std::copy_n(lookahead.begin(),2*count,dest);
    return count;
}

unsigned PlaybackReader::pull(float* dest,unsigned frames,PlaybackSpeed value){
    if(!frames)return 0;
    constexpr unsigned ramp=Audio::rate/100;
    std::array<float,2*ramp> tail;
    unsigned blend=0;
    if(speed!=value){
        if(started)blend=render(tail.data(),std::min(frames,ramp));
        configure(value);
    }
    started=true;
    if(!processor&&lookahead.empty()&&!eof)return Reader::pull(dest,frames);
    auto count=render(dest,frames);
    if(!count)return 0;
    blend=std::min(blend,count);
    for(unsigned i=0;i<blend;++i){
        float mix=float(i+1)/blend;
        for(unsigned ch=0;ch<2;++ch){
            auto at=2*i+ch;
            dest[at]=std::lerp(tail[at],dest[at],mix);
        }
    }
    fraction+=count*speed.ratio();
    auto used=std::min(size_t(std::round(fraction)),lookahead.size()/2);
    fraction-=used;
    lookahead.erase(lookahead.begin(),lookahead.begin()+2*used);
    return count;
}
}
