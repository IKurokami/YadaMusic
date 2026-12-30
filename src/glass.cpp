#include "canvas.h"
#include "season.h"
#include "glass_vs.h"
#include "glass_ps.h"
namespace pm {
namespace {
struct alignas(16) Surface {
    using Row=std::array<float,4>;
    Row bounds,other,sampleBox,optics,interaction;
    Color tint;
    Row animation;
    Row rotation,outline,flight,indent,style;
};
static_assert(sizeof(Surface)==192);
}
void GlassPipeline::init(ID3D11Device* d){
    d->GetImmediateContext(&gpu);
    check(d->CreateVertexShader(glass_vs,sizeof(glass_vs),nullptr,&vs));
    check(d->CreatePixelShader(glass_ps,sizeof(glass_ps),nullptr,&ps));
    D3D11_BUFFER_DESC b{};b.ByteWidth=sizeof(Surface);b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    b.Usage=D3D11_USAGE_DYNAMIC;b.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;
    check(d->CreateBuffer(&b,nullptr,&constants));
    D3D11_SAMPLER_DESC sampler{};
    sampler.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.AddressU=sampler.AddressV=sampler.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.ComparisonFunc=D3D11_COMPARISON_NEVER;
    sampler.MaxAnisotropy=1;
    sampler.MaxLOD=6;
    check(d->CreateSamplerState(&sampler,&linear));
}
void GlassPipeline::releaseTargets(){
    if(gpu)gpu->OMSetRenderTargets(0,nullptr,nullptr);
    windowView.Reset();back.Reset();cacheView.Reset();cache.Reset();
}
void GlassPipeline::clearCapture(){
    input.Reset();copy.Reset();
    capacityX=capacityY=0;filtered=false;capture.release();
}
void GlassPipeline::reserve(ID3D11Device* d,UINT x,UINT y,bool frost){
    if(!input)capture.start();
    capture.touch(GetTickCount64());usedThisFrame=true;
    if(input&&x<=capacityX&&y<=capacityY&&(!frost||filtered))return;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width=std::max(capacityX,(x+255u)&~255u);
    desc.Height=std::max(capacityY,(y+127u)&~127u);
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    if(frost||filtered){
        desc.MipLevels=7;
        desc.BindFlags|=D3D11_BIND_RENDER_TARGET;
        desc.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
    }
    ComPtr<ID3D11Texture2D> replacement;ComPtr<ID3D11ShaderResourceView> view;
    check(d->CreateTexture2D(&desc,nullptr,&replacement));
    check(d->CreateShaderResourceView(replacement.Get(),nullptr,&view));
    capacityX=desc.Width;capacityY=desc.Height;filtered=desc.MipLevels>1;
    copy=std::move(replacement);input=std::move(view);grown=true;
}
// Zero tint selects clear optics. Keep the theme RGB for the solid
// high-contrast fallback. Opacity only fades the optical effect.
void Canvas::panelGlass(Rect r,float radius,const Theme& theme,float x,float y,float opacity,Rect anchor,float join,float angle,
                        const GlassContour& contour){
    if(opacity<=0)return;
    Lens pane{radius,.08f,0,0,x,y,anchor,join};
    pane.opacity=std::min(opacity,1.f);
    pane.angle=angle;
    pane.contour=contour;
    glass(r,theme.surface.alpha(0),pane);
}
// Dimming affects the backdrop behind the preview, before drawing its controls.
void Canvas::previewGlass(Rect r,float radius,const Theme& theme,float x,float y,float opacity){
    if(opacity<=0)return;
    Lens pane{radius,.08f,0,0,x,y};
    pane.opacity=std::min(opacity,1.f);
    pane.material=Lens::Material::Preview;
    glass(r,theme.surface.alpha(0),pane);
}
// This pass reads the completed pill (glass, glyphs and artwork) from the
// same small GPU scratch texture as the lens. No second layer or readback.
void Canvas::squeezeIsland(Rect r,float radius,float x,float y,float pressure,float core){
    if(pressure+core<.002f||r.w<80||r.h<1||temporary||!optics.ps)return;
    Lens lens{radius,pressure,0,core,x,y};
    lens.material=Lens::Material::Squeeze;
    glass(r,{},lens);
}
// Finish the D2D batch before interop. Call outside of a clip/layer. No Map of a
// rendered image, pipeline query, CPU blur or runtime shader compilation.
void Canvas::glass(Rect r,Color tint,const Lens& l){
    if(r.w<1||r.h<1)return;
    auto& g=optics;
    // Use the existing solid style while the temporary renderer is active.
    // This avoids CPU refraction and the extra scene copy on startup.
    const bool squeezing=l.material==Lens::Material::Squeeze;
    if(temporary||!g.ps||(solidMaterials&&!squeezing)){
        if(squeezing)return;
        if(l.contour.horizon)return;
        if(l.material==Lens::Material::Preview){
            // A missing shader must never turn a clear preview opaque.
            box(r,l.radius,Color::rgb(0xffffff).alpha(.48f*l.opacity),1);
            return;
        }
        if(l.material==Lens::Material::Cover){
            if(l.softness>0)box(l.joined,l.joined.w*.5f,Color::rgb(0x11131a).alpha(.68f*l.energy*l.opacity));
            return;
        }
        tint.a=l.opacity;
        box(r,{{std::min(l.leftRadius,l.topRadius),l.topRadius},{l.leftRadius,l.radius}},tint);
        if(l.joined.w>0)box(l.joined,l.joined.h*.5f,tint);
        return;
    }
    const float s=dpi/96.f;
    const float rad=l.angle*.017453292519943295f;
    const float cosA=l.angle!=0?std::cos(rad):1.f;
    const float sinA=l.angle!=0?std::sin(rad):0.f;
    auto b=r;
    if(squeezing){b.y-=8;b.h+=16;}
    if(l.material==Lens::Material::Slider)b=b.inset(-17);
    const auto& contour=l.contour;
    if(contour.page.w>0)b.h+=31;
    bool joined=l.joined.w>0&&l.joined.h>0&&l.softness>0;
    if(joined){
        auto x=std::min(b.x,l.joined.x),y=std::min(b.y,l.joined.y);
        b={x,y,std::max(b.r(),l.joined.r())-x,std::max(b.b(),l.joined.b())-y};
    }else if(l.angle!=0){
        const float ac=std::abs(cosA),as=std::abs(sinA);
        b=r.center(ac*r.w+as*r.h,as*r.w+ac*r.h);
    }
    // The read apron is independent of the raster footprint. A smooth union
    // extends by at most k/4; a single pill needs only its AA fringe.
    auto area=b.inset(-(1.f/s+(joined?l.softness*.25f:0.f))).intersect({0,0,w(),h()});
    if(area.w<=0||area.h<=0)return;
    auto region=area.inset(-22.f).intersect({0,0,w(),h()});
    D3D11_BOX source{UINT(region.x*s),UINT(region.y*s),0,
        std::min(width,UINT(std::ceil(region.r()*s))),std::min(height,UINT(std::ceil(region.b()*s))),1};
    const bool mipmaps=l.material==Lens::Material::Taskbar||l.material==Lens::Material::FolderBackdrop||
                       l.material==Lens::Material::FrostedPanel;
    const UINT headroom=l.material==Lens::Material::Cover?UINT(std::ceil(6*s)):0;
    g.reserve(d3.Get(),source.right-source.left+headroom,source.bottom-source.top,mipmaps);
    auto shape=[s](Rect v){return Surface::Row{v.cx()*s,v.cy()*s,v.w*s*.5f,v.h*s*.5f};};
    auto radius=[&](float value){return std::min({value,r.w*.5f,r.h*.5f})*s;};
    Surface values{shape(r),shape(l.joined),
        {float(source.left),float(source.top),1.f/g.capacityX,1.f/g.capacityY},
        {radius(l.radius),joined?l.softness*s:0,s,float(l.material)},
        {l.pointerX*s,l.pointerY*s,l.energy,l.material==Lens::Material::Cover?l.rimExtension:l.audio},tint,
        {glassDim*.01f,float(source.right-source.left),float(source.bottom-source.top),l.opacity},
        {cosA,sinA,radius(l.leftRadius),radius(l.topRadius)},
        {contour.page.x,contour.page.y,contour.page.w,contour.page.h},
        {contour.head,contour.tail,contour.weight,contour.phase},
        {contour.center,contour.span,contour.depth,contour.horizon?1.f:0.f},
        {season::festive()?1.f:0.f,l.material==Lens::Material::Folder?l.phase:0.f,0,0}};
    auto c=g.gpu.Get();
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(c->Map(g.constants.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped));
    std::memcpy(mapped.pData,&values,sizeof(values));c->Unmap(g.constants.Get(),0);
    auto dst=recording?g.cacheView.Get():g.windowView.Get();
    auto src=recording?g.cache.Get():g.back.Get();
    check(dc->EndDraw());
    c->OMSetRenderTargets(0,nullptr,nullptr);
    c->CopySubresourceRegion(g.copy.Get(),0,0,0,0,src,0,&source);
    if(mipmaps)c->GenerateMips(g.input.Get());
    D3D11_VIEWPORT vp{std::floor(area.x*s),std::floor(area.y*s),std::ceil(area.w*s)+1,std::ceil(area.h*s)+1,0,1};
    c->RSSetViewports(1,&vp);c->RSSetState(nullptr);
    c->OMSetRenderTargets(1,&dst,nullptr);c->OMSetDepthStencilState(nullptr,0);c->OMSetBlendState(nullptr,nullptr,~0u);
    c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    c->GSSetShader(nullptr,nullptr,0);c->VSSetShader(g.vs.Get(),nullptr,0);
    c->PSSetShader(g.ps.Get(),nullptr,0);c->PSSetConstantBuffers(0,1,g.constants.GetAddressOf());
    c->PSSetShaderResources(0,1,g.input.GetAddressOf());
    c->PSSetSamplers(0,1,g.linear.GetAddressOf());
    c->Draw(3,0);
    ID3D11ShaderResourceView* none=nullptr;
    c->PSSetShaderResources(0,1,&none);c->OMSetRenderTargets(0,nullptr,nullptr);
    dc->BeginDraw();
}
}
