#include "picture.hlsli"
#include "colors.hlsli"
#include "surface.hlsli"
#include "lights.hlsli"

#define MOST_STEPS 8

// Follows light back from the eye to wherever it came from, one way for each pixel. Adding up many frames gives what a
// camera would see.
#ifdef HAS_RAYS
cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float2 texel;
    float2 pathPad;
#include "light_values.hlsli"
};

#include "lamps.hlsli"
#include "fog.hlsli"
#include "chance.hlsli"
#include "rays.hlsli"
#include "ray_light.hlsli"

float coverage(float facing, float alpha)
{
    const float a2 = alpha * alpha;
    return 2.0 * facing / (facing + sqrt(a2 + (1.0 - a2) * facing * facing));
}

// The way a tiny part of a rough surface faces, of those that can be seen from here, after Heitz
float3 pickFacet(float3 toEye, float alpha, float2 chances)
{
    const float3 stretched = normalize(float3(alpha * toEye.xy, toEye.z));
    const float lengthSquared = dot(stretched.xy, stretched.xy);
    const float3 across = lengthSquared > 1e-7 ? float3(-stretched.y, stretched.x, 0.0) * rsqrt(lengthSquared) : float3(1.0, 0.0, 0.0);
    const float3 along = cross(stretched, across);
    float2 flat = pickInDisc(chances);
    const float part = 0.5 * (1.0 + stretched.z);
    flat.y = (1.0 - part) * sqrt(1.0 - flat.x * flat.x) + part * flat.y;
    const float3 found = flat.x * across + flat.y * along + sqrt(max(1.0 - dot(flat, flat), 0.0)) * stretched;
    return normalize(float3(alpha * found.xy, max(found.z, 1e-6)));
}

// Where it goes on to, and how much of it does. The direction is none when it ends here.
float3 bounceOff(Surface surface, float3 flatNormal, inout float3 left, out bool isSharp, inout uint chance)
{
    const float3 edge = surface.mirror + (1.0 - surface.mirror) * pow(1.0 - surface.facingEye, 5.0);
    const float shiny = dot(edge, 0.333);
    const float matte = dot(surface.diffuse, 0.333);
    const float odds = clamp(shiny / max(shiny + matte, 1e-4), 0.1, 1.0);
    isSharp = getChance(chance) < odds;
    if (!isSharp)
    {
        left *= surface.diffuse / (1.0 - odds);
        return pickAround(surface.normal, getChances(chance));
    }
    float3 across;
    float3 along;
    findSides(surface.normal, across, along);
    const float alpha = surface.roughness * surface.roughness;
    const float3 toEye = float3(dot(surface.toEye, across), dot(surface.toEye, along), surface.facingEye);
    const float3 facet = pickFacet(toEye, alpha, getChances(chance));
    const float3 flat = reflect(-toEye, facet);
    if (flat.z <= 0.0)
    {
        return 0.0;
    }
    const float3 reflected = surface.mirror + (1.0 - surface.mirror) * pow(1.0 - saturate(dot(toEye, facet)), 5.0);
    left *= reflected * coverage(flat.z, alpha) / odds;
    return across * flat.x + along * flat.y + surface.normal * flat.z;
}

float4 followPath(float3 from, float3 direction, inout uint chance)
{
    float3 light = 0.0;
    float3 left = 1.0;
    bool isSharp = true;
    float3 first = from;
    float spread = texel.y;
    for (int i = 0; i < MOST_STEPS; i++)
    {
        const Met met = findMet(from, direction, spread);
        if (!met.isSolid)
        {
            // The sky behind everything is drawn as ever
            return i == 0 ? 0.0 : float4(addFog(addAir(light + left * getOpenSky(direction), eye, first), eye, first), 1.0);
        }
        first = i == 0 ? met.position : first;
        if (isSharp || (met.marks & SOLID_IS_LAMP) == 0)
        {
            light += left * met.glow;
        }
        const Surface surface = toSurface(met, direction);
        const float3 leaving = leave(met.position, met.flatNormal, met.distance);
        float3 given = left * lightFromSome(surface, leaving, false, chance);
        if (i > 0)
        {
            given *= min(1.0, 12.0 / max(max(given.r, max(given.g, given.b)), 1e-4)); // Or a few would leave bright spots
        }
        light += given;
        bool isNextSharp;
        direction = bounceOff(surface, met.flatNormal, left, isNextSharp, chance);
        isSharp = isNextSharp;
        if (!any(direction != 0.0) || dot(direction, met.flatNormal) <= 0.0)
        {
            break;
        }
        // Those with little left to carry are mostly given up on, and the rest stand for them
        const float worth = clamp(max(left.r, max(left.g, left.b)), 0.05, 1.0);
        if (i > 2)
        {
            if (getChance(chance) > worth)
            {
                break;
            }
            left /= worth;
        }
        from = leaving;
        spread = max(spread, isSharp ? surface.roughness * surface.roughness : 0.2);
    }
    return float4(addFog(addAir(light, eye, first), eye, first), 1.0);
}
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const uint2 pixel = (uint2)input.clipPosition.xy;
    uint chance = startChance(pixel, (uint)raySeed);
    const float2 place = input.place + (getChances(chance) - 0.5) * texel;
    const float3 direction = normalize(rayCorner + rayAcross * place.x + rayAlong * place.y);
    const float4 found = followPath(eye, direction, chance);
    return any(isnan(found)) ? 0.0 : found;
#else
    return 0.0;
#endif
}
