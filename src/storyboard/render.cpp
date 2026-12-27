// SPDX-License-Identifier: GPL-3.0-only
// Port of osu-storyboard-render's draw transforms and shader compositing.
// Copyright (c) 2026 ATRI1024, MIT. See licenses/Storyboard-MIT.txt.
#include "storyboard/storyboard.h"
#include <d2d1effects.h>
#include <cmath>

namespace pm::sb {
Str frameName(const Sprite&,int);
void Scene::draw(ID2D1DeviceContext* dc,float width,float height,float ms){
    if(!dc||height<1)return;
    if(dc!=context.Get()){
        for(auto& [name,img]:images)img.bitmap.Reset();
        tint.Reset();context=dc;
        dc->CreateEffect(CLSID_D2D1ColorMatrix,&tint);
    }
    using namespace D2D1;
    D2D1_MATRIX_3X2_F base;
    dc->GetTransform(&base);
    auto blend=dc->GetPrimitiveBlend();
    float scale=height/480,stage=wideScreen?480*16.f/9:640;
    auto margin=std::max(0.f,(width-stage*scale)*.5f);
    dc->PushAxisAlignedClip(RectF(margin,0,width-margin,height),D2D1_ANTIALIAS_MODE_ALIASED);
    constexpr float origin[][2]={{0,0},{.5f,.5f},{0,.5f},{1,0},{.5f,1},{.5f,0},{.5f,.5f},{1,.5f},{0,1},{1,1}};
    for(auto& item:sprites){
        if(item.layer==1||(!item.cover&&(ms<item.start||ms>=item.end)))continue;
        auto value=[&](Channel k,float def=0){return item.value(k,ms,def);};
        float alpha=value(Alpha,1);
        if(alpha>1)alpha=std::fmod(alpha,1.f);
        if(alpha<=.0001f)continue;
        auto it=item.delay?images.find(frameName(item,item.frame(ms))):images.find(item.path);
        if(it==images.end())continue;
        auto& img=it->second;
        if(!img.bitmap){
            auto props=BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),96,96);
            if(img.pixels.empty()||FAILED(dc->CreateBitmap(SizeU(img.width,img.height),img.pixels.data(),
                img.width*4,&props,&img.bitmap)))continue;
        }
        float z=item.cover?std::max(stage/img.width,480.f/img.height):value(Scale,1);
        float sx=value(VX,1)*(value(FlipH)?-1:1),sy=value(VY,1)*(value(FlipV)?-1:1);
        if(!z||!sx||!sy)continue;
        float ax=origin[item.origin][0],ay=origin[item.origin][1];
        if(sx<0)ax=1-ax;
        if(sy<0)ay=1-ay;
        float rad=value(Rotation),c=std::cos(rad),s=std::sin(rad);
        float dx=z*sx*scale,dy=z*sy*scale;
        float x=width*.5f+(value(X,item.x)-320)*scale,y=value(Y,item.y)*scale;
        auto matrix=Matrix3x2F::Translation(-ax*img.width,-ay*img.height)*
            Matrix3x2F(dx*c,dx*s,-dy*s,dy*c,x,y)*base;
        dc->SetTransform(matrix);
        bool add=value(Add)!=0;
        dc->SetPrimitiveBlend(add?D2D1_PRIMITIVE_BLEND_ADD:D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
        if(!tint||item.keys[Red].empty()){
            dc->DrawBitmap(img.bitmap.Get(),nullptr,alpha,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }else{
            D2D1_MATRIX_5X4_F m{};
            m._11=value(Red,255)/255;m._22=value(Green,255)/255;m._33=value(Blue,255)/255;m._44=alpha;
            tint->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX,m);
            tint->SetInput(0,img.bitmap.Get());
            dc->DrawImage(tint.Get(),Point2F(),D2D1_INTERPOLATION_MODE_LINEAR,
                          add?D2D1_COMPOSITE_MODE_PLUS:D2D1_COMPOSITE_MODE_SOURCE_OVER);
        }
    }
    dc->SetPrimitiveBlend(blend);dc->SetTransform(base);dc->PopAxisAlignedClip();
}
}
