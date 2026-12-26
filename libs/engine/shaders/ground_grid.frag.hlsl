#include "picture.hlsli"

cbuffer Uniforms : register(b0, space3)
{
    float4 color;
    float2 middle;
    float reach;
    float step; // Between the finest lines
    float toNext; // From 0 to 1 as those give way to ones ten times as far apart
    int isUpright; // Across and up
};

// How much of a pixel is on a line, for lines this far apart
float2 findLines(float2 place, float2 size, float apart)
{
    const float2 away = abs(frac(place / apart - 0.5) - 0.5) * apart;
    const float2 shown = saturate(1.0 - away / max(size, 1e-6));
    return shown * saturate(1.5 - 4.0 * size / apart); // Gone before they run together
}

// The place in the picture is one on the ground, in metres
float4 main(PictureVertex input) : SV_Target0
{
    const float2 place = input.place;
    const float2 size = fwidth(place);
    const float2 fine = findLines(place, size, step) * (1.0 - toNext) * 0.6;
    const float2 usual = findLines(place, size, step * 10.0) * lerp(1.0, 0.6, toNext);
    const float2 wide = findLines(place, size, step * 100.0);
    const float2 lines = max(max(fine, usual), wide);
    const float fade = saturate(1.0 - length(place - middle) / reach);
    float4 shown = float4(color.rgb, max(lines.x, lines.y) * color.a * fade);
    // The two that go through the middle of the world, in the colours of their axes
    const float2 axes = saturate(1.5 - abs(place) / max(size, 1e-6)) * fade * fade;
    shown = lerp(shown, float4(0.75, 0.10, 0.10, 0.9), axes.y);
    const float3 other = isUpright != 0 ? float3(0.20, 0.55, 0.08) : float3(0.10, 0.22, 0.80);
    return lerp(shown, float4(other, 0.9), axes.x);
}
