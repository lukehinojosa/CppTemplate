#include "shadow_holes.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 colDiffuse;
    float4 surfaceNumbers; // Anything less solid than the last is left out
};

void main(HoledCaster input)
{
    clip(texture0.Sample(texture0Sampler, input.texturePlace).a * colDiffuse.a - surfaceNumbers.w);
}
