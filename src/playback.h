#pragma once
#include "render_bindings.h"
#include "renderer.h"
#include "scene_catalog.h"
#include <cmath>
#include <iomanip>
#include <sstream>
namespace worlds {
inline bool usesAudio(const Assignment& a){
 return shellmenu::builtIn(a.scene)&&a.reaction!=Reaction::Off&&a.params.strength>0&&a.params.movement>0;
}
struct FrameRate {
 double start=0, gpu=0;
 unsigned count=0, timed=0;
 void record(double ms){++count;if(ms>0&&std::isfinite(ms)){gpu+=ms;++timed;}}
 std::wstring report(double now,bool active){
  std::wostringstream out;
  if(!active)out<<L"Idle";
  else if(start>0&&now-start>=.5&&count){
   out<<std::fixed<<std::setprecision(1)<<count/(now-start)<<L" FPS";
   if(timed)out<<L" · "<<std::setprecision(2)<<gpu/timed<<L" ms GPU";
  }else out<<L"Waiting for frames";
  start=now;gpu=0;count=timed=0;return out.str();
 }
};
// Integrate each independent speed; edits affect future steps, never past time.
struct PlaybackClock {
 double elapsed=0, motion=0, wind=0;
 bool fadeIn=false;
 void reset(Scene previous,Scene next){
  elapsed=motion=wind=0;
  fadeIn=shellmenu::builtIn(previous)&&shellmenu::builtIn(next);
 }
 FrameData advance(const Assignment& a,AudioFeatures sound,double delta,int quality){
  const auto& p=a.params;
  elapsed+=delta;
  double step=delta*p.movement;
  motion+=step;
  wind+=step*p.flow;
  FrameData data;
  data.time=float(motion);
  data.dt=boundedDelta(float(delta));
  if(a.scene==Scene::Smoke)data.dt*=p.movement;
  data.brightness=p.brightness;
  if(fadeIn){
   // Fade up the new scene without retaining a second renderer or scene assets.
   double v=std::min(1.,elapsed/.38);
   data.brightness*=float(.16+.84*v*v*(3.-2.*v));
   if(v>=1.)fadeIn=false;
  }
  data.movement=1;
  data.detail=p.detail;data.flow=p.flow;
  data.turbulence=p.turbulence;data.density=p.density;data.palette=float(p.palette);
  data.reaction=usesAudio(a)?(a.reaction==Reaction::Gentle?.35f:1.f)*p.strength:0;
  data.bass=sound.bass;data.mid=sound.mid;data.treble=sound.treble;
  data.energy=sound.energy;data.impulse=sound.transient;
  if(isProceduralWorld(a.scene)||shellmenu::describe(a.scene).solar)data.spare[binding::quality]=float(quality);
  if(a.scene==Scene::SwedishChristmas){
   data.spare[binding::elapsed]=float(1.+std::fmod(elapsed,86400.));
   // Preserve sub-frame precision for fast falling flakes after weeks of uptime.
   data.spare[binding::motionBlock]=float(motion-std::fmod(motion,256.));
   data.spare[binding::motionRemainder]=float(std::fmod(motion,256.));
   data.spare[binding::windBlock]=float(wind-std::fmod(wind,256.));
   data.spare[binding::windRemainder]=float(std::fmod(wind,256.));
  }
  if(isProceduralWorld(a.scene)||a.scene==Scene::Orbit||a.scene==Scene::Bloom)data.spare[binding::windClock]=float(wind+1.);
  return data;
 }
};
}
