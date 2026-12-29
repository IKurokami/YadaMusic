#include "ui/app.h"
#include "ui/new_year.h"

namespace pm {
void App::drawNewYearRefresh(){
    auto& f=pullRefresh;
    Rect view=mainRect;
    float open=f.drop.unit();
    bool failed=f.running()&&!dest.music->error.empty();
    View label=!f.running()?(f.armed()?L"Release to refresh":L"Pull to refresh"):
               failed?L"Couldn’t refresh":f.landing&&clock>=f.landing?L"Happy New Year":L"Refreshing music";
    if(reduce){
        Rect caption{view.cx()-104,pageContent().y+5,208,32};
        canvas.box(caption,16,theme.tint);
        canvas.text(label,caption,14,theme.onTint,650,Mid);
        return;
    }
    if(view.w<70||view.h<54||open<.003f){pageLayer();return;}
    float h=RefreshMotion::reach(view.h)*std::max(0.f,f.drop.get());
    float age=f.running()?float(std::max(0.,clock-f.started)):0;
    float swap=!f.before.bitmap?1.f:!f.landing?0.f:flow::smooth(float((clock-f.landing)/.24));
    auto pane=mainRect.move(0,h);
    auto corners=paneCorners(view);
    if(canvas.bigSur)corners.top={0,0};
    canvas.mask(view,corners);
    canvas.box(view,0,canvas.pageColor());
    if(swap<1)canvas.drawPreviewPane(f.before,pane);
    if(swap>0)canvas.drawPage(pane,false,swap);
    Rect sky{view.x,view.y,view.w,h};
    newyear::sky(canvas,sky,open,age,flow::smooth(h/64));
    if(h>65){
        float opacity=flow::smooth((h-65)/36);
        Rect caption{sky.cx()-88,sky.b()-36,176,27};
        canvas.box(caption,14,Color::rgb(0x081735).alpha(.83f*opacity));
        canvas.text(label,caption,14,Color::rgb(0xffe3a0).alpha(opacity),650,Mid);
    }
    canvas.unmask();
}
}
