// SPDX-License-Identifier: GPL-3.0-only
// Both the artwork pass and the glass pass use this same signed distance.
// Dimensions are in DIPs. The incoming card's throat and the bottom of the
// Island form a single continuous contour at contact.
struct LandingShape {
    float2 uv;
    float d,width,height,contact,body;
};
LandingShape dock(float2 p,float4 src,float4 dst,float4 move,float pillDistance,float tear,float4 hand){
    float head=move.x,tail=move.y,weight=move.z,phase=move.w;
    float2 center=dst.xy+dst.zw*.5;
    float outlet=min(92.,dst.z*.27);
    float top=lerp(src.y,center.y+2,head);
    float bottom=lerp(src.y+src.w,center.y+3,tail);
    float lengthY=max(bottom-top,1.);
    float z=saturate((p.y-top)/lengthY);
    float wave=hand.y, pressure=hand.w;
    float tension=sin(3.1415926*z)*weight;
    float follow=lerp(head,tail,smoothstep(.04,.79,z));
    float axis=lerp(src.x+src.z*.5,center.x,follow);
    axis+=tension*(center.x-src.x-src.z*.5)*.054;
    float width=max(1.,lerp(src.z,outlet,follow)*(1-.09*tension+.026*weight*sin(10*z-7*phase)));
    float oscillation=sin(wave+z*13.);
    if(tear>0){
        // The whole sheet contracts. Even the last row stays under
        // tension once the leading edge has passed the horizon.
        float along=pow(z,1.48);
        float strand=lerp(.42,.21,pressure);
        float taper=lerp(.016,strand,along)*(.94+.06*smoothstep(.78,1.,z));
        float remaining=1.-tail;
        float body=lerp(1.,taper,head)*remaining;
        width=max(1.,src.z*body+head*10.*(1.-z)*remaining);
        float bend=weight*remaining*sin(3.1415926*z);
        axis=lerp(center.x,src.x+src.z*.5,lerp(1.,smoothstep(.0,1.,z)*.77,head)*remaining);
        axis+=bend*(oscillation*3.2+6.*sin(5.*z-wave));
        width*=1.+.025*bend*oscillation;
        // Brush the rim with just the leading edge. The rest of the
        // page stays broad until the grab point approaches the hole.
        float edge=(1.-smoothstep(2.,dst.w*.5+20.,src.y))*
                   (1.-smoothstep(dst.w*.36,dst.w*.5+94.,p.y-center.y));
        axis=lerp(axis,center.x,edge*(1.-head));
        width=lerp(width,min(width,dst.z*.36),edge);
    }
    float2 local=float2(p.x-axis,p.y-top-lengthY*.5);
    float2 halfSize=float2(width,lengthY)*.5;
    float corner=min(min(halfSize.x,halfSize.y),lerp(28.,31.,follow));
    float2 q=abs(local)-halfSize+corner;
    float page=length(max(q,0))+min(max(q.x,q.y),0)-corner;
    float touch=smoothstep(.133,.216,phase)*(1.-smoothstep(.73,.835,phase));
    float k=(29+15*tear)*weight;
    float overlap=max(0,k-abs(page-pillDistance));
    float united=min(page,pillDistance)-overlap*overlap/(4*max(k,.01));
    LandingShape f;
    f.width=width;f.height=lengthY;
    f.uv=float2(.5+local.x/width,z+(.074+.19*tear)*tension*(1-z));
    if(tear>0)f.uv.y=z;

    f.d=united;f.contact=touch;f.body=page;
    return f;
}
