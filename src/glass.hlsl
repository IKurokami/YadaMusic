// A single clipped full-screen triangle. All distances below are in physical pixels.
// Scene is a padded copy of just this surface's backdrop, never a CPU readback.
Texture2D<float4> scene : register(t0);
cbuffer Surface : register(b0) {
    float4 bounds; // centre and half extent
    float4 other;
    float4 sampleBox;
    float4 optics; // radius, union radius, scale, material
    float4 interaction;
    float4 tint;
    float4 animation; // blur strength, copy dimensions, opacity
    float4 rotation;  // cos(angle), sin(angle), left and top edge radii
    float4 blur;      // mip level, largest texel size, tap spacing, unused
};
float2 rotateToLocal(float2 v) {
    return float2(v.x*rotation.x+v.y*rotation.y,-v.x*rotation.y+v.y*rotation.x);
}
float2 rotateToWorld(float2 v) {
    return float2(v.x*rotation.x-v.y*rotation.y,v.x*rotation.y+v.y*rotation.x);
}
float4 vsMain(uint i:SV_VertexID):SV_Position {
    float2 p=float2((i<<1)&2, i&2);
    return float4(p*float2(2,-2)+float2(-1,1),0,1);
}
float roundBox(float2 p,float2 dimensions,float radius) {
    float2 q=abs(p)-dimensions+radius;
    return length(max(q,0))+min(max(q.x,q.y),0)-radius;
}
float distanceAt(float2 pos,float2 p,float radius) {
    float a=roundBox(p,bounds.zw,radius);
    if(optics.y<=0)return a;
    float b=roundBox(pos-other.xy,other.zw,min(other.z,other.w));
    // Keep the SDF exact outside the join. Evaluating b+(a-b) there
    // lets rounding on the moving fader perturb the opposite rim's normal.
    float overlap=saturate(1.-abs(a-b)/optics.y);
    return min(a,b)-.25*optics.y*overlap*overlap;
}
// Sample within the part of the backdrop copied for this lens.
SamplerState linearClamp : register(s0);
float3 readAt(float2 pos) {
    float2 px=clamp(pos-sampleBox.xy,.5,animation.yz-.5);
    return scene.SampleLevel(linearClamp,px*sampleBox.zw,0).rgb;
}
float3 softSample(float2 pos) {
    // The scratch texture can be larger than the current copy. Even the
    // outer bilinear samples must stay within fully populated mip texels.
    float margin=.5*blur.y;
    float2 limit=floor(animation.yz/blur.y)*blur.y-margin;
    float2 px=clamp(pos-sampleBox.xy,margin,limit);
    return scene.SampleLevel(linearClamp,px*sampleBox.zw,blur.x).rgb;
}
float3 softScene(float2 pos) {
    // A normalized 1:2:1 kernel on both axes after prefiltering. Sampling
    // the original text at widely spaced offsets leaves multiple copies.
    float2 dx=float2(blur.z,0),dy=dx.yx;
    float3 sum=4.*softSample(pos);
    sum+=2.*(softSample(pos+dx)+softSample(pos-dx)+softSample(pos+dy)+softSample(pos-dy));
    sum+=softSample(pos+dx+dy)+softSample(pos-dx+dy)+softSample(pos+dx-dy)+softSample(pos-dx-dy);
    return sum/16.;
}
float2 foldedOffset(float2 p,float2 halfSize,float scale) {
    float2 edge=max(0,(halfSize-abs(p))/scale);
    float2 u=pow(saturate(1-edge/107.),4.44);
    float2 w=exp(-edge/34.)*pow(saturate((95.-edge)/44.),1.6);
    float fold=pow(dot(pow(u,2.55),float2(1,1)),1./2.55);
    return -sign(p)*w*rsqrt(dot(w,w)+1.e-9)*fold;
}
float4 psMain(float4 vertex:SV_Position):SV_Target {
    float2 pos=vertex.xy;
    float2 halfSize=bounds.zw;
    float2 pWorld=pos-bounds.xy;
    float2 p=rotateToLocal(pWorld);
    float r=p.y<0.?rotation.w:optics.x;
    if(p.x<0.)r=min(r,rotation.z);
    float d=distanceAt(pos,p,r);
    float2 dd=float2(ddx(d),ddy(d));
    float aa=max(.45,abs(dd.x)+abs(dd.y));
    clip(.5-d);
    // A transparent cover lens shares a single silhouette with the fader.
    // Only the bevel and its side chamber bend pixels. Album lettering in
    // the flat centre remains at its original resolution and colour.
    bool preview=optics.w>1.5;
    [branch] if(optics.w>.5 && !preview) {
        float dp=optics.z;
        float2 normal=dd*rsqrt(dot(dd,dd)+1.e-6);
        float depthDip=max(-d,0.)/dp;
        float extra=interaction.w*smoothstep(halfSize.y-optics.x-20.*dp,halfSize.y-optics.x,abs(p.y));
        float bevel=1.-smoothstep(0.,min(12.,halfSize.x/dp*.22)+extra,depthDip);
        float rightEdge=pos.x-(bounds.x+bounds.z);
        // Leave full-resolution artwork untouched. The shoulder withdraws
        // into the continuous rim without a second capsule fading over it.
        if(depthDip>13.+extra && rightEdge < -13.*dp) discard;
        float shoulder=1.-smoothstep(other.w,other.w+24.*dp,abs(pos.y-other.y));
        float side=smoothstep(-12.*dp,2.*dp,rightEdge)*saturate(interaction.z)*shoulder;
        float2 sourcePos=pos-normal*(5.+7.*bevel)*dp*bevel;
        // Map the extra lip back onto real pixels. The inner part of the
        // photograph remains a 1:1 sample, independent of hover and lyrics.
        float extensionFade=1.-smoothstep(extra+6.,extra+12.,depthDip);
        sourcePos.y-=sign(p.y)*extra*dp*extensionFade;
        // Pull a curved sliver of the actual playing cover across the
        // volume reservoir. Its length is independent of pointer movement.
        float across=saturate((rightEdge+6.*dp)/max(other.x+other.z-bounds.x-bounds.z+6.*dp,1.));
        float2 reflection=float2(bounds.x+bounds.z-(11.+27.*across)*dp,
            pos.y+(pos.y-other.y)*(.08-.21*across));
        sourcePos=lerp(sourcePos,reflection,side);
        if(other.z>0)sourcePos.x=min(sourcePos.x,bounds.x+bounds.z-7.5*dp);
        float2 fringe=normal*dp*(.65*bevel+.45*side);
        float3 original=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
        float3 refracted=float3(readAt(sourcePos+fringe).r,readAt(sourcePos).g,readAt(sourcePos-fringe).b);
        // Samples at the original mask boundary are only partly covered.
        // Keep them fully refracted until the sample is inside the art.
        float3 body=lerp(original,refracted,saturate(max(bevel*2.8,extensionFade)+side*2.4));
        body=lerp(body,tint.rgb,side*.37);
        float upLight=saturate(dot(normal,float2(-.52,-.85)));
        float downLight=saturate(dot(normal,float2(.42,.9)));
        float fresnel=exp2(-depthDip*.97);
        float shine=fresnel*(.12+.43*upLight+.24*downLight)+.046*bevel;
        float coverage=animation.w*(1.-smoothstep(-.69*aa,.69*aa,d));
        return float4(lerp(original,lerp(body,1.,shine),coverage),1);
    }
    float scale=max(.001,min(halfSize.x/141.5,halfSize.y/194.5));
    // The zero setting leaves the interior bit-exact. Blur covers the
    // whole pane, but only the 14 DIP rim bends the scene underneath.
    if(preview){
        if(animation.x<=0. && d < -14.*optics.z)discard;
        scale=min(scale,.47*optics.z);
    }
    float depth=max(-d,0.);
    float2 offset=foldedOffset(p,halfSize,scale);
    float blend=smoothstep(.28,1.,r/min(halfSize.x,halfSize.y));
    // Keep the radius continuous where the end caps meet the straight sides.
    float2 axis=max(halfSize-r,0.);
    float2 cap=p-clamp(p,-axis,axis);
    if(optics.y>0){cap=dd;blend=1;}
    float falloff=pow(saturate(1.-depth/(107.*scale)),4.44);
    offset=lerp(offset,-cap/max(length(cap),.001)*falloff,blend);
    float2 delta=(interaction.xy-pos)/optics.z;
    float proximity=exp2(-dot(delta,delta)/9300.);
    float bend=1.+proximity*interaction.z*.086+interaction.w*.012;
    offset*=77.75*scale*bend;
    if(preview)offset*=.46*(1.-smoothstep(3.,14.,depth/optics.z));
    float2 worldOffset=rotateToWorld(offset);
    float2 q=pos+worldOffset;
    float2 split=worldOffset*(.63*.032);
    float3 base=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
    float3 lens=base;
    [branch] if(blur.z>0.)lens=softScene(q);
    else if(dot(offset,offset)>.00001)
        lens=float3(readAt(q+split).r,readAt(q).g,readAt(q-split).b);
    float frost=animation.x;
    [branch] if(frost>0. && blur.z<=0.) {
        float2 tap=float2(1.,0.)*(1.+4.*frost)*optics.z;
        float3 blurred=lens*4.;
        [unroll] for(int i=0;i<4;++i) {
            blurred+=2.*(readAt(q+tap)+readAt(q-tap));
            blurred+=readAt(q+tap*1.9)+readAt(q-tap*1.9);
            tap=float2(tap.x-tap.y,tap.x+tap.y)*.707107;
        }
        lens=lerp(lens,blurred/28.,frost);
    }
    // Light UI glass transmits the refracted scene without a colour veil
    // or exposure floor. Clear panels also pass through the original scene.
    float daylight=smoothstep(.36,.66,tint.g)*saturate(tint.a*6.);
    float3 c=lens;
    [branch] if(tint.a>0. && daylight<1.) {
        float edge=depth/scale;
        lens=lerp(lens,float3(.91,.94,1.),.021+.011*exp(-edge/16.));
        lens*=1.-.038*exp(-edge/17.);
        // Limit exposure behind pale labels on dark glass.
        float inkZone=smoothstep(1.,min(23.*scale,19.*optics.z),depth);
        float chroma=max(lens.r,max(lens.g,lens.b))-min(lens.r,min(lens.g,lens.b));
        float colorfulness=smoothstep(.075,.31,chroma);
        float detail=lerp(.31,-.19,colorfulness)*smoothstep(.25,.55,tint.a);
        float mixAmount=tint.a*.10+inkZone*(tint.a*.9+detail);
        float3 tinted=lerp(lens,tint.rgb,mixAmount);
        float3 linearRGB=pow(max((tinted+.055)/1.055,0),2.4);
        float luminance=dot(linearRGB,float3(.2126,.7152,.0722));
        float3 night=tinted*min(1.,sqrt(.069/max(luminance,.001)));
        c=lerp(lerp(tinted,night,inkZone*saturate(tint.a*6.)),c,daylight);
    }
    if(!preview)c=lerp(c,tint.rgb,.76*frost);
    float diagonal=abs(dot(p/halfSize,float2(.5,.5)));
    float light=.24+.25*smoothstep(.05,.83,diagonal);
    float rim=1.-smoothstep(.12*scale,.78*scale+aa*.68,abs(d));
    float shine=.29+proximity*.13;
    if(preview)shine+=.52;
    // A white reflection alone disappears against a bright page. Pair it
    // with a narrow inner shadow, strongest opposite the light source.
    float facing=saturate(.5+dot(dd,float2(-.3,-.4)));
    float depthDip=depth/optics.z;
    float bevel=exp2(-depthDip/2.6)*(1.-smoothstep(6.,12.,depthDip));
    c*=1.-daylight*bevel*(1.-rim)*(.10+.13*(1.-facing));
    shine+=daylight*(.38+.72*facing);
    c=lerp(c,float3(1,1,1),saturate(light*rim*shine));
    float coverage=animation.w*(1.-smoothstep(-.69*aa,.69*aa,d));
    return float4(lerp(base,c,coverage),1);
}
