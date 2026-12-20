// Adds up the cells of mist from the eye to each one
#include "picture.hlsli"

Texture2D mistCells : register(t0, space2);
SamplerState mistCellsSampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "mist_values.hlsli"
    float3 mistCorner;
    float sumPad1;
    float3 mistRight;
    float sumPad2;
    float3 mistUp;
    float sumPad3;
};

#define MOST_SLICES 64

float4 main(PictureVertex input) : SV_Target0
{
    const float2 pixel = floor(input.place * mistTile.zw / mistTile.xy);
    const float2 tile = floor(pixel * mistTile.xy + 0.0001);
    const float2 place = (pixel - tile / mistTile.xy + 0.5) * mistTile.xy;
    const float slice = tile.y * mistTile.z + tile.x;
    const float longer = length(mistCorner + mistRight * place.x + mistUp * place.y) / mistAcross.w;
    float3 light = 0.0;
    float left = 1.0;
    float from = 0.0;
    for (int i = 0; i < MOST_SLICES; i++)
    {
        if (i > slice)
        {
            break;
        }
        const float2 corner = float2(fmod((float)i, mistTile.z), floor(i / mistTile.z));
        const float4 cell = mistCells.SampleLevel(mistCellsSampler, (corner + place) / mistTile.zw, 0.0);
        const float part = (i + 1.0) / mistUpward.w;
        const float to = part * part;
        const float through = exp(-cell.a * (to - from) * longer);
        light += cell.rgb / max(cell.a, 1e-7) * (left * (1.0 - through));
        left *= through;
        from = to;
    }
    return float4(light, left);
}
