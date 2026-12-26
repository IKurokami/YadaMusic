// Experimental CPU consumer of the same Canvas primitives. No device context,
// adapter or swap chain. Only compiled into bootstrap comparison builds.
#pragma once
#include "canvas.h"
namespace pm {
class Dib {
    struct Data;
    std::unique_ptr<Data> p;
public:
    Dib();
    ~Dib();
    void resize(UINT,UINT,float);
    HRESULT present(HWND);
    void clear(Color);
    void transform(D2D1_MATRIX_3X2_F);
    void push(ID2D1Geometry*,D2D1_MATRIX_3X2_F,float alpha=1);
    void clip(Rect);
    void pop();
    void path(ID2D1Geometry*,D2D1_MATRIX_3X2_F,Color,float stroke=0);
    void line(float,float,float,float,float,Color);
    void gradient(ID2D1Geometry*,D2D1_MATRIX_3X2_F,D2D1_POINT_2F,D2D1_POINT_2F,std::span<const D2D1_GRADIENT_STOP>);
    void glyphs(IDWriteTextLayout*,float,float,Color,float degrees=0);
    void image(const Pixels&,Rect,Rect,float);
    void beginPage(Rect,Color);
    void endPage();
    void page(Rect,float);
};
}
