// SPDX-License-Identifier: GPL-3.0-only
// Native D3D11 rendering for the release gesture. All coordinates except
// texture offsets and clip positions are relative to the viewport, in DIPs.
cbuffer Flight : register(b0) {
    float4 extent;      // size, DIP per pixel, sleeve count
    float4 orbit;       // centre, projected radii
    float4 timing;      // elapsed, animation phase, horizon, particle budget
    float4 theme;       // native pane RGB, interrupted flight progress
    float4 craft;       // centre y, scale, reveal, continuous clock
    float4 course;      // translation in DIPs, inverse screen rotation
    float4 oldMap, newMap, corners;
    float4 border;
    float4 photo[768];
};
Texture2D<float4> previousPage : register(t0);
Texture2D<float4> nextPage : register(t1);
Texture2D<float4> hull : register(t2);
SamplerState linearClamp : register(s0);

static const float tau=6.283185307;
static const float elapsed=timing.x;
static const float phase=timing.y;
static const float height=timing.z;
static const float2 size=extent.xy;
static const float2 screenCenter=float2(extent.x*.5,craft.x);
static const float2 axis=float2(.926,-.378);
float2 spiralPlane(float2 p){return float2(dot(p,axis),dot(p,float2(-axis.y,axis.x)));}
float2 project(float2 p){return float2(p.x*axis.x-p.y*axis.y,p.x*axis.y+p.y*axis.x);}
float ramp(float a,float b,float v){return smoothstep(a,b,v);}
float sq(float a){return a*a;}
float hash(float2 p){
    float3 t=frac(p.xyx*float3(.1031,.1030,.0973));
    t+=dot(t,t.yzx+33.33);
    return frac((t.x+t.y)*t.z);
}
float noise(float2 p){
    float2 z=floor(p),f=frac(p);
    f=f*f*(3.-2.*f);
    return lerp(lerp(hash(z),hash(z+float2(1,0)),f.x),
                lerp(hash(z+float2(0,1)),hash(z+1),f.x),f.y);
}
float2 uv(float2 p,float4 t){return (p+t.xy)*t.zw;}
float4 premul(float3 color,float a){return float4(color*a,a);}
float rounded(float2 p,float2 box,float radius){
    float2 d=abs(p)-box+radius;
    return length(max(d,0))+min(max(d.x,d.y),0)-radius;
}
float stars(float2 p,float pitch,float strength){
    float2 q=p/pitch;
    float2 cell=floor(q);
    float r=hash(cell);
    float2 o=frac(q)-.15-.7*float2(hash(cell+1.2),hash(cell+3.9));
    float d=dot(o,o)*pitch*pitch;
    return strength*r*r*(.6+.35*sin(craft.w*1.6+r*60))*(exp2(-d*2.6)+.11*exp2(-d*.16));
}
#include "launch.hlsli"
float3 skyColor(float2 p,float horizon,float3 tint){
    float x=p.x-size.x*.5;
    float h=max(0,horizon-p.y);
    float y=h/max(height,1);
    float3 col=lerp(float3(.011,.026,.084),float3(.087,.207,.406),exp2(-y*2.41));
    col+=float3(.17,.32,.473)*exp2(-y*9.)+float3(.09,.21,.35)*exp2(-y*29.);
    col+=float3(.16,.24,.32)*exp2(-h*.61);
    col+=float3(.68,.8,1.)*(stars(p,20,.41)+stars(p+5,47,.91));
    [branch]if(abs(x-course.x)<max(max(132.,height*1.48),craft.y*144)&&
               (craft.y>.001||phase<.4))col=launch(col,p,tint);
    return col;
}

static const bool outbound=phase>=blast;
float3 photoPixel(float2 p){
    float3 old=previousPage.SampleLevel(linearClamp,uv(p,oldMap),0).rgb;
    float3 fresh=nextPage.SampleLevel(linearClamp,uv(p,newMap),0).rgb;
    return (outbound||phase<0)?fresh:old;
}
float peak(float3 c){return max(c.x,max(c.y,c.z));}
float3 pigment(float3 c){
    float v=peak(c);
    return (c+.006)/(v+.006);
}
// Resolve the core's color on the four background vertices. Stratified
// probes weight colorful regions above neutral text and margins. No fixed
// blue/gold palette and no readback from the graphics device.
float3 palette(){
    float3 sum=0;
    uint cards=(uint)extent.w;
    if(cards==0)return pigment(theme.rgb+.18);
    uint probes=min(128u,cards*16u);
    [loop]for(uint i=0;i<probes;i++){
        uint card=uint((i+.5)*cards/probes);
        float4 r=photo[card];
        float2 uv0=.095+.81*frac((i+.5)*float2(.75487766,.5698403));
        float3 pixel=photoPixel(r.xy+uv0*r.zw);
        float saturation=peak(pixel)-min(pixel.x,min(pixel.y,pixel.z));
        sum+=pixel*(.095+2.4*saturation)*sqrt(r.z*r.w);
    }
    return pigment(sum);
}
// Both the eroding photograph and its moving fragments use this front.
// The slight curl prevents a row of pictures from dissolving in lockstep.
float flightTime(float2 xy,float card){
    float wave=xy.y*.135+xy.x*.046+frac(card*.3819)*.079;
    float rough=hash(floor(xy*412)+card)*.083+.064*noise(xy*5.4+card);
    return outbound?3.043-phase+wave*.89+rough:phase-.474-wave-rough;
}
float maskAt(float2 p){
    float2 b=size*.5;
    float2 pair=p.y<b.y?corners.xy:corners.zw;
    float radius=p.x<b.x?pair.x:pair.y;
    return saturate(.5-rounded(p-b,b,min(radius,b.y))/extent.z);
}
float3 nova(float2 p,float3 tint){
    float2 q=spiralPlane(p-orbit.xy)/orbit.zw;
    float2 radial=(p-orbit.xy)/orbit.z;
    float d=length(q),r=length(radial);
    float rise=ramp(.81,1.58,phase);
    float pulse=ramp(1.65,1.82,phase)*(1-ramp(1.82,2.03,phase));
    float implosion=ramp(1.84,2.146,phase);
    float life=rise*(1-ramp(2.35,2.91,phase));
    float flash=ramp(2.117,2.185,phase)*(1-ramp(2.185,2.55,phase));
    float heat=1-implosion;
    float solar=.016+(.142+.09*pulse)*heat;
    float3 whiteHot=lerp(tint,1,.44+.43*flash);
    // A hot photosphere, a contracting luminous limb, then a scattering
    // shock front. The opposing jets stay aligned with the tilted disk.
    float core=life*exp2(-sq(r/solar)*1.36);
    float corona=life*exp2(-r/(solar*1.32))*(.34+.32*pulse);
    float shell=exp2(-sq((d-(.63+.28*pulse)*heat)*26));
    float ring=shell*(.25*pulse+.41*implosion)*(1-ramp(2.132,2.18,phase));
    float t=max(0,phase-blast);
    float front=1.98*(1-exp2(-t*5.85));
    float speed=exp2(-t*4.8);
    float blastRadius=abs(d-front);
    float shock=(.46*exp2(-sq(blastRadius*31))+.36*exp2(-sq(blastRadius*8)))*speed*ramp(2.16,2.235,phase);
    float2 jet=float2(radial.x*.94-radial.y*.341,radial.x*.341+radial.y*.94);
    float jetWidth=.0017+.012*abs(jet.x);
    float jets=exp2(-abs(jet.y)/jetWidth-abs(jet.x)*1.54)+
               .39*exp2(-abs(jet.x)*125.-abs(jet.y)*5.5);
    float beam=flash*(1.53*jets+exp2(-r*5.2)+.33*exp2(-d*2.4));
    float3 radiance=tint*(corona+ring+shock+beam*.48)+whiteHot*(core+beam*.91);
    float light=ramp(.5,.88,theme.g);
    float shadow=light*saturate(.46*life*exp2(-d*d*2.8)+shock+beam);
    float3 nebula=lerp(theme.rgb,tint*tint*.32,shadow);
    return nebula+radiance*(1-.57*light);
}
float4 backdrop(float2 p,float3 tint){
    float x=(p.x-size.x*.5)/(size.x*.5);
    float horizon=launchHorizon(height,x);
    float3 col=theme.rgb;
    if(phase<.84 && p.y>=height){
        float2 src=p-float2(0,height);
        float3 current=phase>=0 && oldMap.z>0?previousPage.SampleLevel(linearClamp,uv(src,oldMap),0).rgb:
                                              nextPage.SampleLevel(linearClamp,uv(src,newMap),0).rgb;
        col=lerp(current,col,ramp(.42,.8,phase));
    }
    [branch]if(phase>.82&&phase<2.96)col=nova(p,tint);
    if(phase>3.0){
        float stagger=.132*p.y/size.y+.045*p.x/size.x;
        float reveal=ramp(3.005+stagger,3.266+stagger,phase);
        float3 fresh=nextPage.SampleLevel(linearClamp,uv(p,newMap),0).rgb;
        col=lerp(col,fresh,reveal);
    }
    [branch]if(height>.02 && p.y<horizon+1){
        float skyMask=saturate(height/14)*saturate(.5+horizon-p.y);
        col=lerp(col,skyColor(p,horizon,tint),skyMask);
    }
    // The pulse meets the nose at level flight. It stays on the centreline
    // when the aircraft banks away from the flash.
    if(phase>1.95 && phase<2.32){
        float y0=craft.x+craft.y*43.5;
        float y1=lerp(y0,orbit.y,ramp(1.995,2.16,phase));
        float power=ramp(1.95,2.04,phase)*(1-ramp(2.16,2.32,phase));
        float dx=abs(p.x-size.x*.5);
        float ray=ramp(y0-2,y0+1,p.y)*(1-ramp(y1,y1+4,p.y));
        float bloom=exp2(-sq(dx*.081)-sq((p.y-y0)*.089))+
                    exp2(-sq(dx*.057)-sq((p.y-y1)*.067));
        float glare=exp2(-sq(dx*.032)-sq((p.y-y0)*.69));
        col+=power*(float3(.063,.58,1.14)*(ray*exp2(-dx*.43)+bloom+.77*glare)
                       +ray*exp2(-sq(dx*.79)));
    }
    // Return the live pane under the retreating wing. Sample at the same
    // moving origin as the original covers so the rows never jump.
    [branch]if(theme.w>0 && p.y>=height){
        float2 src=p-float2(0,height);
        float3 fresh=nextPage.SampleLevel(linearClamp,uv(src,newMap),0).rgb;
        col=lerp(col,fresh,ramp(.04,.59,theme.w));
    }
    return premul(col,maskAt(p));
}
struct Varying {
    float4 pos: SV_Position;
    float2 p: TEXCOORD0;
    float2 local: TEXCOORD1;
    nointerpolation float4 radiance: COLOR0;
    nointerpolation uint id: TEXCOORD2;
};
Varying vsMain(uint corner:SV_VertexID,uint instance:SV_InstanceID){
    Varying o=(Varying)0;
    o.id=instance;
    float2 v=float2(corner&1,corner>>1);
    float2 p=v*size;
    o.local=v;
    uint count=(uint)extent.w;
    if(instance==0){
        if((phase>.82&&phase<2.96)||(height>.02&&phase<.4))o.radiance=float4(palette(),0);
    }else if(instance<=count){
        float4 box=photo[instance-1];
        if(phase>.96&&phase<2.93)box=0;
        p=box.xy+v*box.zw;
        if(!outbound)p.y+=height;
    }else{
        uint k=instance-count-1;
        uint card=k%max(1u,count);
        float4 box=photo[card];
        float key=floor(k/max(1.,extent.w))+card*19.21;
        float2 xy=frac(.5+key*float2(.754877666,.569840296));
        float2 src=box.xy+box.zw*xy;
        float2 start=src+float2(0,outbound?0:height);
        float f=flightTime(xy,card);
        float2 seed=float2(k%419,k/419);
        float a=hash(seed+11),b=hash(seed+28),c=hash(seed+63),z=hash(seed+46);
        float t=ramp(0,(outbound?.726:.664)+.103*z,f);
        float arc=4*t*(1-t);
        float2 dir=spiralPlane(start-orbit.xy)/orbit.zw;
        float distance0=length(dir);

        // Differential rotation in a softened potential. Sections nearer
        // the centre accelerate first, stretching a sleeve into thin streams.
        float core=.136;
        float shear=rsqrt(core+distance0*distance0);
        float inward=outbound?-1.:1.;
        float fall=1.-t;
        float orbitAngle=inward*((rsqrt(.115+fall)-.947)*1.93+
                         arc*(shear*.46+.48*(xy.y-.5)));
        float sn,cs;sincos(orbitAngle,sn,cs);
        float2 stream=float2(cs*dir.x-sn*dir.y,sn*dir.x+cs*dir.y);
        stream+=arc*float2(c-.5,z-.5)*.073;
        // Compress across the tidal axis while extending along the tangent.
        float radius=.012+.979*pow(a,1.16);
        float omega=.42+.38*rsqrt(.12+radius*radius*radius);
        float phi=tau*(.5*(k&1)+.74*log2(1+radius*1.65))+
                  (b+c+z-1.5)*(.33+.75*radius)+elapsed*omega;
        phi+=tau*hash(seed+214)*(1-ramp(.08,.29,radius));
        if(k%8==0)phi+=tau*b;
        float collapse=ramp(1.835,2.155,phase);
        float novaPulse=ramp(1.64,1.82,phase);
        float eventAge=max(0,phase-blast);
        float eject=1-exp2(-eventAge*8.7);
        float diskScale=outbound?.019+(1.13+.35*b)*eject:
            .019+(.922+.083*novaPulse)*(1-collapse);
        phi+=collapse*collapse*2.51+eject*(2.65-.86*radius);
        sincos(phi,sn,cs);
        float2 disk=float2(cs,sn)*radius;
        float depth=sn*.6+.4*(z-.5);
        disk.y+=(hash(seed+99)+hash(seed+122)-1)*(.108+.063*radius);
        disk*=diskScale*(1+.074*depth);
        float2 radial=stream*fall+disk*t;
        float2 center=orbit.xy+project(radial*orbit.zw);
        float2 forward=float2(-radial.y,radial.x)-inward*radial*(.25+fall);
        float2 tangent=project(forward*orbit.zw)+float2(.001,0);
        tangent*=rsqrt(max(1.e-7,dot(tangent,tangent)));
        float2 across=float2(-tangent.y,tangent.x);
        float stretch=arc*(1.6+1.5*b+1.1*shear)+t*(1-diskScale)*1.6;
        stretch+=outbound?1.8*t*eject*(1-eject)*4.:0;
        stretch=clamp(stretch,0.,7.);

        float3 pixel=count>0?photoPixel(src):theme.rgb+.23;
        float3 hue=pigment(pixel);
        float flicker=.87+.13*sin(elapsed*(2+6*b)+a*173);
        float spark=step(.991,z);
        float density=saturate(orbit.z*orbit.w/timing.w);
        float fade=ramp(-.035,.062,f)*(1-ramp(3.34,3.47,phase));
        if(count==0)fade*=ramp(.35,.86,t);
        float scatter=ramp(.1,.94,t);
        float lightMode=ramp(.5,.85,theme.g);
        float brilliance=(.14+.49*sq(c)+spark)*(.63+.68*density)*flicker;
        // As the disc collapses its projected density rises quadratically.
        // Attenuate each particle so the colored filaments stay legible.
        brilliance*=lerp(.12,.66,ramp(.025,.32,radius))*saturate(.05+diskScale*diskScale);
        float3 luminous=lerp(hue,pixel,.22)*brilliance;
        float opacity=(.39+.32*z)*lightMode*saturate(.04+diskScale);
        float3 ink=hue*hue*opacity*(.32+.37*peak(pixel));
        float3 color=lerp(pixel,lerp(luminous,ink+luminous*.34,lightMode),scatter);
        float gain=fade*rsqrt(1+stretch);
        o.radiance=float4(color,lerp(.88,opacity,scatter))*gain;

        float pointScale=clamp(sqrt(orbit.z*orbit.w/timing.w),.67,1.75);
        float width=(.65+z*.91+.21*depth+spark*1.72)*pointScale;
        float grain=sqrt(max(1.,box.z*box.w*extent.w/timing.w));
        width=lerp(clamp(grain*1.14,1.28,5.2),width,t);
        width=max(width,extent.z*1.06);
        float2 q=v*2-1;
        o.local=q;
        float thin=rsqrt(1+.65*stretch);
        p=center+tangent*(q.x*width*(1+stretch))+across*(q.y*width*thin);
    }
    o.p=p;
    o.pos=float4(p/size*float2(2,-2)+float2(-1,1),0,1);
    return o;
}
float4 psMain(Varying v):SV_Target{
    [branch]if(v.id==0)return backdrop(v.p,v.radiance.rgb);
    float inside=maskAt(v.p)*saturate(v.p.y-height+.5)*(1-ramp(.03,.58,theme.w));
    [branch]if(v.id<=(uint)extent.w){
        float f=flightTime(v.local,(float)(v.id-1));
        float2 src=v.p-float2(0,outbound?0:height);
        float alpha=1-ramp(-.045,.055,f);
        alpha*=outbound?1-ramp(3.389,3.47,phase):ramp(.42,.497,phase);
        return premul(photoPixel(src),alpha*inside);
    }
    float d=dot(v.local,v.local);
    float light=exp2(-d*5.8)+.074*exp2(-d*2.1);
    return v.radiance*(light*inside);
}
