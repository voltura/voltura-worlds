#include "common.hlsli"
#include "uranus_common.hlsli"

float3 uranusClouds(float3 n){
 float t=uranusClock();
 float wind=t*turbulence*.00016*(1-2*n.y*n.y);
 float3 p=uranusRY(n,frac(t/900)*(2*uranusPi)+wind);
 float latitude=asin(clamp(n.y,-1,1));
 float bands=sin(latitude*19+.16*sin(latitude*37))*.65+sin(latitude*42)*.35;
 float broad=cloudNoise(p*5+float3(7,3,11))-.5;
 float fine=cloudNoise(p*27+float3(13,1,5))-.5;
 float variation=bands*.042*flow+broad*.065+fine*.045*detail;
 // Assigned infrared colors, with the bright seasonal northern hood and
 // a softer edge around its central cap. This is not a global Webb texture.
 float hood=smoothstep(.55,.90,n.y+.018*broad);
 float cap=smoothstep(.91,.993,n.y+.006*fine);
 float3 base=float3(.18,.31,.70)*(1+variation);
 return base+hood*float3(.18,.22,.21)*(1.+.045*fine)+cap*float3(.66,.65,.49);
}
float4 PS(float4 pixel:SV_POSITION,float2 uv:TEXCOORD):SV_TARGET{
 float2 q=uranusScreen(uv);
 float3 o=uranusToBody(float3(q,3)),d=uranusToBody(float3(0,0,-1));
 float3 metric=float3(1,1/(uranusPolar*uranusPolar),1);
 float a=dot(d*d,metric),b=dot(o*d,metric),c=dot(o*o,metric)-1;
 float disc=b*b-a*c;
 float r=sqrt(max(1-disc/a,.000001));
 float edge=max(fwidth(r),.000001),coverage=saturate((1-r)/edge+.5);
 float hazeWidth=.004+.003*density;
 float outer=saturate((1+hazeWidth*4-r)/edge+.5);
 float globeT=(-b-sqrt(max(disc,0)))/a;
 float ringT=-o.y/d.y;
 float3 ringPoint=o+d*ringT;
 float ringR=length(ringPoint.xz);
 float footprint=max(fwidth(ringR)*.5,.00002);
 float ringAlpha=ringT>0?uranusRingOpacity(ringR,footprint):0;
 clip(max(outer,ringAlpha)-.00001);
 float3 body=o+d*globeT;
 float3 n=uranusToWorld(normalize(body*metric));
 float mu=dot(n,uranusLight()),view=max(n.z,.001);
 float day=smoothstep(-.015,.015,mu);
 float incidence=max(mu,0)*day;
 float diffuse=incidence*(.72+.28/max(incidence+view,.08));
 float3 albedo=uranusClouds(normalize(body));
 float3 color=albedo*(.46+.96*diffuse)*(.78+.22*sqrt(view));
 float shell=exp(-max(r-1,0)/hazeWidth);
 float limb=pow(1-saturate(view),3);
 float3 haze=float3(.48,.73,1)*(.07+.04*density)*day;
 color+=haze*limb;
 // Audio changes radiance only: never geometry, light, stars or camera.
 float audio=movement>0?reaction*saturate(energy)*.035:0;
 color*=1+audio;
 float haloAlpha=shell*day*.35;
 float alpha=lerp(haloAlpha,1,coverage)*outer;
 float3 premult=lerp(haze*shell*.35*(1+audio),color,coverage)*outer;
 if(spare1.x>.5&&spare1.x<1.5)return float4(tone(albedo)*coverage,coverage);
 if(spare1.x>1.5&&spare1.x<2.5)return float4(coverage.xxx,1);
 if(spare1.x>2.5)return float4((diffuse*coverage).xxx,1);
 float3 ringColor=lerp(float3(.43,.48,.66),float3(.65,.83,1),smoothstep(1.55,2.0,ringR));
 float3 ring=ringColor*ringAlpha*(.93+.07*smoothstep(1.45,2.,ringR)+audio);
 // The near ring can pass in front of the atmosphere; the far ring
 // is occluded by the globe. Return straight alpha for the scene pipeline.
 premult=ringT<globeT?ring+premult*(1-ringAlpha):premult+ring*(1-alpha);
 alpha+=ringAlpha*(1-alpha);
 return float4(tone(uranusGrade(premult))/max(alpha,.00001),alpha);
}
