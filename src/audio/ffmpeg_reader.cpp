// SPDX-License-Identifier: GPL-3.0-only
// Progressive input and seek preroll adapted from ytm-rs stream.rs and opus.rs.
#include "audio/ffmpeg_reader.h"
#include "audio/stream.h"
#include <cmath>
#include <exception>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libavutil/channel_layout.h>
#include <libavutil/mem.h>
#include <libswresample/swresample.h>
}

namespace pm {
namespace {
constexpr AVRational outputTime{1,Audio::rate};

// An incomplete portable installation must not turn the first decoder
// request into an unhandled MSVC delay-load exception. Resolve the pinned
// package from the executable directory only, on the requesting worker.
bool bundledDecoder(){
    static const bool ready=[]{
        const auto folder=exeDir();
        for(auto name:{L"avutil-61.dll",L"swresample-7.dll",L"avcodec-63.dll",L"avformat-63.dll"}){
            // Keep a process-lifetime reference, like the delay import table.
            if(!LoadLibraryExW((folder/name).c_str(),nullptr,
                LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32))return false;
        }
        return true;
    }();
    return ready;
}

template<auto Free>
struct Release {
    template<class T> void operator()(T* object) const noexcept { Free(&object); }
};
struct ReleaseIO {
    void operator()(AVIOContext* io) const noexcept {
        av_freep(&io->buffer);
        avio_context_free(&io);
    }
};

// Custom AVIO only. FFmpeg sees bytes, never a media URL or an additional protocol.
class Input {
    std::unique_ptr<StreamWindow> window;
    Handle file;
    std::stop_token stop;
    int64_t size,position{};
    std::exception_ptr failure;
    static int read(void* opaque,uint8_t* data,int count) noexcept {
        auto& input=*static_cast<Input*>(opaque);
        if(input.stop.stop_requested())return AVERROR_EXIT;
        if(input.failure)return AVERROR(EIO);
        if(count<=0)return AVERROR(EINVAL);
        if(input.position>=input.size)return AVERROR_EOF;
        try{
            size_t n{};
            if(input.window)n=input.window->read(input.position,{reinterpret_cast<char*>(data),size_t(count)});
            else{
                DWORD bytes{};
                if(!ReadFile(input.file,data,DWORD(count),&bytes,nullptr))return AVERROR(EIO);
                n=bytes;
            }
            input.position+=int64_t(n);
            return n?int(n):AVERROR_EOF;
        }catch(...){
            input.failure=std::current_exception();
            return AVERROR(EIO);
        }
    }
    static int64_t seek(void* opaque,int64_t offset,int whence) noexcept {
        auto& input=*static_cast<Input*>(opaque);
        if(input.stop.stop_requested())return AVERROR_EXIT;
        whence&=~AVSEEK_FORCE;
        if(whence==AVSEEK_SIZE)return input.size;
        int64_t base=0;
        switch(whence){
        case SEEK_SET:break;
        case SEEK_CUR:base=input.position;break;
        case SEEK_END:base=input.size;break;
        default:return AVERROR(EINVAL);
        }
        if(offset < -base||offset>input.size-base)return AVERROR(EINVAL);
        if(!input.window){
            LARGE_INTEGER target{};
            target.QuadPart=base+offset;
            if(!SetFilePointerEx(input.file,target,nullptr,FILE_BEGIN))return AVERROR(EIO);
        }
        return input.position=base+offset;
    }
    void init(){
        constexpr int bufferSize=32768;
        auto buffer=static_cast<uint8_t*>(av_malloc(bufferSize));
        if(!buffer)throw std::bad_alloc();
        io.reset(avio_alloc_context(buffer,bufferSize,0,this,read,nullptr,seek));
        if(!io){av_free(buffer);throw std::bad_alloc();}
    }
public:
    std::unique_ptr<AVIOContext,ReleaseIO> io;
    Input(StreamLease lease,ResolveStream resolve,std::stop_token cancel)
        :window(std::make_unique<StreamWindow>(std::move(lease),std::move(resolve),cancel)),stop(cancel),
         size(int64_t(window->size())){init();}
    Input(const Str& path,std::stop_token cancel):stop(cancel){
        file.reset(CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                               nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr));
        LARGE_INTEGER length{};
        if(file.h==INVALID_HANDLE_VALUE||GetFileType(file)!=FILE_TYPE_DISK||
           !GetFileSizeEx(file,&length)||length.QuadPart<=0)throw MediaError{MF_E_INVALID_FILE_FORMAT};
        size=length.QuadPart;
        init();
    }
    static int interrupted(void* opaque) noexcept {
        return static_cast<Input*>(opaque)->stop.stop_requested();
    }
    void check(int result=0) const {
        if(stop.stop_requested()||result==AVERROR_EXIT)throw MediaError{E_ABORT};
        if(failure)std::rethrow_exception(failure);
        if(result==AVERROR(ENOMEM))throw std::bad_alloc();
        if(result<0)throw MediaError{MF_E_INVALID_FILE_FORMAT,L"This stream could not be decoded"};
    }
};

using Container=std::unique_ptr<AVFormatContext,Release<avformat_close_input>>;
Container readHeader(Input& input){
    static std::once_flag log;
    std::call_once(log,[]{av_log_set_level(AV_LOG_ERROR);});
    auto ctx=avformat_alloc_context();
    if(!ctx)throw std::bad_alloc();
    ctx->pb=input.io.get();
    ctx->flags|=AVFMT_FLAG_CUSTOM_IO;
    ctx->interrupt_callback={Input::interrupted,&input};
    ctx->probesize=64*1024;
    ctx->max_analyze_duration=500000;
    ctx->max_probe_packets=48;
    ctx->max_streams=16;
    ctx->max_index_size=1024*1024;
    ctx->skip_estimate_duration_from_pts=1;
    ctx->io_open=[](AVFormatContext*,AVIOContext**,const char*,int,AVDictionary**){return AVERROR(EPERM);};
    auto result=avformat_open_input(&ctx,nullptr,nullptr,nullptr);
    Container header(ctx);
    input.check(result);
    return header;
}

class AVReader final:public StreamDecoder {
    Input input;
    Container format;
    std::unique_ptr<AVCodecContext,Release<avcodec_free_context>> codec;
    std::unique_ptr<AVFrame,Release<av_frame_free>> frame{av_frame_alloc()};
    std::unique_ptr<AVPacket,Release<av_packet_free>> packet{av_packet_alloc()};
    std::unique_ptr<SwrContext,Release<swr_free>> resampler;
    AVStream* audio{};
    int64_t origin{},skipTo=-1,nextSample=AV_NOPTS_VALUE;
    bool draining{},eof{};
    int sampleRate{},channels{},sampleFormat=AV_SAMPLE_FMT_NONE;

    void openContainer(){
        format=readHeader(input);
        auto ctx=format.get();
        input.check(avformat_find_stream_info(ctx,nullptr));
        const AVCodec* decoder=nullptr;
        int id=av_find_best_stream(ctx,AVMEDIA_TYPE_AUDIO,-1,-1,&decoder,0);
        if(id<0||!decoder)throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE,L"Unsupported audio format"};
        audio=ctx->streams[id];
        for(unsigned i=0;i<ctx->nb_streams;++i)if(ctx->streams[i]!=audio)ctx->streams[i]->discard=AVDISCARD_ALL;
        origin=audio->start_time==AV_NOPTS_VALUE?0:std::max<int64_t>(0,audio->start_time);
        codec.reset(avcodec_alloc_context3(decoder));
        if(!codec)throw std::bad_alloc();
        input.check(avcodec_parameters_to_context(codec.get(),audio->codecpar));
        codec->pkt_timebase=audio->time_base;
        codec->thread_count=1;
        input.check(avcodec_open2(codec.get(),decoder,nullptr));
    }
    void seek(int64_t sample){
        int64_t from=std::max<int64_t>(0,sample-Audio::rate/4);
        int64_t ts=origin+av_rescale_q(from,outputTime,audio->time_base);
        if(from>0){
            auto result=av_seek_frame(format.get(),audio->index,ts,AVSEEK_FLAG_BACKWARD);
            input.check();
            if(result<0)throw MediaError{MF_E_INVALIDREQUEST,L"Seeking is unavailable for this stream"};
            avcodec_flush_buffers(codec.get());
        }
        skipTo=sample;
    }
    bool decode(){
        av_frame_unref(frame.get());
        for(;;){
            input.check();
            int r=avcodec_receive_frame(codec.get(),frame.get());
            if(!r)return true;
            if(r==AVERROR_EOF)return false;
            if(r!=AVERROR(EAGAIN)||draining)input.check(r);
            do{
                av_packet_unref(packet.get());
                r=av_read_frame(format.get(),packet.get());
                if(r==AVERROR_EOF)break;
                input.check(r);
            }while(packet->stream_index!=audio->index);
            draining=r==AVERROR_EOF;
            input.check();
            input.check(avcodec_send_packet(codec.get(),draining?nullptr:packet.get()));
            av_packet_unref(packet.get());
        }
    }
    void configure(){
        if(frame->sample_rate<8000||frame->sample_rate>384000||frame->nb_samples<=0||
           frame->nb_samples>384000||frame->ch_layout.nb_channels<1||frame->ch_layout.nb_channels>8)
            throw MediaError{MF_E_INVALID_FILE_FORMAT};
        if(resampler&&sampleRate==frame->sample_rate&&channels==frame->ch_layout.nb_channels&&sampleFormat==frame->format)
            return;
        sampleRate=frame->sample_rate;channels=frame->ch_layout.nb_channels;sampleFormat=frame->format;
        const AVChannelLayout stereo=AV_CHANNEL_LAYOUT_STEREO;
        SwrContext* converter=nullptr;
        auto result=swr_alloc_set_opts2(&converter,&stereo,AV_SAMPLE_FMT_FLT,Audio::rate,
            &frame->ch_layout,AVSampleFormat(sampleFormat),sampleRate,0,nullptr);
        resampler.reset(converter);
        input.check(result);
        input.check(swr_init(converter));
    }
    void init(AudioInfo& info,int64_t& cursor,double from){
        if(!frame||!packet)throw std::bad_alloc();
        openContainer();
        info.hz=unsigned(codec->sample_rate);
        info.channels=unsigned(codec->ch_layout.nb_channels);
        info.bits=unsigned(std::max(0,codec->bits_per_raw_sample));
        if(audio->duration>0)info.duration=audio->duration*av_q2d(audio->time_base);
        else if(format->duration>0)info.duration=double(format->duration)/AV_TIME_BASE;
        if(!std::isfinite(info.duration)||info.duration<0||info.duration>86400*30)
            throw MediaError{MF_E_INVALID_FILE_FORMAT};
        if(from>0&&std::isfinite(from)){
            from=std::min(from,info.duration>0?std::max(0.,info.duration-.01):86400.*30);
            cursor=int64_t(from*Audio::rate);
            seek(cursor);
        }
    }
public:
    AVReader(StreamLease lease,ResolveStream resolve,std::stop_token stop,AudioInfo& info,
             int64_t& cursor,double from):input(std::move(lease),std::move(resolve),stop){init(info,cursor,from);}
    AVReader(const Str& path,std::stop_token stop,AudioInfo& info,
             int64_t& cursor,double from):input(path,stop){init(info,cursor,from);}
    bool read(std::vector<float>& stereo,size_t& offset) override {
        for(;;){
            if(!eof)eof=!decode();
            if(!eof)configure();
            if(!resampler)return false;
            auto inputFrames=eof?0:frame->nb_samples;
            int capacity=swr_get_out_samples(resampler.get(),inputFrames);
            input.check(capacity);
            if(!capacity)return false;
            if(capacity>Audio::rate*4)throw MediaError{MF_E_INVALID_FILE_FORMAT};
            stereo.resize(size_t(capacity)*2);
            auto buffer=reinterpret_cast<uint8_t*>(stereo.data());
            int count=swr_convert(resampler.get(),&buffer,capacity,eof?nullptr:frame->extended_data,inputFrames);
            input.check(count);
            if(!count){if(eof)return false;continue;}
            stereo.resize(size_t(count)*2);
            offset=0;
            if(skipTo>=0){
                if(nextSample==AV_NOPTS_VALUE){
                    auto ts=frame->best_effort_timestamp;
                    if(ts==AV_NOPTS_VALUE)throw MediaError{MF_E_INVALIDREQUEST,L"This audio has no seek timestamps"};
                    nextSample=av_rescale_q(ts-origin,audio->time_base,outputTime);
                    if(codec->codec_id==AV_CODEC_ID_OPUS&&audio->time_base.num==1&&audio->time_base.den==1000&&
                       codec->initial_padding>0&&nextSample>0&&nextSample<86400ll*30*Audio::rate){
                        constexpr int quantum=Audio::rate/400;
                        int64_t end=nextSample+frame->nb_samples+codec->initial_padding;
                        nextSample+=(end+quantum/2)/quantum*quantum-end;
                    }
                }
                auto skip=std::clamp<int64_t>(skipTo-nextSample,0,count);
                nextSample+=count;
                if(skip==count)continue;
                offset=size_t(skip)*2;
                skipTo=-1;
            }
            return true;
        }
    }
};

struct ReleaseParser {
    void operator()(AVCodecParserContext* p)const noexcept{av_parser_close(p);}
};

// Decodes ADTS AAC HLS segments (visionOS itag 234) using FFmpeg AAC parser + codec.
class HlsReader final:public StreamDecoder {
    HlsWindow window;
    std::stop_token stop;
    std::unique_ptr<AVCodecContext,Release<avcodec_free_context>> codec;
    std::unique_ptr<AVCodecParserContext,ReleaseParser> parser;
    std::unique_ptr<AVFrame,Release<av_frame_free>> frame{av_frame_alloc()};
    std::unique_ptr<AVPacket,Release<av_packet_free>> packet{av_packet_alloc()};
    std::unique_ptr<SwrContext,Release<swr_free>> resampler;
    std::vector<uint8_t> segmentBytes;
    size_t segIndex=0,segOffset=0;
    int64_t skipSamples=0;
    bool draining=false,eof=false;
    int sampleRate=0,channels=0,sampleFormat=AV_SAMPLE_FMT_NONE;

    void configure(){
        if(frame->sample_rate<8000||frame->sample_rate>384000||frame->nb_samples<=0||
           frame->nb_samples>384000||frame->ch_layout.nb_channels<1||frame->ch_layout.nb_channels>8)
            throw MediaError{MF_E_INVALID_FILE_FORMAT};
        if(resampler&&sampleRate==frame->sample_rate&&channels==frame->ch_layout.nb_channels&&sampleFormat==frame->format)
            return;
        sampleRate=frame->sample_rate;channels=frame->ch_layout.nb_channels;sampleFormat=frame->format;
        const AVChannelLayout stereo=AV_CHANNEL_LAYOUT_STEREO;
        SwrContext* converter=nullptr;
        if(swr_alloc_set_opts2(&converter,&stereo,AV_SAMPLE_FMT_FLT,Audio::rate,
            &frame->ch_layout,AVSampleFormat(sampleFormat),sampleRate,0,nullptr)<0){
            swr_free(&converter);throw MediaError{E_FAIL};
        }
        resampler.reset(converter);
        if(swr_init(converter)<0)throw MediaError{E_FAIL};
    }
    bool decode(){
        av_frame_unref(frame.get());
        for(;;){
            if(stop.stop_requested())throw MediaError{E_ABORT};
            int r=avcodec_receive_frame(codec.get(),frame.get());
            if(!r)return true;
            if(r==AVERROR_EOF)return false;
            if(r!=AVERROR(EAGAIN)||draining)throw MediaError{MF_E_INVALID_FILE_FORMAT};

            for(;;){
                if(segOffset>=segmentBytes.size()){
                    if(segIndex<window.segmentCount()){
                        segmentBytes=window.readSegment(segIndex++);
                        segOffset=0;
                    }else{
                        uint8_t* outData=nullptr;int outSize=0;
                        av_parser_parse2(parser.get(),codec.get(),&outData,&outSize,nullptr,0,AV_NOPTS_VALUE,AV_NOPTS_VALUE,0);
                        if(outSize>0){
                            av_packet_unref(packet.get());
                            if(av_new_packet(packet.get(),outSize)<0)throw std::bad_alloc();
                            std::memcpy(packet->data,outData,size_t(outSize));
                            if(avcodec_send_packet(codec.get(),packet.get())<0)throw MediaError{MF_E_INVALID_FILE_FORMAT};
                            av_packet_unref(packet.get());
                            break;
                        }
                        draining=true;
                        avcodec_send_packet(codec.get(),nullptr);
                        break;
                    }
                }
                uint8_t* outData=nullptr;int outSize=0;
                int consumed=av_parser_parse2(parser.get(),codec.get(),&outData,&outSize,
                    segmentBytes.data()+segOffset,int(segmentBytes.size()-segOffset),
                    AV_NOPTS_VALUE,AV_NOPTS_VALUE,0);
                if(consumed<0)throw MediaError{MF_E_INVALID_FILE_FORMAT};
                segOffset+=size_t(consumed);
                if(outSize>0){
                    av_packet_unref(packet.get());
                    if(av_new_packet(packet.get(),outSize)<0)throw std::bad_alloc();
                    std::memcpy(packet->data,outData,size_t(outSize));
                    if(avcodec_send_packet(codec.get(),packet.get())<0)throw MediaError{MF_E_INVALID_FILE_FORMAT};
                    av_packet_unref(packet.get());
                    break;
                }
            }
        }
    }
public:
    HlsReader(StreamLease lease,ResolveStream resolve,std::stop_token st,AudioInfo& info,int64_t& cursor,double from)
        :window(std::move(lease),std::move(resolve),st),stop(st){
        if(!frame||!packet)throw std::bad_alloc();
        const AVCodec* dec=avcodec_find_decoder(AV_CODEC_ID_AAC);
        if(!dec)throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
        codec.reset(avcodec_alloc_context3(dec));
        parser.reset(av_parser_init(AV_CODEC_ID_AAC));
        if(!codec||!parser)throw std::bad_alloc();
        codec->thread_count=1;
        if(avcodec_open2(codec.get(),dec,nullptr)<0)throw MediaError{MF_E_UNSUPPORTED_BYTESTREAM_TYPE};
        info.duration=window.duration();
        if(from>0&&std::isfinite(from)){
            from=std::min(from,info.duration>0?std::max(0.,info.duration-.01):86400.*30);
            cursor=int64_t(from*Audio::rate);
            size_t k=0;
            for(size_t i=0;i<window.segmentCount();++i){
                if(window.segmentStart(i)<=from)k=i;else break;
            }
            segIndex=k;
            skipSamples=int64_t(std::max(0.0,from-window.segmentStart(k))*Audio::rate);
        }
        // Prime first frame to populate AudioInfo sample rate / channels.
        if(!decode())throw MediaError{MF_E_INVALID_FILE_FORMAT};
        configure();
        info.hz=unsigned(sampleRate);
        info.channels=unsigned(channels);
        info.bits=0;
    }
    bool read(std::vector<float>& stereo,size_t& offset) override {
        for(;;){
            if(!frame->nb_samples&&!eof)eof=!decode();
            if(!eof)configure();
            if(!resampler)return false;
            auto inputFrames=eof?0:frame->nb_samples;
            int capacity=swr_get_out_samples(resampler.get(),inputFrames);
            if(capacity<0)throw MediaError{MF_E_INVALID_FILE_FORMAT};
            if(!capacity)return false;
            stereo.resize(size_t(capacity)*2);
            auto buffer=reinterpret_cast<uint8_t*>(stereo.data());
            int count=swr_convert(resampler.get(),&buffer,capacity,eof?nullptr:frame->extended_data,inputFrames);
            av_frame_unref(frame.get());
            if(count<0)throw MediaError{MF_E_INVALID_FILE_FORMAT};
            if(!count){if(eof)return false;continue;}
            stereo.resize(size_t(count)*2);
            offset=0;
            if(skipSamples>0){
                auto skip=std::min<int64_t>(skipSamples,count);
                skipSamples-=skip;
                if(skip==count)continue;
                offset=size_t(skip)*2;
            }
            return true;
        }
    }
};

std::unique_ptr<StreamDecoder> openLease(StreamLease lease,Source& source,AudioInfo& info,
                                          int64_t& cursor,double from,std::stop_token stop){
    if(stop.stop_requested())throw MediaError{E_ABORT};
    if(lease.gainDb)source.gainDb=*lease.gainDb;
    info.duration=lease.seconds;
    if(lease.isHls())return std::make_unique<HlsReader>(std::move(lease),source.resolve,stop,info,cursor,from);
    return std::make_unique<AVReader>(std::move(lease),source.resolve,stop,info,cursor,from);
}

// Decouple a short-lived progressive lease from the output clock. Keep up
// to two seconds of decoded stereo before EQ and crossfade. Playback starts
// with the first packet, and a seek can discard the reserve immediately.
class RenewableReader final:public StreamDecoder {
    std::array<float,2*Audio::rate*2> pcm;
    size_t head{},available{};
    std::mutex mutex;
    std::condition_variable_any changed;
    std::exception_ptr failure;
    bool finished{};
    std::stop_source child;
    std::stop_callback<std::function<void()>> cancel;
    std::jthread worker;

    void pump(std::unique_ptr<StreamDecoder> input,Source source,int64_t next)noexcept{
        auto stop=child.get_token();
        std::exception_ptr error;
        try{
            std::vector<float> frame;
            bool replaced=false;
            while(!stop.stop_requested()){
                size_t offset=0;
                try{
                    if(!input->read(frame,offset))break;
                }catch(const MediaError& e){
                    if(!e.leaseInvalidated||replaced||stop.stop_requested())throw;
                    replaced=true;
                    input.reset();
                    // Resume at the first sample not yet enqueued. The time
                    // at the speakers is earlier and would repeat a phrase.
                    AudioInfo info{};
                    int64_t cursor=0;
                    auto from=std::nextafter(double(next)/Audio::rate,double(next+1));
                    input=openLease(source.resolve(stop),source,info,cursor,from,stop);
                    if(cursor!=next)throw MediaError{MF_E_INVALIDREQUEST};
                    continue;
                }
                while(offset<frame.size()){
                    std::unique_lock lock(mutex);
                    if(!changed.wait(lock,stop,[&]{return available<pcm.size();}))return;
                    auto tail=(head+available)%pcm.size();
                    auto count=std::min({pcm.size()-available,pcm.size()-tail,frame.size()-offset});
                    std::copy_n(frame.data()+offset,count,pcm.data()+tail);
                    available+=count;offset+=count;next+=int64_t(count/2);
                    lock.unlock();changed.notify_one();
                }
            }
        }catch(...){error=std::current_exception();}
        std::scoped_lock lock(mutex);
        failure=error;finished=true;changed.notify_all();
    }
public:
    RenewableReader(StreamLease lease,Source& source,AudioInfo& info,int64_t& cursor,
                    double from,std::stop_token parent)
        :cancel(parent,[this]{child.request_stop();}){
        auto input=openLease(std::move(lease),source,info,cursor,from,child.get_token());
        worker=std::jthread(&RenewableReader::pump,this,std::move(input),source,cursor);
    }
    ~RenewableReader(){child.request_stop();}
    bool read(std::vector<float>& stereo,size_t& offset)override{
        auto stop=child.get_token();
        std::unique_lock lock(mutex);
        changed.wait(lock,stop,[&]{return available||finished;});
        if(stop.stop_requested())throw MediaError{E_ABORT};
        if(!available){
            if(failure)std::rethrow_exception(failure);
            return false;
        }
        auto count=std::min({available,pcm.size()-head,size_t(4096)});
        stereo.assign(pcm.data()+head,pcm.data()+head+count);
        offset=0;head=(head+count)%pcm.size();available-=count;
        lock.unlock();changed.notify_one();
        return true;
    }
};
}

// Inspect the container on a file worker. No stream analysis or PCM decoding.
std::vector<Str> embeddedLyrics(const Str& path,std::stop_token stop)try{
    if(path.size()<4||path[1]!=L':'||path.contains(L"://")||stop.stop_requested())return {};
    if(!bundledDecoder())return {};
    Input file(path,stop);
    auto header=readHeader(file);
    std::vector<Str> values;
    size_t left=2*1024*1024;
    auto collect=[&](AVDictionary* tags){
        const AVDictionaryEntry* tag=nullptr;
        while(!stop.stop_requested()&&values.size()<12&&(tag=av_dict_get(tags,"",tag,AV_DICT_IGNORE_SUFFIX))){
            if(!tag->value||!tag->key||strlen(tag->key)>80)continue;
            auto name=lower(wide(tag->key));
            if(name!=L"lyrics"&&!name.starts_with(L"lyrics-")&&name!=L"uslt"&&
               name!=L"unsyncedlyrics"&&name!=L"syncedlyrics"&&name!=L"unsynced lyrics")continue;
            auto size=strnlen(tag->value,left+1);
            if(!size||size>left)continue;
            values.push_back(wide(std::string_view(tag->value,size)));
            left-=size;
        }
    };
    collect(header->metadata);
    for(unsigned i=0;i<header->nb_streams;++i){
        auto stream=header->streams[i];
        if(stream->codecpar->codec_type==AVMEDIA_TYPE_AUDIO)collect(stream->metadata);
    }
    return values;
}catch(const MediaError&){return {};}

std::unique_ptr<StreamDecoder> StreamDecoder::tryFile(const Str& path,AudioInfo& info,int64_t& cursor,
                                                     double from,std::stop_token stop){
    // Use the already linked decoder for regular local music files. Keep
    // URL handling, authorization and network access on the stream path.
    if(path.size()<4||path[1]!=L':'||path.contains(L"://"))return {};
    auto ext=fs::path(path).extension().wstring();
    // lazer stores audio by content hash, without a filename extension.
    if(!ext.empty()&&_wcsicmp(ext.c_str(),L".ogg")&&_wcsicmp(ext.c_str(),L".m4a")&&
       _wcsicmp(ext.c_str(),L".mp3")&&_wcsicmp(ext.c_str(),L".flac"))return {};
    if(stop.stop_requested())throw MediaError{E_ABORT};
    if(!bundledDecoder())return {};
    try{
        return std::make_unique<AVReader>(path,stop,info,cursor,from);
    }catch(const MediaError&){
        if(stop.stop_requested())throw;
        // Preserve the native reader for unsupported files or seek tables.
        info={};cursor=0;return {};
    }
}

std::unique_ptr<StreamDecoder> StreamDecoder::open(Source& source,AudioInfo& info,int64_t& cursor,
                                                   double from,std::stop_token stop){
    if(stop.stop_requested())throw MediaError{E_ABORT};
    if(!bundledDecoder())throw MediaError{HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND)};
    auto lease=source.resolve?source.resolve(stop):StreamLease{source.path};
    if(source.resolve&&lease.onRefused&&!lease.isHls()){
        try{return std::make_unique<RenewableReader>(std::move(lease),source,info,cursor,from,stop);}
        catch(const MediaError& e){
            // Expiry during initial probing or a seek precedes the read
            // loop. Accept only a provider-invalidated lease, once.
            if(!e.leaseInvalidated||stop.stop_requested())throw;
            lease=source.resolve(stop);
            info={};cursor=0;
        }
    }
    return openLease(std::move(lease),source,info,cursor,from,stop);
}
}
