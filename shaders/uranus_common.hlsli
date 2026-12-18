static const float uranusPi=3.14159265359;
static const float uranusPolar=24973.0/25559.0;
float uranusClock(){return time*movement;}
float3 uranusRX(float3 p,float a){float s,c;sincos(a,s,c);return float3(p.x,c*p.y-s*p.z,s*p.y+c*p.z);}
float3 uranusRY(float3 p,float a){float s,c;sincos(a,s,c);return float3(c*p.x+s*p.z,p.y,-s*p.x+c*p.z);}
float3 uranusRZ(float3 p,float a){float s,c;sincos(a,s,c);return float3(c*p.x-s*p.y,s*p.x+c*p.y,p.z);}
// High northern latitude exposes the ring plane and puts the polar cap upper right.
float3 uranusToBody(float3 p){return uranusRX(uranusRZ(p,radians(54)),-radians(63));}
float3 uranusToWorld(float3 p){return uranusRZ(uranusRX(p,radians(63)),-radians(54));}
float2 uranusScreen(float2 uv){
#ifdef JOURNEY
 return journeyScreen(uv);
#else
 float2 p=(uv-.5)*resolution/min(resolution.x,resolution.y);p.y=-p.y;return p/.225;
#endif
}
float3 uranusLight(){return normalize(float3(-.25,.25,1));}
float3 uranusGrade(float3 c){
#ifdef JOURNEY
 return c;
#else
 return c*(palette<.5?float3(1,1,1):palette<1.5?float3(.88,1.10,1.01):palette<2.5?float3(.90,.99,1.10):float3(1.07,1.015,.97));
#endif
}
// Radius in equatorial radii. Use pixel-integrated bands so narrow rings remain
// stable as the camera travels. This is an artistic brightness profile.
float uranusRingBand(float r,float footprint,float center,float width){
 float a=saturate((r+footprint-center+width)/max(2*width,.00001));
 float b=saturate((r-footprint-center+width)/max(2*width,.00001));
 return (a-b)*width/footprint;
}
float uranusRingOpacity(float r,float footprint){
 float dust=.042*exp(-pow((r-1.49)/.065,2));
 return saturate(dust
  +.22*uranusRingBand(r,footprint,1.64,.006)
  +.24*uranusRingBand(r,footprint,1.67,.008)
  +.42*uranusRingBand(r,footprint,1.75,.012)
  +.30*uranusRingBand(r,footprint,1.85,.009)
  +.45*uranusRingBand(r,footprint,1.92,.010)
  +.92*uranusRingBand(r,footprint,2.00,.021));
}
