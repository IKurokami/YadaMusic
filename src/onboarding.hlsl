// Full-size drawer transitions. Both inputs are native resolution, opaque.
Texture2D prior : register(t0);
Texture2D nextPage : register(t1);
SamplerState linearClamp : register(s0);
cbuffer Setup : register(b0) {
    float2 size;
    float progress, pixelScale;
    float finish, light;
    float buttonWidth,buttonY;
};
float4 vsMain(uint id:SV_VertexID):SV_POSITION {
    return float4((id & 1)*2.0-1.0,1.0-(id>>1)*2.0,0,1);
}
float hash(float2 p) {
    float3 v=frac(p.xyx*float3(.1031,.1030,.0973));
    v+=dot(v,v.yzx+33.33);
    return frac((v.x+v.y)*v.z);
}
float noise(float2 p) {
    float2 a=floor(p), b=frac(p);
    b=b*b*(3-2*b);
    return lerp(lerp(hash(a),hash(a+float2(1,0)),b.x),
                lerp(hash(a+float2(0,1)),hash(a+1),b.x),b.y);
}
float3 samplePage(float2 uv,float amount) {
    return lerp(prior.SampleLevel(linearClamp,uv,0).rgb,nextPage.SampleLevel(linearClamp,uv,0).rgb,amount);
}
// Signed time since the front passed a point. The source starts as the
// Continue button, curving into an ellipse as the wave travels up the page.
float arrival(float2 delta) {
    float reach=.5*buttonWidth/size.x;
    float span=reach*(1.-smoothstep(.015,.52,length(delta)));
    float2 v=float2(max(abs(delta.x)-span,0.)*1.24,delta.y);
    return .085+.413*length(v);
}

// Pressure builds at each wall independently. The returning crest travels
// a short distance inward while the halo contracts to the outermost cells.
float2 contact(float2 age,float2 depth) {
    float2 hold=smoothstep(-.092,.032,age);
    float2 spread=.155*exp2(-12.*max(0.,age));
    float2 halo=exp2(-depth/max(.001,spread))*(1.-smoothstep(.18,.43,depth));
    float2 echo=1.-smoothstep(0.,.063,abs(depth-max(0.,age)*.58));
    return hold*(halo+.53*echo*(1.-smoothstep(.015,.235,age)));
}
// The wave starts at the player. Once it reaches the lower corners,
// surface tension carries it up both sides and around the upper corners.
// Use the same arrival field for the front and all four wall impacts.
float glassArrival(float x,float y,float reach) {
    float span=reach*(1.-smoothstep(.0,.74,y));
    float direct=.052+length(float2(.66*max(0.,x-span),.685*(y-.058)));
    float side=.052+.66*(.5-reach)+(.25+.60*reach)*y;
    float along=side+(.5-x)*(.68-.32*smoothstep(.64,1.,y));
    float join=saturate(1.-abs(along-direct)/.096);
    return min(along,direct)-.024*join*join;
}

// Blend signed distances before shading. Two independent highlights would
// cross at a right angle instead of curling around the same rounded corner.
float glassRidge(float2 distance,float2 strength,float radius,float width) {
    float weight=saturate(.5+.5*(distance.y-distance.x)/radius);
    float d=lerp(distance.y,distance.x,weight)-radius*weight*(1.-weight);
    return lerp(strength.y,strength.x,weight)*(1.-smoothstep(.12*width,width,abs(d)));
}

float4 psMain(float4 position:SV_POSITION):SV_TARGET {
    float2 uv=position.xy/size;
    float t=progress;
    if(t<=0)return float4(prior.SampleLevel(linearClamp,uv,0).rgb,1);
    if(t>=1)return float4(nextPage.SampleLevel(linearClamp,uv,0).rgb,1);
    [branch] if(finish>1.5){
        float2 screen=size/pixelScale;
        float unit=clamp(min(screen.x,screen.y),340.,1040.);
        float x=abs(uv.x-.5), y=1.-uv.y;
        float reach=clamp(302./screen.x,.16,.294);
        float age=t-glassArrival(x,y,reach);
        float2 gradient=float2(ddx(age),ddy(age))*pixelScale;
        float slope=max(length(gradient),.26/unit);
        float2 dir=-gradient/slope;
        float distance=age/slope;
        float incoming=smoothstep(-.022,.029,age);
        float2 depth=min(uv,1.-uv)*screen;
        float2 hit=t-float2(glassArrival(.5,y,reach),glassArrival(x,step(.5,y),reach));
        float start=smoothstep(0.,.082,t)*(1.-smoothstep(.84,1.,t));
        float2 hold=smoothstep(-.055,.025,hit)*(1.-smoothstep(.105,.385,hit));
        // Keep a narrow, moving film on the glass after the direct wave passes.
        // The two normals overlap at corners, so the lens bends on both axes.
        float2 wall=contact(hit,depth/unit)*hold;
        float2 compression=1.-smoothstep(0.,.13,abs(hit-.048));
        float2 film=hold*(.42+.58*compression);
        float2 rim=hold*exp2(-depth/(3.+unit*.019*film));
        float2 elapsed=max(0.,hit);
        float2 wave=depth/unit-.175*(1.-exp2(-7.5*elapsed));
        float2 bounce=hold*(1.-smoothstep(.0,.052,abs(wave)));
        float crest=1.-smoothstep(0.,.083,abs(age));
        float trail=1.-smoothstep(0.,.092,abs(age-.072));
        float pressure=saturate(wall.x+wall.y);
        float edge=saturate(rim.x+rim.y);
        float reflection=max(bounce.x,bounce.y);
        [branch] if(crest+trail+pressure+edge+reflection<.001)
            return float4(samplePage(uv,incoming),1);

        float2 outward=sign(uv-.5);
        float2 bend=outward*(wall*6.+rim*4.-bounce*4.5);
        float lens=(crest*crest-.33*trail)*(1.-.56*pressure);
        float2 at=uv+(dir*lens*10.-bend)*start/screen;
        float2 split=(dir*1.48*lens+outward*(wall*2.1-bounce*.8))*start/screen;
        float3 base=samplePage(at,incoming);
        base.r=samplePage(at+split,incoming).r;
        base.b=samplePage(at-split,incoming).b;

        // A travelling caustic inside the rim, followed by a softer reflected crest.
        float filament=glassRidge(depth-(1.+film*unit*.014),hold,.075*unit,2.6);
        float returned=glassRidge(wave,hold,.13,.014);
        float shine=.5+.5*cos(6.5*uv.x+3.6*y-8.*t+1.8*reflection);
        float3 cool=lerp(float3(.05,.76,1.),float3(.035,.41,.96),light);
        float3 warm=lerp(float3(.98,.43,.84),float3(.85,.19,.57),light);
        float3 tint=lerp(cool,warm,shine);
        float3 specular=lerp(tint,1.,.76);
        float glint=1.-smoothstep(.1,2.1,abs(distance));
        float glow=.16*crest*crest+.052*trail+.26*pressure+.41*edge+.10*reflection;
        float flare=.34*glint*(1.-edge)+.72*filament+.16*returned;
        float3 color=lerp(base,tint,start*saturate(glow));
        color=lerp(color,specular,start*saturate(flare));
        return float4(saturate(color),1);
    }
    [branch] if(finish>.5){
        float2 source=float2(.5,buttonY/size.y);
        float2 delta=uv-source;
        float age=t-arrival(delta);
        float2 depth=min(uv,1.-uv);
        [branch] if(t>.72&&min(depth.x,depth.y)>.17)
            return float4(nextPage.SampleLevel(linearClamp,uv,0).rgb,1);
        float2 wallAge=t-float2(arrival(float2(.5,delta.y)),
                                arrival(float2(delta.x,step(.5,uv.y)-source.y)));
        float2 wall=contact(wallAge,depth);
        float corner=saturate(1.-max(depth.x,depth.y)*5.);
        float2 grid=max(1.,round(size/(4.8*pixelScale)));
        float2 cell=floor(uv*grid);
        float2 index=min(cell,grid-1.-cell);
        float rim=1.-step(.5,min(index.x,index.y));
        // Finish along the same path as impact, with the last sparks in
        // the two far corners. Combine the axes instead of switching walls
        // across the diagonal of the window.
        float2 release=.765+.34*(t-wallAge)+.047*corner;
        float2 fade=1.-smoothstep(release-.175,release,t);
        wall*=fade;
        float2 rail=(1.-step(.5,index))*smoothstep(-.04,.028,wallAge)*fade;
        float outline=max(rail.x,rail.y);
        float pressure=saturate(max(wall.x,wall.y)+.52*min(wall.x,wall.y));
        float band=smoothstep(-.122,.002,age)*(1.-smoothstep(.008,.151,age));
        float start=smoothstep(0.,.105,t);
        float energy=start*max(band,max(pressure,.78*outline));

        // Let the centre settle without additional texture reads once it clears.
        float refract=start*smoothstep(-.315,-.06,age)*(1.-smoothstep(.01,.18,age));
        [branch] if(max(energy,refract)<.001)
            return float4(samplePage(uv,step(0.,age)),1);
        float2 dir=delta*size/max(length(delta*size),.16*size.y);
        float2 normal=sign(uv-.5)*wall;
        float2 shift=dir*(sin(24.*age)*refract*11.)-normal*(7.*start);
        float2 split=dir*(refract*5.5)+normal*(2.8*start);
        float2 at=uv+shift*pixelScale/size;
        float incoming=smoothstep(-.012,.065,age);
        float3 base=samplePage(at,incoming);
        float2 offset=split*pixelScale/size;
        base.r=samplePage(at+offset,incoming).r;
        base.b=samplePage(at-offset,incoming).b;

        // Fixed, interleaved square LEDs. Illuminate the sparse lattice first,
        // then fill its gaps at the crest. Vary brightness, never cell position.
        float2 parity=fmod(cell,2.);
        float rank=abs(parity.x-parity.y)*.56+min(parity.x,parity.y)*.28;
        float seed=hash(cell);
        float density=smoothstep(0.,.27,energy-.71*rank*(1.-rim)-seed*.19);
        float2 box=abs(frac(uv*grid)-.5);
        float aa=.55/(4.8*pixelScale);
        float radius=.09+.237*energy+.054*seed;
        float dotMask=1.-smoothstep(radius-aa,radius+aa,max(box.x,box.y));
        float phase=4.6*uv.x+2.4*delta.y-5.85*t+1.35*age+.6;
        phase-=.56*sin(phase+.42);
        float3 colour=.5+.5*cos(phase+float3(0.,-2.094,2.094));
        colour=colour*colour;
        float whiteCore=smoothstep(.74,1.,energy)*(.18+.37*seed);
        float3 led=lerp(.055+colour*1.19,1.,whiteCore);
        float3 mat=lerp(base,float3(.071,.065,.085),smoothstep(.04,1.,energy)*.86);
        float3 rgb=lerp(mat,led,dotMask*density);
        return float4(saturate(rgb),1);
    }
    float2 origin=float2(.5,.57);
    float2 p=(uv-origin)*size;
    float radius=length(origin*size);
    float2 dir=p/max(1,length(p));
    float d=length(p)/radius;
    float3 rgb;
    {
        // Irregular, burning circular edge and a trailing field of embers.
        float2 s=p/radius;
        float growth=t*t*(3-2*t);
        float edge=d-lerp(-.16,1.23,growth);
        if(edge>.30)return float4(prior.SampleLevel(linearClamp,uv,0).rgb,1);
        if(edge<-.52)return float4(nextPage.SampleLevel(linearClamp,uv,0).rgb,1);
        float warp=noise(s*7+t*1.2)+.43*noise(s*20-t*2)+.13*noise(s*63+t);
        edge+=(warp-.78)*.13;
        float amount=1-smoothstep(-.009,.009,edge);
        float flare=exp(-abs(edge)*31);
        float2 shift=dir*flare*pixelScale/size;
        float2 v=uv-shift*(9+12*warp);
        rgb=samplePage(v,amount);
        rgb.r=samplePage(v-4*shift,amount).r;
        rgb.b=samplePage(v+4*shift,amount).b;
        float3 fire=lerp(float3(.40,.27,1),float3(1,.33,.09),smoothstep(.4,1.04,warp));
        rgb=lerp(rgb,fire+.66*flare,flare*.92);
        float2 grid=(position.xy-dir*t*64*pixelScale)/(3.4*pixelScale);
        float seed=hash(floor(grid));
        float spark=(1-smoothstep(.07,.34,length(frac(grid)-.5)))*smoothstep(.81,.99,seed);
        spark*=amount*(1-smoothstep(.02,.42,-edge))*(1-smoothstep(.74,1,t));
        rgb=lerp(rgb,lerp(fire+.32,fire*.43,light),spark);
    }
    return float4(saturate(rgb),1);
}
