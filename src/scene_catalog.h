#pragma once
#include "model.h"
#include <string_view>
namespace worlds::shellmenu {
// String IDs are the IPC contract; scene enum values and array offsets are not.
struct Visualization { Scene scene; const wchar_t* name; const wchar_t* id; const char* key; bool solar=false; };
inline constexpr Visualization visualizations[]={
 {Scene::Aurora,L"Aurora",L"aurora","aurora"},{Scene::Orbit,L"Orbit",L"orbit","orbit"},
 {Scene::Mars,L"Mars",L"mars","mars",true},{Scene::Earth,L"Earth",L"earth","earth",true},
 {Scene::Moon,L"Moon",L"moon","moon",true},{Scene::Jupiter,L"Jupiter",L"jupiter","jupiter",true},
 {Scene::Saturn,L"Saturn",L"saturn","saturn",true},{Scene::Mercury,L"Mercury",L"mercury","mercury",true},
 {Scene::Venus,L"Venus",L"venus","venus",true},{Scene::Neptune,L"Neptune",L"neptune","neptune",true},
 {Scene::Uranus,L"Uranus",L"uranus","uranus",true},{Scene::Pluto,L"Pluto",L"pluto","pluto",true},
 {Scene::Sun,L"Sun",L"sun","sun",true},{Scene::Smoke,L"Smoke",L"smoke","smoke"},
 {Scene::Bloom,L"Bloom",L"bloom","bloom"},{Scene::Silk,L"Silk",L"silk","silk"},
 {Scene::Eclipse,L"Eclipse",L"eclipse","eclipse"},{Scene::Lattice,L"Lattice",L"lattice","lattice"},
 {Scene::Drift,L"Drift",L"drift","drift"},{Scene::Contour,L"Contour",L"contour","contour"},
 {Scene::PlasticMetal,L"Plastic metal",L"plastic-metal","plastic_metal"},{Scene::Ripples,L"Ripples",L"ripples","ripples"},
 {Scene::ForestWater,L"Forest Water",L"forest-water","forest_water"},
 {Scene::TropicalParadise,L"Tropical Paradise",L"tropical-paradise","tropical_paradise"},
 {Scene::TropicalIsland,L"Tropical Island",L"tropical-island","tropical_island"},
 {Scene::SwedishChristmas,L"Swedish Christmas",L"swedish-christmas","swedish_christmas"},
 {Scene::SolarSystemJourney,L"Solar System Journey",L"solar_system_journey","solar_system_journey",true},
 {Scene::Off,L"Random",L"random","random"},{Scene::Off,L"Random Solar System",L"random-solar","random_solar"},
 {Scene::Off,L"Off",L"off","off"},{Scene::Video,L"Imported video",L"video","video"}
};
inline constexpr bool builtIn(Scene s){return s!=Scene::Off&&s!=Scene::Video;}
inline constexpr const Visualization& describe(Scene scene){
 for(auto& v:visualizations)if(v.scene==scene&&(scene!=Scene::Off||std::string_view(v.key)=="off"))return v;
 throw std::runtime_error("Unknown World");
}
inline std::wstring playbackLabel(const Assignment& a){
 if(a.dayCycle){
  std::wstring title=L"Daily";
  if(a.seasonal)title+=L" (Dec: Swedish Christmas)";
  for(auto world:a.playlist)title+=std::wstring(L" · ")+describe(world).name;
  return title;
 }
 if(!a.playlist.empty())return L"Shuffle favorites ("+std::to_wstring(a.playlist.size())+L")";
 if(a.random)return a.randomPool==RandomPool::SolarSystem?L"Random Solar System":L"Random";
 return describe(a.scene).name;
}
inline constexpr bool adaptiveDetail(Scene s){
 switch(s){
 case Scene::Smoke:case Scene::Silk:case Scene::Eclipse:case Scene::Drift:
 case Scene::Contour:case Scene::Lattice:case Scene::PlasticMetal:case Scene::Ripples:case Scene::Sun:case Scene::ForestWater:
 case Scene::Earth:case Scene::Mars:case Scene::Venus:case Scene::Neptune:
 case Scene::Uranus:case Scene::SolarSystemJourney:case Scene::TropicalIsland:return true;
 default:return false;
 }
}
}
