#pragma once
#include <windows.h>
#include "video_settings.h"
#include <array>
#include <map>
#include <stdexcept>
#include <string>
#include <filesystem>
#include <vector>
#include <mutex>
#include <optional>
#include <atomic>
#include <chrono>
#include <exception>
namespace worlds {
enum class Scene { Aurora, Orbit, Smoke, Video, Bloom, Off, Silk, Eclipse, Lattice, Drift, Contour, PlasticMetal, Ripples, Mars, Earth, Moon, Jupiter, Saturn, Mercury, Venus, Uranus, Neptune, Pluto, Sun, ForestWater, TropicalParadise, TropicalIsland, SolarSystemJourney, SwedishChristmas };
enum class OutputPreference { Auto, Sdr };
enum class Quality { Eco, Auto, High };
enum class FrameLimit { Auto, Fps30, Fps60 };
struct DisplayPerformance {
    Quality quality=Quality::Auto;
    FrameLimit frameLimit=FrameLimit::Auto;
    bool operator==(const DisplayPerformance&)const=default;
};
enum class Reaction { Off, Gentle, Expressive };
enum class RandomPool { All, SolarSystem };
struct Parameters {
    float brightness=1, movement=1, detail=1, flow=1, turbulence=1, density=1, strength=.5f;
    int palette=0;
};
struct Assignment {
    DisplayPerformance performance;
    OutputPreference output=OutputPreference::Auto;
    Scene scene=Scene::Aurora;
    Parameters params;
    Reaction reaction=Reaction::Off;
    std::wstring video;
    bool fit=false;
    VideoSettings videoSettings;
    // A snapshot keeps shuffled favorites and saved presets independent of future edits.
    std::vector<Scene> playlist;
    bool dayCycle=false,seasonal=false;
    bool random=false;
    int randomInterval=300;
    RandomPool randomPool=RandomPool::All;
    bool showBodyStatistics=false;
    bool journeyShowBodyStatistics=true;
    bool christmasFollowLocalTime=false;
};
// Before 0.7 these controls were shared with other scenes and did nothing here.
inline void migrateWinter(Assignment& a){
 if(a.scene!=Scene::SwedishChristmas)return;
 a.params.detail=a.params.flow=a.params.turbulence=a.params.density=1;
 a.params.palette=0;
 a.reaction=Reaction::Off;
}
struct Appearance { Parameters params; Reaction reaction; };
struct Settings {
    // Keep history out of Assignment, which is copied by the render worker.
    std::map<std::wstring,std::map<Scene,Appearance>> appearances;
    std::vector<Scene> favorites;
    void remember(const std::wstring& id,const Assignment& a){
        if(a.scene!=Scene::Video&&a.scene!=Scene::Off)
            appearances[id][a.scene]={a.params,a.reaction};
    }
    void recall(const std::wstring& id,Assignment& a) const {
        Appearance style{{},Reaction::Off};
        if(auto d=appearances.find(id);d!=appearances.end())
            if(auto i=d->second.find(a.scene);i!=d->second.end())style=i->second;
        a.params=style.params;a.reaction=style.reaction;
    }
    Quality quality=Quality::Auto;
    int fps=60;
    bool pauseBattery=true;
    std::wstring audioDevice;
    std::vector<std::pair<std::wstring,Assignment>> displays;
};
struct Monitor { HMONITOR handle{}; RECT rect{}; std::wstring id,name; double refreshHz=60; LUID adapter{}; };
struct AudioFeatures { float bass=0,mid=0,treble=0,energy=0,transient=0; };
struct PauseState { bool manual=false,locked=false,asleep=false,suspended=false,remote=false,battery=false,covered=false; };
bool shouldPause(const PauseState&,bool pauseBattery);
bool valid(const Parameters&);
float boundedDelta(float seconds);
std::filesystem::path profilePath();
Settings loadSettings(const std::filesystem::path&,bool& replacedUnavailableScenes);
void saveSettings(const std::filesystem::path&,const Settings&);
Assignment assignmentFor(const Settings&,const std::wstring&);
std::string utf8(const std::wstring&);
std::wstring wide(const std::string&);
std::wstring describeError(const std::exception&);
std::string sceneName(Scene);
std::optional<Scene> findScene(const std::string&);
Scene parseScene(const std::string&);
bool isProceduralWorld(Scene);
}
