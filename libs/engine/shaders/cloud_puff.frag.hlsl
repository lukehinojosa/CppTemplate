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

struct Input
{
    float2 side : TEXCOORD0;
    float3 from : TEXCOORD1;
    float3 cloud : TEXCOORD2; // How much cloud there is, how much is in the way of the sun, and how thick it is. That's under 0 where the first has the map in it already.
    float3 spreads : TEXCOORD3;
    float4 sunlight : TEXCOORD4; // And how much of the shade is on the side that's seen
    float4 left : TEXCOORD5;
};

// How much of the noise counts as cloud at a height, from 0 to 1
float getFull(float amount, float part)
{
    const float top = lerp(0.25, 1.0, amount);
    return saturate(amount * 1.5 - 0.35 + cloudSuns[puffLayer * SUN_HEIGHTS].w) * saturate(part * 9.0) * saturate((top - part) / (top * 0.55));
}

float4 main(Input input) : SV_Target0
{
    const float round = saturate(1.0 - dot(input.side, input.side));
    const float4 span = cloudSpans[puffLayer];
    const float up = cloudHeight + input.from.y - span.x;
    const float part = up / span.y;
    if (round <= 0.05 || part <= 0.0 || part >= 1.0)
    {
        discard;
    }
    const float2 along = turnAlong(puffLayer, input.from.xz);
    float amount = input.cloud.x;
    if (input.cloud.z > 0.0)
    {
        const float4 map = cloudMap.SampleLevel(cloudMapSampler, cloudMaps[puffLayer].xy + along * cloudMaps[puffLayer].z, 0.0);
        amount += map[puffLayer] - MAP_LEAST;
    }
    amount = saturate(amount);
    const float full = getFull(amount, part);
    if (full <= 0.02)
    {
        discard;
    }
    const float4 shape = cloudShapes[puffLayer];
    const float3 place = shape.xyz + float3(along, up) * shape.w;
    const float whole = saturate((readNoise(place).r - 1.0 + full) / max(full, 0.05));
    if (whole <= 0.0)
    {
        discard;
    }
    float solid = whole;
    if (input.left.w > 0.0)
    {
        const float small = readNoise(place * SMALL_LUMPS).g;
        const float eaten = lerp(1.0 - small, small, saturate(part * 5.0)) * input.left.w;
        solid = saturate((whole - eaten) / (1.0 - eaten));
    }
    const float hides = 1.0 - exp(-solid * span.z * abs(input.cloud.z) * round * round);
    if (hides < 0.004)
    {
        discard;
    }
    const float beside = getFull(amount, part + sunDirection.y * LUMP / span.y);
    const float3 towards = float3(turnAlong(puffLayer, sunDirection.xz), sunDirection.y) * (LUMP * shape.w);
    const float lump = saturate((readNoise(place + towards).r - 1.0 + beside) / max(beside, 0.05));
    const float depth = (max(input.cloud.y, 0.0) * 1.1 + (lump * 0.13 + solid * 0.02) * span.z) * input.sunlight.w;
    const float given = dot(input.spreads, float3(1.0, 0.75, 0.6) * exp(-depth * float3(1.0, 0.3, 0.08)));
    const float3 around = lerp(cloudBelow, cloudAbove, 0.25 + 0.75 * part) * lerp(0.55, 1.0, part);
    const float3 light = input.sunlight.rgb * given * 0.9 + around * input.left.rgb;
    return float4(light * hides, hides * dot(input.left.rgb, 1.0 / 3.0));
}
