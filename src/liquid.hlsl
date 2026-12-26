// SPDX-License-Identifier: GPL-3.0-only
cbuffer PageFlight:register(b0){
    float4 card,pill,ink;
    float phase,head,tail,weight;
    float2 crop;
    float dip,pad;
};
Texture2D<float4> page:register(t0);
SamplerState bilinear:register(s0);
float4 vsMain(uint i:SV_VertexID):SV_Position{
    return float4(float2(i&1,i>>1)*float2(2,-2)+float2(-1,1),0,1);
}
float box(float2 q,float2 b,float k){
    float2 f=abs(q)-b+k;
    return length(max(f,0))+min(max(f.x,f.y),0)-k;
}
#include "diffusion.hlsli"
#include "landing.hlsli"
float4 psMain(float4 sv:SV_Position):SV_Target{
    float2 p=sv.xy*dip;

    float2 center=pill.xy+pill.zw*.5;
    float pillD=box(p-center,pill.zw*.5,pill.w*.5);
    LandingShape f=dock(p,card,pill,float4(head,tail,weight,phase),pillD);
    float width=f.width,lengthY=f.height;
    float aa=max(dip*.8,fwidth(f.body));
    float mask=saturate(.5-f.body/aa);
    float neck=saturate(.5-f.d/max(dip*.8,fwidth(f.d)));
    mask=lerp(mask,neck,f.contact*(1-smoothstep(5.,21.,f.body)));
    float2 uv=f.uv;
    float flow=dyeFlow(uv*float2(2.1,2.7),phase*5.2);
    float absorb=smoothstep(.09,.69,phase)*(1-smoothstep(0.,max(24.,lengthY*.71),p.y-center.y));
    float contactMix=smoothstep(.12,.30,phase)*(1-smoothstep(pill.w*.53,pill.w*2.07,p.y-center.y));
    float fold=smoothstep(.56,.818,phase);
    float melt=saturate(lerp(max(contactMix,absorb*(1+.24*flow)),1.,fold));
    uv.x+=.036*melt*flow;
    // Match the sampling footprint to the local contraction. The page
    // stays sharp at the tail and loses detail continuously at the neck.
    uint w,h;
    page.GetDimensions(w,h);
    float2 pixels=crop*float2(w,h);
    float lod=clamp(log2(max(1.,max(pixels.x/width,pixels.y/lengthY)*dip))+3.9*melt,0.,6.);
    float pitch=exp2(ceil(lod));
    float2 inset=.5*pitch/max(pixels,1.);
    float2 last=floor(pixels/pitch)*pitch/max(pixels,1.)-inset;
    float3 c=page.SampleLevel(bilinear,clamp(uv,inset,max(last,inset))*crop,lod).rgb;
    c=diffuseMix(c,ink.rgb,melt);
    // Let the clear lens own the entire inside of the pill.
    mask*=lerp(1,smoothstep(0.,.95*pill.w,p.y-center.y),f.contact);
    float opacity=1-smoothstep(.773,.877,phase);
    return float4(c*mask,mask)*opacity;
}
