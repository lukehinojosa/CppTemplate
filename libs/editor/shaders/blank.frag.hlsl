// Leaves the picture as it is, to begin a shader for a camera with. Each value below shows in the Inspector, with what's
// beside it: what it is at first, the least and most it can be, and what it's for.
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float amount; // 1 from 0 to 1: How much of the change shows
};
#include "camera.hlsli"

// The colour of the picture at a place, which goes from 0,0 at the bottom left to 1,1. There's also readDistance(place),
// in metres, getBrightness(color), scatter(place) for something random, time in seconds, and size, the picture's in pixels.
float3 change(float2 place)
{
    const float3 color = readPicture(place);
    const float3 changed = color; // What it should be instead
    return lerp(color, changed, amount);
}
