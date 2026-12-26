#include "picture.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 tint;
    float4 part; // Of the picture: left, top, right and bottom, in its pixels
    float2 size; // Of all of it
    int isCrisp;
    int spritePad;
};

#define MOST_CELLS 4

// Each of the picture's pixels counts for as much of this one as it covers, so pixel art has square pixels that are all as
// large however it's turned or moved, without any flicker
float4 readCrisp(float2 at)
{
    const float2 wide = clamp(fwidth(at), 0.001, MOST_CELLS - 1.0);
    const float2 low = at - wide * 0.5;
    const float2 high = at + wide * 0.5;
    const float2 first = floor(low);
    float4 total = 0.0;
    for (int i = 0; i < MOST_CELLS * MOST_CELLS; i++)
    {
        const float2 cell = first + float2(i % MOST_CELLS, i / MOST_CELLS);
        const float2 share = saturate((min(high, cell + 1.0) - max(low, cell)) / wide);
        const float weight = share.x * share.y;
        if (weight > 0.0)
        {
            const float4 color = texture0.SampleLevel(texture0Sampler, (clamp(cell, part.xy, part.zw - 1.0) + 0.5) / size, 0.0);
            total += float4(color.rgb * color.a, color.a) * weight;
        }
    }
    return float4(total.rgb / max(total.a, 0.0001), total.a);
}

// A frame of a sheet that stands in the world, in its own colours whatever the light
float4 main(PictureVertex input) : SV_Target0
{
    const float2 at = input.place * size;
    const float4 smoothed = texture0.Sample(texture0Sampler, clamp(at, part.xy + 0.5, part.zw - 0.5) / size);
    const float4 color = (isCrisp != 0 ? readCrisp(at) : smoothed) * tint;
    if (color.a <= 0.002)
    {
        discard;
    }
    return color;
}
