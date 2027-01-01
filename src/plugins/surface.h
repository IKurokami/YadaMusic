// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include "../../plugins/sdk/yada_surface.h"
#include <stop_token>
#include <cstring>

namespace pm::plugins {
// One render worker, one outstanding request. Only the mapping and three
// synchronization handles are inherited. No filenames appear on the command line.
class Surface {
    Handle process,mapping,request,reply;
    YadaSurfaceV1* data{};
    bool ready{};
    size_t bytes{};
    bool wait(std::stop_token stop,DWORD timeout){
        HANDLE handles[]={reply.h,process.h};
        auto start=GetTickCount64();
        do{
            if(stop.stop_requested())return false;
            auto result=WaitForMultipleObjects(2,handles,FALSE,100);
            if(result==WAIT_OBJECT_0)return data->ok!=0;
            if(result!=WAIT_TIMEOUT)return false;
        }while(GetTickCount64()-start<timeout);
        return false;
    }
public:
    Surface()=default;
    Surface(const Surface&)=delete;
    Surface& operator=(const Surface&)=delete;
    ~Surface(){
        if(process.h){
            if(ready){data->command=YadaSurfaceV1::Close;SetEvent(request);}
            if(WaitForSingleObject(process,ready?2000:0)==WAIT_TIMEOUT){
                TerminateProcess(process,1);
                WaitForSingleObject(process,2000);
            }
        }
        if(data)UnmapViewOfFile(data);
    }
    bool open(const fs::path& worker,std::string_view chart,std::string_view background,
              UINT width,UINT height,std::stop_token stop={}){
        if(worker.empty()||!worker.is_absolute()||data||stop.stop_requested()||
           chart.size()>=YadaSurfaceV1::maxPath||background.size()>=YadaSurfaceV1::maxPath||
           !width||!height||width>8192||height>8192||uint64_t(width)*height>(32u<<20))return false;
        bytes=size_t(width)*height*4;
        SECURITY_ATTRIBUTES attributes{sizeof(attributes),nullptr,TRUE};
        mapping.reset(CreateFileMappingW(INVALID_HANDLE_VALUE,&attributes,PAGE_READWRITE,0,DWORD(sizeof(*data)+bytes),nullptr));
        request.reset(CreateEventW(&attributes,FALSE,FALSE,nullptr));
        reply.reset(CreateEventW(&attributes,FALSE,FALSE,nullptr));
        Handle parent;
        if(!mapping.h||!request.h||!reply.h||!DuplicateHandle(GetCurrentProcess(),GetCurrentProcess(),
            GetCurrentProcess(),&parent.h,SYNCHRONIZE,TRUE,0))return false;
        data=static_cast<YadaSurfaceV1*>(MapViewOfFile(mapping,FILE_MAP_READ|FILE_MAP_WRITE,0,0,0));
        if(!data)return false;
        data->abi=YadaSurfaceV1::version;data->width=width;data->height=height;
        data->command=YadaSurfaceV1::Open;
        if(!chart.empty())std::memcpy(data->chart,chart.data(),chart.size());
        if(!background.empty())std::memcpy(data->background,background.data(),background.size());
        HANDLE handles[]={mapping.h,request.h,reply.h,parent.h};
        STARTUPINFOEXW startup{};
        startup.StartupInfo.cb=sizeof(startup);
        SIZE_T size{};
        InitializeProcThreadAttributeList(nullptr,1,0,&size);
        std::vector<unsigned char> buffer(size);
        startup.lpAttributeList=reinterpret_cast<PPROC_THREAD_ATTRIBUTE_LIST>(buffer.data());
        if(!InitializeProcThreadAttributeList(startup.lpAttributeList,1,0,&size))return false;
        struct Reset {
            PPROC_THREAD_ATTRIBUTE_LIST list;
            ~Reset(){DeleteProcThreadAttributeList(list);}
        } reset{startup.lpAttributeList};
        if(!UpdateProcThreadAttribute(startup.lpAttributeList,0,PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                                      handles,sizeof(handles),nullptr,nullptr))return false;
        Str command=L"\""+worker.wstring()+L"\"";
        for(auto h:handles)command+=L" "+std::to_wstring(reinterpret_cast<uintptr_t>(h));
        PROCESS_INFORMATION child{};
        if(!CreateProcessW(worker.c_str(),command.data(),nullptr,nullptr,TRUE,
             EXTENDED_STARTUPINFO_PRESENT|CREATE_NO_WINDOW,nullptr,worker.parent_path().c_str(),
             &startup.StartupInfo,&child))return false;
        process.reset(child.hProcess);
        CloseHandle(child.hThread);
        for(auto h:handles)SetHandleInformation(h,HANDLE_FLAG_INHERIT,0);
        ready=wait(stop,30000);
        return ready;
    }
    bool render(double timeMs,void* pixels,size_t size,std::stop_token stop={}){
        if(!ready||!pixels||size!=bytes||stop.stop_requested())return false;
        data->command=YadaSurfaceV1::Frame;data->timeMs=timeMs;data->ok=0;
        if(!SetEvent(request)||!wait(stop,8000)){ready=false;return false;}
        std::memcpy(pixels,data+1,bytes);
        return true;
    }
};
}
