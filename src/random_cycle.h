#pragma once
#include "scene_catalog.h"
#include "body_catalog.h"
#include <algorithm>
#include <random>

namespace worlds {
// The full tour is longer than most shuffle intervals. Choose it explicitly
// or put it in a personal playlist to include it in a shorter rotation.
inline constexpr bool standardShuffle(Scene scene){
 return shellmenu::builtIn(scene)&&scene!=Scene::SolarSystemJourney;
}
inline constexpr std::array randomIntervals{30,60,120,300,600,900,1800};
inline bool validRandomInterval(int seconds){return std::find(randomIntervals.begin(),randomIntervals.end(),seconds)!=randomIntervals.end();}
inline bool validRandomScene(Scene scene,RandomPool pool){return pool==RandomPool::SolarSystem?bodyFacts(scene)!=nullptr:pool==RandomPool::All&&standardShuffle(scene);}
inline void readPlaylistEntry(Assignment& a,const std::string& key){
 auto scene=parseScene(key);
 if(scene==Scene::Video||scene==Scene::Off||std::find(a.playlist.begin(),a.playlist.end(),scene)!=a.playlist.end())
  throw std::runtime_error("Invalid World playlist");
 a.playlist.push_back(scene);
}
inline bool validPlaylist(const Assignment& a){
 if(a.dayCycle)return !a.random&&a.playlist.size()==4&&
   ((a.seasonal&&a.scene==Scene::SwedishChristmas)||std::find(a.playlist.begin(),a.playlist.end(),a.scene)!=a.playlist.end());
 if(a.seasonal)return false;
 if(a.playlist.empty())return !a.random||validRandomScene(a.scene,a.randomPool);
 return a.random&&a.randomPool==RandomPool::All&&a.playlist.size()>=2&&
   std::find(a.playlist.begin(),a.playlist.end(),a.scene)!=a.playlist.end();
}
inline Scene scheduledScene(const Assignment& a){
 SYSTEMTIME local{};GetLocalTime(&local);
 if(a.seasonal&&local.wMonth==12)return Scene::SwedishChristmas;
 auto h=local.wHour;
 return a.playlist[h<6||h>=22?3:h<10?0:h<17?1:2];
}
// Each display owns its shuffle and countdown; elapsed time is active playback time.
class RandomCycle {
 std::mt19937 engine_{std::random_device{}()};
 std::vector<Scene> bag_;
 RandomPool pool_=RandomPool::All;
 size_t next_=bag_.size();
 uint64_t elapsed_=0;
 bool started_=false;
 int interval_=0;
public:
 void reset(bool keepScene=false,RandomPool pool=RandomPool::All){next_=bag_.size();elapsed_=0;started_=keepScene;pool_=pool;}
 bool advance(Assignment& a,uint64_t milliseconds,bool active){
  if(a.dayCycle&&a.playlist.size()==4&&active){
   auto next=scheduledScene(a);if(a.scene==next)return false;
   a.scene=next;return true;
  }
  if(!a.random){reset();return false;}
  if(pool_!=a.randomPool)reset(false,a.randomPool);
  if(interval_!=a.randomInterval){interval_=a.randomInterval;elapsed_=0;}
  if(!active)return false;
  if(started_){elapsed_+=milliseconds;if(elapsed_<uint64_t(a.randomInterval)*1000)return false;}
  elapsed_=0;started_=true;
  if(next_==bag_.size()){
   bag_.clear();
   if(!a.playlist.empty())bag_=a.playlist;
   else if(pool_==RandomPool::SolarSystem){for(const auto& body:bodyCatalog)bag_.push_back(body.scene);}
   else for(auto& v:shellmenu::visualizations)if(standardShuffle(v.scene))bag_.push_back(v.scene);
   std::shuffle(bag_.begin(),bag_.end(),engine_);next_=0;
   // Avoid an immediate repeat, including at the boundary between shuffles.
   if(bag_[0]==a.scene)std::swap(bag_[0],bag_[1]);
  }
  a.scene=bag_[next_++];return true;
 }
};
}
