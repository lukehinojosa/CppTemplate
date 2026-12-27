#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2); // The scene as it was
SamplerState texture0Sampler : register(s0, space2);
Texture2D blurredMap : register(t1, space2); // From lens_blur.frag.hlsl
SamplerState blurredMapSampler : register(s1, space2);
Texture2D solidMap : register(t2, space2); // How far off solid things are, as the graphics card stores it
SamplerState solidMapSampler : register(s2, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float2 whole; // How much of the picture is in use
    float2 blurredTexel;
    float focusDistance;
    float focusRange;
    float reachPixels; // As far as light can spread, in the scene's pixels
};
#include "lens.hlsli"

float4 main(PictureVertex input) : SV_Target0
{
    const float2 across = input.place / whole;
    float4 blurred = 0.0;
    float weights = 0.0;
    for (int i = 0; i < 9; i++)
    {
        const float2 beside = float2(i % 3 - 1, i / 3 - 1);
        const float weight = (2.0 - abs(beside.x)) * (2.0 - abs(beside.y));
        blurred += blurredMap.SampleLevel(blurredMapSampler, across + beside * blurredTexel, 0.0) * weight;
        weights += weight;
    }
    blurred /= weights;
    const float3 sharp = texture0.SampleLevel(texture0Sampler, input.place, 0.0).rgb;
    const float own = abs(findBlur(solidMap.SampleLevel(solidMapSampler, across, 0.0).r)) * reachPixels;
    const float amount = max(smoothstep(0.5, 2.5, own), blurred.a);
    return float4(amount > 0.0 ? toScreen(lerp(toLightUnbounded(sharp), blurred.rgb, amount)) : sharp, 1.0);
}
