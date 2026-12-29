// SPDX-License-Identifier: GPL-3.0-only
#include "starship.h"
#include "starship_vs.h"
#include "starship_ps.h"
#include <DirectXMath.h>
#include <d2d1_1.h>
#include <array>
#include <vector>

namespace pm {
namespace {
using namespace DirectX;
using V=XMFLOAT3;
struct Vertex {
    V pos,normal;
    float material,tone;
};
static_assert(sizeof(Vertex)==32);
enum Material { Skin, Underside, Chine, Frame, Window, Duct, Lip, Exhaust, Port, Starboard };

// The whole planform is lofted between two continuous polylines. Each change
// of slope on the notched trailing edge has a matching vertex on both skins.
struct FlyingWing {
    std::vector<Vertex> data;
    static float leading(float x){
        x=std::abs(x);
        return x<2?43.5f-.34f*x:42.82f-.789f*(x-2);
    }
    static float trailing(float x){
        x=std::abs(x);
        if(x<15)return -25.f+.825f*x;
        if(x<31)return -12.625f-.81f*(x-15);
        if(x<48)return -25.585f+.79f*(x-31);
        if(x<84)return -12.155f-.787f*(x-48);
        return -40.487f-.275f*(x-84);
    }
    static float profile(float x,float y,bool top=true){
        x=std::abs(x);
        float v=std::clamp((leading(x)-y)/(leading(x)-trailing(x)),0.f,1.f);
        float arch=std::sqrt(v)*(1-v)*2.6f;
        float span=std::max(0.f,1-x/112.f);
        float bulk=2.2f*span+4.25f*std::exp(-x*x*.0065f)+.45f;
        float base=-1.7f*x/108;
        if(!top)return base-.09f-arch*bulk*.51f;
        float spine=std::exp(-x*x/41.f-(y-24)*(y-24)/175.f);
        float fairing=std::exp(-(x-20)*(x-20)/54.f-y*y/206.f);
        return base+.09f+arch*(bulk+4.f*spine+3.65f*fairing);
    }
    static V normal(float x,float y,bool top){
        constexpr float h=.38f;
        V n{profile(x-h,y,top)-profile(x+h,y,top),profile(x,y-h,top)-profile(x,y+h,top),2*h};
        V result;
        XMStoreFloat3(&result,XMVectorScale(XMVector3Normalize(XMLoadFloat3(&n)),top?1.f:-1.f));
        return result;
    }
    void patch(Vertex a,Vertex b,Vertex c,Vertex d){
        data.insert(data.end(),{a,b,c,a,c,d});
    }
    void facet(V a,V b,V c,V d,Material material,float tone=1){
        auto origin=XMLoadFloat3(&a);
        auto n=XMVector3Normalize(XMVector3Cross(XMVectorSubtract(XMLoadFloat3(&b),origin),
                                                XMVectorSubtract(XMLoadFloat3(&d),origin)));
        V face;XMStoreFloat3(&face,XMVectorGetZ(n)<0?XMVectorNegate(n):n);
        float m=float(material);
        patch({a,face,m,tone},{b,face,m,tone},{c,face,m,tone},{d,face,m,tone});
    }
    void build(){
        data.reserve(16400);
        constexpr float stations[]={0,2,4,6,8,10,12,15,17,19,21,23,25,27,29,31,36,41,45,48,51,59,70,77,84,95,104,108};
        constexpr float chord[]={0,.012f,.036f,.079f,.13f,.19f,.26f,.34f,.42f,.51f,.60f,.69f,.78f,.85f,.92f,.973f,1};
        for(float side:{-1.f,1.f}){
            for(size_t i=1;i<std::size(stations);++i){
                float a=side*stations[i-1],b=side*stations[i];
                auto skin=[](float x,float t,bool top,Material mat,float tone){
                    float y=std::lerp(leading(x),trailing(x),t);
                    return Vertex{{x,y,profile(x,y,top)},normal(x,y,top),float(mat),tone};
                };
                for(size_t j=1;j<std::size(chord);++j){
                    float u=chord[j-1],v=chord[j];
                    Material mat=j<=2?Chine:Skin;
                    float tint=j>=14?.86f+.045f*(i%3):1.f;
                    patch(skin(a,u,true,mat,tint),skin(b,u,true,mat,tint),
                          skin(b,v,true,mat,tint),skin(a,v,true,mat,tint));
                    patch(skin(a,v,false,Underside,1),skin(b,v,false,Underside,1),
                          skin(b,u,false,Underside,1),skin(a,u,false,Underside,1));
                    if(i+1==std::size(stations))
                        patch(skin(b,u,true,Chine,1),skin(b,v,true,Chine,1),
                              skin(b,v,false,Chine,1),skin(b,u,false,Chine,1));
                }
                for(float t:{0.f,1.f})
                    patch(skin(a,t,false,Chine,1),skin(b,t,false,Chine,1),
                          skin(b,t,true,Chine,1),skin(a,t,true,Chine,1));
            }
            // Fixed canopy. A narrow centre post separates two swept panes.
            auto at=[side](float x,float y,float rise){
                return V{x*side,y,profile(x,y)+rise};
            };
            facet(at(0,37.6f,.32f),at(6.9f,31,.62f),at(6.55f,25,.36f),at(0,30,2.4f),Frame);
            facet(at(.42f,36.5f,.81f),at(4.15f,32.65f,1.7f),at(3.75f,29.1f,2.36f),at(.42f,30.4f,2.76f),Window);
            facet(at(4.64f,32.4f,1.5f),at(6.45f,30.65f,.93f),at(6.14f,26.35f,1.1f),at(4.31f,28.9f,2.19f),Window,.73f);
            facet(at(0,30,2.4f),at(6.55f,25,.36f),at(4,19,.08f),at(0,18,.26f),Skin,1.09f);
            // Twin curved shoulders on each side of the cockpit. The dark
            // openings are recessed between the front sill and raised lip.
            constexpr float rim[]={12,14.5f,17.5f,20,23,25.5f,27};
            auto inlet=[&](float x,int row){
                float bend=(x-19.5f)/7.5f;
                float crest=1-bend*bend;
                float y=13-(x-19)*.45f;
                if(row==0)return at(x,y+2.4f*crest,.13f);
                if(row==1)return at(x,y+1.6f*crest,.42f);
                if(row==2)return at(x,y-2.3f*crest,.12f+2.3f*crest);
                if(row==3)return at(x,y-3.3f*crest,.13f+2.63f*crest);
                if(row==4)return at(x,y-6.7f*crest,.1f+1.28f*crest);
                return at(x,y-10.6f*crest,.1f);
            };
            constexpr Material bands[]={Lip,Duct,Lip,Skin,Skin};
            for(size_t i=1;i<std::size(rim);++i){
                for(int j=0;j<5;++j){
                    auto a=rim[i-1],b=rim[i];
                    facet(inlet(a,j),inlet(b,j),inlet(b,j+1),inlet(a,j+1),bands[j],j==3?1.18f:1.f);
                }
            }
            // Exhaust panels lie flush with the rear shoulders.
            for(int i=0;i<2;++i){
                float x=16.4f+4.9f*i,k=x+4.5f;
                facet(at(x,-6,.4f),at(k,-6.9f,.4f),at(k,-15.3f,.27f),at(x,-13.8f,.27f),Exhaust);
                facet(at(x,-12.6f,.62f),at(k,-13.7f,.62f),at(k,-15.3f,.56f),at(x,-14,.56f),Duct);
            }
            facet(at(99.3f,-37,.28f),at(103.1f,-39.95f,.24f),at(103.35f,-41.4f,.29f),
                  at(99.5f,-38.6f,.35f),side>0?Port:Starboard);
        }
    }
};
}
// Even when the 3D pipeline is unavailable, trace the same leading and
// trailing edges rather than switching the pull gesture to a different icon.
void Starship::silhouette(ID2D1DeviceContext* dc,float x,float y,float scale,float turn){
    if(!dc||scale<.01f)return;
    ComPtr<ID2D1Factory> factory;
    ComPtr<ID2D1PathGeometry> path;
    ComPtr<ID2D1GeometrySink> pen;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->GetFactory(&factory);
    if(FAILED(factory->CreatePathGeometry(&path))||FAILED(path->Open(&pen))||
       FAILED(dc->CreateSolidColorBrush(D2D1::ColorF(0x54647e),&brush)))return;
    float c=scale*std::cos(turn),s=scale*std::sin(turn);
    auto point=[&](float a,float b){return D2D1_POINT_2F{x+c*a+s*b,y+c*b-s*a};};
    pen->BeginFigure(point(0,FlyingWing::leading(0)),D2D1_FIGURE_BEGIN_FILLED);
    pen->AddLine(point(108,FlyingWing::leading(108)));
    for(float a:{108.f,84.f,48.f,31.f,15.f,0.f,-15.f,-31.f,-48.f,-84.f,-108.f})
        pen->AddLine(point(a,FlyingWing::trailing(a)));
    pen->AddLine(point(-108,FlyingWing::leading(108)));
    pen->EndFigure(D2D1_FIGURE_END_CLOSED);
    if(FAILED(pen->Close()))return;
    dc->FillGeometry(path.Get(),brush.Get());
    brush->SetColor(D2D1::ColorF(0xadc9ea));
    dc->DrawGeometry(path.Get(),brush.Get(),scale);
}

ID2D1Bitmap1* Starship::view(ID2D1DeviceContext* dc){
    if(!surface&&image){
        ComPtr<ID3D11Resource> resource;
        ComPtr<IDXGISurface> dxgi;
        image->GetResource(&resource);
        auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_R8G8B8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
        if(SUCCEEDED(resource.As(&dxgi)))dc->CreateBitmapFromDxgiSurface(dxgi.Get(),&props,&surface);
    }
    return surface.Get();
}
bool Starship::init(ID3D11Device* d,bool software){
    FlyingWing hull;hull.build();
    count=UINT(hull.data.size());
    D3D11_BUFFER_DESC buffer{};
    buffer.ByteWidth=count*sizeof(Vertex);buffer.BindFlags=D3D11_BIND_VERTEX_BUFFER;
    buffer.Usage=D3D11_USAGE_IMMUTABLE;
    D3D11_SUBRESOURCE_DATA source{hull.data.data()};
    if(FAILED(d->CreateBuffer(&buffer,&source,&vertices)))return false;
    buffer.ByteWidth=16;buffer.Usage=D3D11_USAGE_DEFAULT;buffer.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    if(FAILED(d->CreateBuffer(&buffer,nullptr,&pose)))return false;
    D3D11_INPUT_ELEMENT_DESC elements[]={
        {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
        {"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0},
        {"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,24,D3D11_INPUT_PER_VERTEX_DATA,0}
    };
    if(FAILED(d->CreateVertexShader(starship_vs,sizeof(starship_vs),nullptr,&vs))||
       FAILED(d->CreatePixelShader(starship_ps,sizeof(starship_ps),nullptr,&ps))||
       FAILED(d->CreateInputLayout(elements,3,starship_vs,sizeof(starship_vs),&layout)))return false;
    resolution=software?384:768;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width=resolution;desc.Height=resolution/2;
    desc.ArraySize=desc.MipLevels=desc.SampleDesc.Count=1;
    desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> rgba,z;
    if(FAILED(d->CreateTexture2D(&desc,nullptr,&rgba))||
       FAILED(d->CreateShaderResourceView(rgba.Get(),nullptr,&image))||
       FAILED(d->CreateRenderTargetView(rgba.Get(),nullptr,&color)))return false;
    desc.Format=DXGI_FORMAT_D24_UNORM_S8_UINT;
    desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;
    if(FAILED(d->CreateTexture2D(&desc,nullptr,&z))||
       FAILED(d->CreateDepthStencilView(z.Get(),nullptr,&depth)))return false;
    D3D11_RASTERIZER_DESC rs{};
    rs.FillMode=D3D11_FILL_SOLID;rs.CullMode=D3D11_CULL_NONE;rs.DepthClipEnable=TRUE;
    return SUCCEEDED(d->CreateRasterizerState(&rs,&raster));
}

ID3D11ShaderResourceView* Starship::render(ID3D11DeviceContext* g,float time,float phase,float open,float bank){
    const float constants[]={time,phase,open,bank};
    const float clear[]={0,0,0,0};
    g->UpdateSubresource(pose.Get(),0,nullptr,constants,0,0);
    D3D11_VIEWPORT viewport{0,0,float(resolution),resolution*.5f,0,1};
    g->RSSetViewports(1,&viewport);g->RSSetState(raster.Get());
    g->OMSetDepthStencilState(nullptr,0);
    g->OMSetBlendState(nullptr,nullptr,~0u);
    g->ClearDepthStencilView(depth.Get(),D3D11_CLEAR_DEPTH,1,0);
    g->ClearRenderTargetView(color.Get(),clear);
    g->OMSetRenderTargets(1,color.GetAddressOf(),depth.Get());
    UINT stride=sizeof(Vertex),offset=0;
    g->IASetVertexBuffers(0,1,vertices.GetAddressOf(),&stride,&offset);
    g->IASetInputLayout(layout.Get());g->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    g->GSSetShader(nullptr,nullptr,0);g->VSSetShader(vs.Get(),nullptr,0);g->PSSetShader(ps.Get(),nullptr,0);
    g->VSSetConstantBuffers(0,1,pose.GetAddressOf());
    g->PSSetConstantBuffers(0,1,pose.GetAddressOf());
    g->Draw(count,0);
    ID3D11Buffer* none=nullptr;
    g->IASetVertexBuffers(0,1,&none,&stride,&offset);
    g->OMSetRenderTargets(0,nullptr,nullptr);
    return image.Get();
}
}
