#pragma once
#include "audio/ffmpeg_reader.h"
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>
namespace pm {
struct MediaError {
    HRESULT code;
    Str reason;
    // Only the provider can invalidate a short-lived stream and authorize
    // resolving a replacement. A normal denial is terminal.
    bool leaseInvalidated=false;
    double retryAt{}; // steady clock deadline from the server, when supplied
};
inline void mfcheck(HRESULT hr){if(FAILED(hr))throw MediaError{hr};}
class Reader {
    ComPtr<IMFSourceReader> reader;
    std::unique_ptr<StreamDecoder> stream;
    std::vector<float> pending;
    size_t offset=0;
    bool done=false;
    int64_t discardTo=-1;
    bool read();
public:
    AudioInfo info;
    Source source;
    int64_t cursor{};
    explicit Reader(Source src,double from=0,std::stop_token token={});
    bool prime(){return offset<pending.size()||read();}
    unsigned pull(float* dest,unsigned count);
};
}
