// Follows the light back through volumes of cloud, for part of a view, or for the picture of every way that's kept.
// With IS_FAR it only finds how far off they are.
#include "picture.hlsli"
#include "colors.hlsli"

Texture2D cloudMap : register(t0, space2);
SamplerState cloudMapSampler : register(s0, space2);
Texture2D cloudNoise : register(t1, space2);
SamplerState cloudNoiseSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "cloud_values.hlsli"
    float3 sunDirection;
    float followPad;
#include "fog_values.hlsli"
#include "eye_values.hlsli"
};

#include "fog.hlsli"
#include "clouds.hlsli"
#include "cloud_sky.hlsli"

// Evenly spread over any few pixels next to each other, and over frames
float getSpreadChance(float2 pixel)
{
    return frac(52.9829189 * frac(dot(pixel + 5.588238 * cloudSeed, float2(0.06711056, 0.00583715))));
}

float4 main(PictureVertex input) : SV_Target0
{
#ifdef IS_KEPT
    const float3 dir = fromKeptPlace(input.place);
#else
    const float3 dir = normalize(rayCorner + rayAcross * input.place.x + rayAlong * input.place.y);
#endif
    float distance;
#ifdef IS_FAR
    const float4 found = followClouds(dir, 0.5, false, distance);
    return float4(distance, found.a, 0.0, 1.0);
#else
#ifdef IS_KEPT
    return followClouds(dir, 0.5, true, distance);
#else
    return followClouds(dir, getSpreadChance(input.clipPosition.xy), true, distance);
#endif
#endif
}
