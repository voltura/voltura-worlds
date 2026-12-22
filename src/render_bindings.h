#pragma once
namespace worlds::binding {
// The scene root table spans three contiguous SRVs. Keep the pre-existing
// Smoke and video ranges between the sky table and Mars reserved.
inline constexpr unsigned countPerScene=3;
inline constexpr unsigned scene=66;
inline constexpr unsigned aurora=69;
inline constexpr unsigned orbit=72;
inline constexpr unsigned sky=82;
inline constexpr unsigned mars=393;
inline constexpr unsigned earth=396;
inline constexpr unsigned moon=399;
inline constexpr unsigned jupiter=402;
inline constexpr unsigned saturn=405;
inline constexpr unsigned mercury=408;
inline constexpr unsigned pluto=411;
inline constexpr unsigned sun=414;
inline constexpr unsigned forest=417;
inline constexpr unsigned paradise=420;
inline constexpr unsigned island=423;
inline constexpr unsigned winter=426;
inline constexpr unsigned heapSize=winter+countPerScene;
inline constexpr unsigned quality=0,localHour=1,elapsed=3,windClock=5,directArtwork=7;
inline constexpr unsigned motionBlock=8,motionRemainder=9,windBlock=10,windRemainder=11;
inline constexpr unsigned projectedX=8,projectedY=9,projectedRadius=10;
}
