#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D solidMap : register(t1, space2); // How far off solid things are, as the graphics card stores it
SamplerState solidMapSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float2 whole; // How much of the picture is in use
    float2 texel;
    float2 furthest;
    float focusDistance;
    float focusRange;
};
#include "lens.hlsli"

float3 read(float2 place)
{
    return toLightUnbounded(min(texture0.SampleLevel(texture0Sampler, clamp(place, texel * 0.5, furthest), 0.0).rgb, 8.0));
}

// The scene at half its size as amounts of light, with how blurred each part of it is
float4 main(PictureVertex input) : SV_Target0
{
    const float blur = findBlur(solidMap.SampleLevel(solidMapSampler, input.place / whole, 0.0).r);
    const float3 light = read(input.place + texel * float2(0.5, 0.5)) + read(input.place + texel * float2(-0.5, 0.5)) +
                         read(input.place + texel * float2(0.5, -0.5)) + read(input.place + texel * float2(-0.5, -0.5));
    return float4(light * 0.25, blur);
}
