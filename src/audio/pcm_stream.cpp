#include "audio/decoder.h"
#include <All.h>
#include <MACLib.h>
#include <fstream>
#include <bit>
#include <cmath>

namespace pm {
namespace {
// Present a seekable PCM view to the native WAVE media source. Only a small window
// is decoded at once, and the normal MF channel mixer and resampler remain in use.
class PcmStream final : public IStream {
    std::atomic<ULONG> refs{1};
    std::mutex guard;
    std::unique_ptr<APE::IAPEDecompress> decoder;
    std::ifstream aiff;
    uint64_t dataOffset{},length{},position{},cursor{},first{},cached{};
    unsigned channels{},bits{},rate{},frameBytes{};
    bool floating=false;
    std::array<BYTE,44> header{};
    std::vector<BYTE> buffer;
    template<class T>T big(){
        T v{};if(!aiff.read(reinterpret_cast<char*>(&v),sizeof(v)))throw MediaError{MF_E_INVALID_FILE_FORMAT};
        return std::byteswap(v);
    }
    void openAiff(const Str& name){
        aiff.open(fs::path(name),std::ios::binary);
        if(big<uint32_t>()!=0x464f524d)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        auto end=8ull+big<uint32_t>();
        if(big<uint32_t>()!=0x41494646)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        uint64_t blockCount=0,bytes=0;
        for(uint64_t pos=12;pos+8<=end;){
            aiff.seekg(pos);auto chunk=big<uint32_t>(),len=big<uint32_t>();
            if(pos+8+len>end)throw MediaError{MF_E_INVALID_FILE_FORMAT};
            if(chunk==0x434f4d4d&&len>=18){
                channels=big<uint16_t>();blockCount=big<uint32_t>();bits=big<uint16_t>();
                auto power=big<uint16_t>();auto mantissa=big<uint64_t>();
                double hz=std::ldexp(double(mantissa),int(power)-16383-63);
                if(hz<1||hz>768000)throw MediaError{MF_E_INVALID_FILE_FORMAT};
                rate=unsigned(hz+.5);
            }else if(chunk==0x53534e44&&len>=8){
                auto skip=big<uint32_t>();
                if(skip>len-8)throw MediaError{MF_E_INVALID_FILE_FORMAT};
                dataOffset=pos+16+skip;bytes=len-8-skip;
            }
            pos+=8ull+len+(len&1);
            if(blockCount&&dataOffset)break;
        }
        length=std::min(bytes,blockCount*channels*(bits/8));
    }
    void openApe(const Str& name){
        int error=0;
        decoder.reset(CreateIAPEDecompress(name.c_str(),&error,true,false,false));
        if(!decoder||error)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        using Info=APE::IAPEDecompress;
        channels=unsigned(decoder->GetInfo(Info::APE_INFO_CHANNELS));
        bits=unsigned(decoder->GetInfo(Info::APE_INFO_BITS_PER_SAMPLE));
        rate=unsigned(decoder->GetInfo(Info::APE_INFO_SAMPLE_RATE));
        floating=(decoder->GetInfo(Info::APE_INFO_FORMAT_FLAGS)&APE_FORMAT_FLAG_FLOATING_POINT)!=0;
        auto count=decoder->GetInfo(Info::APE_DECOMPRESS_TOTAL_BLOCKS);
        if(count<1||count>UINT32_MAX)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        length=uint64_t(count)*decoder->GetInfo(Info::APE_INFO_BLOCK_ALIGN);
    }
    bool fill(uint64_t at){
        first=at/frameBytes*frameBytes;
        auto count=std::min<uint64_t>((length-header.size()-first)/frameBytes,8192);
        if(count==0)return false;
        if(decoder){
            if(cursor!=first&&decoder->Seek(first/frameBytes))return false;
            APE::int64 got=0;
            if(decoder->GetData(buffer.data(),count,&got)||got<=0)return false;
            cached=got*frameBytes;cursor=first+cached;
        }else{
            cached=count*frameBytes;
            aiff.clear();aiff.seekg(dataOffset+first);
            if(!aiff.read(reinterpret_cast<char*>(buffer.data()),cached))return false;
            if(bits==8)for(size_t i=0;i<cached;i++)buffer[i]^=0x80;
            else for(size_t i=0;i<cached;i+=bits/8)std::reverse(buffer.data()+i,buffer.data()+i+bits/8);
        }
        return true;
    }
public:
    PcmStream(const Str& path,bool ape){
        if(ape)openApe(path);else openAiff(path);
        if(!length||length>UINT32_MAX-44||!channels||channels>8||rate<1000||rate>768000||
            (bits!=8&&bits!=16&&bits!=24&&bits!=32))throw MediaError{MF_E_INVALID_FILE_FORMAT};
        frameBytes=channels*(bits/8);if(length%frameBytes)throw MediaError{MF_E_INVALID_FILE_FORMAT};buffer.resize(8192*frameBytes);
        auto word=[&](size_t offset,uint16_t v){memcpy(header.data()+offset,&v,2);};
        auto dword=[&](size_t offset,uint32_t v){memcpy(header.data()+offset,&v,4);};
        memcpy(header.data(),"RIFF",4);dword(4,uint32_t(length+36));memcpy(header.data()+8,"WAVEfmt ",8);
        dword(16,16);word(20,floating?3:1);word(22,uint16_t(channels));dword(24,rate);dword(28,rate*frameBytes);
        word(32,uint16_t(frameBytes));word(34,uint16_t(bits));memcpy(header.data()+36,"data",4);dword(40,uint32_t(length));
        length+=44;
    }
    ULONG STDMETHODCALLTYPE AddRef()override{return ++refs;}
    ULONG STDMETHODCALLTYPE Release()override{auto n=--refs;if(!n)delete this;return n;}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out)override{
        if(!out)return E_POINTER;
        *out=nullptr;if(iid!=IID_IUnknown&&iid!=IID_ISequentialStream&&iid!=IID_IStream)return E_NOINTERFACE;
        *out=static_cast<IStream*>(this);AddRef();return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Read(void* dest,ULONG size,ULONG* result)override try{
        std::scoped_lock lock(guard);ULONG done=0;
        auto output=static_cast<BYTE*>(dest);
        if(!output)return E_POINTER;
        if(result)*result=0;
        while(done<size&&position<length){
            if(position<header.size()){
                auto n=std::min(size-done,ULONG(header.size()-position));
                memcpy(output+done,header.data()+position,n);done+=n;position+=n;continue;
            }
            auto at=position-header.size();
            if((at<first||at>=first+cached)&&!fill(at))return STG_E_READFAULT;
            auto n=std::min({size-done,ULONG(first+cached-at),ULONG(length-position)});
            memcpy(output+done,buffer.data()+(at-first),n);position+=n;done+=n;
        }
        if(result)*result=done;
        return done==size?S_OK:S_FALSE;
    }catch(...){return STG_E_READFAULT;}
    HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER off,DWORD origin,ULARGE_INTEGER* out)override{
        std::scoped_lock lock(guard);
        if(origin>STREAM_SEEK_END)return STG_E_INVALIDFUNCTION;
        auto base=origin==STREAM_SEEK_SET?0:origin==STREAM_SEEK_CUR?position:length;
        if(off.QuadPart< -int64_t(base)||off.QuadPart>int64_t(length-base))return STG_E_INVALIDFUNCTION;
        position=base+off.QuadPart;if(out)out->QuadPart=position;return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Stat(STATSTG* s,DWORD)override{
        if(!s)return E_POINTER;*s={};s->type=STGTY_STREAM;s->cbSize.QuadPart=length;s->grfMode=STGM_READ;return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Write(const void*,ULONG,ULONG*)override{return STG_E_ACCESSDENIED;}
    HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER)override{return STG_E_ACCESSDENIED;}
    HRESULT STDMETHODCALLTYPE CopyTo(IStream*,ULARGE_INTEGER,ULARGE_INTEGER*,ULARGE_INTEGER*)override{return E_NOTIMPL;}
    HRESULT STDMETHODCALLTYPE Commit(DWORD)override{return S_OK;}
    HRESULT STDMETHODCALLTYPE Revert()override{return STG_E_INVALIDFUNCTION;}
    HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD)override{return STG_E_INVALIDFUNCTION;}
    HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD)override{return STG_E_INVALIDFUNCTION;}
    HRESULT STDMETHODCALLTYPE Clone(IStream**)override{return E_NOTIMPL;}
};
}
ComPtr<IMFSourceReader> pcmReader(const Str& path,IMFAttributes* attr,bool ape){
    ComPtr<IStream> source;source.Attach(new PcmStream(path,ape));
    ComPtr<IMFByteStream> stream;
    mfcheck(MFCreateMFByteStreamOnStream(source.Get(),&stream));
    ComPtr<IMFAttributes> attrs;
    if(SUCCEEDED(stream.As(&attrs)))attrs->SetString(MF_BYTESTREAM_CONTENT_TYPE,L"audio/wav");
    ComPtr<IMFSourceReader> result;
    mfcheck(MFCreateSourceReaderFromByteStream(stream.Get(),attr,&result));return result;
}
}
