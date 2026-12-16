// A panel filled with flowing light that glows towards its edges, whatever its corners are
#include "../../../libs/ui/shaders/ui.hlsli"

cbuffer Uniforms : register(b0, space3)
{
    float2 size; // In pixels
    float time;
    float scale; // Pixels for each GUI unit
};

float4 main(Spot spot) : SV_Target0
{
    const float2 place = spot.place * size / scale / 60.0;
    const float wave = sin(place.x * 3.0 + time) + sin(place.y * 4.0 - time * 1.3) + sin((place.x + place.y) * 2.5 + time * 0.7);
    const float streak = pow(saturate(1.0 - abs(wave) * 0.8), 6.0);
    const float edge = saturate(1.0 + getDistance(spot) / (14.0 * scale));
    const float3 color = spot.color.rgb * (0.25 + 0.75 * edge * edge) + streak * 0.45;
    return float4(color, spot.color.a * getCover(spot));
}
