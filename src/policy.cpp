#include "scene_catalog.h"
#include "model.h"
#include <cmath>
#include <algorithm>
namespace worlds {
bool shouldPause(const PauseState& s,bool battery) {
 return s.manual||s.locked||s.asleep||s.suspended||s.remote||s.covered||(battery&&s.battery);
}
bool valid(const Parameters& p) {
 for(float v:{p.brightness,p.movement,p.detail,p.flow,p.turbulence,p.density,p.strength})
  if(!std::isfinite(v)||v<0||v>2) return false;
 return p.palette>=0&&p.palette<=3&&p.strength<=1;
}
float boundedDelta(float t) { return std::isfinite(t)?std::clamp(t,0.f,.05f):0.f; }
Assignment assignmentFor(const Settings& s,const std::wstring& id) {
 for(const auto& [key,value]:s.displays) if(key==id) return value;
 return {};
}
std::string sceneName(Scene s){return shellmenu::describe(s).key;}
std::optional<Scene> findScene(const std::string& key){
 for(auto& v:shellmenu::visualizations)
  if(key==v.key&& &v==&shellmenu::describe(v.scene))return v.scene;
 return std::nullopt;
}
Scene parseScene(const std::string& s) {
 if(auto scene=findScene(s))return *scene;
 throw std::runtime_error("Unsupported World scene");
}
bool isProceduralWorld(Scene scene){return (scene>=Scene::Silk&&scene<=Scene::Ripples)||scene==Scene::ForestWater||scene==Scene::TropicalParadise||scene==Scene::TropicalIsland||scene==Scene::SwedishChristmas;}
}
