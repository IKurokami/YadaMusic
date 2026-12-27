// SPDX-License-Identifier: GPL-3.0-only
cbuffer PageFlight:register(b0){
    float4 card,pill,ink;
    float phase,head,tail,weight;
    float2 crop;
    float dip,tear;
    float tension,wave,grip,pressure;
    float verticalScale;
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
// Advect sparse grains along a circular path. Integer counts per
// revolution keep the orbits continuous as the phase wraps around.
float grain(float2 p){
    float3 q=frac(p.xyx*float3(.1031,.11369,.13787));
    q+=dot(q,q.yzx+19.19);
    return frac((q.x+q.y)*q.z);
}
float debris(float2 q,float time,float lanes,float count,float seed){
    float r=length(q);
    float angle=atan2(q.y,q.x);
    float lane=(r-1.)*lanes;
    float track=floor(lane);
    float spin=(angle-time)/6.2831853;
    float x=frac(spin+grain(float2(track,seed)))*count;
    float2 cell=float2(floor(x),track+seed);
    float a=grain(cell);
    float b=grain(cell+23.81);
    float2 d=float2(frac(x)-.5,frac(lane)-.5)+.54*(float2(a,b)-.5);
    d.x*=lerp(1.35,3.,a);
    float spark=1-smoothstep(.03,.13+.23*b,length(d));
    return spark*smoothstep(.24,.65,a)*(1-smoothstep(1.15,2.14,r));
}
// The event horizon is centred on y=0. Let the viewport clip the upper
// half so the centre never moves when the disc expands under a pull.
float4 blackHole(float2 pointDIP){
    float radius=max(.5,pill.w*.5);
    float2 q=(pointDIP-pill.xy-pill.zw*.5)/radius;
    float r=length(q);
    float aa=max(.006,dip/radius);
    float theta=atan2(q.y,q.x);
    float swirl=theta*3+log(max(.9,r))*14-wave;
    float flicker=.76+.16*sin(swirl)+.08*sin(5*swirl+wave*2);
    float rim=abs(r-1.016);
    float edge=1-smoothstep(.009,.017+aa,rim);
    float corona=exp2(-rim*9)*flicker;
    float spiral=exp2(-abs(r-1.16-.05*sin(swirl))*29)*flicker;
    // A foreshortened orbit sweeps around the silhouette, brightest on
    // its approaching side. Keep the interior completely dark.
    float y=q.y-.07*q.x;
    float orbit=length(float2(q.x,y*4.6));
    float bands=.62+.23*sin(orbit*34.+swirl)+.15*cos(orbit*67.-wave);
    float disk=exp2(-abs(orbit-1.49)*3.1)*bands;
    float falloff=1-smoothstep(1.4,3.2,r);
    float halo=exp2(-abs(r-1.)*3.5)*falloff;
    float boost=.86+.18*sin(theta+1.2)+.19*weight;
    float radiance=boost*(.77*corona+.45*spiral+1.18*disk+.20*halo);
    float3 hot=lerp(float3(1,.65,.32),saturate(ink.rgb+.15),.46);
    float3 light=hot*radiance+float3(1,.92,.79)*edge;
    float dust=0;
    if(weight>.001&&r<2.6){
        float2 track=q*float2(.96,1.);
        dust=debris(track,wave,11.,76.,71.)+
             .68*debris(track*float2(.84,1.04),2.*wave,15.,123.,131.);
        dust*=weight*smoothstep(.98,1.09,r);
        float stream=exp2(-abs(r-1.27-.095*sin(swirl))*14);
        dust+=stream*weight*(.095+.085*sin(swirl*3.+wave));
        light+=dust*float3(1.,.86,.64);
    }
    float core=1-smoothstep(.965-aa,.992+aa,r);
    float alpha=saturate(radiance+edge+.33*halo+dust);
    return lerp(float4(min(light,alpha),alpha),float4(.004,.004,.009,1),core)*phase;
}
float4 psMain(float4 sv:SV_Position):SV_Target{
    float2 p=sv.xy*dip;
    [branch] if(crop.x<0)return blackHole(p);

    float2 center=pill.xy+pill.zw*.5;
    float pillD=box(p-center,pill.zw*.5,pill.w*.5);
    LandingShape f=dock(p,card,pill,float4(head,tail,weight,phase),pillD,tear,float4(tension,wave,grip,pressure));
    float width=f.width,lengthY=f.height;
    float aa=max(dip*.8,fwidth(f.body));
    float mask=saturate(.5-f.body/aa);
    float neck=saturate(.5-f.d/max(dip*.8,fwidth(f.d)));
    mask=lerp(mask,neck,f.contact*(1-smoothstep(5.,21.,f.body)));
    float2 uv=f.uv;
    if(tear>0){
        // Pin the row under the pointer. Distribute the extra length
        // below that row and let the top run faster into the throat.
        float g=clamp(grip,.045,.99);
        float pinned=min(g*verticalScale,.99);
        float sampled=uv.y<g?uv.y*pinned/g:lerp(pinned,1.,(uv.y-g)/(1.-g));
        float pull=1.-smoothstep(.07*g,g,uv.y);
        uv.y=lerp(uv.y,sampled,tension);
        uv.y+=.57*head*pull*uv.y*(1.-uv.y);
    }
    // Stretch the original pixels into separate fine filaments along the
    // two edges, leaving a solid core and an untouched area under the hand.
    float y=saturate((p.y-center.y)/lengthY);
    float zone=smoothstep(.012,.095,y)*(1-smoothstep(.13,max(.25,grip*.84),y));
    float stress=tension*zone*(1-smoothstep(.2*grip,max(.045,grip),y));
    float side=abs(uv.x-.5)*2;
    float strand=side*25.+1.28*sin(17.*y+wave+sign(uv.x-.5)*1.2);
    float ridge=sin(strand)*.5+.5;
    float fibers=smoothstep(.31,.86,side)*stress;
    float slit=smoothstep(.76,.94,ridge)*smoothstep(.58,.8,side);
    mask*=1-slit*stress;
    uv.y+=fibers*(.06+pressure*.065)*(ridge-.5);
    uv.x+=.012*fibers*sin(7.*strand+wave);
    float flow=dyeFlow(uv*float2(2.1,2.7),phase*5.2);
    float absorb=smoothstep(.09,.69,phase)*(1-smoothstep(0.,max(24.,lengthY*.71),p.y-center.y));
    float contactMix=smoothstep(.12,.30,phase)*(1-smoothstep(pill.w*.53,pill.w*2.07,p.y-center.y));
    float fold=smoothstep(.56,.818,phase);
    float melt=saturate(lerp(max(contactMix,absorb*(1+.24*flow)),1.,fold));
    melt*=1-.83*tension*smoothstep(.02,.12,y);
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
    c+=fibers*(.075+.045*pressure)*pow(saturate(ridge),3.);
    // The Home lens is transparent. A dismissed page passes behind
    // the opaque horizon and must remain visible all the way to its rim.
    if(tear==0)mask*=lerp(1,smoothstep(0.,.95*pill.w,p.y-center.y),f.contact);
    if(tear>0&&head>.001){
        // Break the actual page into grains before it reaches the rim.
        // Carry its sampled colours along the spiral into the disc.
        float2 q=p-center;
        float dist=length(q);
        float radius=pill.w*.5;
        float capture=head*(1-smoothstep(radius*.95,radius*3.9,dist));
        float breakup=max(capture,smoothstep(.58,.85,phase));
        float spin=saturate(1-dist/(radius*3.4));
        float angle=spin*spin*2.35;
        float2 dustPos=float2(q.x*cos(angle)+q.y*sin(angle),q.y*cos(angle)-q.x*sin(angle));
        float2 cells=float2(dustPos.x/3.2,dustPos.y/3.8+wave*(16./6.2831853));
        float2 id=floor(cells);
        id.y-=16.*floor(id.y/16.);
        float seed=grain(id);
        float2 offset=.53*(float2(grain(id+9.17),grain(id+32.5))-.5);
        float2 delta=frac(cells)-.5-offset;
        delta.x*=1.34;
        float mote=1-smoothstep(.055,.22+.18*seed,length(delta));
        float scatter=smoothstep(.08,.82,breakup);
        float keep=smoothstep(breakup-.22,breakup+.05,seed);
        float dust=lerp(1.,mote*keep,scatter);
        float haze=1-smoothstep(0.,34.*breakup+1.,max(0.,f.body));
        mask=max(mask*dust,head*scatter*seed*mote*haze*.74);
        c=lerp(c,lerp(c*1.55,float3(1.,.79,.49),.32+.52*seed),scatter);
    }
    float opacity=1-smoothstep(.773,.877,phase);
    return float4(c*mask,mask)*opacity;
}
