// Smooths mist that's been added up, into a finer grid where that's wanted. What's kept for the next frame isn't smoothed, as
// it would spread further every time.
#include "picture.hlsli"

Texture2D mistSum : register(t0, space2);
SamplerState mistSumSampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "mist_values.hlsli"
    float2 cellTile; // One over the size of one picture before it's made finer
    float2 blurPad;
};

float4 main(PictureVertex input) : SV_Target0
{
    const float2 pixel = floor(input.place * mistTile.zw / mistTile.xy);
    const float2 tile = floor(pixel * mistTile.xy + 0.0001);
    const float2 place = (pixel - tile / mistTile.xy + 0.5) * mistTile.xy;
    const float2 off = cellTile * 1.3;
    float4 found = 0.0;
    for (int i = 0; i < 9; i++)
    {
        const float2 aside = float2(i % 3 - 1, i / 3 - 1);
        const float2 share = 0.36 - 0.04 * abs(aside);
        const float2 inside = clamp(place + aside * off, cellTile * 0.5, 1.0 - cellTile * 0.5);
        found += mistSum.SampleLevel(mistSumSampler, (tile + inside) / mistTile.zw, 0.0) * (share.x * share.y);
    }
    return found;
}
