#include "picture.hlsli"

// How much sunlight gets through the clouds to each place on the ground near the eye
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
    float isFlat;
    float3 eye;
    float shadePad;
#include "fog_values.hlsli"
    float4 shadeArea; // Its corner from the eye and its size
};

#include "fog.hlsli"
#include "clouds.hlsli"

#define SHADE_STEPS 10
#define THROUGH_ANYWAY 0.06 // Light that comes out of the bottom of even the thickest

float4 main(PictureVertex input) : SV_Target0
{
    const float2 ground = shadeArea.xy + input.place * shadeArea.z;
    const float2 slope = sunDirection.xz / max(sunDirection.y, 0.05);
    const float longer = min(1.0 / max(sunDirection.y, 0.05), 6.0);
    float depth = 0.0;
    for (int i = 0; i < 4 && i < cloudCount; i++)
    {
        const float4 span = cloudSpans[i];
        if (span.z <= 0.0)
        {
            continue;
        }
        if (isFlat > 0.0)
        {
            depth += getSheetDepth(i, getSheet(i, ground + slope * (span.x + span.y * 0.4), 0.0, 0.0));
            continue;
        }
        const float weather = getWeather(ground + slope * span.x);
        for (int j = 0; j < SHADE_STEPS; j++)
        {
            // Closer together near the bottom under towers
            const float step = (j + 0.5) / SHADE_STEPS;
            const bool isTall = i == 0 && cloudTowers.x < 1.0;
            const float height = span.x + span.y * (isTall ? step * step : step);
            const float2 from = ground + slope * height;
            depth += getCloud(i, findTower(i, from), float3(from.x, 0.0, from.y), height, 0.0, 0.0, weather, false) * span.z * span.y * (isTall ? step * 2.0 : 1.0) * longer / SHADE_STEPS;
        }
    }
    return float4(lerp(THROUGH_ANYWAY, 1.0, exp(-depth)).xxx, 1.0);
}
