// SPDX-License-Identifier: GPL-3.0-only
// Both the artwork pass and the glass pass use this same signed distance.
// Dimensions are in DIPs. The incoming card's throat and the bottom of the
// Island form a single continuous contour at contact.
struct LandingShape {
    float2 uv;
    float d,width,height,contact,body;
};
LandingShape dock(float2 p,float4 src,float4 dst,float4 move,float pillDistance){
    float head=move.x,tail=move.y,weight=move.z,phase=move.w;
    float2 center=dst.xy+dst.zw*.5;
    float outlet=min(92.,dst.z*.27);
    float top=lerp(src.y,center.y+2,head);
    float bottom=lerp(src.y+src.w,center.y+3,tail);
    float lengthY=max(bottom-top,1.);
    float z=saturate((p.y-top)/lengthY);
    float belly=smoothstep(.04,.79,z);
    float follow=lerp(head,tail,belly);
    float tension=sin(3.1415926*z)*weight;
    float axis=lerp(src.x+src.z*.5,center.x,follow);
    axis+=tension*(center.x-src.x-src.z*.5)*.054;
    float width=max(1.,lerp(src.z,outlet,follow)*(1-.09*tension+.026*weight*sin(10*z-7*phase)));
    float2 local=float2(p.x-axis,p.y-top-lengthY*.5);
    float2 halfSize=float2(width,lengthY)*.5;
    float corner=min(min(halfSize.x,halfSize.y),lerp(28.,31.,follow));
    float2 q=abs(local)-halfSize+corner;
    float page=length(max(q,0))+min(max(q.x,q.y),0)-corner;
    float touch=smoothstep(.133,.216,phase)*(1.-smoothstep(.73,.835,phase));
    float k=29*weight;
    float overlap=max(0,k-abs(page-pillDistance));
    float united=min(page,pillDistance)-overlap*overlap/(4*max(k,.01));
    LandingShape f;
    f.width=width;f.height=lengthY;
    f.uv=float2(.5+local.x/width,z+.074*tension*(1-z));
    f.d=united;f.contact=touch;f.body=page;
    return f;
}
