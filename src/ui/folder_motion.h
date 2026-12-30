// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/flow.h"

namespace pm::folder {
// Project the flap about its bottom hinge. Depth magnifies the near edge
// as it tilts forward. The fan and the long-press grid share one origin.
struct Pocket {
    Rect rear,tab,front;
    float radius,taper,fan;
    Pocket(Rect art,float hover,float release=0):fan(hover){
        float w=std::min(art.w,art.h)*.885f;
        float base=art.cy()+w*.49f;
        radius=.058f*w;
        rear={art.cx()-.49f*w,base-.67f*w,.98f*w,.65f*w};
        tab={art.cx()-.025f*w,base-.745f*w,.515f*w,.34f*w};
        float angle=std::lerp(.86f*hover,1.12f,release);
        float depth=.175f*std::sin(angle);
        float width=w/(1-depth);
        float h=.57f*width*std::cos(angle);
        taper=.5f*depth;
        front={art.cx()-.5f*width,base-h,width,h};
    }
    // Like Setup, lift the lead cover before the two outside sleeves turn.
    // Keep the same slot order while the expanded grid is opening or closing.
    struct Sleeve { Rect face; float degrees; };
    Sleeve sleeve(int i,int count)const{
        const int slot=i%3;
        const bool pair=count==2,lead=slot==0;
        const float side=count==1?0.f:lead?(pair?1.f:0.f):slot==1?-1.f:1.f;
        const float delay=lead?0.f:slot==1?.09f:.16f;
        const float rise=flow::smooth((fan-delay)/.84f);
        const float spread=flow::smooth((fan-.17f)/.83f);
        const float angle=side*std::lerp(pair?4.f:5.f,pair?9.f:13.f,spread);
        const float offset=pair?std::lerp(.12f,.229f,spread):std::lerp(.176f,.31f,spread);
        const float size=count==1?.69f:pair?.596f:lead?.605f:std::lerp(.56f,.50f,spread);
        const float lift=pair?(lead?.32f:.254f):lead?.334f:.228f;
        const float top=std::lerp(lead?.18f:.096f,lift,rise);
        const float d=rear.w*size;
        return {{rear.cx()+side*rear.w*offset-d*.5f,rear.y-top*rear.w,d,d},angle};
    }
    Rect coverAt(int i,int count)const{return sleeve(i,count).face;}
};
// Compose rotation with the active scroll and page transforms. Restore the
// latter before painting the glass, labels or the next cover.
struct Turn {
    ID2D1DeviceContext* dc;
    D2D1_MATRIX_3X2_F prior;
    Turn(Canvas& canvas,Rect face,float degrees)
        :dc(degrees!=0&&!canvas.framebuffer()?canvas.context():nullptr){
        if(!dc)return;
        dc->GetTransform(&prior);
        dc->SetTransform(D2D1::Matrix3x2F::Rotation(degrees,{face.cx(),face.cy()})*prior);
    }
    ~Turn(){if(dc)dc->SetTransform(prior);}
};
// Draw the lip identically before, during and after the lift.
inline void lip(Canvas& canvas,const Pocket& pocket,bool dark,float alpha=1){
    if(alpha<=0||pocket.front.w<1)return;
    auto sheet=Color::rgb(dark?0x343445:0xf4f7ff);
    canvas.maskFolder(pocket.front,pocket.taper);
    canvas.gradient(pocket.front,0,sheet.alpha((.24f-pocket.taper)*alpha),sheet.alpha(.69f*alpha),true);
    canvas.unmask();
}
inline void glass(Canvas& canvas,const Pocket& pocket,bool dark,float x,float y,float opacity){
    Lens lens{pocket.radius,.45f+.55f*pocket.fan,pocket.taper,pocket.fan,x,y};
    lens.material=Lens::Material::Folder;
    lens.opacity=opacity;
    canvas.glass(pocket.front,Color::rgb(dark?0x323346:0xf8faff).alpha(.12f),lens);
}
struct Grid {
    Rect frame,header,rows;
    int columns;
    float pitch,stride,side,overflow,insetY;
    Grid(Rect window,int count){
        const float margin=std::clamp(window.w*.035f,20.f,64.f);
        const float gutter=std::clamp(window.h*.04f,16.f,44.f);
        frame={window.x+margin,window.y+gutter,window.w-2*margin,window.h-2*gutter};
        header={frame.x,frame.y,frame.w,58};
        rows={frame.x,header.b()+12,frame.w,frame.h-70};
        float target=std::clamp(window.h*.195f,125.f,182.f);
        // Give a short collection enough rows to fan out in both axes.
        // Large collections continue to use all available columns.
        int capacity=std::max(1,int(std::round(rows.w/target)));
        int balanced=int(std::ceil(std::sqrt(count*std::clamp(rows.w/rows.h,1.25f,1.65f))));
        columns=std::clamp(std::min(balanced,count),1,capacity);
        int lines=std::max(1,(count+columns-1)/columns);
        pitch=std::min(rows.w/columns,rows.h*.64f);
        // A sparse folder can use larger art without leaving its last row
        // just a few pixels below the viewport.
        side=std::min(pitch*.82f,248.f);
        if(lines*(side+36)>rows.h&&rows.h/lines-36>=side*.84f)side=rows.h/lines-36;
        stride=side+36;
        overflow=std::max(0.f,lines*stride-rows.h);
        insetY=std::max(0.f,(rows.h-lines*stride)*.5f);
    }
    // The header floats above the grid. Include the partially exposed
    // rows under it and at the bottom edge, regardless of library size.
    struct Range {int first,end;};
    Range visible(int count,float scroll,Rect window)const{
        float top=rows.y+insetY-scroll;
        int firstLine=std::max(0,int(std::floor((window.y-top)/stride)));
        int afterLast=std::max(firstLine,int(std::ceil((window.b()-top)/stride)));
        return {std::min(count,firstLine*columns),std::min(count,afterLast*columns)};
    }
    // Pick the first substantially visible line below the floating header.
    // A short last line borrows neighbours from the preceding visible row.
    int pocketStart(int count,float scroll)const{
        const float offset=std::clamp(scroll,0.f,overflow);
        const int line=int(std::floor(offset/stride+.5f));
        return std::min(line*columns,std::max(0,count-3));
    }
    Rect tile(int index,float scroll)const{
        return {rows.cx()+(index%columns-(columns-1)*.5f)*pitch-side*.5f,
                rows.y+insetY+(index/columns)*stride-scroll,side,side};
    }
};
// Camera-facing album sleeves on a transient concave surface. Coordinates
// are relative to the visible rows so a scrolled folder has the same depth
// profile as its first screen. The animation has no independent timers.
struct Flight {
    int index;
    Rect image;
    float depth,opening,bend,tiltX,tiltY;
};
inline Flight project(const Grid& grid,Rect source,int index,int count,float scroll,float t){
    auto dest=grid.tile(index,scroll);
    if(t<=0)return {index,source,0,0,0,0,0};
    if(t>=1)return {index,dest,0,1,0,0,0};

    float halfX=(grid.columns-1)*grid.pitch*.5f;
    int lines=(count+grid.columns-1)/grid.columns;
    float halfY=std::min((lines-1)*grid.stride,grid.rows.h-grid.stride)*.5f;
    float x=(dest.cx()-grid.rows.cx())/std::max(halfX,1.f);
    float y=std::clamp((dest.cy()-grid.rows.cy()+18)/std::max(halfY,1.f),-1.f,1.f);
    // For one or two rows the outside columns still pull ahead of the
    // middle. A constant radius in one axis should not flatten the other.
    float ax=grid.columns>2?1.f:0.f,ay=lines>2?1.f:0.f;
    float radius2=(x*x*ax+y*y*ay)/std::max(1.f,ax+ay);
    float delay=.042f*(1-radius2);
    float u=std::clamp((t-delay)/(1-delay),0.f,1.f);
    float bend=4*u*(1-u);
    bend*=bend;
    float z=(ax+ay>0?std::lerp(-.47f,.215f,radius2):.075f)*bend;
    float perspective=1/(1-z);
    // Dolly the optical centre from the pocket to the centre of the grid.
    // Project the grid offsets about that moving point, not the window.
    float side=std::lerp(source.w,dest.w,u)*perspective*(1-.19f*bend);
    float drift=(perspective-1)*u*.71f;
    auto offset=[](float centre,float delta,float low,float high){
        float free=std::max(1.f,delta<0?centre-low:high-centre);
        float ratio=delta/free;
        return centre+delta/std::sqrt(1+ratio*ratio);
    };
    // Ease out before a near corner can leave the window, even on an
    // ultrawide display with the source in the first or last column.
    float cx=offset(std::lerp(source.cx(),dest.cx(),u),(dest.cx()-grid.rows.cx())*drift,
                    side*.53f,grid.frame.r()+grid.frame.x-side*.53f);
    float cy=offset(std::lerp(source.cy(),dest.cy(),u),(dest.cy()-grid.rows.cy())*drift,
                    grid.header.b()+side*.53f,grid.frame.b()-side*.53f);
    cy+=std::min(grid.side*.18f,32.f)*bend;
    // A slight turn toward the lens on both axes. Limit the tilt so the
    // face remains readable like the upright icons in the reference.
    float yaw=x*bend*.27f,pitch=y*bend*.22f;
    float w=side*std::cos(yaw),h=side*std::cos(pitch);
    return {index,{cx-w*.5f,cy-h*.5f,w,h},z,u,bend,yaw,pitch};
}
}
