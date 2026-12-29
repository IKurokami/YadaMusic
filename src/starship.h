// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include <d3d11.h>

#include <d2d1_1.h>

namespace pm {
// A persistent mesh, rendered into a small supersampled surface. The main
// refresh shader composites its premultiplied image into the sky.
class Starship {
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> ps;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11Buffer> vertices,pose;
    ComPtr<ID3D11RenderTargetView> color;
    ComPtr<ID3D11DepthStencilView> depth;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11ShaderResourceView> image;
    ComPtr<ID2D1Bitmap1> surface;
    UINT count{},resolution{};
public:
    static void silhouette(ID2D1DeviceContext*,float x,float y,float scale,float turn);
    bool init(ID3D11Device*,bool software);
    ID3D11ShaderResourceView* render(ID3D11DeviceContext*,float time,float phase,float open,float bank=0);
    ID2D1Bitmap1* view(ID2D1DeviceContext*);
};
}
