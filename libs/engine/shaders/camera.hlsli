// What a shader for a camera can use, after its block of values. Places go from 0,0 at the bottom left to 1,1. Such a
// shader has a function float3 change(float2 place) that gives the colour there, as it's seen on the screen.
#include "picture.hlsli"
#include "colors.hlsli"
#include "bend.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D distanceMap : register(t1, space2);
SamplerState distanceMapSampler : register(s1, space2);

// Back inside from past an edge, as in a mirror
float2 keepInside(float2 place)
{
    return 1.0 - abs(1.0 - abs(place));
}

float3 readPicture(float2 place)
{
    return texture0.SampleLevel(texture0Sampler, keepInside(place), 0.0).rgb;
}

// Metres from the camera, straight ahead. It's a million for the sky, and where nothing is known.
float readDistance(float2 place)
{
    const float2 inside = keepInside(place);
    const float2 there = cameraBend != 0.0 ? bendLight(inside, cameraBend, float2(size.x / size.y, 1.0)) : inside;
    const float stored = distanceMap.SampleLevel(distanceMapSampler, there, 0.0).r;
    return hasDistances != 0 && stored < 1.0 ? depthScale / max(depthEnd - stored, 1e-9) : 1e6;
}

float getBrightness(float3 color)
{
    return dot(color, float3(0.2126, 0.7152, 0.0722));
}

// Looks random, from 0 to 1, and the same each time for the same place
float scatter(float2 place)
{
    return frac(sin(dot(place, float2(12.9898, 78.233))) * 43758.5453);
}

float3 change(float2 place);

float4 main(PictureVertex input) : SV_Target0
{
    return float4(change(input.place), 1.0);
}
