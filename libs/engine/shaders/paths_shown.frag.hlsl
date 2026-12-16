#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float exposure;
    int isUnbounded;
    float frames; // Added up so far
};

// Puts the picture that paths have made so far over the sky
float4 main(PictureVertex input) : SV_Target0
{
    const float4 found = texture0.SampleLevel(texture0Sampler, input.place, 0.0);
    const float3 light = found.rgb / max(found.a, 1e-4) * exposure;
    return float4(toScreen(isUnbounded != 0 ? light : fitBrightness(light)), saturate(found.a / frames));
}
