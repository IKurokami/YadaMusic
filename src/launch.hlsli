// SPDX-License-Identifier: GPL-3.0-only
#include "starship_pose.hlsli"

#include "diffusion.hlsli"

// The colour at the origin is exactly the frame surface. A soft plume
// progressively releases the wing into the sky as the pull advances.
struct Veil { float film,amount,inside; float3 hue; };
Veil veil(float2 p,float3 tint){
    Veil v=(Veil)0;
    float u=craft.z;
    float radius=max(7.,height*.44);
    float2 q=p/radius;
    float t=u*2.8+craft.w*.48;
    float flow=dyeFlow(q,t);
    float lift=ramp(.53,.965,u);
    float2 shape=launchInset(height,u);
    float span=shape.x,depth=shape.y;
    float gap=p.y-insetDepth(p.x,span,depth);
    float aa=max(extent.z,fwidth(gap))*.7;
    v.inside=(1-ramp(-aa,aa,gap))*ramp(0,2,depth);
    float2 offset=float2(q.x*.49+flow*.22,q.y-.61+lift*.91);
    float mass=exp2(-dot(offset,offset)*1.15);
    v.amount=mass*(1-ramp(1.7,3.25,abs(q.x)))*(1-ramp(.64,1,u));
    v.hue=tint*(.30+.10*flow);
    v.film=(1-ramp(-13.,13.,gap))*(1-lift);
    return v;
}

// A pair of faint condensation trails follows the bank of the actual
// airframe. The two ends are projected separately to preserve perspective.
float3 vapour(float2 p,FlightPose m,float side,float leave){
    float3 tip=orient(float3(100*side,-44,-1.5),m);
    float3 tail=orient(float3(102*side,-66,-1.3),m);
    float2 a=tip.xy/perspective(tip);
    float2 d=normalize(tail.xy/perspective(tail)-a);
    float2 q=p-a;
    float y=dot(q,d);
    float x=dot(q,float2(d.y,-d.x));
    float u=saturate(y/22);
    float mist=exp2(-sq(x/(.7+3.2*u)))*(1-u)*(1-u)*ramp(-1,2,y);
    float intensity=.22+.43*abs(m.attitude.y)+.29*leave;
    return float3(.53,.74,.94)*intensity*mist;
}
float3 launch(float3 sky,float2 p,float3 tint){
    float3 col=sky;
    Veil w=(Veil)0;
    if(craft.z<1 && phase<.4){
        w=veil(float2(p.x-screenCenter.x,p.y),tint);
        col=diffuseMix(sky,w.hue,w.amount);
        col=lerp(col,border.rgb,w.inside);
    }
    // Start banking on the flash itself. Project onto the flight path after
    // shading the mesh, so the rotated tips never hit the texture bounds.
    float scale=max(.001,craft.y);
    float2 local=(p-screenCenter-course.xy)/scale;
    float2 pos=local*course.z+float2(-local.y,local.x)*course.w;
    [branch]if(craft.y>.001&&all(abs(pos)<float2(128,64))){
        float2 st=pos/float2(256,128)+.5;
        float4 aircraft=0;
        float2 stepUV=min(1.8,extent.z/scale)/float2(768,384);
        [unroll]for(int j=-1;j<=1;++j)
            [unroll]for(int i=-1;i<=1;++i)
                aircraft+=hull.SampleLevel(linearClamp,st+float2(i,j)*stepUV,0);
        aircraft/=9.;
        float appear=ramp(.145,.485,craft.z);
        float power=appear*(1-w.film*.76);
        if(abs(pos.x)>28&&pos.y<-15&&phase>0){
            FlightPose m=flightPose(phase,craft.w,craft.z);
            float fade=(1-ramp(109,127,abs(pos.x)))*(1-ramp(49,63,abs(pos.y)));
            col+=vapour(pos,m,sign(pos.x),departure(phase))*power*ramp(0,.24,phase)*fade;
        }
        float cover=appear*(1-.52*w.film);
        aircraft.rgb*=lerp(1,.59+.55*tint,w.film);
        col=col*(1-aircraft.a*cover)+aircraft.rgb*cover;
    }
    return col;
}
