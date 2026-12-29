// The picture of foam, once: where it shows first and last as there's more of it, which makes it lace and then whole, and the
// bubbles it's made of
cbuffer Settings : register(b0, space2)
{
    int side; // Pixels each way
};
#include "chance.hlsli"
#include "water_foam.hlsli"
[[vk::image_format("rgba8")]] RWTexture2D<float4> result : register(u0, space1);

float2 pickIn(int2 cell, int repeats, uint seed)
{
    const uint2 kept = (uint2)((cell + repeats) % repeats);
    uint state = startChance(kept, seed);
    return getChances(state);
}

// How far the nearest two of a cell's scattered points are, then which way the first is, counted in cells
float4 findNearest(float2 at, int repeats, uint seed)
{
    const int2 cell = (int2)floor(at);
    float2 nearest = 9.0;
    float2 way = 0.0;
    for (int i = 0; i < 25; i++)
    {
        const int2 beside = cell + int2(i % 5 - 2, i / 5 - 2);
        const float2 off = (float2)beside + pickIn(beside, repeats, seed) - at;
        const float away = length(off);
        way = away < nearest.x ? off : way;
        nearest = away < nearest.x ? float2(away, nearest.x) : float2(nearest.x, min(nearest.y, away));
    }
    return float4(nearest, way);
}

float2 bend(float2 at)
{
    const float2 turned = at * 6.2831853;
    return float2(sin(turned.y * 3.0 + 1.7 * sin(turned.x * 2.0)), sin(turned.x * 2.0 + 1.3 + 1.9 * sin(turned.y * 3.0))) * 0.018 +
           float2(sin(turned.y * 11.0 + 2.0 * sin(turned.x * 7.0)), sin(turned.x * 13.0 + 2.0 * sin(turned.y * 9.0))) * 0.0045;
}

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x >= side || (int)id.y >= side)
    {
        return;
    }
    const float2 place = ((float2)id.xy + 0.5) / (float)side;
    const float2 bent = place + bend(place);
    // Holes of three sizes, the smaller ones in what the larger ones left
    float shows = 0.0;
    static const int HOLES[3] = { 9, 23, 61 };
    static const float PARTS[3] = { 0.42, 0.46, 0.44 };
    for (int i = 0; i < 3; i++)
    {
        const float4 hole = findNearest(bent * (float)HOLES[i], HOLES[i], 3u + (uint)i);
        shows += saturate((hole.y - hole.x) * 1.35) * PARTS[i];
    }
    const int BUBBLES = 190;
    const float4 bubble = findNearest(place * (float)BUBBLES, BUBBLES, 9u);
    const float wide = 0.62;
    const float round = saturate(1.0 - bubble.x * bubble.x / (wide * wide));
    result[id.xy] = float4(saturate(shows), sqrt(round), saturate(-bubble.zw * (round > 0.0 ? 0.5 / wide : 0.0) + 0.5));
}
