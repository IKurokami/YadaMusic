// SPDX-License-Identifier: GPL-3.0-only
#include "starship_pose.hlsli"
cbuffer Pose:register(b0){float time,phase,open,bank;}
struct Vertex{
    float3 p:POSITION;
    float3 n:NORMAL;
    float2 tags:TEXCOORD0;
};
struct Surface{
    float4 position:SV_Position;
    float3 normal:NORMAL;
    float3 local:TEXCOORD0;
    nointerpolation float2 tags:TEXCOORD1;
    nointerpolation float flash:TEXCOORD2;
};
Surface vsMain(Vertex v){
    FlightPose m=flightPose(phase,time,open);
    m.attitude.y+=bank;
    float3 p=orient(v.p,m);
    Surface o;
    o.position=float4(p.x/128.,-p.y/64.,.5-p.z/258.,perspective(p));
    o.normal=orient(v.n,m);
    o.local=v.p;
    o.tags=v.tags;
    o.flash=m.focus;
    return o;
}
float seam(float x,float width){
    float pixel=max(.26,fwidth(x)*.55);
    return 1-smoothstep(width-pixel,width+pixel,abs(x));
}
float4 psMain(Surface v):SV_Target{
    float mat=v.tags.x;
    float3 n=normalize(v.normal);
    float3 r=reflect(float3(0,0,-1),n);
    float2 p=float2(abs(v.local.x),v.local.y);
    float key=saturate(dot(n,float3(-.53,-.62,.57)));
    float rim=pow(saturate(1-abs(n.z)),2);
    float ribbon=exp2(-7*abs(r.x*.41+r.y+.41));
    float glint=exp2(-18*abs(r.x*.8-r.y*.47-.37));
    float3 sky=float3(.40,.62,.90);
    float3 reflected=ribbon*sky+glint*float3(.94,.87,.76)*.53;
    float3 base=float3(.069,.087,.126)+float3(.155,.174,.205)*key;
    float3 col=base+.18*reflected+sky*(.32*rim);
    // Subtle seams follow the swept trailing controls and the centre spine.
    // Antialias in model space so the surface remains calm in a steep bank.
    float trailing=p.y+.787*p.x-25.62;
    float folds=seam(trailing-6.8,.36)+.48*seam(trailing-8.1,.21);
    float joint=min(abs(p.x-61),min(abs(p.x-75),abs(p.x-87)));
    float ribs=seam(joint,.34)*(1-smoothstep(6,8,trailing));
    float spine=seam(abs(p.y-2)+p.x*.81-6.3,.37)*(1-smoothstep(6,8,p.x));
    float edge=seam(44.4-.789*p.x-p.y-4.3,.36);
    float panels=saturate((folds+ribs)*smoothstep(45,50,p.x)+spine);
    if(mat==0)col=col*(1-.52*panels)+float3(.091,.10,.115)*edge;
    // Flatter lower skin with swept controls and recessed bay doors.
    float leading=44.4-.789*p.x-p.y;
    float bay=max(abs(p.x-6.2)-4.6,abs(p.y-3.5)+.56*abs(p.x-6.2)-14.);
    float hatch=max(abs(p.x-23)-4.6,abs(p.y+1.5)+.66*abs(p.x-23)-8.);
    float door=min(bay,hatch);
    float bevel=seam(door,.61);
    float stripe=seam(leading-1.1,1.05);
    float nose=seam(abs(p.y-24)+p.x*.8-4,.56);
    float keel=seam(p.x,.63)*(1-smoothstep(15,21,abs(p.y-3)));
    float marker=seam(p.x-82,1.5)*seam(leading-6,1.02);
    float3 lamp=v.local.x<0?float3(1,.16,.09):float3(.08,1,.71);
    float lip=seam(door+1.4,.55);
    if(mat==1){
        float3 metal=base+.092*sky+.31*reflected+sky*(.39*rim+.16*stripe);
        metal+=sky*(.14*edge+.075*lip);
        metal*=1-.17*(1-smoothstep(-1,1,door));
        col=metal*(1-.61*saturate((folds+ribs)*smoothstep(45,50,p.x)+bevel+nose+keel));
        col+=lamp*marker;
    }
    if(mat==2)col=base+.078+.35*reflected+sky*(.20+.36*rim);
    if(mat==3)col=base*.54+.17*reflected;
    if(mat==4)col=float3(.026,.09,.137)+.41*reflected+
        float3(.91,.63,.33)*(.21+.71*saturate(r.y+.43));
    if(mat==5)col=float3(.006,.012,.022);
    if(mat==6)col=base+.23*sky+.26*reflected;
    if(mat==7)col=base*.39+.093*reflected;
    if(mat==8)col=float3(1,.14,.08);
    if(mat==9)col=float3(.07,.94,.68);
    float fire=saturate(.45+n.y*.83)*smoothstep(-15,41,p.y);
    col+=v.flash*fire*float3(.21,.43,.64);
    return float4(saturate(col*v.tags.y),1);
}
