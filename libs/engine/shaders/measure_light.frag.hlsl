#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D beforeMap : register(t1, space2); // What came out of this in the last frame
SamplerState beforeMapSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 whole; // How much of the picture is in use
    float least;
    float most;
    float share; // How much of the way it goes in this frame
};

#define ACROSS 24
#define DOWN 14
#define MIDDLE_GRAY 0.2

// How much a picture has to be brightened, from many places in it with those near the middle counting for more
float4 main(PictureVertex input) : SV_Target0
{
    float total = 0.0;
    float weights = 0.0;
    for (int i = 0; i < ACROSS * DOWN; i++)
    {
        const float2 across = float2((i % ACROSS + 0.5) / ACROSS, (i / ACROSS + 0.5) / DOWN);
        const float3 light = toLightUnbounded(min(texture0.SampleLevel(texture0Sampler, across * whole, 0.0).rgb, 24.0));
        const float2 away = across * 2.0 - 1.0;
        const float weight = exp(-dot(away, away));
        total += log2(clamp(dot(light, float3(0.2126, 0.7152, 0.0722)), 0.002, 16.0)) * weight;
        weights += weight;
    }
    const float wanted = clamp(MIDDLE_GRAY / exp2(total / weights), least, most);
    const float before = beforeMap.SampleLevel(beforeMapSampler, float2(0.5, 0.5), 0.0).r;
    return float4(share < 1.0 ? lerp(before, wanted, share) : wanted, 0.0, 0.0, 1.0);
}
