// SPDX-License-Identifier: GPL-3.0-only
// A continuous, low-frequency displacement in surface coordinates. Keep this
// field reversible under the finger, with no independent particles or rims.
float dyeFlow(float2 p,float t){
    float2 q=p+.23*sin(p.yx*2.3+float2(t,-t)*.71);
    return .62*sin(2.8*q.x+1.4*q.y+t)+.38*cos(3.3*q.y-1.6*q.x-.74*t);
}
// Interpolate energy in our display-referred render targets to preserve
// the luminosity of the source through the middle of the transition.
float3 diffuseMix(float3 a,float3 b,float x){
    return sqrt(max(0,lerp(a*a,b*b,saturate(x))));
}

// One continuous displacement of the outside surface. The height and its
// first two derivatives vanish at both shoulders, even when scrubbed.
float insetDepth(float x,float span,float depth){
    float q=saturate(abs(x)/max(span,.01));
    float shoulder=1-q*q;
    return depth*shoulder*shoulder*shoulder/(1+.65*q*q);
}
float2 launchInset(float height,float open){
    return height*lerp(float2(1.18,.77),float2(.71,0.),smoothstep(.53,.965,open));
}
float launchHorizon(float height,float normalizedX){
    return height*(.944+.055*normalizedX*normalizedX);
}
