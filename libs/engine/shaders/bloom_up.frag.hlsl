#include "picture.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel; // Of the picture being read
    float strength;
};

float4 main(PictureVertex input) : SV_Target0
{
    float3 total = 0.0;
    for (int y = -1; y <= 1; y++)
    {
        for (int x = -1; x <= 1; x++)
        {
            const float weight = (x == 0 ? 2.0 : 1.0) * (y == 0 ? 2.0 : 1.0);
            total += texture0.Sample(texture0Sampler, input.place + texel * float2(x, y)).rgb * weight;
        }
    }
    return float4(total / 16.0, strength);
}
