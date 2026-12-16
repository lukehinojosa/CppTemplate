#include "shadow_holes.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float4 colDiffuse;
    float4 surfaceNumbers; // Anything less solid than the last is left out
    float2 texel;
    float2 solidPad;
};

#include "solid.hlsli"

float4 main(HoledCaster input) : SV_Target0
{
    const float4 solid = getSolid(input.clipPosition);
    clip(texture0.Sample(texture0Sampler, input.texturePlace).a * colDiffuse.a - surfaceNumbers.w);
    return solid;
}
