#pragma once
#include "model.h"

namespace worlds {
// Labels follow the persisted parameter and palette order. Scenes sharing a
// material can reuse the same control names without sharing adjustments.
struct WorldControls {
 std::array<const wchar_t*,7> names;
 std::array<const wchar_t*,4> palettes;
};
inline constexpr WorldControls worldControls(Scene scene){
 constexpr std::array uranusNames{L"Brightness",L"Movement",L"Cloud detail",L"Band contrast",L"Cloud drift",L"Atmosphere",L"Audio strength"};
 constexpr std::array islandNames{L"Brightness",L"Movement",L"Water detail",L"Wave speed",L"Swell strength",L"Palm breeze",L"Audio strength"};
 constexpr std::array tropicalNames{L"Brightness",L"Movement",L"Water detail",L"Waterfall flow",L"Water ripples",L"Foliage breeze",L"Audio strength"};
 constexpr std::array forestNames{L"Brightness",L"Movement",L"Detail",L"Flow",L"Turbulence",L"Floating leaves",L"Audio strength"};
 constexpr std::array winterNames{L"Brightness",L"Movement",L"Snow detail",L"Wind",L"Gusts",L"Snowfall",L"Audio strength"};
 constexpr std::array orbitNames{L"Brightness",L"Movement",L"Rock detail",L"Cloud drift",L"Mineral variation",L"Ring light",L"Audio strength"};
 constexpr std::array auroraNames{L"Brightness",L"Movement",L"Veil detail",L"Drift",L"Folds",L"Filaments",L"Audio strength"};
 constexpr std::array regularNames{L"Brightness",L"Movement",L"Detail",L"Flow",L"Turbulence",L"Density",L"Audio strength"};
 constexpr std::array journeyNames{L"Brightness",L"Tour speed",L"Surface detail",L"Camera drift",L"Surface activity",L"Atmosphere",L"Audio strength"};
 constexpr std::array sunNames{L"Brightness",L"Movement",L"Surface detail",L"Camera drift",L"Solar activity",L"Corona",L"Audio strength"};
 constexpr std::array plutoNames{L"Brightness",L"Movement",L"Surface detail",L"Camera drift",L"Sun angle",L"Atmosphere",L"Audio strength"};
 constexpr std::array mercuryNames{L"Brightness",L"Movement",L"Terrain relief",L"Camera drift",L"Sun angle",L"Surface contrast",L"Audio strength"};
 constexpr std::array marsNames{L"Brightness",L"Movement",L"Terrain relief",L"Camera drift",L"Dust variation",L"Atmosphere",L"Audio strength"};
 constexpr std::array cloudNames{L"Brightness",L"Movement",L"Cloud detail",L"Camera drift",L"Cloud drift",L"Atmosphere",L"Audio strength"};
 constexpr std::array moonNames{L"Brightness",L"Movement",L"Terrain relief",L"Camera drift",L"Sun angle",L"Earth light",L"Audio strength"};
 constexpr std::array tropicalPalettes{L"Natural",L"Warm sunlight",L"Cool lagoon",L"Soft overcast"};
 constexpr std::array forestPalettes{L"Natural",L"Summer",L"Autumn",L"Overcast"};
 constexpr std::array journeyPalettes{L"Original body colors",L"Warm / golden Sun",L"Cool / amber Sun",L"Neutral survey"};
 constexpr std::array regularPalettes{L"Teal / violet / gold",L"Emerald / blue",L"Ember / gold",L"Silver"};
 constexpr std::array uranusPalettes{L"Webb-inspired",L"Pale aqua",L"Cool blue",L"Neutral survey"};
 constexpr std::array neptunePalettes{L"Cinematic blue",L"Natural blue-green",L"Deep azure",L"Neutral survey"};
 constexpr std::array venusPalettes{L"Natural Venus",L"Warm sulfur",L"Cool ivory",L"Neutral survey"};
 constexpr std::array sunPalettes{L"SDO orange (false color)",L"Golden corona (false color)",L"Deep amber (false color)",L"Neutral intensity (false color)"};
 constexpr std::array plutoPalettes{L"Natural Pluto",L"Warm ice",L"Cool ice",L"Neutral survey"};
 constexpr std::array mercuryPalettes{L"Natural Mercury",L"Warm stone",L"Cool gray",L"Neutral survey"};
 constexpr std::array marsPalettes{L"Natural Mars",L"Warm dust",L"Cool dusk",L"Survey neutral"};
 constexpr std::array saturnPalettes{L"Natural Saturn",L"Warm gold",L"Cool haze",L"Neutral survey"};
 constexpr std::array jupiterPalettes{L"Natural Jupiter",L"Warm belts",L"Cool haze",L"Neutral survey"};
 constexpr std::array moonPalettes{L"Natural Moon",L"Warm sunlight",L"Cool silver",L"Neutral survey"};
 constexpr std::array earthPalettes{L"Natural Earth",L"Warm daylight",L"Cool daylight",L"Neutral survey"};
 constexpr std::array winterPalettes{L"Natural",L"Candlelight",L"Blue hour",L"Moonlight"};
 constexpr std::array orbitPalettes{L"Natural",L"Ocean",L"Amber",L"Cool sky"};
 switch(scene){
 case Scene::Aurora:return {auroraNames,regularPalettes};
 case Scene::Orbit:return {orbitNames,orbitPalettes};
 case Scene::SwedishChristmas:return {winterNames,winterPalettes};
 case Scene::SolarSystemJourney:return {journeyNames,journeyPalettes};
 case Scene::TropicalIsland:return {islandNames,tropicalPalettes};
 case Scene::TropicalParadise:return {tropicalNames,tropicalPalettes};
 case Scene::ForestWater:return {forestNames,forestPalettes};
 case Scene::Sun:return {sunNames,sunPalettes};
 case Scene::Pluto:return {plutoNames,plutoPalettes};
 case Scene::Uranus:return {uranusNames,uranusPalettes};
 case Scene::Mercury:return {mercuryNames,mercuryPalettes};
 case Scene::Saturn:return {cloudNames,saturnPalettes};
 case Scene::Jupiter:return {cloudNames,jupiterPalettes};
 case Scene::Venus:return {cloudNames,venusPalettes};
 case Scene::Neptune:return {cloudNames,neptunePalettes};
 case Scene::Moon:return {moonNames,moonPalettes};
 case Scene::Earth:return {cloudNames,earthPalettes};
 case Scene::Mars:return {marsNames,marsPalettes};
 default:return {regularNames,regularPalettes};
 }
}
}
