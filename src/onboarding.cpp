#include "canvas.h"
#include "ui/setup_layout.h"
#include "onboarding_vs.h"
#include "onboarding_ps.h"

namespace pm {
void Canvas::tilt(float angle,float x,float y){
    dc->SetTransform(D2D1::Matrix3x2F::Rotation(angle,{x,y}));
}
bool Canvas::revealSetup(Layer& before,Layer& after,float progress,Reveal effect,bool toLight){
    auto gpu=optics.gpu.Get();
    auto output=optics.windowView.Get();
    auto& fx=onboarding;
    if(!gpu||!output||!before.texture||!after.texture||fx.unavailable)return false;
    struct Params {float width,height,t,scale,finish,light,buttonWidth,buttonY;};
    if(!fx.uniforms){
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth=sizeof(Params);desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        if(FAILED(d3->CreateVertexShader(onboarding_vs,sizeof(onboarding_vs),nullptr,&fx.vs))||
           FAILED(d3->CreatePixelShader(onboarding_ps,sizeof(onboarding_ps),nullptr,&fx.ps))||
           FAILED(d3->CreateBuffer(&desc,nullptr,&fx.uniforms))){
            fx.unavailable=true;return false;
        }
    }
    for(auto layer:{&before,&after})
        if(!layer->sample&&FAILED(d3->CreateShaderResourceView(layer->texture.Get(),nullptr,&layer->sample)))return false;
    const SetupLayout layout(w(),h(),0);
    const float scale=dpi/96.f;
    Params data{float(width),float(height),progress,scale,float(effect),float(toLight),
                layout.width*scale,(layout.bottom+layout.buttonH*.5f)*scale};
    check(dc->EndDraw());
    gpu->UpdateSubresource(fx.uniforms.Get(),0,nullptr,&data,0,0);
    D3D11_VIEWPORT viewport{0,0,float(width),float(height),0,1};
    gpu->RSSetState(nullptr);gpu->RSSetViewports(1,&viewport);
    gpu->OMSetRenderTargets(1,&output,nullptr);
    gpu->OMSetDepthStencilState(nullptr,0);gpu->OMSetBlendState(nullptr,nullptr,~0u);
    gpu->IASetInputLayout(nullptr);gpu->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    gpu->GSSetShader(nullptr,nullptr,0);
    gpu->VSSetShader(fx.vs.Get(),nullptr,0);gpu->PSSetShader(fx.ps.Get(),nullptr,0);
    gpu->PSSetConstantBuffers(0,1,fx.uniforms.GetAddressOf());
    ID3D11ShaderResourceView* textures[]{before.sample.Get(),after.sample.Get()};
    gpu->PSSetShaderResources(0,2,textures);
    gpu->PSSetSamplers(0,1,optics.linear.GetAddressOf());
    gpu->Draw(4,0);
    ID3D11ShaderResourceView* empty[2]{};
    gpu->PSSetShaderResources(0,2,empty);gpu->OMSetRenderTargets(0,nullptr,nullptr);
    dc->BeginDraw();
    return true;
}
}
