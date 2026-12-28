#include "picture.hlsli"
#include "colors.hlsli"
#include "surface.hlsli"
#include "lights.hlsli"
#ifdef HAS_RAYS
#include "octahedron.hlsli"
#include "patch.hlsli"
#endif

#define MOST_STEPS 2 // Where patches of light don't end it sooner

// The light thrown onto each spot by everything around it, from one ray, so it's grainy until it's smoothed
#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space2);
SamplerState depthMapSampler : register(s0, space2);
Texture2D bakedMap : register(t1, space2);
SamplerState bakedMapSampler : register(s1, space2);
Texture2D solidMap : register(t2, space2);
SamplerState solidMapSampler : register(s2, space2);
Texture2D sharedMap : register(t3, space2);
SamplerState sharedMapSampler : register(s3, space2);
Texture2D otherMap : register(t4, space2);
SamplerState otherMapSampler : register(s4, space2);
Texture2D solidOtherMap : register(t5, space2);
SamplerState solidOtherMapSampler : register(s5, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float2 texel;
    float isSharing;
    float isRaw;
    float4x4 toOther;
#include "light_values.hlsli"
#include "patch_values.hlsli"
};

#include "lamps.hlsli"
#include "chance.hlsli"
#include "rays.hlsli"
#include "ray_light.hlsli"
#include "ray_screen.hlsli"
#include "ray_seen.hlsli"
#include "ray_shared.hlsli"

[[vk::binding(4, RAY_SPACE)]] StructuredBuffer<uint2> patchTable;
[[vk::binding(5, RAY_SPACE)]] StructuredBuffer<Patch> patches;
#include "patch_key.hlsli"
#include "patches.hlsli"

// The patch that knows how much light has already gathered there. One that's as wide as the ray is long knows too little.
uint findKnown(Met met, bool isLast)
{
    if (patchCell <= 0.0 || (!isLast && met.distance < getPatchSize(met.position)))
    {
        return NO_PATCH;
    }
    const uint found = findPatch(met.position, met.flatNormal);
    return found != NO_PATCH && patches[found].frames > 0.0 ? found : NO_PATCH;
}

float3 followBounces(float3 from, float3 direction, inout uint chance)
{
    float3 light = 0.0;
    float3 left = 1.0;
    for (int i = 0; i < MOST_STEPS; i++)
    {
        const Met met = findMet(from, direction, 0.2);
        if (!met.isSolid)
        {
            return light + left * getOpenSky(direction);
        }
        Surface surface = toSurface(met, direction);
        // Metal has nothing else to give, so it's taken for paint of the same colour
        surface.diffuse = met.color;
        surface.mirror = 0.0;
        if ((met.marks & SOLID_IS_LAMP) == 0)
        {
            light += left * met.glow;
        }
        const float3 leaving = leave(met.position, met.flatNormal, met.distance);
        light += left * lightFromSome(surface, leaving, (met.marks & SOLID_IS_BAKED) != 0 && bakedRange > 0.0, chance);
        if ((met.marks & SOLID_IS_BAKED) != 0 && bakedRange > 0.0)
        {
            const float3 baked = bakedMap.SampleLevel(bakedMapSampler, met.bakedPlace, 0.0).rgb;
            return light + left * surface.diffuse * baked * baked * bakedRange;
        }
        left *= surface.diffuse;
        const uint known = findKnown(met, i + 1 == MOST_STEPS);
        if (known != NO_PATCH)
        {
            return light + left * readPatch(known, met.normal);
        }
        from = leaving;
        direction = pickAround(met.normal, getChances(chance));
    }
    return light;
}
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 solid = readSolid(input.place);
    if (solid.w <= 0.0)
    {
        return float4(0.0, 0.0, 0.0, 1.0);
    }
    const float3 place = getPlace(input.place);
    if (isShared(input.place))
    {
        float trust;
        return readOther(place, solid.xyz, trust);
    }
    const uint2 pixel = (uint2)input.clipPosition.xy;
    uint chance = startChance(pixel, (uint)raySeed + 7u);
    const float3 direction = pickAround(solid.xyz, getSpread(pixel, 31, raySeed));
    const float3 light = followBounces(leave(place, solid.xyz, solid.w), direction, chance);
    // A few very bright ones would leave spots
    const float most = max(light.r, max(light.g, light.b));
    return float4(light * min(1.0, 8.0 / max(most, 1e-4)), 1.0);
#else
    return 0.0;
#endif
}
