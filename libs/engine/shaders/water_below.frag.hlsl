// The water's surface from below: everything above it squeezed into a round window, and a mirror of what's down there past that
#define IS_WATER
#include "lit_surface.hlsli"
#include "rooms.hlsli"
#include "water_foam.hlsli"
#include "water_foam_look.hlsli"
#include "wind.hlsli"
#include "whitecaps.hlsli"
#include "water_sun.hlsli"
#ifdef HAS_RAYS
#include "chance.hlsli"
#include "rays.hlsli"
#include "ray_light.hlsli"
#include "patch.hlsli"
[[vk::binding(4, RAY_SPACE)]] StructuredBuffer<uint2> patchTable;
[[vk::binding(5, RAY_SPACE)]] StructuredBuffer<Patch> patches;
#include "patch_key.hlsli"
#include "patches.hlsli"
#include "patch_gather.hlsli"
#include "rayed.hlsli"
#endif
#include "water_see.hlsli"
#include "water_waves.hlsli"
#include "air_lit.hlsli"
#include "water_inside.hlsli"

static const float BRIGHTER = 1.77; // As all the light from above is squeezed into less than half the ways
static const float FURTHEST_BELOW = 25.0; // Metres

// How much a surface mirrors from below, at this much of an angle
float findFresnel(float facing)
{
    const float past = WATER_BENDS * WATER_BENDS * (1.0 - facing * facing);
    if (past >= 1.0)
    {
        return 1.0;
    }
    const float out_ = sqrt(1.0 - past);
    const float across = (WATER_BENDS * facing - out_) / (WATER_BENDS * facing + out_);
    const float along = (facing - WATER_BENDS * out_) / (facing + WATER_BENDS * out_);
    return 0.5 * (across * across + along * along);
}

// Over all the small waves within a pixel
float findMirroring(float facing, float spread)
{
    float mirrors = 0.0;
    for (int i = -2; i <= 2; i++)
    {
        mirrors += findFresnel(clamp(facing + i * 0.6 * spread, 0.02, 1.0));
    }
    return mirrors / 5.0;
}

// What's above the water that way
float3 findAbove(Surface surface, float3 direction, float spread, Here here, float away)
{
    const float roughness = clamp(sqrt(spread) * 0.8, 0.05, ROUGHEST);
    float3 light = getOutside(normalize(direction + float3(0.0, 0.02 + roughness * roughness, 0.0)), roughness);
#ifdef HAS_RAYS
    if ((rayParts & RAYS_FOR_REFLECTIONS) != 0)
    {
        surface.roughness = min(surface.roughness, 0.08);
        const float4 met = followMirrored(surface, float3(0.0, 1.0, 0.0), direction, away, (Rayed)0);
        return lerp(light, met.rgb, met.a);
    }
#endif
    if (distanceScale.x != 0.0)
    {
        const Followed followed = follow(here, surface.position + direction * 0.05, direction, 60.0, STEPS_AWAY, 0.35 + 0.03 * here.ahead, here.ahead);
        if (followed.isMet)
        {
            const float2 edge = min(followed.pixel - sceneEnds.xy, sceneEnds.zw - followed.pixel) / abs(sceneSpan.zw);
            light = lerp(light, readScene(followed.pixel) / max(exposure, 1e-4), saturate(min(edge.x, edge.y) * 8.0) * followed.sure);
        }
    }
    return light;
}

// What's down there that way, through all the water on the way
float3 findBelow(Surface surface, float3 direction, float deep, Here here, float away)
{
    float far = min(deep / max(-direction.y, 0.05), FURTHEST_BELOW);
    float3 light = 0.0;
    float known = 0.0;
    if (distanceScale.x != 0.0)
    {
        const Followed followed = follow(here, surface.position + direction * 0.02, direction, min(far * 1.5 + 0.5, FURTHEST_BELOW), STEPS_AWAY, 0.6 + 0.05 * here.ahead, 0.0);
        if (followed.isMet)
        {
            const float2 edge = min(followed.pixel - sceneEnds.xy, sceneEnds.zw - followed.pixel) / abs(sceneSpan.zw);
            known = saturate(min(edge.x, edge.y) * 8.0) * followed.sure;
            light = readScene(followed.pixel) / max(exposure, 1e-4);
            far = lerp(far, followed.far, known);
        }
    }
#ifdef HAS_RAYS
    if (known < 1.0 && (rayParts & RAYS_FOR_REFLECTIONS) != 0)
    {
        const Met met = findMet(leave(surface.position, float3(0.0, -1.0, 0.0), away), direction, 0.01);
        if (met.isSolid)
        {
            const Surface seen = toSurface(met, direction);
            const Sunk sunk = getSunkAt(met.position, normalize(sunDirection), float2(0.02, 0.0), float2(0.0, 0.02));
            const float3 there = met.glow + getAround(met.normal) * seen.diffuse * sunk.around + lightFromAll(seen, leave(met.position, met.flatNormal, away + met.distance), false) * sunk.sun;
            light = lerp(there, light, known);
            far = lerp(met.distance, far, known);
            known = 1.0;
        }
    }
#endif
    const Inside inside = lookEvenly(surface.position, direction, far, 0.0);
    // Where nobody knows what's there, it's like what's just inside the picture, or as bright as the water in front of it
    float3 guess = inside.light / max(1.0 - inside.clear, 0.05);
    if (known < 1.0 && distanceScale.x != 0.0)
    {
        const float3 spot = findOnScreen(surface.position + direction * far, here);
        const float2 across = abs(sceneSpan.zw) * 2.0;
        const float2 off = abs(frac((spot.xy - sceneEnds.xy) / (across * 2.0) + 0.5) * 2.0 - 1.0);
        const float2 inner = sceneEnds.xy + off * (sceneEnds.zw - sceneEnds.xy);
        const float nears = saturate(1.0 - abs(readDistance(inner) - spot.z) / (1.2 * spot.z)) * saturate(spot.z * 2.0 - 0.2);
        guess = lerp(guess, readScene(inner) / max(exposure, 1e-4), nears);
    }
    return inside.light + inside.clear * lerp(guess, light, known);
}

// The sun through the surface, which small waves break up into glitter
float3 findSunThrough(float3 direction, float spread, float away)
{
    const float wide = 0.045 + spread * 0.45;
    const float aside = 1.0 - dot(direction, normalize(sunDirection));
    return sunColor * min(exp(-2.0 * aside / (wide * wide)) / (wide * wide), 40.0 / (1.0 + 0.02 * away * away)); // Far off, a pixel is wider than a glint
}

float4 main(Input input) : SV_Target0
{
    clip(input.place.w - 0.0001);
    const float3 position = input.place.xyz;
    const float away = length(viewPos - position);
    const float3 toEye = (viewPos - position) / away;
    const float3 given = normalize(input.normal);
    // So far off, the water in front of it is all there is, and that's been drawn
    const bool isHidden = insidePlain < 0.5 && away * min(lookTakes.r, min(lookTakes.g, lookTakes.b)) > 9.0;
    clip(isFromBelow(input) && !isHidden ? 1.0 : -1.0);

    const float2 blows = capWind > 0.0 ? getWind(position) : 0.0;
    const float steep = ripplesSteep * findGusty(blows) * saturate((input.place.w - 0.005) / 0.06);
    const float4 ripples = readRipples(position.xz, input.drift);
    const float2 slope = -given.xz / max(given.y, 0.1) + ripples.xy * steep;
    const float2 rough = max(ripples.zw - ripples.xy * ripples.xy, 0.0) * (steep * steep);
    const float spread = min(sqrt(SMOOTHEST * SMOOTHEST + rough.x + rough.y), 0.5);
    float3 normal = -normalize(float3(-slope.x, 1.0, -slope.y));
    normal = normalize(normal + toEye * max(0.03 - dot(normal, toEye), 0.0));

    Surface surface;
    surface.position = position;
    surface.normal = normal;
    surface.toEye = toEye;
    surface.diffuse = 0.0;
    surface.mirror = 0.02;
    surface.roughness = clamp(sqrt(spread), 0.05, ROUGHEST);
    surface.facingEye = max(dot(normal, toEye), 1e-3);
    Here here;
    const float4 clip_ = mul(float4(position, 1.0), toClip);
    here.pixel = input.clipPosition.xy;
    here.middle = clip_.xy / clip_.w;
    here.ahead = clip_.w;

    const float3 sunDir = normalize(sunDirection);
    const float sunLit = any(sunColor > 0.0) ? findSunLit(position, float3(0.0, 1.0, 0.0), sunDir, input.clipPosition.xy, 0.0) : 0.0;
    const float mirrors = findMirroring(surface.facingEye, spread);
    float3 light = 0.0;
    if (mirrors < 0.995)
    {
        // Steeper than it can get out, it goes along the surface
        const float3 through = refract(-toEye, normal, WATER_BENDS);
        const float3 level = normalize(float3(-toEye.x, 0.05, -toEye.z));
        const float3 bent = dot(through, through) > 0.5 ? normalize(float3(through.x, max(through.y, 0.02), through.z)) : level;
        light += (1.0 - mirrors) * BRIGHTER * (findAbove(surface, bent, spread, here, away) + sunLit * findSunThrough(bent, spread, away));
    }
    if (mirrors > 0.005)
    {
        float3 back = reflect(-toEye, normal);
        back = normalize(float3(back.x, -abs(back.y) - 0.01, back.z));
        light += mirrors * findBelow(surface, back, input.place.w, here, away);
    }

    // Foam keeps some of the light out, and glows with the rest
    const float2 caps = findCaps(texture3, texture3Sampler, position.xz, blows, input.place.w);
    const float carried = 1.0 - input.look.x > 0.012 ? (1.0 - input.look.x) * 1.15 : 0.0;
    const float amount = max(carried, caps.x);
    if (amount > 0.0 || caps.y > 0.0)
    {
        const Foam foam = findFoam(texture3, texture3Sampler, position.xz - foamLeans * position.y, input.drift, waterTurn, amount);
        const float3 glows = (getAround(float3(0.0, 1.0, 0.0)) + sunColor * (sunLit * saturate(sunDir.y))) * lerp(0.6, 0.25, foam.thick);
        light = lerp(light, glows, lerp(foam.cover, 1.0, caps.y) * 0.85);
    }

    if (insidePlain > 0.5)
    {
        light = addFog(addAir(light * exposure, viewPos, position), viewPos, position);
    }
    else
    {
        const Inside inside = lookInside(viewPos, -toEye, away, input.clipPosition.xy);
        light = (light * inside.clear + inside.light) * exposure;
    }
    return float4(toScreen(isUnbounded != 0 ? light : fitBrightness(light)), saturate(input.place.w / 0.004));
}
