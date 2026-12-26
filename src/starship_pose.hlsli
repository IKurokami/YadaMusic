// SPDX-License-Identifier: GPL-3.0-only
// The model and its wake share one rigid pose. XY is the image plane,
// with the aircraft's nose pointing down towards the collapsing stars.
float2 rotate(float2 p,float a){
    float s,c;sincos(a,s,c);
    return float2(p.x*c-p.y*s,p.x*s+p.y*c);
}
float motor(float from,float to,float u){
    float t=saturate((u-from)/(to-from));
    return t*t*t*(t*(t*6-15)+10);
}
static const float blast=2.16;
float departure(float t){return saturate((t-blast)/.38);}
struct FlightPose{
    float3 attitude;
    float focus;
};
FlightPose flightPose(float phaseTime,float seconds,float open){
    float u=departure(phaseTime);
    float rise=motor(.18,.96,open);
    float bank=motor(0,.44,phaseTime)-motor(.44,1.34,phaseTime);
    float steady=motor(1.61,1.96,phaseTime);
    float turn=1-pow(1-saturate(u*4.4),2);
    FlightPose m;
    m.focus=motor(1.52,2.088,phaseTime)*(1-motor(2.18,2.49,phaseTime));
    float yaw=.039*sin(2.6*seconds)+.063*(1-rise)-.084*bank;
    float roll=lerp(-.58,.168,rise)+.123*sin(2.1*seconds)-.56*bank;
    float pitch=lerp(.185,.124,rise)+.042*cos(2.8*seconds);
    m.attitude=float3(yaw,roll,pitch)*(1-steady);
    m.attitude.yz+=float2(1.12*turn-.49*motor(.44,1,u),.12*turn);
    return m;
}
float3 orient(float3 p,FlightPose m){
    p.xz=rotate(p.xz,m.attitude.y);
    p.yz=rotate(p.yz,m.attitude.z);
    p.xy=rotate(p.xy,m.attitude.x);
    return p;
}
float perspective(float3 p){return 1-p.z/820.;}
