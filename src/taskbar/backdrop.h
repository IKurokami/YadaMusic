// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.ui.composition.interop.h>
#include <windows.graphics.effects.interop.h>
#include <d2d1_1.h>
#pragma comment(lib,"dxguid.lib")
#include <dispatcherqueue.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#pragma comment(lib,"CoreMessaging.lib")

namespace pm::taskbar {
namespace composition=winrt::Windows::UI::Composition;
namespace systemUI=winrt::Windows::System;
namespace interop=ABI::Windows::UI::Composition;
namespace fx=winrt::Windows::Graphics::Effects;
namespace abiFx=ABI::Windows::Graphics::Effects;
// Source-in is evaluated by Windows Composition on the GPU. A backdrop
// brush cannot be passed directly to CompositionMaskBrush.Source.
struct GlassMask:winrt::implements<GlassMask,fx::IGraphicsEffect,fx::IGraphicsEffectSource,
                                         abiFx::IGraphicsEffectD2D1Interop>{
    winrt::hstring label{L"PlayerGlass"};
    winrt::hstring Name()const{return label;}
    void Name(winrt::hstring const& value){label=value;}
    HRESULT __stdcall GetEffectId(GUID* id)noexcept override{*id=CLSID_D2D1Composite;return S_OK;}
    HRESULT __stdcall GetNamedPropertyMapping(LPCWSTR,UINT*,abiFx::GRAPHICS_EFFECT_PROPERTY_MAPPING*)noexcept override{
        return E_INVALIDARG;
    }
    HRESULT __stdcall GetPropertyCount(UINT* count)noexcept override{*count=1;return S_OK;}
    HRESULT __stdcall GetProperty(UINT index,ABI::Windows::Foundation::IPropertyValue** value)noexcept override{
        if(index)return E_INVALIDARG;
        try{
            auto mode=winrt::Windows::Foundation::PropertyValue::CreateUInt32(D2D1_COMPOSITE_MODE_SOURCE_IN);
            *value=reinterpret_cast<ABI::Windows::Foundation::IPropertyValue*>(
                winrt::detach_abi(mode.as<winrt::Windows::Foundation::IPropertyValue>()));
            return S_OK;
        }catch(...){return winrt::to_hresult();}
    }
    HRESULT __stdcall GetSourceCount(UINT* count)noexcept override{*count=2;return S_OK;}
    HRESULT __stdcall GetSource(UINT index,abiFx::IGraphicsEffectSource** value)noexcept override{
        if(index>1)return E_INVALIDARG;
        try{
            composition::CompositionEffectSourceParameter source(index?L"Desktop":L"Mask");
            *value=reinterpret_cast<abiFx::IGraphicsEffectSource*>(winrt::detach_abi(source.as<fx::IGraphicsEffectSource>()));
            return S_OK;
        }catch(...){return winrt::to_hresult();}
    }
};

// One dispatcher per app UI thread. Borrow an existing queue if the host
// already has one. Release the compositor before the WinRT apartment exits.
struct DesktopHost {
    static inline thread_local DesktopHost* current{};
    systemUI::DispatcherQueueController controller{nullptr};
    composition::Compositor compositor{nullptr};
    DesktopHost(){current=this;}
    ~DesktopHost(){
        current=nullptr;
        try{
            if(compositor)compositor.Close();
            if(controller)controller.ShutdownQueueAsync();
        }catch(...){}
    }
    composition::Compositor get(){
        if(!compositor){
            if(!systemUI::DispatcherQueue::GetForCurrentThread()){
                DispatcherQueueOptions options{sizeof(options),DQTYPE_THREAD_CURRENT,DQTAT_COM_NONE};
                winrt::check_hresult(CreateDispatcherQueueController(options,
                    reinterpret_cast<PDISPATCHERQUEUECONTROLLER*>(winrt::put_abi(controller))));
            }
            compositor=composition::Compositor();
        }
        return compositor;
    }
};
struct DesktopBackdrop {
    composition::Desktop::DesktopWindowTarget target{nullptr};
    HRESULT status{S_FALSE};
    void clear()noexcept{
        if(!target)return;
        try{target.Root(nullptr);target.Close();}catch(...){}
        target=nullptr;
    }
    ~DesktopBackdrop(){clear();}
    bool attach(HWND window,IDXGISwapChain1* chain,UINT width,UINT height)noexcept{
        if(!DesktopHost::current)return false;
        try{
            BOOL on=TRUE;
            winrt::check_hresult(DwmSetWindowAttribute(window,DWMWA_USE_HOSTBACKDROPBRUSH,&on,sizeof(on)));
            auto compositor=DesktopHost::current->get();
            // Reuse the alpha channel from the player for the desktop mask.
            // Windows owns the live backdrop. No desktop texture is copied
            // into app memory or sent to the taskbar process.
            composition::ICompositionSurface surface{nullptr};
            winrt::check_hresult(compositor.as<interop::ICompositorInterop>()->CreateCompositionSurfaceForSwapChain(
                chain,reinterpret_cast<interop::ICompositionSurface**>(winrt::put_abi(surface))));
            auto player=compositor.CreateSurfaceBrush(surface);
            player.Stretch(composition::CompositionStretch::Fill);
            auto glass=compositor.CreateEffectFactory(winrt::make<GlassMask>()).CreateBrush();
            glass.SetSourceParameter(L"Desktop",compositor.CreateHostBackdropBrush());
            glass.SetSourceParameter(L"Mask",player);
            auto root=compositor.CreateContainerVisual();
            root.Size({float(width),float(height)});
            auto append=[&](const composition::CompositionBrush& brush){
                auto layer=compositor.CreateSpriteVisual();
                layer.Size(root.Size());layer.Brush(brush);
                root.Children().InsertAtTop(layer);
            };
            append(glass);append(player);
            winrt::check_hresult(compositor.as<interop::Desktop::ICompositorDesktopInterop>()->CreateDesktopWindowTarget(
                window,TRUE,reinterpret_cast<interop::Desktop::IDesktopWindowTarget**>(winrt::put_abi(target))));
            target.Root(root);
            status=S_OK;return true;
        }catch(...){
            status=winrt::to_hresult();clear();
            BOOL off=FALSE;
            DwmSetWindowAttribute(window,DWMWA_USE_HOSTBACKDROPBRUSH,&off,sizeof(off));
            return false;
        }
    }
};
}
