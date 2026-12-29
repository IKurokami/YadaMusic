// SPDX-License-Identifier: GPL-3.0-only
#include "canvas.h"
#include "starship.h"
#include "wing_flight.h"
#include "stardust_vs.h"
#include "stardust_ps.h"

namespace pm {
namespace {
constexpr unsigned cards=768;
using Row=std::array<float,4>;
// Mirrors the HLSL cbuffer. Positions are in DIPs relative to the scroll
// viewport. Only the two texture transforms depend on the backing pixels.
struct alignas(16) Flight {
    Row extent,orbit,timing,theme,craft,course,oldMap,newMap,corners;
    Color border;
    Rect photo[cards];
};
static_assert(sizeof(Flight)==(10+cards)*16);

Row textureMap(Canvas::Pane& pane,ID3D11Device* device,Rect origin,Rect view,float scale){
    if(!pane.bitmap)return {};
    if(!pane.sample){
        ComPtr<IDXGISurface> surface;
        ComPtr<ID3D11Texture2D> texture;
        if(FAILED(pane.bitmap->GetSurface(&surface))||FAILED(surface.As(&texture))||
           FAILED(device->CreateShaderResourceView(texture.Get(),nullptr,&pane.sample)))return {};
    }
    auto pixels=pane.bitmap->GetPixelSize();
    return {view.x-origin.x,view.y-origin.y,scale/pixels.width,scale/pixels.height};
}
}

// Draw the atmosphere, the dissolving covers, then all stars in one instanced
// call. Direct2D owns both page textures. There is no image upload or readback.
void Canvas::aircraft(float x,float y,float scale,float turn,float bank,float time,float open,float phase,float alpha){
    if(!dc||scale<.001f||alpha<.001f)return;
    if(d3&&!temporary&&!dust.unavailable){
        if(!dust.ship){
            auto model=std::make_shared<Starship>();
            if(model->init(d3.Get(),software))dust.ship=std::move(model);
            else dust.unavailable=true;
        }
        if(dust.ship)if(auto bitmap=dust.ship->view(dc.Get())){
            ComPtr<ID3D11DeviceContext> gpu;
            d3->GetImmediateContext(&gpu);
            check(dc->EndDraw());
            dust.ship->render(gpu.Get(),time,phase,open,bank);
            dc->BeginDraw();
            D2D1_MATRIX_3X2_F base;
            dc->GetTransform(&base);
            dc->SetTransform(D2D1::Matrix3x2F::Rotation(-turn*57.29578f,{x,y})*base);
            auto r=D2D1::RectF(x-128*scale,y-64*scale,x+128*scale,y+64*scale);
            dc->DrawBitmap(bitmap,r,alpha,D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
            dc->SetTransform(base);
            return;
        }
    }
    Starship::silhouette(dc.Get(),x,y,scale,turn);
}

bool Canvas::stardust(const Stardust& f,Pane& previous,groups::Corners corners){
    auto g=optics.gpu.Get();
    auto dst=recording?optics.cacheView.Get():optics.windowView.Get();
    if(!g||!dst||temporary||dust.unavailable)return false;
    if(!dust.blend){
        D3D11_BUFFER_DESC cb{};
        cb.ByteWidth=sizeof(Flight);cb.Usage=D3D11_USAGE_DYNAMIC;
        cb.BindFlags=D3D11_BIND_CONSTANT_BUFFER;cb.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;
        D3D11_BLEND_DESC bd{};
        auto& color=bd.RenderTarget[0];
        color.BlendEnable=TRUE; color.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;
        color.SrcBlend=color.SrcBlendAlpha=D3D11_BLEND_ONE;
        color.DestBlend=color.DestBlendAlpha=D3D11_BLEND_INV_SRC_ALPHA;
        color.BlendOp=color.BlendOpAlpha=D3D11_BLEND_OP_ADD;
        if(FAILED(d3->CreateVertexShader(stardust_vs,sizeof(stardust_vs),nullptr,&dust.vs))||
           FAILED(d3->CreatePixelShader(stardust_ps,sizeof(stardust_ps),nullptr,&dust.ps))||
           FAILED(d3->CreateBuffer(&cb,nullptr,&dust.constants))||
           FAILED(d3->CreateBlendState(&bd,&dust.blend))){
            dust.unavailable=true;
            return false;
        }
    }
    const float s=dpi/96.f;
    auto r=f.view;
    auto galaxy=f.orbit;
    Flight data{};
    // During the Apple Music pull, the viewport grows up into the toolbar.
    // Keep both the sample coordinates and the particle seeds page-local.
    auto source=r;
    if(bigSur)source.y=f.origin.y;
    data.oldMap=textureMap(previous,d3.Get(),f.previousOrigin,source,s);
    data.newMap=textureMap(page,d3.Get(),f.origin,source,s);
    if(!page.sample)return false;
    // The pulse is the handoff point. Index each full, unshifted page
    // independently so a different grid or row count still gets every cover.
    auto photos=f.time<WingFlight::burst?f.before:f.after;
    const unsigned count=unsigned(std::min<size_t>(cards,photos.size()));
    for(unsigned i=0;i<count;++i)data.photo[i]=photos[i].move(-source.x,-source.y);
    unsigned n=std::clamp(unsigned(r.w*r.h*.129f),36000u,108000u);
    if(software)n=11000;
    data.extent={r.w,r.h,1.f/s,float(count)};
    data.border=f.border;
    data.orbit={galaxy.cx()-r.x,galaxy.cy()-r.y,galaxy.w*.5f,galaxy.h*.5f};
    data.timing={f.age,f.time,f.offset,float(n)};
    data.theme={page.base.r,page.base.g,page.base.b,f.peek};
    data.corners={corners.top.leading,corners.top.trailing,corners.bottom.leading,corners.bottom.trailing};
    data.craft={f.bodyY-r.y,f.scale,f.open,f.motion};
    auto route=WingFlight::at(f.time,r.w,f.offset,f.peek,f.side);
    data.course={route.x,route.y,std::cos(route.turn),std::sin(route.turn)};
    data.craft[1]*=route.zoom;
    D3D11_MAPPED_SUBRESOURCE map{};
    if(FAILED(g->Map(dust.constants.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&map)))return false;
    std::memcpy(map.pData,&data,sizeof(data));
    g->Unmap(dust.constants.Get(),0);

    // Called on the scene target, outside all clips, once D2D has completed
    // the current page. The following UI elements stay on the same target.
    check(dc->EndDraw());
    ID3D11ShaderResourceView* aircraft=nullptr;
    if(f.offset>1&&data.craft[1]>.001f){
        if(!dust.ship){
            auto model=std::make_shared<Starship>();
            if(!model->init(d3.Get(),software)){
                dust.unavailable=true;
                dc->BeginDraw();
                return false;
            }
            dust.ship=std::move(model);
        }
        aircraft=dust.ship->render(g,f.motion,f.time,f.open);
    }
    D3D11_VIEWPORT vp{r.x*s,r.y*s,r.w*s,r.h*s,0,1};
    g->RSSetViewports(1,&vp);g->RSSetState(nullptr);
    g->OMSetRenderTargets(1,&dst,nullptr);
    g->OMSetDepthStencilState(nullptr,0);g->OMSetBlendState(dust.blend.Get(),nullptr,~0u);
    g->IASetInputLayout(nullptr);g->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    g->GSSetShader(nullptr,nullptr,0);
    g->VSSetShader(dust.vs.Get(),nullptr,0);g->PSSetShader(dust.ps.Get(),nullptr,0);
    g->VSSetConstantBuffers(0,1,dust.constants.GetAddressOf());
    g->PSSetConstantBuffers(0,1,dust.constants.GetAddressOf());
    ID3D11ShaderResourceView* textures[]={previous.sample.Get(),page.sample.Get(),aircraft};
    g->VSSetShaderResources(0,2,textures);g->PSSetShaderResources(0,3,textures);
    g->VSSetSamplers(0,1,optics.linear.GetAddressOf());
    g->PSSetSamplers(0,1,optics.linear.GetAddressOf());
    bool flying=f.time>.42f&&f.time<3.47f&&f.peek<.60f;
    g->DrawInstanced(4,1+(flying?count+n:0),0,0);
    ID3D11ShaderResourceView* empty[3]{};
    g->VSSetShaderResources(0,2,empty);g->PSSetShaderResources(0,3,empty);
    g->OMSetRenderTargets(0,nullptr,nullptr);g->OMSetBlendState(nullptr,nullptr,~0u);
    dc->BeginDraw();
    return true;
}
}
