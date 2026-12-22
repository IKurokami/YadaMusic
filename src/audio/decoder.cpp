#include "audio/decoder.h"
#include <propvarutil.h>
namespace pm {
ComPtr<IMFSourceReader> pcmReader(const Str&,IMFAttributes*,bool);
static ComPtr<IMFSourceReader> openLocal(const Str& path){
    if(path.contains(L"://")||path.starts_with(L"ytm:"))throw MediaError{E_ACCESSDENIED,L"Choose this song again to request playback"};
    ComPtr<IMFAttributes> attr;mfcheck(MFCreateAttributes(&attr,3));
    attr->SetUINT32(MF_LOW_LATENCY,TRUE);
    auto ext=fs::path(path).extension().wstring();
    if(!_wcsicmp(ext.c_str(),L".ape"))return pcmReader(path,attr.Get(),true);
    if(!_wcsicmp(ext.c_str(),L".aiff")||!_wcsicmp(ext.c_str(),L".aif"))return pcmReader(path,attr.Get(),false);
    ComPtr<IMFSourceReader> r;
    mfcheck(MFCreateSourceReaderFromURL(path.c_str(),attr.Get(),&r));return r;
}
static AudioInfo describe(IMFSourceReader* reader) {
    AudioInfo result;
    PROPVARIANT d{};
    if(SUCCEEDED(reader->GetPresentationAttribute(DWORD(MF_SOURCE_READER_MEDIASOURCE),MF_PD_DURATION,&d))){
        if(d.vt==VT_UI8)result.duration=d.uhVal.QuadPart/1.e7;
        PropVariantClear(&d);
    }
    ComPtr<IMFMediaType> native;
    mfcheck(reader->GetNativeMediaType(DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM),0,&native));
    result.hz=MFGetAttributeUINT32(native.Get(),MF_MT_AUDIO_SAMPLES_PER_SECOND,0);
    result.bits=MFGetAttributeUINT32(native.Get(),MF_MT_AUDIO_BITS_PER_SAMPLE,0);
    result.channels=MFGetAttributeUINT32(native.Get(),MF_MT_AUDIO_NUM_CHANNELS,0);
    return result;
}
AudioInfo probe(const Str& path){
    try{return describe(openLocal(path).Get());}catch(const MediaError&){return {};}
}
Reader::Reader(Source value,double from,std::stop_token stop):source(std::move(value)){
    if(source.resolve||source.path.starts_with(L"https://")||source.path.starts_with(L"http://127.0.0.1:")){
        stream=StreamDecoder::open(source,info,cursor,from,stop);
        return;
    }
    stream=StreamDecoder::tryFile(source.path,info,cursor,from,stop);
    if(stream)return;
    reader=openLocal(source.path);
    info=describe(reader.Get());
    mfcheck(reader->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS),FALSE));
    mfcheck(reader->SetStreamSelection(DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM),TRUE));
    ComPtr<IMFMediaType> out;mfcheck(MFCreateMediaType(&out));
    out->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Audio);out->SetGUID(MF_MT_SUBTYPE,MFAudioFormat_Float);
    out->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS,2);
    out->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND,Audio::rate);
    out->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE,32);
    out->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT,8);
    out->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,Audio::rate*8);
    mfcheck(reader->SetCurrentMediaType(DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM),nullptr,out.Get()));
    if(from>0){
        if(info.duration>0)from=std::min(from,std::max(0.,info.duration-.01));
        PROPVARIANT pos{};pos.vt=VT_I8;pos.hVal.QuadPart=LONGLONG(from*1.e7);
        mfcheck(reader->SetCurrentPosition(GUID_NULL,pos));
        discardTo=cursor=int64_t(from*Audio::rate);
    }
}
bool Reader::read(){
    if(stream){
        if(done)return false;
        if(stream->read(pending,offset))return true;
        // A resampler can reserve a final output block and return zero.
        // Never replay that scratch space on a smaller, subsequent pull.
        pending.clear();offset=0;done=true;
        return false;
    }
    while(!done){
        DWORD flags=0;LONGLONG tick=0;
        ComPtr<IMFSample> sample;
        mfcheck(reader->ReadSample(DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM),0,nullptr,&flags,&tick,&sample));
        if(flags&MF_SOURCE_READERF_ERROR)throw MediaError{E_FAIL};
        done=(flags&MF_SOURCE_READERF_ENDOFSTREAM)!=0;
        if(!sample)continue;
        ComPtr<IMFMediaBuffer> buf;mfcheck(sample->ConvertToContiguousBuffer(&buf));
        BYTE* ptr=nullptr;DWORD bytes=0;
        mfcheck(buf->GetCurrentLength(&bytes));pending.resize(bytes/sizeof(float));
        mfcheck(buf->Lock(&ptr,nullptr,nullptr));
        std::memcpy(pending.data(),ptr,pending.size()*sizeof(float));buf->Unlock();offset=0;
        if(discardTo>=0){
            auto skip=discardTo-int64_t(tick*double(Audio::rate)/1.e7);
            if(skip>0)offset=std::min(pending.size(),size_t(skip)*2);
            if(offset<pending.size())discardTo=-1;
        }
        if(offset<pending.size())return true;
    }
    return false;
}
unsigned Reader::pull(float* dest,unsigned count) {
    unsigned total=0;
    while(total<count){
        if(offset+1>=pending.size()&&!read())break;
        auto copy=std::min(unsigned((pending.size()-offset)/2),count-total);
        if(!copy)break;
        std::memcpy(dest+2*total,pending.data()+offset,copy*8);offset+=2*copy;total+=copy;
    }
    cursor+=total;return total;
}
}
