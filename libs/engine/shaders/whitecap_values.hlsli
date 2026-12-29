// What Whitecaps::tell() tells a shader, inside its block of values
#include "wind_values.hlsli"
    float4 capMoves; // How far foam was blown along, the time, and how readily water turns white
    float2 capLines; // Which way it blows without its gusts
    float capWind; // One over how steep small waves are in the wind without its gusts, or 0 without any wind
    float capCover; // The share that's white in the wind without its gusts
