// Draws some of the grid in cloud_grid.hlsli
#include "picture.hlsli"

Texture2D cloudMap : register(t0, space2);
SamplerState cloudMapSampler : register(s0, space2);
Texture2D cloudNoise : register(t1, space2);
SamplerState cloudNoiseSampler : register(s1, space2);
#define HAS_TOWERS
Texture2D towerShapes : register(t2, space2);
SamplerState towerShapesSampler : register(s2, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "cloud_values.hlsli"
    float3 sunDirection;
    float gridPad;
    float3 eye;
    float gridMorePad;
#include "fog_values.hlsli"
    float4 gridPlace;
};

#include "fog.hlsli"
#include "clouds.hlsli"
#include "cloud_grid.hlsli"

#define STEPS 18
#define GROWTH 1.12
#define SUM_OF_STEPS 55.75 // Of 1, GROWTH, GROWTH squared and so on
#define SKY_WAYS 6
#define SKY_STEPS 6
#define SKY_REACH 1.3 // Times as tall as clouds get
#define SKY_DIMS 0.25
#define FURTHEST 1.8 // Times as far as the layer is thick, with the sun low

float findDepth(float2 from, float part, float weather)
{
    const float4 span = cloudSpans[0];
    const float left = (sunDirection.y > 0.0 ? 1.0 - part : part) / max(abs(sunDirection.y), 0.001);
    const float longest = min(left, FURTHEST) * span.y;
    float depth = 0.0;
    float at = 0.0;
    float pace = longest / SUM_OF_STEPS;
    for (int i = 0; i < STEPS; i++)
    {
        const float middle = at + pace * 0.5;
        const float2 there = from + sunDirection.xz * middle;
        depth += getCloud(0, findTower(0, there), float3(there.x, 0.0, there.y), span.x + part * span.y + sunDirection.y * middle, 0.0, 0.0, weather, true) * pace * saturate((longest - middle) / (longest * 0.4));
        at += pace;
        pace *= GROWTH;
    }
    return depth * span.z;
}

// How much of the sky can be seen from a place, from 0 to 1. Light gets a good way into clouds, so they only dim it slowly.
float findOpen(float2 from, float part, float weather)
{
    const float4 span = cloudSpans[0];
    const float longest = getHeapHeight(0) * SKY_REACH;
    float open = 0.0;
    for (int i = 0; i < SKY_WAYS; i++)
    {
        const float turn = (i - 1.0) * (6.2831853 / (SKY_WAYS - 1.0));
        const float3 way = i == 0 ? float3(0.0, 1.0, 0.0) : float3(cos(turn) * 0.82, 0.57, sin(turn) * 0.82);
        float depth = 0.0;
        for (int j = 0; j < SKY_STEPS; j++)
        {
            const float end = (j + 1.0) / SKY_STEPS;
            const float start = j / (float)SKY_STEPS;
            const float middle = (end * end + start * start) * 0.5 * longest;
            const float2 there = from + way.xz * middle;
            depth += getCloud(0, findTower(0, there), float3(there.x, 0.0, there.y), span.x + part * span.y + way.y * middle, 0.0, 0.0, weather, false) * (end * end - start * start) * longest;
        }
        open += (i == 0 ? 0.28 : 0.72 / (SKY_WAYS - 1.0)) / (1.0 + depth * span.z * SKY_DIMS);
    }
    return open;
}

float4 main(PictureVertex input) : SV_Target0
{
    const float2 pixel = floor(input.place * float2(GRID_ACROSS, GRID_ROOM * GRID_TILES));
    const float tile = floor(pixel.y / GRID_ROOM);
    const float2 place = float2(pixel.x, pixel.y - tile * GRID_ROOM - 1.0);
    // Each place stands for the nearest one to the eye
    const float2 eyePlace = floor(gridPlace.xy);
    const float2 steps = frac((place - eyePlace + GRID_ACROSS * 0.5 + 0.25) / GRID_ACROSS) * GRID_ACROSS - 0.25 - GRID_ACROSS * 0.5;
    const float2 from = (round(steps) + 0.5 - frac(gridPlace.xy)) / gridPlace.z;
    const float weather = getWeather(from);
    if (tile >= GRID_SKY_FROM)
    {
        const float4 skyParts = pow(((tile - GRID_SKY_FROM) * 3.0 + float4(0.0, 1.0, 2.0, 3.0)) / GRID_SKY_HEIGHTS, 1.0 / gridPlace.w);
        return float4(findOpen(from, skyParts.x, weather), findOpen(from, skyParts.y, weather), findOpen(from, skyParts.z, weather), findOpen(from, skyParts.w, weather));
    }
    const float4 parts = pow((tile * 3.0 + float4(0.0, 1.0, 2.0, 3.0)) / GRID_HEIGHTS, 1.0 / gridPlace.w);
    return float4(findDepth(from, parts.x, weather), findDepth(from, parts.y, weather), findDepth(from, parts.z, weather), findDepth(from, parts.w, weather));
}
