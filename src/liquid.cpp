// SPDX-License-Identifier: GPL-3.0-only
#include "canvas.h"
#include "liquid_vs.h"
#include "liquid_ps.h"

namespace pm {
bool Canvas::drawFlight(const PageFlight& w){
    auto g=optics.gpu.Get();
    auto dst=recording?optics.cacheView.Get():optics.windowView.Get();
    if(!g||!dst||temporary||liquid.unavailable)return false;
    struct alignas(16) Uniform {
        Rect card,pill;
        Color ink;
        float phase,head,tail,weight;
        float sx,sy,px,tear;
        float tension,wave,grip,pressure;
        float verticalScale,pad[3];
    };
    static_assert(sizeof(Uniform)==112);
    if(!liquid.blend){
        D3D11_BUFFER_DESC cb{};
        cb.ByteWidth=sizeof(Uniform);cb.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        D3D11_BLEND_DESC bd{};
        auto& blend=bd.RenderTarget[0];
        blend.BlendEnable=TRUE;blend.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;
        blend.SrcBlend=blend.SrcBlendAlpha=D3D11_BLEND_ONE;
        blend.DestBlend=blend.DestBlendAlpha=D3D11_BLEND_INV_SRC_ALPHA;
        blend.BlendOp=blend.BlendOpAlpha=D3D11_BLEND_OP_ADD;
        if(FAILED(d3->CreateVertexShader(liquid_vs,sizeof(liquid_vs),nullptr,&liquid.vs))||
           FAILED(d3->CreatePixelShader(liquid_ps,sizeof(liquid_ps),nullptr,&liquid.ps))||
           FAILED(d3->CreateBuffer(&cb,nullptr,&liquid.constants))||
           FAILED(d3->CreateBlendState(&bd,&liquid.blend))){
            liquid.unavailable=true;return false;
        }
    }
    float s=dpi/96.f;
    Uniform data{w.card,w.pill,w.ink,w.phase,w.head,w.tail,w.weight,
                 0,0,1.f/s,w.tear,w.tension,w.wave,w.grip,w.pressure,1,{}};
    // The horizon is a separate, texture-free pass, once per frame even
    // when several cards are in flight. A crop is always positive for a page.
    if(w.horizon)data.sx=-1;
    ComPtr<ID3D11Texture2D> snapshot;
    D3D11_BOX source{};
    if(!w.horizon){
        if(!prior.bitmap)return false;
        ComPtr<IDXGISurface> surface;
        if(FAILED(prior.bitmap->GetSurface(&surface))||FAILED(surface.As(&snapshot)))return false;
        // Ratio of the stretched sheet to its undistorted capture.
        if(w.tear>0&&w.tension>0)data.verticalScale=std::max(1.f,w.card.h/std::max(1.f,prior.source.h));
        auto pixels=prior.bitmap->GetPixelSize();
        source={0,0,0,std::min(pixels.width,UINT(std::ceil(prior.source.w*s))),
            std::min(pixels.height,UINT(std::ceil(prior.source.h*s))),1};
        if(source.right<1||source.bottom<1)return false;
        optics.reserve(d3.Get(),source.right,source.bottom,true);
        data.sx=float(source.right)/optics.capacityX;data.sy=float(source.bottom)/optics.capacityY;
    }
    // Only the card and the joining edge need shading. Never capture or tint
    // the desktop outside the two surfaces. All geometry is in logical DIPs.
    float left=std::min(w.card.x,w.pill.x);
    float right=std::max(w.card.r(),w.pill.r());
    Rect area{left,w.pill.y,right-left,std::max(w.card.b(),w.pill.b())-w.pill.y};
    if(w.horizon)area=w.pill.center(w.pill.w*3.35f,w.pill.h*2.35f);
    area=area.inset(-22).intersect({0,0,this->w(),h()});
    if(area.w<1||area.h<1)return false;
    check(dc->EndDraw());
    g->OMSetRenderTargets(0,nullptr,nullptr);
    if(snapshot){
        g->CopySubresourceRegion(optics.copy.Get(),0,0,0,0,snapshot.Get(),0,&source);
        g->GenerateMips(optics.input.Get());
    }
    g->UpdateSubresource(liquid.constants.Get(),0,nullptr,&data,0,0);
    D3D11_VIEWPORT vp{area.x*s,area.y*s,area.w*s,area.h*s,0,1};
    g->RSSetViewports(1,&vp);g->RSSetState(nullptr);
    g->OMSetRenderTargets(1,&dst,nullptr);
    g->OMSetDepthStencilState(nullptr,0);
    g->OMSetBlendState(liquid.blend.Get(),nullptr,~0u);
    g->IASetInputLayout(nullptr);g->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    g->GSSetShader(nullptr,nullptr,0);
    g->VSSetShader(liquid.vs.Get(),nullptr,0);g->PSSetShader(liquid.ps.Get(),nullptr,0);
    g->PSSetConstantBuffers(0,1,liquid.constants.GetAddressOf());
    ID3D11ShaderResourceView* texture=snapshot?optics.input.Get():nullptr;
    g->PSSetShaderResources(0,1,&texture);
    g->PSSetSamplers(0,1,optics.linear.GetAddressOf());
    g->Draw(4,0);
    texture=nullptr;g->PSSetShaderResources(0,1,&texture);
    g->OMSetRenderTargets(0,nullptr,nullptr);g->OMSetBlendState(nullptr,nullptr,~0u);
    dc->BeginDraw();
    return true;
}
}
