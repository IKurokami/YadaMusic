#pragma once
#include "audio/audio.h"

namespace pm {
std::vector<Str> embeddedLyrics(const Str& path,std::stop_token);
// Worker-owned decoder. No libav types, URLs or format parsing reach the output callback.
class StreamDecoder {
public:
    virtual ~StreamDecoder()=default;
    virtual bool read(std::vector<float>& stereo,size_t& offset)=0;
    static std::unique_ptr<StreamDecoder> open(Source& source,AudioInfo&,int64_t& cursor,
                                               double from,std::stop_token);
    static std::unique_ptr<StreamDecoder> tryFile(const Str& path,AudioInfo&,int64_t& cursor,
                                                 double from,std::stop_token);
};
}
