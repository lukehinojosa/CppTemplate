// What water does to the light on things under it: it takes some, red first, and waves throw the sun's together in bright lines.
// Needs water_light_values.hlsli in the block of values before it.
#include "water_ripples.hlsli"
#ifdef HAS_RAYS
#define WATER_LIGHT_PLACE t18
#define WATER_LIGHT_SAMPLER s18
#define WATER_PATTERN_PLACE t19
#define WATER_PATTERN_SAMPLER s19
#else // The places in between are for rays
#define WATER_LIGHT_PLACE t14
#define WATER_LIGHT_SAMPLER s14
#define WATER_PATTERN_PLACE t15
#define WATER_PATTERN_SAMPLER s15
#endif
Texture2D waterLightMap : register(WATER_LIGHT_PLACE, space2); // How large waves gather it, and how high the surface is
SamplerState waterLightMapSampler : register(WATER_LIGHT_SAMPLER, space2);
Texture2D waterPatternMap : register(WATER_PATTERN_PLACE, space2); // How small ones do, at four depths
SamplerState waterPatternMapSampler : register(WATER_PATTERN_SAMPLER, space2);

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

// With how the place changes from pixel to pixel
Sunk getSunkAt(float3 position, float3 toSun, float2 across, float2 down)
{
    Sunk sunk;
    sunk.sun = 1.0;
    sunk.around = 1.0;
    sunk.shine = 1.0;
    const float2 place = (position.xz - waterLightPlace.xy) * waterLightPlace.z;
    if (waterLightPlace.z <= 0.0 || any(abs(place - 0.5) > 0.5005)) // Up to the very edge of the ground
    {
        return sunk;
    }
    const float4 over = waterLightMap.SampleLevel(waterLightMapSampler, place, 0.0);
    const float deep = over.g / max(over.a, 0.01) + waterLightPlace.w - position.y;
    if (deep <= 0.0 || over.a < 0.5)
    {
        return sunk;
    }
    // Back along the bent way of the sun's light to where it came in
    const float3 bent = refract(-normalize(float3(toSun.x, max(toSun.y, 0.05), toSun.z)), float3(0.0, 1.0, 0.0), 1.0 / WATER_BENDS);
    const float2 from = position.xz + bent.xz / bent.y * deep;
    const float2 fromPlace = saturate((from - waterLightPlace.xy) * waterLightPlace.z);
    const float gathered = lerp(1.0, waterLightMap.SampleLevel(waterLightMapSampler, fromPlace, 0.0).r, saturate(deep * 10.0));
    const float4 layers = waterPatternMap.SampleGrad(waterPatternMapSampler, from / RIPPLES_WIDE, across / RIPPLES_WIDE, down / RIPPLES_WIDE);
    // Each colour bends a little differently, so the lines have coloured edges
    const float3 pattern = float3(pickPattern(layers, deep * 0.88), pickPattern(layers, deep), pickPattern(layers, deep * 1.14));
    sunk.sun = gathered * max(lerp(1.0, pattern, waterPattern), 0.0) * exp(waterTakes * (deep / bent.y));
    sunk.around = exp(-1.2 * waterTakes * deep);
    sunk.shine = 1.0 - 0.9 * saturate(deep * 100.0);
    return sunk;
}

Sunk getSunk(float3 position, float3 toSun)
{
    return getSunkAt(position, toSun, ddx(position.xz), ddy(position.xz));
}
