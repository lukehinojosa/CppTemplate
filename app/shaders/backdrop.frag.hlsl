// Slow drifting colours behind the title screen. A game's own shader for a menu: see "Menus" in the README.
#include "../../libs/ui/shaders/ui.hlsli"

cbuffer Uniforms : register(b0, space3)
{
    float2 size;
    float time;
    float3 glowA;
    float3 glowB;
};

// A soft round light that wanders
float getGlow(float2 place, float2 center, float reach)
{
    const float away = length(place - center) / reach;
    return exp(-away * away * 2.5);
}

float4 main(Spot spot) : SV_Target0
{
    const float2 place = float2(spot.place.x * size.x / size.y, spot.place.y);
    const float wide = size.x / size.y;
    const float a = getGlow(place, float2(wide * (0.25 + 0.12 * sin(time * 0.21)), 0.2 + 0.15 * cos(time * 0.17)), 0.75);
    const float b = getGlow(place, float2(wide * (0.8 + 0.1 * cos(time * 0.13)), 0.8 + 0.12 * sin(time * 0.19)), 0.85);
    const float c = getGlow(place, float2(wide * (0.6 + 0.2 * sin(time * 0.11)), 0.35 + 0.2 * sin(time * 0.15)), 0.5);
    const float3 color = spot.color.rgb + glowA * (a * 0.42 + c * 0.14) + glowB * (b * 0.4 + c * 0.1);
    // Less than one step of colour, which hides the bands a slow fade would show
    const float grain = frac(52.98 * frac(dot(spot.place * size, float2(0.0671, 0.00584)))) - 0.5;
    return float4(color + grain / 255.0, spot.color.a * getCover(spot));
}
