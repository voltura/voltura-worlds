#include "common.hlsli"
#include "swedish_christmas_common.hlsli"
Texture2D<float4> nightArtwork : register(t0);
Texture2D<float4> dayArtwork : register(t1);
Texture2D<float4> tomteArtwork : register(t2);
SamplerState linearClamp : register(s0);

// Positions and animation timings follow the Julkalender artwork overlays.
static const float artworkAspect=1672./941.;
static const float2 artworkMetric=float2(artworkAspect,1.);
#include "swedish_christmas_tomte.hlsli"
static const float2 chimney=float2(.6535,.326);
static const float3 lamps[]={
 float3(.861,.491,0),float3(.850,.532,1),float3(.886,.531,2),
 float3(.851,.592,1),float3(.897,.581,0),float3(.870,.645,2),
 float3(.835,.666,0),float3(.880,.686,1),float3(.922,.699,0),
 float3(.833,.738,2),float3(.881,.745,0)
};
static const float3 lampColors[]={float3(1.,.08,.03),float3(.08,.40,1.),float3(.04,.89,.28)};
static const float2 snowGlints[]={
 float2(.16,.82),float2(.26,.91),float2(.35,.88),float2(.47,.84),float2(.57,.79),
 float2(.63,.92),float2(.68,.84),float2(.73,.86),float2(.81,.81),float2(.91,.90)
};

struct ChristmasFrame {
 float4 position : SV_POSITION;
 float2 uv : TEXCOORD0;
 nointerpolation float4 puffs[9] : TEXCOORD1;
 nointerpolation float4 glints[3] : TEXCOORD10;
 nointerpolation float daylight : TEXCOORD13;
 nointerpolation float4 tomte[5] : TEXCOORD14;
};

ChristmasFrame VS(uint id : SV_VertexID) {
 ChristmasFrame frame;
 frame.uv=float2((id<<1)&2,id&2);
 frame.position=float4(frame.uv*float2(2,-2)+float2(-1,1),0,1);
 frame.daylight=christmasDaylight();
 poseTomte(artworkCover(resolution),frame.tomte);
 // The animation of each puff and glint is uniform across the image.
 float t=time*movement;
 [unroll]for(int i=0;i<9;i++){
  float age=frac((t+i)/9.);
  float2 center=artworkAspect*float2(
   (.016+.024*flow)*age+sin(age*8.-t*.58)*.007*age*turbulence,
   -.08*age-.014*age*age);
  float spread=artworkAspect*(.004+.012*age);
  float opacity=lerp(.25,.32,frame.daylight)*sin(3.141593*age)*(1.-.46*age);
  frame.puffs[i]=float4(center,spread,opacity);
 }
 frame.glints[2]=0.;
 [unroll]for(int i=0;i<10;i++)
  frame.glints[i/4][i%4]=pow(max(0.,sin(t*(.94+i*.041)+i*3.7)),6.);
 return frame;
}

float radialGlow(float2 offset,float radius) {
 return saturate(1.-length(offset)/radius);
}

float3 chimneySmoke(float3 color,float2 p,float t,ChristmasFrame frame) {
 // Limit the puff work to the chimney and the sky immediately above it.
 float2 position=(p-chimney)*artworkMetric;
 float height=-position.y;
 float lateral=position.x-(.18+.24*flow)*height;
 [branch]if(height<0.||height>.21||abs(lateral)>.015+.27*height)return color;

 // Advect the wisps at the rise speed of the puffs. The bend grows as
 // the smoke clears the lip, leaving the point of emission anchored.
 float2 drifting=float2(lateral,height-t*.018);
 float eddy=noise(float3(drifting*float2(86.,68.),0.));
 float wisps=noise(float3((drifting+float2(eddy*.007,0.))*float2(195.,143.),7.));
 position.x-=(eddy-.5)*min(height*.19,.022);

 // A continuous stream reaches the first few puffs even as a new puff forms.
 float streamRadius=.007+min(height,.055)*.13;
 float stream=1.-smoothstep(0.,streamRadius,abs(position.x-(.13+.24*flow)*height));
 float transmission=1.-stream*(1.-smoothstep(.019,.062,height))*lerp(.29,.42,frame.daylight);
 [unroll]for(int i=0;i<9;i++){
  float4 puff=frame.puffs[i];
  float spread=puff.z,opacity=puff.w;
  float2 delta=position-puff.xy;
  transmission*=1.-opacity*radialGlow(delta,spread);
  transmission*=1.-opacity*.60*radialGlow(delta-spread*float2(-.52,.37),spread*.72);
  transmission*=1.-opacity*.54*radialGlow(delta-spread*float2(.43,-.48),spread*.85);
 }
 float3 smokeColor=lerp(float3(.58,.69,.86),float3(.93,.85,.72),frame.daylight);
 float opacity=(1.-transmission)*(.51+.52*eddy+.46*wisps)*smoothstep(0.,.002,height);
 return lerp(color,smokeColor,saturate(opacity));
}

float3 twinkleTree(float3 color,float2 p,float t,float pixelSize) {
 const float interval=1.65;
 float progress=frac(t/interval)*interval/.85;
 [branch]if(progress>=1.||any(p<float2(.81,.47))||any(p>float2(.94,.77)))return color;
 uint slot=(uint)floor(t/interval);
 float3 lamp=lamps[(slot*7u)%11u];
 float2 delta=(p-lamp.xy)*artworkMetric;
 float pulse=sin(3.141593*progress);
 float radius=artworkAspect*.0038;
 color=lerp(color,lampColors[(uint)lamp.z],.82*pulse*radialGlow(delta,radius*2.));
 color=lerp(color,float3(1.,.96,.80),pulse*radialGlow(delta,radius*1.35));
 float core=1.-smoothstep(-pixelSize,pixelSize,length(delta)-radius*.53);
 return lerp(color,float3(1.,.98,.88),.88*pulse*core);
}

float3 glitterSnow(float3 color,float2 p,float pixelSize,ChristmasFrame frame) {
 [branch]if(p.y<.77||p.y>.95)return color;
 [unroll]for(int i=0;i<10;i++){
  float strength=frame.glints[i/4][i%4]*saturate(detail);
  float size=.0070*(i%3==0?1.25:1.);
  float2 delta=(p-snowGlints[i])*artworkMetric;
  float2 quadrant=abs(delta);
  [branch]if(strength>.08&&all(quadrant<size*1.65)){
   float warm=smoothstep(.4,.8,p.x)*(1.-frame.daylight);
   float3 reflection=lerp(float3(.66,.80,1.),float3(1.,.85,.62),warm);
   float distanceToCenter=length(delta);
   float core=1.-smoothstep(size*.08,size*.24+pixelSize,distanceToCenter);
   float2 reach=saturate(1.-quadrant/size);
   float2 armWidth=max(pixelSize*2.,size*.17)*reach.yx;
   float2 arms=(1.-smoothstep(max(0.,armWidth-pixelSize),armWidth+pixelSize,quadrant))*reach.yx;
   float halo=radialGlow(delta,size*1.65);
   color*=1.-.22*halo*strength;
   color+=reflection*strength*(1.12*core+.84*max(arms.x,arms.y)+.22*halo);
  }
 }
 return color;
}

float4 PS(ChristmasFrame frame) : SV_TARGET {
 float2 cover=artworkCover(resolution);
 float2 p=(frame.uv-.5)*cover+artworkCenter(cover);
 float t=time*movement;
 float daylight=frame.daylight;
 float twilight=4.*daylight*(1.-daylight);
 float2 dx=ddx(p),dy=ddy(p);
 // The local clock spends twenty hours per day at an exact endpoint.
 float3 color;
 [branch]if(daylight==0.)color=nightArtwork.SampleGrad(linearClamp,p,dx,dy).rgb;
 else if(daylight==1.)color=dayArtwork.SampleGrad(linearClamp,p,dx,dy).rgb;
 else {
  float3 night=nightArtwork.SampleGrad(linearClamp,p,dx,dy).rgb;
  float3 day=dayArtwork.SampleGrad(linearClamp,p,dx,dy).rgb;
  color=lerp(night,day,daylight);
  float horizon=1.-smoothstep(.08,.47,abs(p.y-.38));
  color+=twilight*day*float3(.23,.075,.016)*horizon;
 }
 // Only warm highlights and their spill breathe, leaving roof edges intact.
 [branch]if(p.x>.49&&p.x<.94&&p.y>.45&&p.y<.89&&daylight<1.){
  float warmth=saturate((color.r-color.b)*3.);
  float flicker=.024*sin(t*1.41+p.x*32.)+.016*sin(t*2.7+p.x*11.);
  float spill=radialGlow((p-float2(.665,.735))*float2(1.7,1.),.145);
  float2 fade=smoothstep(0.,.018,min(p-float2(.49,.45),float2(.94,.89)-p));
  color+=fade.x*fade.y*(1.-daylight)*(1.+energy*reaction*.3)*
    (warmth*color*(.045+flicker)+float3(.033,.014,.003)*spill*spill);
 }

 float pixelSize=.5*cover.y/resolution.y;
 color=chimneySmoke(color,p,t,frame);
 color=twinkleTree(color,p,t,pixelSize);
 color=glitterSnow(color,p,pixelSize,frame);
 color*=1.+.035*reaction*energy*daylight;
 color=paintTomte(color,p,daylight,frame.tomte);
 if(palette>.5)color*=palette<1.5?float3(1.12,1.015,.88):palette<2.5?float3(.86,.99,1.16):float3(.93,1.04,1.09);
 if(palette>2.5)color=lerp(color,dot(color,float3(.21,.72,.07)),.48);
 return float4(artworkOutput(tone(color),frame.uv*resolution),1.);
}
