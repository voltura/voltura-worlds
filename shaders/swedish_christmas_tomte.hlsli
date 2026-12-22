// The first 72 x 96 pose in the Julkalender atlas has both legs exposed.
// Sample its coat, trousers and boots separately to animate the legs independently.
static const float2 tomteAtlasSize=float2(288.,96.);
static const float2 tomteCoatHem=float2(37.,70.);
static const float tomtePixel=.86/941.;
static const float tomteStride=43.;
static const float tomteCycle=1.12;
static const float tomteStance=.60;

struct TomteLegArt {
 float2 hip, knee, ankle;
 float bootAngle, ankleHeight;
};
static const TomteLegArt farLegArt={float2(28.,69.),float2(21.,77.),float2(14.5,85.5),.60,6.1};
static const TomteLegArt nearLegArt={float2(44.,69.),float2(49.5,77.),float2(55.,85.),-.34,6.7};

float2 tomteTurn(float2 v,float angle) {
 float s,c;
 sincos(angle,s,c);
 return float2(c*v.x-s*v.y,s*v.x+c*v.y);
}

float2 artworkCover(float2 viewport) {
 float2 cover=float2(viewport.x/viewport.y/artworkAspect,1.);
 return cover/max(1.,cover.x);
}

float2 artworkCenter(float2 cover) {
 return float2(lerp(.5,.66,1.-cover.x),.5);
}

float2 tomteAnkle(float phase,float floorY,float ankleHeight,out float roll) {
 // During stance, the foot advances relative to the figure at its exact
 // travel speed, keeping the contact point planted in artwork coordinates.
 float x=tomteStride*(phase-.5*tomteStance);
 float plant=saturate(phase/tomteStance);
 roll=.23*(1.-smoothstep(0.,.20,plant))-.36*smoothstep(.70,1.,plant);
 float2 ankle=float2(x,floorY-ankleHeight);
 float2 toe=float2(-8.,ankleHeight),heel=float2(6.,ankleHeight);
 if(phase<=tomteStance){
  float2 pivot=roll>=0.?heel:toe;
  return ankle+pivot-tomteTurn(pivot,roll);
 }
 float swing=(phase-tomteStance)/(1.-tomteStance);
 float reach=swing*swing*swing*(10.+swing*(-15.+6.*swing));
 ankle.x-=tomteStride*reach;
 ankle.y-=7.5*sin(3.141593*swing);
 roll=lerp(-.36,.23,smoothstep(.12,.95,swing))-.17*sin(3.141593*swing);
 // Match the heel and toe contact pivots at the ends of the airborne phase.
 return ankle+lerp(toe-tomteTurn(toe,-.36),heel-tomteTurn(heel,.23),reach);
}

float2 tomteKnee(float2 hip,float2 ankle) {
 const float thigh=12.,shin=11.5;
 float2 axis=normalize(ankle-hip);
 float reach=min(length(ankle-hip),thigh+shin-.01);
 float along=(thigh*thigh-shin*shin+reach*reach)/(2.*reach);
 return hip+axis*along+float2(-axis.y,axis.x)*sqrt(max(0.,thigh*thigh-along*along));
}

void poseTomte(float2 cover,out float4 pose[5]) {
 [unroll]for(int i=0;i<5;i++)pose[i]=0.;

 const float period=15.*60.;
 float slot=floor(winterElapsed()/period);
 float delay=slot==0.?80.:lerp(75.,195.,hash(float3(slot,19.,6.)));
 float age=winterElapsed()-slot*period-delay;
 if(age<0.||age>60.)return;

 float2 center=artworkCenter(cover);
 float x=center.x+.5*cover.x+48.*tomtePixel/artworkAspect
        -age*(tomteStride/tomteCycle)*tomtePixel/artworkAspect;
 if(x<center.x-.5*cover.x-48.*tomtePixel/artworkAspect)return;

 // Follow the snowbank and keep the feet in the wide crop.
 float slope=(x-.80)/.40;
 float ground=min(.825+.034*exp(-slope*slope),.5+.46*cover.y);
 float cycles=age/tomteCycle;
 float wave=sin(6.283185*cycles);
 float bob=cos(12.566370*(cycles-.27));
 float2 hip=float2(.7*wave,-24.3-1.15*bob);
 float farRoll,nearRoll;
 float2 farAnkle=tomteAnkle(frac(cycles+.5),-.9,farLegArt.ankleHeight,farRoll);
 float2 nearAnkle=tomteAnkle(frac(cycles),.3,nearLegArt.ankleHeight,nearRoll);
 float2 farKnee=tomteKnee(hip+float2(-1.,0.),farAnkle);
 float2 nearKnee=tomteKnee(hip+float2(2.,0.),nearAnkle);
 pose[0]=float4(x,ground,hip);
 pose[1]=float4(farKnee,nearKnee);
 pose[2]=float4(farAnkle,nearAnkle);
 pose[3]=float4(farRoll,nearRoll,wave,1.);
 pose[4].xy=float2(-.024*wave,.075*sin(6.283185*(cycles-.12)));
}

float4 sampleTomte(float2 p,float mip) {
 if(any(p<0.)||p.x>=72.||p.y>=96.)return 0.;
 return tomteArtwork.SampleLevel(linearClamp,p/tomteAtlasSize,mip);
}

float4 tomteOver(float4 front,float4 back) {
 // Both layers carry premultiplied color.
 return front+back*(1.-front.a);
}

float4 tomteCloth(float2 p,float2 start,float2 end,float2 artStart,float2 artEnd,
                  float width,float overlap,float mip) {
 float lengthToJoint=length(end-start);
 float2 axis=(end-start)/lengthToJoint;
 float2 artAxis=normalize(artEnd-artStart);
 float along=dot(p-start,axis);
 float across=dot(p-start,float2(-axis.y,axis.x));
 float coverage=smoothstep(-overlap-1.,-overlap,along)
               *(1.-smoothstep(lengthToJoint+overlap,lengthToJoint+overlap+1.,along))
               *(1.-smoothstep(width-1.,width,abs(across)));
 if(coverage<=0.)return 0.;
 float2 samplePoint=lerp(artStart,artEnd,along/lengthToJoint)+across*float2(-artAxis.y,artAxis.x);
 float4 cloth=sampleTomte(samplePoint,mip);
 cloth.a*=coverage;
 return float4(cloth.rgb*cloth.a,cloth.a);
}

float4 paintTomteLeg(float2 p,float2 hip,float2 knee,float2 ankle,float roll,
                     TomteLegArt art,float mip) {
 float4 thigh=tomteCloth(p,hip,knee,art.hip,art.knee,9.,3.,mip);
 float4 shin=tomteCloth(p,knee,ankle,art.knee,art.ankle,7.5,2.,mip);
 float2 bootPoint=art.ankle+tomteTurn(p-ankle,art.bootAngle-roll);
 float along=dot(bootPoint-art.ankle,normalize(art.ankle-art.knee));
 float4 boot=sampleTomte(bootPoint,mip);
 boot.a*=smoothstep(-5.,-3.,along)*(1.-smoothstep(11.,13.,length(bootPoint-art.ankle)));
 return tomteOver(float4(boot.rgb*boot.a,boot.a),tomteOver(shin,thigh));
}

float tomteFootShadow(float2 p,float2 ankle,float floorY,float ankleHeight) {
 float lift=max(0.,floorY-ankleHeight-ankle.y);
 float2 offset=p-float2(ankle.x-1.5,floorY+.8);
 float2 scale=float2(10.+lift*.5,2.2+lift*.28);
 return exp(-dot(offset/scale,offset/scale))*.30/(1.+lift*.24);
}

float3 paintTomte(float3 color,float2 artworkUV,float daylight,float4 pose[5]) {
 [branch]if(pose[3].w==0.)return color;
 float2 p=(artworkUV-pose[0].xy)*artworkMetric/tomtePixel;
 [branch]if(any(p<float2(-54.,-96.))||any(p>float2(46.,18.)))return color;

 float2 hip=pose[0].zw;
 float2 farAnkle=pose[2].xy,nearAnkle=pose[2].zw;
 float shadow=tomteFootShadow(p,farAnkle,-.9,farLegArt.ankleHeight)
             +tomteFootShadow(p,nearAnkle,.3,nearLegArt.ankleHeight);
 float2 bodyShadow=(p-float2(2.,1.))/float2(21.,3.8);
 shadow+=.18*exp(-dot(bodyShadow,bodyShadow));
 color*=1.-saturate(shadow)*float3(.82,.71,.53);

 float mip=clamp(log2(artworkCover(resolution).y/(resolution.y*tomtePixel)),0.,2.);
 float4 farLeg=paintTomteLeg(p,hip+float2(-1.,0.),pose[1].xy,farAnkle,pose[3].x,farLegArt,mip);
 float4 nearLeg=paintTomteLeg(p,hip+float2(2.,0.),pose[1].zw,nearAnkle,pose[3].y,nearLegArt,mip);
 farLeg.rgb*=.72;
 float4 legs=tomteOver(nearLeg,farLeg);

 float2 coatPoint=tomteCoatHem+tomteTurn(p-hip,pose[4].x);
 float2 lanternPivot=float2(7.5,49.);
 float lanternWeight=(1.-smoothstep(12.,20.,coatPoint.x))*smoothstep(48.,58.,coatPoint.y);
 coatPoint=lerp(coatPoint,lanternPivot+tomteTurn(coatPoint-lanternPivot,pose[4].y),lanternWeight);
 coatPoint.x+=1.2*pose[3].z*smoothstep(42.,54.,coatPoint.x)*smoothstep(35.,56.,coatPoint.y);
 float hem=70.5-.006*(coatPoint.x-37.)*(coatPoint.x-37.);
 // The lantern hangs low at the left of the coat.
 hem=lerp(70.5,hem,smoothstep(14.,21.,coatPoint.x));
 float4 coat=sampleTomte(coatPoint,mip);
 coat.a*=1.-smoothstep(hem-.65,hem+.65,coatPoint.y);
 float4 figure=tomteOver(float4(coat.rgb*coat.a,coat.a),legs);

 float2 lantern=coatPoint-float2(7.,64.);
 float glow=exp(-dot(lantern,lantern)/48.);
 float2 lightOnSnow=(p-float2(-28.,1.))/float2(17.,6.);
 color+=float3(.62,.27,.055)*(glow*.23+exp(-dot(lightOnSnow,lightOnSnow))*.16)*(1.-.84*daylight);
 float3 light=lerp(float3(.73,.79,.96),float3(1.05,1.05,1.03),daylight);
 figure.rgb*=lerp(light,1.,glow);
 return color*(1.-figure.a)+figure.rgb;
}
