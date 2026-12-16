#include "picture.hlsli"

Texture2D texture0 : register(t0, space2); // From nooks.frag.hlsl
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel; // One way at a time, so it's across or down
};

// Blends neighbours that are part of the same surface
float4 main(PictureVertex input) : SV_Target0
{
    const float2 middle = texture0.SampleLevel(texture0Sampler, input.place, 0.0).rg;
    const float slope = texture0.SampleLevel(texture0Sampler, input.place + texel, 0.0).g - texture0.SampleLevel(texture0Sampler, input.place - texel, 0.0).g;
    const float steepness = clamp(slope * 0.5, -0.1 * middle.y, 0.1 * middle.y);
    float total = middle.x;
    float weights = 1.0;
    for (int i = -3; i <= 3; i++)
    {
        const float2 found = texture0.SampleLevel(texture0Sampler, input.place + texel * i, 0.0).rg;
        const float away = abs(found.y - middle.y - steepness * i) / (0.02 * middle.y + 0.01);
        const float weight = i == 0 ? 0.0 : exp(-i * i * 0.12) * saturate(1.0 - away);
        total += found.x * weight;
        weights += weight;
    }
    return float4(total / weights, middle.y, 0.0, 1.0);
}
