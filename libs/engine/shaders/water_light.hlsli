// What water does to the light on things under it: it takes some, red first, and waves throw the sun's together in bright lines.
// Needs water_light_values.hlsli in the block of values before it.
#include "water_ripples.hlsli"
Texture2D waterLightMap : register(t14, space2); // How large waves gather it, and how high the surface is
SamplerState waterLightMapSampler : register(s14, space2);
Texture2D waterPatternMap : register(t15, space2); // How small ones do, at four depths
SamplerState waterPatternMapSampler : register(s15, space2);

static const int MOST_WATERS = 4; // As water_light_values.hlsli has them

struct Sunk
{
    float3 sun; // How much of the sun's light gets there
    float3 around; // And of the light from all around
    float shine; // How much it still reflects, as water is nearly as dense as what's in it
};

// How bright the pattern is this far down, between the two depths around it
float pickPattern(float4 layers, float deep)
{
    const float at = log2(max(deep, 0.001) / PATTERN_FIRST) / PATTERN_GROWS;
    const float4 near = saturate(1.0 - abs(at - float4(0.0, 1.0, 2.0, 3.0)));
    const float past = saturate(at - 3.0);
    const float before = saturate(-at);
    return dot(layers, near) + past * layers.w + before * lerp(1.0, layers.x, saturate(deep / PATTERN_FIRST));
}

// One water's own part of the picture, with places from 0 to 1 over it
float4 readWaterLight(int which, float2 place)
{
    const float4 tile = waterTiles[which];
    return waterLightMap.SampleLevel(waterLightMapSampler, tile.xy + clamp(place * tile.z, tile.w, tile.z - tile.w), 0.0);
}

// With how the place changes from pixel to pixel
Sunk getSunkAt(float3 position, float3 toSun, float2 across, float2 down)
{
    Sunk sunk;
    sunk.sun = 1.0;
    sunk.around = 1.0;
    sunk.shine = 1.0;
    float4 span = 0.0;
    float4 takes = 0.0;
    float deep = 0.0;
    float left = 1.0;
    float most = 0.0;
    int which = 0;
    // The first one that it's under, or several where that fades into the next
    for (int i = 0; i < MOST_WATERS; i++)
    {
        const float4 its = waterLightPlaces[i];
        if (its.z <= 0.0 || left < 0.01)
        {
            break;
        }
        const float2 place = (position.xz - its.xy) * its.z;
        if (all(abs(place - 0.5) <= 0.5005)) // Up to the very edge of the ground
        {
            const float4 over = readWaterLight(i, place);
            const float under = over.a >= 0.5 ? over.g / over.a + its.w - position.y : 0.0;
            const float share = under > 0.0 ? left * saturate(over.b / over.a) * saturate(under * 12.0) : 0.0; // What only wets it leaves it to the next
            deep += under * share;
            takes += waterTakes[i] * share;
            left -= share;
            span = share > most ? its : span;
            which = share > most ? i : which;
            most = max(most, share);
        }
    }
    if (deep <= 0.0 || most <= 0.0)
    {
        return sunk;
    }
    takes /= 1.0 - left;
    // Back along the bent way of the sun's light to where it came in
    const float3 bent = refract(-normalize(float3(toSun.x, max(toSun.y, 0.05), toSun.z)), float3(0.0, 1.0, 0.0), 1.0 / WATER_BENDS);
    const float2 from = position.xz + bent.xz / bent.y * deep;
    const float2 fromPlace = saturate((from - span.xy) * span.z);
    const float gathered = lerp(1.0, readWaterLight(which, fromPlace).r, saturate(deep * 10.0));
    const float4 layers = waterPatternMap.SampleGrad(waterPatternMapSampler, from / RIPPLES_WIDE, across / RIPPLES_WIDE, down / RIPPLES_WIDE);
    // Each colour bends a little differently, so the lines have coloured edges
    const float3 pattern = float3(pickPattern(layers, deep * 0.88), pickPattern(layers, deep), pickPattern(layers, deep * 1.14));
    sunk.sun = gathered * max(lerp(1.0, pattern, takes.w), 0.0) * exp(takes.rgb * (deep / bent.y));
    sunk.around = exp(-1.2 * takes.rgb * deep);
    sunk.shine = 1.0 - 0.9 * saturate(deep * 100.0);
    return sunk;
}

Sunk getSunk(float3 position, float3 toSun)
{
    return getSunkAt(position, toSun, ddx(position.xz), ddy(position.xz));
}
