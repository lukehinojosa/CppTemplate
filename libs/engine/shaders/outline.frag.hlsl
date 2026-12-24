#include "picture.hlsli"

#define WAYS 16

Texture2D texture0 : register(t0, space2); // How far away things are, with the furthest there is where there are none
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 color;
    float2 texel;
    float width;
};

float isCovered(float2 place)
{
    return texture0.SampleLevel(texture0Sampler, place, 0.0).r < 1.0 ? 1.0 : 0.0;
}

// Colours what's just outside of things, by how much of a ring around each pixel they cover
float4 main(PictureVertex input) : SV_Target0
{
    float found = 0.0;
    for (int i = 0; i < WAYS; i++)
    {
        const float angle = 6.2831853 * i / WAYS;
        const float2 way = float2(cos(angle), sin(angle)) * texel * width;
        found += isCovered(input.place + way) + isCovered(input.place + way * 0.5);
    }
    const float share = found / (2.0 * WAYS);
    const float outside = 1.0 - isCovered(input.place);
    // A thin line right inside too, so the edge itself isn't stepped
    const float shown = lerp(saturate((1.0 - share) * 3.0 - 0.35), saturate(share * 5.0), outside);
    return float4(color.rgb, color.a * shown);
}
