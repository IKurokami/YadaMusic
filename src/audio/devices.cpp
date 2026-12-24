// SPDX-License-Identifier: GPL-3.0-only
#include "audio/devices.h"
#include <windows.h>
#include <mmdeviceapi.h>
#include <wrl/client.h>
#include <initguid.h>
#include <functiondiscoverykeys_devpkey.h>
#include <algorithm>
#include <atomic>

namespace pm::devices {
using Microsoft::WRL::ComPtr;
namespace {
class Notifications final:public IMMNotificationClient {
    std::atomic<ULONG> refs{1};
    HWND window;
    UINT message;
    HRESULT changed()const{
        // Only post here. WASAPI can hold internal locks during notification.
        PostMessageW(window,message,0,0);
        return S_OK;
    }
public:
    Notifications(HWND w,UINT msg):window(w),message(msg){}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out)override{
        if(!out)return E_POINTER;
        *out=nullptr;
        if(iid!=__uuidof(IUnknown)&&iid!=__uuidof(IMMNotificationClient))return E_NOINTERFACE;
        *out=static_cast<IMMNotificationClient*>(this);
        AddRef();return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef()override{return ++refs;}
    ULONG STDMETHODCALLTYPE Release()override{
        auto n=--refs;
        if(!n)delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR)override{return changed();}
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR)override{return changed();}
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR,DWORD)override{return changed();}
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow,ERole role,LPCWSTR)override{
        return role==eConsole?changed():S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR,const PROPERTYKEY key)override{
        return IsEqualPropertyKey(key,PKEY_Device_FriendlyName)?changed():S_OK;
    }
};
std::wstring endpointId(IMMDevice* device){
    LPWSTR raw{};
    if(FAILED(device->GetId(&raw))||!raw)return {};
    std::unique_ptr<wchar_t,decltype(&CoTaskMemFree)> release(raw,CoTaskMemFree);
    return raw;
}
bool enumerate(IMMDeviceEnumerator* source,EDataFlow flow,List& list){
    ComPtr<IMMDeviceCollection> collection;
    UINT count{};
    if(FAILED(source->EnumAudioEndpoints(flow,DEVICE_STATE_ACTIVE,&collection))||
       FAILED(collection->GetCount(&count)))return false;
    ComPtr<IMMDevice> current;
    if(SUCCEEDED(source->GetDefaultAudioEndpoint(flow,eConsole,&current)))
        list.current=endpointId(current.Get());
    for(UINT i=0;i<count;++i){
        ComPtr<IMMDevice> device;
        if(FAILED(collection->Item(i,&device)))continue;
        Endpoint endpoint{endpointId(device.Get()),{}};
        if(endpoint.id.empty())continue;
        ComPtr<IPropertyStore> store;
        if(SUCCEEDED(device->OpenPropertyStore(STGM_READ,&store))){
            PROPVARIANT value{};
            if(SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName,&value))&&value.vt==VT_LPWSTR&&value.pwszVal)
                endpoint.name=value.pwszVal;
            PropVariantClear(&value);
        }
        if(endpoint.name.empty())endpoint.name=flow==eRender?L"Output":L"Input";
        list.items.push_back(std::move(endpoint));
    }
    std::ranges::sort(list.items,[](auto& a,auto& b){
        return a.name==b.name?a.id<b.id:a.name<b.name;
    });
    // Make identical USB devices distinguishable without exposing opaque IDs.
    for(size_t i=0;i<list.items.size();){
        auto j=i+1;
        while(j<list.items.size()&&list.items[j].name==list.items[i].name)++j;
        if(j>i+1)for(auto k=i;k<j;++k)list.items[k].name+=L" ("+std::to_wstring(k-i+1)+L")";
        i=j;
    }
    return true;
}
}
struct Monitor::Impl {
    ComPtr<IMMDeviceEnumerator> source;
    ComPtr<IMMNotificationClient> listener;
    ~Impl(){
        if(listener)source->UnregisterEndpointNotificationCallback(listener.Get());
    }
};
Monitor::Monitor(void* window,unsigned message):impl(std::make_unique<Impl>()){
    if(FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(&impl->source))))return;
    if(window){
        impl->listener.Attach(new Notifications(static_cast<HWND>(window),message));
        if(FAILED(impl->source->RegisterEndpointNotificationCallback(impl->listener.Get())))
            impl->listener.Reset();
    }
}
Monitor::~Monitor()=default;
bool Monitor::watching()const{return impl->listener!=nullptr;}
Catalog Monitor::scan()const{
    Catalog c;
    c.ready=impl->source&&enumerate(impl->source.Get(),eRender,c.outputs)&&
                           enumerate(impl->source.Get(),eCapture,c.inputs);
    return c;
}
}

