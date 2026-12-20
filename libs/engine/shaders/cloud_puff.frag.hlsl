// What's on one card of CloudPuffs: the same cloud as in clouds.hlsli, at one place along the way
#define IS_LIGHT
#define IS_KEPT
Texture2D cloudMap : register(t0, space2);
SamplerState cloudMapSampler : register(s0, space2);
Texture2D cloudNoise : register(t1, space2);
SamplerState cloudNoiseSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "cloud_values.hlsli"
    float3 sunDirection;
    int puffLayer;
#include "fog_values.hlsli"
    float3 eye;
    float puffPad;
};

#include "fog.hlsli"
#include "clouds.hlsli"

#define LUMP 0.09 // Kilometres towards the sun that each lump is shaded from

#define STEEPEST 5.0 // How quickly the noise changes

struct Input
{
    float2 side : TEXCOORD0;
    float3 from : TEXCOORD1;
    float3 cloud : TEXCOORD2; // How much cloud there is, how much is in the way of the sun, and how thick it is. That's under 0 where the first has the map in it already.
    float3 spreads : TEXCOORD3;
    float4 sunlight : TEXCOORD4; // And how much of the shade is on the side that's seen
    float4 left : TEXCOORD5;
    float4 place : TEXCOORD6; // In the noise, and how far up it's seen towards
    float3 towards : TEXCOORD7;
};

// How much of the noise counts as cloud at a height, from 0 to 1
float getFull(float amount, float part)
{
    const float top = lerp(0.25, 1.0, amount);
    return saturate(amount * 1.5 - 0.35 + cloudSuns[puffLayer * SUN_HEIGHTS].w) * saturate((part - UNEVEN * (1.0 - amount)) * 9.0) * saturate((top - part) / (top * 0.55));
}

float4 main(Input input) : SV_Target0
{
    const float round = saturate(1.0 - dot(input.side, input.side));
    const float pixel = length(fwidth(input.place.xyz)); // How much of the noise it covers
    const float4 span = cloudSpans[puffLayer];
    const float up = cloudHeight + input.from.y - span.x;
    const float part = up / span.y;
    if (round <= 0.05 || part <= 0.0 || part >= 1.0)
    {
        discard;
    }
    float amount = input.cloud.x;
    if (input.cloud.z > 0.0)
    {
        const float2 at = cloudMaps[puffLayer].xy + turnAlong(puffLayer, input.from.xz) * cloudMaps[puffLayer].z;
        const float4 map = cloudMap.SampleLevel(cloudMapSampler, at, 0.0);
        amount = saturate(amount + map[puffLayer] - MAP_LEAST) * getRolled(puffLayer, at);
    }
    amount = saturate(amount);
    const float full = getFull(amount, part);
    if (full <= 0.02)
    {
        discard;
    }
    const float2 wide = readNoise(input.place.xyz);
    const float whole = saturate((wide.r - 1.0 + full) / max(full, EDGE));
    if (whole <= 0.0)
    {
        discard;
    }
    // An edge thinner than a pixel would look like steps
    const float covered = saturate((wide.r - 1.0 + full) / max(pixel * STEEPEST, 1e-5));
    float solid = whole;
    if (input.left.w > 0.0)
    {
        const float eaten = findEaten(wide, readNoise(input.place.xyz * SMALL_LUMPS), saturate(part * 3.0) * saturate(amount * 1.6 - 0.1)) * input.left.w;
        solid = saturate((whole - eaten) / (1.0 - eaten));
    }
    const float hides = (1.0 - exp(-solid * span.z * abs(input.cloud.z) * round * round)) * covered;
    if (hides < 0.004)
    {
        discard;
    }
    const float beside = getFull(amount, part + sunDirection.y * LUMP / span.y);
    const float lump = saturate((readNoise(input.place.xyz + input.towards).r - 1.0 + beside) / max(beside, EDGE));
    const float depth = (max(input.cloud.y, 0.0) * 1.1 + (lump * 0.13 + solid * 0.02) * span.z) * input.sunlight.w;
    const float3 around = getAround(part, getUsualOpen(part));
    const float3 light = input.sunlight.rgb * dot(input.spreads, getSunThrough(depth)) + around * input.left.rgb;
    return float4(light * hides, hides * dot(input.left.rgb, 1.0 / 3.0));
}
