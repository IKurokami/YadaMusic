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
    float4 animation; // backdrop dimming, copy dimensions, opacity
    float4 rotation;  // cos(angle), sin(angle), left and top edge radii
    float4 outline,flight,indent;
    float4 style; // x: flat seasonal glass, y: projected folder inset per side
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
    // Grow the volume shoulder out of the rim. A capsule already inside
    // the artwork must never contribute an internal edge or a normal.
    bool rail=optics.w>.5 && optics.w<1.5;
    float2 center=other.xy;
    if(rail)center.x=lerp(bounds.x+bounds.z-other.z-optics.y,other.x,saturate(interaction.z));
    float b=roundBox(pos-center,other.zw,min(other.z,other.w));
    // Keep the SDF exact outside the join. Evaluating b+(a-b) there
    // lets rounding on the moving fader perturb the opposite rim's normal.
    float overlap=saturate(1.-abs(a-b)/optics.y);
    float joined=min(a,b)-.25*optics.y*overlap*overlap;
    return rail?lerp(a,joined,smoothstep(0.,.55,interaction.z)):joined;
}
// Sample within the part of the backdrop copied for this lens.
SamplerState linearClamp : register(s0);
float3 readAt(float2 pos) {
    float2 px=clamp(pos-sampleBox.xy,.5,animation.yz-.5);
    return scene.SampleLevel(linearClamp,px*sampleBox.zw,0).rgb;
}
// Share the bevel and pointer response across clear and frosted panels.
float4 playerLens(float2 pos,float d,float2 normal,bool clearDock){
    float dp=optics.z;
    float depth=max(0.,-d/dp);
    float bevel=exp2(-depth*.115);
    float2 mouse=(pos-interaction.xy)/dp;
    float nearPointer=exp2(-dot(mouse,mouse)/16600.)*interaction.z;
    float2 q=pos-normal*dp*(bevel*17.+nearPointer*4.)-mouse*nearPointer*.055*dp;
    float3 color;
    if(clearDock){
        color=readAt(q);
    }else{
        // Restrict trilinear reads to complete texels, including the coarser LOD.
        float lod=clamp(log2(18.*dp)-bevel*2.4,1.,5.);
        float grid=exp2(ceil(lod));
        float2 uv=clamp(q-sampleBox.xy,grid*.5,(floor(animation.yz/grid)-.5)*grid)*sampleBox.zw;
        color=scene.SampleLevel(linearClamp,uv,lod).rgb;
    }
    float light=smoothstep(.38,.68,tint.g);
    // Keep text scrolling under the dock from competing with the track title.
    float coating=clearDock?lerp(.86,.91,light)-.38*bevel:lerp(.61,.75,light)-.18*bevel;
    float3 body=lerp(color,tint.rgb,coating);
    float facing=saturate(dot(normal,float2(-.5,-.87)));
    float rim=exp2(-depth*1.25);
    float shine=rim*(.13+.32*facing+.18*nearPointer)+bevel*(.026+.057*facing)+.06*nearPointer;
    body*=1.-animation.x*lerp(.55,.14,light);
    body=lerp(body,1.,shine);
    float alpha=saturate(tint.a+.07*light+.1*bevel+.11*animation.x);
    return float4(body*alpha,alpha);
}
float2 foldedOffset(float2 p,float2 halfSize,float scale) {
    float2 edge=max(0,(halfSize-abs(p))/scale);
    float2 u=pow(saturate(1-edge/107.),4.44);
    float2 w=exp(-edge/34.)*pow(saturate((95.-edge)/44.),1.6);
    float fold=pow(dot(pow(u,2.55),float2(1,1)),1./2.55);
    return -sign(p)*w*rsqrt(dot(w,w)+1.e-9)*fold;
}
#include "landing.hlsli"
#include "diffusion.hlsli"
// A lifted thumb samples the actual rail. The centre is flat, and its
// narrow curved shoulder folds the rail toward the light at either end.
// All lengths are in physical pixels, including the subpixel edge filter.
float4 sliderLens(float2 pos,float2 p,float distance,float2 gradient){
    float dp=optics.z;
    float lift=saturate(interaction.z);
    float2 normal=gradient*rsqrt(dot(gradient,gradient)+1.e-6);
    float aa=max(.65,abs(gradient.x)+abs(gradient.y));
    float mask=1.-smoothstep(-.64*aa,.64*aa,distance);
    float3 base=readAt(pos);
    float radius=min(bounds.z,bounds.w);
    bool vertical=bounds.w>bounds.z;
    float3 outside=base;
    if(style.x<.5){
        float2 axis=max(0.,bounds.zw-radius);
        float2 shade=p-float2(0,(1.+2.*lift)*dp);
        float height=length(shade-clamp(shade,-axis,axis))-radius;
        float shadow=1.-smoothstep(-3.*dp,(8.+7.*lift)*dp,height);
        outside=base*(1.-shadow*lerp(.135,.185,lift));
    }
    if(mask<=0.)return float4(lerp(base,outside,animation.w),1);
    if(lift<=.0001)return float4(lerp(base,lerp(outside,1.,mask),animation.w),1);
    float depth=max(0.,-distance);
    float shoulder=saturate(1.-depth/(radius*.56));
    float curve=1.-sqrt(saturate(1.-shoulder*shoulder));
    float2 offset=-normal*(radius*curve*lift);
    float2 q=pos+offset;
    // A clear band carries the value. The path bends below its baseline
    // and joins the actual fill at each end, even during a fast reversal.
    float2 local=vertical?p.yx:p;
    float bend=1.-smoothstep(.37,.97,abs(local.x)/max(bounds.z,bounds.w));
    float bias=min(dp*10.25,radius*.55)*lift*bend*(1.-smoothstep(.63,.99,abs(local.y)/radius));
    q-=vertical?float2(bias,0):float2(0,bias);
    float2 spread=offset*(.23*curve);
    float3 sampleColor=float3(readAt(q+spread).r,readAt(q).g,readAt(q-spread).b);
    // Integrate a wider footprint at grazing angles than on the flat face.
    float sigma=dp*(5.*curve*lift+3.6*(1.-lift));
    float2 a=float2(sigma,0),b=a.yx;
    float3 soft=(readAt(q+a)+readAt(q-a)+readAt(q+b)+readAt(q-b))*.25;
    float3 lens=lerp(sampleColor,soft,.64*saturate(sigma/dp));
    float light=dot(lens,float3(.2126,.7152,.0722));
    lens=(lens+.105*(1.-light))*(1.-.6*saturate(animation.x));
    if(style.x<.5){
        float top=saturate(abs(normal.y));
        float key=1.-smoothstep(.06*dp,1.96*dp,depth);
        float glint=key*(.065+.29*top*top)+.056*exp2(-depth/(dp*3.))*top;
        float edge=smoothstep(-.65*aa,.58*aa,distance);
        lens=lerp(lens,1.,glint)*(1.-.39*edge);
    }
    float3 face=lerp(1.,lens,lift);
    return float4(lerp(base,lerp(outside,face,mask),animation.w),1);
}
// Inverse map of the finished Island. A broad, delayed pair of lobes
// takes up the material displaced by a narrower contact patch. All
// lengths are physical pixels, including on a per-monitor DPI change.
float4 squeezeIsland(float2 p,float2 halfSize){
    float dp=optics.z;
    float radius=optics.x;
    float thickness=min(halfSize.y,27.*dp);
    float span=min(halfSize.x*.52,lerp(84.,118.,interaction.w)*dp);
    float reach=max(0.,halfSize.x-radius);
    float center=clamp(interaction.x-bounds.x,-reach,reach);
    float q=(p.x-center)/span;
    float contact=exp2(-3.8*q*q);
    float side=abs(q)-1.05;
    float lobes=(1.-contact)*exp2(-4.4*side*side);
    float load=.13*interaction.z+.39*interaction.w;
    float spread=.035*interaction.z+.19*interaction.w;
    float height=halfSize.y+thickness*(spread*lobes-load*contact);
    float bias=clamp((bounds.y-interaction.y)/thickness,-1.,1.);
    float y=p.y-thickness*contact*load*(.14+.33*bias);
    // Continue at unit slope beyond the rim. This erases the old outline
    // without pulling adjacent toolbar pixels into the compressed area.
    float ny=clamp(y/height,-1.,1.);
    float2 src=float2(p.x-q*exp2(-1.85*q*q)*thickness*load*.92,
                      y+ny*(halfSize.y-height));
    float original=roundBox(p,halfSize,radius);
    float warped=roundBox(src,halfSize,radius);
    clip(1.-min(original,warped));
    return float4(readAt(bounds.xy+src),1.);
}
// Blend adjacent mip levels of the live app. A small tent kernel smooths
// the enlarged texels. Never sample the unused capacity of the scratch map.
float4 folderBackdrop(float2 pos){
    float u=animation.w;
    float level=clamp(log2(1.+u*13.*optics.z),0.,5.);
    // A continuous inset prevents the edge jumping on LOD changes.
    float pad=exp2(level)*1.5+1.;
    // The library recedes as the covers approach. Ease the displacement
    // to zero at the window edges so no strip of clamped pixels appears.
    float2 v=pos-bounds.xy;
    float2 extent=saturate(abs(v)/max(bounds.zw,1.));
    float2 recessed=pos+v*(1.-extent*extent)*(.145*u);
    float3 soft=0.;
    [unroll] for(int y=-1;y<=1;++y)[unroll] for(int x=-1;x<=1;++x){
        float2 px=recessed-sampleBox.xy+float2(x,y)*exp2(level);
        float2 uv=clamp(px,pad,animation.yz-pad)*sampleBox.zw;
        soft+=scene.SampleLevel(linearClamp,uv,level).rgb*((x==0?2.:1.)*(y==0?2.:1.)/16.);
    }
    float3 base=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
    return float4(lerp(base,lerp(soft,tint.rgb,tint.a),u),1.);
}
float4 psMain(float4 vertex:SV_Position):SV_Target {
    float2 pos=vertex.xy;
    float2 halfSize=bounds.zw;
    float2 pWorld=pos-bounds.xy;
    // Unlike the desktop popup, the music dock is composited directly
    // into an opaque window. Keep the pixels outside the capsule intact.
    [branch] if(optics.w>7.5){
        float dist=roundBox(pWorld,halfSize,optics.x);
        float2 normal=float2(ddx(dist),ddy(dist));
        clip(.5-dist);
        // Keep the dock clear. Lyrics panels diffuse the large text beneath them.
        float3 body=playerLens(pos,dist,normal,optics.w<8.5).rgb;
        return float4(lerp(readAt(pos),body,saturate(.5-dist)*animation.w),1.);
    }
    [branch] if(optics.w>6.5)return folderBackdrop(pos);
    [branch] if(optics.w>5.5)return squeezeIsland(pWorld,halfSize);
    float2 p=rotateToLocal(pWorld);
    float r=p.y<0.?rotation.w:optics.x;
    if(p.x<0.)r=min(r,rotation.z);
    float d=distanceAt(pos,p,r);
    bool landing=outline.z>0.;
    bool horizon=indent.w>0.;
    float reach=1.;
    bool taskbar=optics.w>4.5;
    bool folder=optics.w>3.5&&!taskbar;
    if(folder){
        // The tab and the pocket form one continuous refracting surface.
        // Compute the gradient after shaping the lip so the bend follows it.
        float width=2.*halfSize.x;
        float2 extent=halfSize;
        float hinge=saturate(.5+.5*p.y/halfSize.y);
        extent.x-=style.y*width*hinge;
        float drop=lerp(.094*width,.332*halfSize.y,saturate(style.y*80.))*smoothstep(-.135,.047,p.x/width);
        float2 shift=float2(0.,.5*drop);
        d=roundBox(p-shift,extent-shift,optics.x);
    }else if(landing){
        float4 dst=float4(bounds.xy-bounds.zw,bounds.zw*2.)/optics.z;
        LandingShape throat=dock(pos/optics.z,outline,dst,flight,d/optics.z,0,float4(0,0,0,0));
        // Refract only the union's outside edge. No highlight can be
        // generated along the former seam inside the merged surface.
        d=min(d,lerp(d,throat.d*optics.z,throat.contact));
        reach=1.-smoothstep(0.,30.*optics.z,p.y-halfSize.y);
    }else if(horizon){
        // Only the exposed boundaries of the starfield. Match its exact
        // contour, leaving the album grid and all four panel corners alone.
        float h=2*halfSize.y;
        float y=p.y+halfSize.y;
        float2 lip=launchInset(h,flight.x);
        float depth=insetDepth(p.x,lip.x,lip.y);
        float top=depth-y,lower=y-launchHorizon(h,p.x/halfSize.x);
        d=max(top,lower);
        reach=smoothstep(0.,5.*optics.z,depth);
        if(lower>top)reach=smoothstep(0.,26.*optics.z,halfSize.x-abs(p.x));
    }else if(indent.z>0.){
        float notch=insetDepth(pos.x/optics.z-indent.x,indent.y,indent.z);
        d=max(d,notch*optics.z-p.y-halfSize.y);
    }
    float2 dd=float2(ddx(d),ddy(d));
    [branch] if(taskbar)return playerLens(pos,d,dd,false);
    [branch] if(!folder && optics.w>2.5)return sliderLens(pos,p,d,dd);
    float aa=max(.45,abs(dd.x)+abs(dd.y));
    clip(.5-d);
    // A transparent cover lens shares a single silhouette with the fader.
    // Only the bevel and its side chamber bend pixels. Album lettering in
    // the flat centre remains at its original resolution and colour.
    bool preview=!folder && optics.w>1.5;
    [branch] if(optics.w>.5 && !preview && !folder) {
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
        float side=smoothstep(-12.*dp,2.*dp,rightEdge)*smoothstep(0.,1.,interaction.z)*shoulder;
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
        float pull=smoothstep(0.,.72,interaction.z)*shoulder;
        sourcePos.x=lerp(sourcePos.x,min(sourcePos.x,bounds.x+bounds.z-7.5*dp),pull);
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
    // Only the rim bends the original scene. Zero dimming is bit-exact inside.
    if(preview){
        if(animation.x<=0. && d < -14.*optics.z)discard;
        scale=min(scale,.47*optics.z);
    }
    float depth=max(-d,0.);
    if(folder){
        depth/=max(1.,length(dd));
        scale=min(.47*optics.z,halfSize.x*.00215);
    }
    // A thin exposed edge at the launch boundary refracts the starfield
    // without reaching through the hull or the caption below it.
    if(horizon){
        reach*=1.-smoothstep(1.*optics.z,6.*optics.z,depth);
        if(reach<=0.)discard;
        scale=min(scale,.063*optics.z);
    }
    float2 offset=foldedOffset(p,halfSize,scale);
    float blend=smoothstep(.28,1.,r/min(halfSize.x,halfSize.y));
    // Keep the radius continuous where the end caps meet the straight sides.
    float2 axis=max(halfSize-r,0.);
    float2 cap=p-clamp(p,-axis,axis);
    if(folder||optics.y>0||landing||horizon||indent.z>0.){cap=dd;blend=1;}
    float falloff=pow(saturate(1.-depth/(107.*scale)),4.44);
    offset=lerp(offset,-cap/max(length(cap),.001)*falloff,blend);
    float2 delta=(interaction.xy-pos)/optics.z;
    float proximity=exp2(-dot(delta,delta)/9300.);
    float bend=1.+proximity*interaction.z*.086+interaction.w*.012;
    offset*=77.75*scale*bend;
    if(folder)offset-=p*(.022+.012*interaction.w);
    if(preview)offset*=.46*(1.-smoothstep(3.,14.,depth/optics.z));
    float2 worldOffset=rotateToWorld(offset);
    float2 q=pos+worldOffset;
    float2 split=worldOffset*(.63*.032);
    float3 base=scene.Load(int3(int2(pos-sampleBox.xy),0)).rgb;
    float3 lens=base;
    [branch] if(dot(offset,offset)>.00001)
        lens=float3(readAt(q+split).r,readAt(q).g,readAt(q-split).b);
    float daylight=smoothstep(.36,.66,tint.g)*(folder?1.:saturate(tint.a*6.));
    float dim=1.-.6*saturate(animation.x);
    float3 c=lens;
    [branch] if(folder){
        // Keep artwork in focus. Increase the tint only under the two labels.
        float label=smoothstep(-.24,.39,p.y/halfSize.y);
        float shoulder=exp2(-depth/(18.*scale));
        float light=saturate(dot(dd,float2(-.46,-.89)));
        float glint=shoulder*(.045+.12*light+.18*proximity);
        // Dimming belongs to the backdrop, not the label's contrast layer.
        c=lerp(lens*dim,tint.rgb,lerp(tint.a,.86,label));
        c=lerp(c,1.,glint);
    }else if(tint.a>0. && daylight<1.) {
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
    // Attenuate the same pixels at every setting. Preserve the highlights
    // on the rim and the foreground, both drawn after this step.
    if(!folder)c*=dim;
    if(style.x<.5){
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
    }
    float coverage=reach*animation.w*(1.-smoothstep(-.69*aa,.69*aa,d));
    return float4(lerp(base,c,coverage),1);
}
