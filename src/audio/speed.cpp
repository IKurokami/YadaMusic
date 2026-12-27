#include "audio/speed.h"
#include "audio/deck_trace.h"
#include <SoundTouch.h>
#include <cmath>

namespace pm {
PlaybackReader::PlaybackReader(Source src,double from,std::stop_token token)
    :Reader(std::move(src),from,token){}
PlaybackReader::~PlaybackReader()=default;

void PlaybackReader::configure(PlaybackSpeed value){
    speed=value;
    if(speed.base()==1&&speed.tempo==1&&!speed.key){
        processor.reset();
        return;
    }
    if(!processor){
        processor=std::make_unique<soundtouch::SoundTouch>();
        processor->setChannels(2);
        processor->setSampleRate(Audio::rate);
    }
    processor->setPitchSemiTones(std::clamp(speed.key,-12,12));
    processor->setRate(speed.mode==SpeedMode::Nightcore?speed.base():1.);
    processor->setTempo((speed.mode==SpeedMode::SpeedUp?speed.base():1.)*speed.tempo);
    processor->clear();
    if(!lookahead.empty())processor->putSamples(lookahead.data(),unsigned(lookahead.size()/2));
    if(eof)processor->flush();
}

#ifndef YADA_AUDIO_ONLY
void PlaybackReader::bufferIntro(unsigned frames){
    preview.resize(2*frames);
    auto n=Reader::pull(preview.data(),frames);
    preview.resize(2*n);
    cursor-=n;
}
#endif
unsigned PlaybackReader::decoded(float* dest,unsigned frames){
    auto start=double(cursor)/Audio::rate;
    unsigned n=0;
#ifndef YADA_AUDIO_ONLY
    if(!preview.empty()){
        n=std::min(frames,unsigned((preview.size()-previewOffset)/2));
        std::copy_n(preview.data()+previewOffset,2*n,dest);
        previewOffset+=2*n;cursor+=n;
        if(previewOffset==preview.size())std::vector<float>().swap(preview);
    }
#endif
    n+=Reader::pull(dest+2*n,frames-n);
#ifndef YADA_AUDIO_ONLY
    if(monitor&&n)monitor(start,dest,n);
#endif
    if(trace)trace->push(cursor-n,dest,n);
    if(observe&&n){
        auto collect=[&](Onsets& data){
            if(data.values.empty()&&!data.pending)data.origin=start;
            data.push(dest,n);
        };
        if(start<30)collect(head);
        if(info.duration>0&&start>=info.duration-30)collect(tailBeats);
    }
    return n;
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
        auto count=decoded(lookahead.data()+end,chunk);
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
    constexpr unsigned ramp=Audio::rate/50;
    std::array<float,2*ramp> tail;
    unsigned blend=0;
    // Release a beat match on the existing time stretcher. Replaying its
    // lookahead for every small tempo step creates repeated transients.
    if(processor&&!eof&&speed.key==value.key&&speed.mode==value.mode&&speed.base()==value.base()&&
       value.tempo!=1&&speed.tempo!=1&&value.tempo!=speed.tempo){
        speed=value;
        processor->setTempo((speed.mode==SpeedMode::SpeedUp?speed.base():1.)*speed.tempo);
    }
    if(speed!=value){
        if(started)blend=render(tail.data(),std::min(frames,ramp));
        configure(value);
    }
    started=true;
    if(!processor&&lookahead.empty()&&!eof)return decoded(dest,frames);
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
