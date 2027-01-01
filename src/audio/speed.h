#pragma once
#include "audio/decoder.h"
#include "audio/vocals.h"
#include "audio/dsp.h"
#include "audio/beat.h"

namespace soundtouch { class SoundTouch; }
namespace pm {
// One processor per decoder, including the incoming side of a crossfade.
// The decoder cursor includes read-ahead. frame() is the source frame that
// will actually be heard at the start of the next block.
class PlaybackReader final : public Reader {
    std::unique_ptr<soundtouch::SoundTouch> processor;
    std::vector<float> lookahead;
    PlaybackSpeed speed;
    double fraction{};
    bool started{},eof{};
    unsigned decoded(float* dest,unsigned frames);
    unsigned render(float* dest,unsigned frames);
    void configure(PlaybackSpeed value);
public:
    std::unique_ptr<performance::Parts> parts;
    std::optional<performance::Controls> controls;
    RemixProcessor remix;
    std::function<void(double,const float*,unsigned)> monitor;
    // Replay the preview through the normal decode path, once, from frame zero.
    std::vector<float> preview;
    size_t previewOffset{};
    std::shared_ptr<vocals::Track> separated;
    float vocalDepth{};
    void bufferIntro(unsigned frames);
    std::shared_ptr<DeckTrace> trace;
    PlaybackReader(Source src,double from=0,std::stop_token token={});
    ~PlaybackReader();
    double frame()const{return double(cursor)-lookahead.size()/2+fraction;}
    unsigned pull(float* dest,unsigned frames,PlaybackSpeed value);
};
}
