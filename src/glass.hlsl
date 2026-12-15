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
    float4 animation;
};
float4 vsMain(uint i:SV_VertexID):SV_Position {
    float2 p=float2((i<<1)&2, i&2);
    return float4(p*float2(2,-2)+float2(-1,1),0,1);
}
float roundBox(float2 p,float2 dimensions,float radius) {
    float2 q=abs(p)-dimensions+radius;
    return length(max(q,0))+min(max(q.x,q.y),0)-radius;
}
float distanceAt(float2 pos) {
    float a=roundBox(pos-bounds.xy,bounds.zw,optics.x);
    if(optics.y<=0)return a;
    float b=roundBox(pos-other.xy,other.zw,min(other.z,other.w));
    float u=saturate(.5+.5*(b-a)/optics.y);
    return lerp(b,a,u)-optics.y*u*(1-u);
}
// The clear preset in liquid-glass.js, evaluated in physical pixels. There is
// one texture level, no neighbouring taps and no frosted pass. Fractional
// coordinates need bilinear interpolation just as in the reference.
SamplerState linearClamp : register(s0);
float3 readAt(float2 pos) {
    float2 px=clamp(pos-sampleBox.xy,.5,animation.yz-.5);
    return scene.SampleLevel(linearClamp,px*sampleBox.zw,0).rgb;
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
    float2 p=pos-bounds.xy;
    float d=distanceAt(pos);
    float2 dd=float2(ddx(d),ddy(d));
    float aa=max(.45,abs(dd.x)+abs(dd.y));
    clip(.5-d);
    // The larger drawer sits above dense labels and thumbnails. Diffuse
    // their detail while retaining the underlying colours and a clear edge.
    [branch] if(optics.w>1.5) {
        float2 normal=dd*rsqrt(dot(dd,dd)+1.e-6);
        float distance=max(-d,0.)/optics.z;
        float curve=exp2(-distance*.26);
        float2 dir=pos-normal*(17.*curve*optics.z);
        float blur=(10.5-7.*curve)*optics.z;
        float3 sky=readAt(dir)*.16;
        [unroll] for(int i=0;i<12;++i){
            float a=i*2.399963;
            float2 tap=float2(cos(a),sin(a))*sqrt((i+.5)/12.);
            sky+=readAt(dir+tap*blur)*.07;
        }
        float2 mouse=(interaction.xy-pos)/optics.z;
        float hot=exp2(-dot(mouse,mouse)/14500.);
        float3 frost=lerp(sky,tint.rgb,.78-.35*curve);
        float light=saturate(dot(normal,float2(-.5,-.86)));
        frost=lerp(frost,1.,(.07+.31*light+.11*hot)*exp2(-distance*1.27)+.028*hot);
        float3 original=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
        return float4(lerp(original,frost,1.-smoothstep(-.69*aa,.69*aa,d)),1);
    }
    // A transparent cover lens shares a single silhouette with the fader.
    // Only the bevel and its side chamber bend pixels. Album lettering in
    // the flat centre remains at its original resolution and colour.
    [branch] if(optics.w>.5) {
        float dp=optics.z;
        float2 normal=dd*rsqrt(dot(dd,dd)+1.e-6);
        float depthDip=max(-d,0.)/dp;
        float bevel=1.-smoothstep(0.,min(12.,halfSize.x/dp*.22),depthDip);
        float rightEdge=pos.x-(bounds.x+bounds.z);
        float side=smoothstep(-12.*dp,2.*dp,rightEdge);
        float2 sourcePos=pos-normal*(5.+7.*bevel)*dp*bevel;
        // Pull a curved sliver of the actual playing cover across the
        // volume reservoir. Its length is independent of pointer movement.
        float across=saturate((rightEdge+6.*dp)/max(other.x+other.z-bounds.x-bounds.z+6.*dp,1.));
        float2 reflection=float2(bounds.x+bounds.z-(11.+27.*across)*dp,
            pos.y+(pos.y-other.y)*(.08-.21*across));
        sourcePos=lerp(sourcePos,reflection,side);
        sourcePos.x=min(sourcePos.x,bounds.x+bounds.z-7.5*dp);
        float2 fringe=normal*dp*(.65*bevel+.45*side);
        float3 original=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
        float3 refracted=float3(readAt(sourcePos+fringe).r,readAt(sourcePos).g,readAt(sourcePos-fringe).b);
        float3 body=lerp(original,refracted,saturate(bevel*1.6+side*2.4));
        body=lerp(body,tint.rgb,side*.37);
        float upLight=saturate(dot(normal,float2(-.52,-.85)));
        float downLight=saturate(dot(normal,float2(.42,.9)));
        float fresnel=exp2(-depthDip*.97);
        float shine=fresnel*(.12+.43*upLight+.24*downLight)+.046*bevel;
        float coverage=1.-smoothstep(-.69*aa,.69*aa,d);
        return float4(lerp(original,lerp(body,1.,shine),coverage),1);
    }
    float scale=max(.001,min(halfSize.x/141.5,halfSize.y/194.5));
    float r=optics.x;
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
    float2 q=pos+offset;
    float2 split=offset*(.63*.032);
    float3 base=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
    float3 lens=base;
    [branch] if(dot(offset,offset)>.00001)
        lens=float3(readAt(q+split).r,readAt(q).g,readAt(q-split).b);
    float edge=depth/scale;
    lens=lerp(lens,float3(.91,.94,1.),.021+.011*exp(-edge/16.));
    lens*=1.-.038*exp(-edge/17.);

    // Preserve colour and straight lines. Only bound the intensity of the
    // source under the text, leaving the folded perimeter clear. With no UI
    // tint, this path is the original transparent lens.
    float inkZone=smoothstep(1.,min(23.*scale,19.*optics.z),depth);
    float paper=smoothstep(.36,.66,tint.g);
    // Pale glyphs and dark text on the page behind the lens are usually
    // neutral. Reduce their contrast without softening the detail in covers.
    float chroma=max(lens.r,max(lens.g,lens.b))-min(lens.r,min(lens.g,lens.b));
    float colorfulness=smoothstep(.075,.31,chroma);
    float detail=lerp(.31,-.19,colorfulness)*smoothstep(.25,.55,tint.a);
    float mixAmount=tint.a*.10+inkZone*(tint.a*.9+detail);
    float3 c=lerp(lens,tint.rgb,mixAmount);
    // Relative luminance matters for saturated covers. Measure in linear
    // light before reducing exposure. Scaling channels together preserves
    // their proportions. On light glass, the convex sRGB transfer means a
    // lower bound on encoded luma also bounds linear luminance from below.
    const float3 weights=float3(.2126,.7152,.0722);
    float3 linearRGB=pow(max((c+.055)/1.055,0),2.4);
    float luminance=dot(linearRGB,weights);
    float3 night=c*min(1.,sqrt(.069/max(luminance,.001)));
    float luma=dot(c,weights);
    float3 day=lerp(c,1.,saturate((.814-luma)/max(1.-luma,.001)));
    c=lerp(c,lerp(night,day,paper),inkZone*saturate(tint.a*6.));
    float diagonal=abs(dot(p/halfSize,float2(.5,.5)));
    float light=.24+.25*smoothstep(.05,.83,diagonal);
    float rim=1.-smoothstep(.12*scale,.78*scale+aa*.68,abs(d));
    float shine=.29+proximity*.13;
    c=lerp(c,float3(1,1,1),saturate(light*rim*shine));
    float coverage=1.-smoothstep(-.69*aa,.69*aa,d);
    return float4(lerp(base,c,coverage),1);
}
