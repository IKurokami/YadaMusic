// SPDX-License-Identifier: GPL-3.0-only
#include "audio/vocals.h"
#include "audio/speed.h"
#include <deque>
#include <condition_variable>
#include <thread>
#include <cmath>
#include <algorithm>

namespace pm::vocals {
namespace {
using namespace std::chrono_literals;
struct Handle {
    HANDLE h{};
    Handle()=default;
    Handle(const Handle&)=delete;
    void close(){if(h&&h!=INVALID_HANDLE_VALUE)CloseHandle(h);h=nullptr;}
    ~Handle(){close();}
};
void ensure(bool ok){if(!ok)throw Status::EngineError;}
struct Attributes {
    std::vector<BYTE> storage;
    LPPROC_THREAD_ATTRIBUTE_LIST list{};
    Attributes(){
        SIZE_T bytes{};
        InitializeProcThreadAttributeList(nullptr,1,0,&bytes);
        storage.resize(bytes);
        list=reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(storage.data());
        ensure(InitializeProcThreadAttributeList(list,1,0,&bytes));
    }
    ~Attributes(){DeleteProcThreadAttributeList(list);}
};
struct Child {
    Handle process,input,output,job;
    std::mutex lock;
    std::condition_variable_any cv;
    std::chrono::steady_clock::time_point until{};
    std::jthread timer;
    ~Child(){
        if(timer.joinable()){timer.request_stop();timer.join();}
        input.close();
        job.close();
        if(process.h)WaitForSingleObject(process.h,1500);
    }
    void deadline(int seconds){
        std::lock_guard guard(lock);
        until=seconds?std::chrono::steady_clock::now()+std::chrono::seconds(seconds):std::chrono::steady_clock::time_point::max();
        cv.notify_one();
    }
    void transfer(void* data,size_t length,bool send){
        auto bytes=static_cast<BYTE*>(data);
        while(length){
            DWORD count{};
            ensure((send?WriteFile(input.h,bytes,DWORD(length),&count,nullptr):
                        ReadFile(output.h,bytes,DWORD(length),&count,nullptr))&&count>0);
            bytes+=count;length-=count;
        }
    }
    void launch(const fs::path& dir,Mode mode,bool cpu,std::stop_token stop){
        wchar_t module[32768]{};
        auto n=GetModuleFileNameW(nullptr,module,32768);
        ensure(n&&n<32768);
        auto exe=fs::path(module).parent_path()/L"YadaSing.exe";
        auto args=L"\""+exe.wstring()+L"\" \""+dir.wstring()+
            (mode==Mode::Lead?L"\" kara_2 ":L"\" kim_vocal_2 ")+(cpu?L"cpu":L"gpu");
        SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
        Handle read,write,errors;
        ensure(CreatePipe(&read.h,&input.h,&sa,65536)&&CreatePipe(&output.h,&write.h,&sa,65536));
        errors.h=CreateFileW(L"NUL",GENERIC_WRITE,FILE_SHARE_WRITE|FILE_SHARE_READ,&sa,OPEN_EXISTING,0,nullptr);
        ensure(errors.h!=INVALID_HANDLE_VALUE);
        STARTUPINFOEXW si{};si.StartupInfo.cb=sizeof(si);
        si.StartupInfo.dwFlags=STARTF_USESTDHANDLES;
        si.StartupInfo.hStdInput=read.h;si.StartupInfo.hStdOutput=write.h;si.StartupInfo.hStdError=errors.h;
        Attributes attrs;si.lpAttributeList=attrs.list;
        HANDLE allowed[]={read.h,write.h,errors.h};
        ensure(UpdateProcThreadAttribute(attrs.list,0,PROC_THREAD_ATTRIBUTE_HANDLE_LIST,allowed,sizeof(allowed),nullptr,nullptr));
        job.h=CreateJobObjectW(nullptr,nullptr);
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        ensure(job.h&&SetInformationJobObject(job.h,JobObjectExtendedLimitInformation,&limits,sizeof(limits)));
        PROCESS_INFORMATION pi{};
        ensure(CreateProcessW(exe.c_str(),args.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW|CREATE_SUSPENDED|
               EXTENDED_STARTUPINFO_PRESENT|BELOW_NORMAL_PRIORITY_CLASS,nullptr,exe.parent_path().c_str(),&si.StartupInfo,&pi));
        process.h=pi.hProcess;Handle thread;thread.h=pi.hThread;
        if(!AssignProcessToJobObject(job.h,process.h)||ResumeThread(thread.h)==DWORD(-1)){
            TerminateProcess(process.h,1);throw Status::EngineError;
        }
        read.close();write.close();
        deadline(240);
        timer=std::jthread([this,stop](std::stop_token quit){
            std::stop_callback notify(stop,[this]{std::lock_guard guard(lock);cv.notify_one();});
            std::unique_lock guard(lock);
            while(!quit.stop_requested()){
                if(stop.stop_requested()||std::chrono::steady_clock::now()>=until){
                    TerminateJobObject(job.h,1);break;
                }
                auto target=until;
                cv.wait_until(guard,quit,target,[&]{return stop.stop_requested()||until!=target;});
            }
        });
        char version[]="YS01",reply{};
        transfer(version,4,true);transfer(&reply,1,false);
        if(reply=='D')throw Status::DownloadError;
        ensure(reply=='R');
        deadline(0);
    }
    void separate(Segment& seg){
        deadline(45);
        transfer(seg.pcm.data(),frames*8,true);
        seg.voice.resize(2*frames);
        transfer(seg.voice.data(),frames*8,false);
        deadline(0);
        std::vector<float>().swap(seg.pcm);
        seg.done.store(true,std::memory_order_release);
    }
};
}
struct Engine::Impl {
    fs::path root;
    std::function<void()> notify;
    std::mutex mutex;
    std::condition_variable_any cv;
    std::deque<std::weak_ptr<Segment>> jobs;
    std::atomic<Status> state{Status::Off};
    std::atomic<unsigned> epoch{};
    Mode selected{};
    std::stop_source interrupt;
    std::jthread thread;
    Impl(fs::path path,std::function<void()> cb):root(std::move(path)),notify(std::move(cb)){}
    ~Impl(){
        thread.request_stop();interrupt.request_stop();cv.notify_all();
        if(thread.joinable())thread.join();
    }
    void report(unsigned version,Status s){
        std::lock_guard guard(mutex);
        if(version!=epoch)return;
        state=s;if(notify)notify();
    }
    void loop(std::stop_token quit){
        unsigned seen{};
        while(!quit.stop_requested()){
            std::unique_lock lock(mutex);
            cv.wait(lock,quit,[&]{return epoch!=seen;});
            if(quit.stop_requested())return;
            seen=epoch;
            auto mode=selected;auto stop=interrupt.get_token();
            lock.unlock();
            if(mode==Mode::Off)continue;
            std::shared_ptr<Segment> current;
            for(bool cpu:{false,true}){
                if(stop.stop_requested())break;
                try{
                    std::unique_ptr<Child> child;
                    bool init=true;
                    while(!stop.stop_requested()){
                        if(!init&&!current){
                            std::unique_lock queue(mutex);
                            auto ready=[&]{return stop.stop_requested()||!jobs.empty();};
                            if(child&&!cv.wait_for(queue,quit,60s,ready)){
                                queue.unlock();child.reset();continue;
                            }
                            cv.wait(queue,quit,ready);
                            if(stop.stop_requested()||quit.stop_requested())break;
                            current=jobs.front().lock();jobs.pop_front();
                            if(!current||current->cancel){current.reset();continue;}
                        }
                        if(!child){
                            child=std::make_unique<Child>();
                            child->launch(root,mode,cpu,stop);
                            report(seen,cpu?Status::Cpu:Status::Ready);
                            init=false;
                        }
                        if(current){child->separate(*current);current.reset();}
                    }
                    break;
                }catch(Status failure){
                    if(failure==Status::DownloadError||cpu){report(seen,failure);break;}
                }catch(...){report(seen,Status::EngineError);break;}
            }
        }
    }
};
Engine::Engine(fs::path root,std::function<void()> cb):impl(std::make_unique<Impl>(std::move(root),std::move(cb))){}
Engine::~Engine()=default;
void Engine::select(Mode value){
    auto& i=*impl;
    std::lock_guard guard(i.mutex);
    if(i.selected==value&&!failed(i.state))return;
    if(!i.thread.joinable())i.thread=std::jthread([&i](std::stop_token quit){i.loop(quit);});
    i.interrupt.request_stop();i.interrupt=std::stop_source{};
    i.jobs.clear();i.selected=value;
    i.state=value==Mode::Off?Status::Off:Status::Preparing;
    ++i.epoch;i.cv.notify_one();
}
Status Engine::status()const{return impl->state;}
unsigned Engine::session()const{
    auto version=impl->epoch.load();
    auto state=status();
    return state==Status::Ready||state==Status::Cpu?version:0;
}
bool Engine::submit(const std::shared_ptr<Segment>& job,unsigned version){
    std::lock_guard guard(impl->mutex);
    if(!version||session()!=version)return false;
    std::erase_if(impl->jobs,[](auto& weak){return weak.expired();});
    if(impl->jobs.size()>=10)return false;
    impl->jobs.emplace_back(job);impl->cv.notify_one();return true;
}


void Track::clear(){
    for(auto& segment:windows)segment->cancel=true;
    windows.clear();epoch=0;next=0;wet=0;tail=pendingEnd=false;
}
void Track::append(Engine& engine,const float* pcm,unsigned count,int64_t start){
    auto segment=std::make_shared<Segment>();
    segment->pcm.resize(2*frames);
    std::copy_n(pcm,count*2,segment->pcm.begin());
    segment->count=count;segment->start=start;
    if(!engine.submit(segment,epoch))return;
    windows.push_back(std::move(segment));
    next=start+step;
    if(count<frames)tail=true;
}
void Track::cue(Engine& engine,const std::vector<float>& pcm){
    if(epoch!=engine.session())clear();
    if(!epoch)epoch=engine.session();
    if(!epoch||tail||pcm.empty()||windows.size()>=4)return;
    auto size=int64_t(pcm.size()/2);
    if(next>=size){tail=true;return;}
    append(engine,pcm.data()+2*next,unsigned(std::min<int64_t>(frames,size-next)),next);
    if(!windows.empty()&&windows.back()->start+frames>=size)tail=true;
}
void Track::prepare(Engine& engine,PlaybackReader& reader,bool incoming){
    if(epoch!=engine.session())clear();
    if(!epoch){epoch=engine.session();next=reader.cursor;}
    if(!epoch)return;
    auto at=reader.cursor;
    while(!windows.empty()&&windows.front()->start+frames<=at){
        windows.front()->cancel=true;windows.erase(windows.begin());
    }
    if(tail||windows.size()>=4)return;
    // Reuse the exact pre-speed PCM and replay it through the same reader.
    // A seek destroys this reader and its jobs. No second URL or decoder.
    auto& pcm=reader.preview;
    auto& offset=reader.previewOffset;
    if(offset>=frames*2){
        pcm.erase(pcm.begin(),pcm.begin()+offset);offset=0;
    }
    auto available=(pcm.size()-offset)/2;
    if(!pendingEnd&&available<frames+step*2){
        // A remote upcoming track already has a buffered intro. Never
        // extend its network request on behalf of a background deck.
        bool remote=reader.source.resolve||reader.source.path.starts_with(L"https://")||
                    reader.source.path.starts_with(L"http://");
        if(!incoming||!remote){
            constexpr unsigned chunk=8192;
            auto start=pcm.size();
            if(!pcm.capacity())pcm.reserve(2*(frames*2+step*2+chunk));
            pcm.resize(start+2*chunk);
            unsigned read=reader.Reader::pull(pcm.data()+start,chunk);
            reader.cursor-=read;
            pcm.resize(start+2*read);
            pendingEnd=read<chunk;
            available+=read;
        }
    }
    if(!available)return;
    if(next<at)next=at;
    auto ahead=next-at;
    if(ahead>=int64_t(available))return;
    auto n=unsigned(std::min<size_t>(frames,available-size_t(ahead)));
    if(n==frames||pendingEnd)append(engine,pcm.data()+offset+2*ahead,n,next);
}
float Track::sample(int64_t frame,int channel)const{
    float v=0,weight=0;
    for(auto& p:windows){
        auto i=frame-p->start;
        if(i<0||i>=p->count||!p->done.load(std::memory_order_acquire))continue;
        float w=std::clamp(float(std::min<int64_t>(i+1,p->count-i))/overlap,0.f,1.f);
        w=w*w*(3-2*w);
        v+=w*p->voice[2*i+channel];weight+=w;
    }
    return weight>0?v/weight:0;
}
void Track::apply(float* pcm,unsigned n,int64_t start,float depth){
    if(windows.empty())return;
    int64_t last=start;
    for(auto& w:windows)if(w->done&&w->start<=start)last=std::max(last,w->start+w->count);
    for(unsigned i=0;i<n;++i){
        // Ramp over 20 ms. If inference falls behind, return to the mix
        // before exhausting the final ready window.
        float target=std::min(depth,std::clamp(float(last-start-i)/960,0.f,1.f));
        wet+=std::clamp(target-wet,-1.f/960,1.f/960);
        if(wet>0)for(int c=0;c<2;++c)pcm[2*i+c]-=wet*sample(start+i,c);
    }
}
}
