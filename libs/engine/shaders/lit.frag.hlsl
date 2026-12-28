#include "lit_surface.hlsli"
#include "rooms.hlsli"
#include "nook_map.hlsli"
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
#endif
#ifdef IS_SHOWN
#include "shown.hlsli"
#endif

#ifdef HAS_RAYS
// What was found with rays for this spot on the screen
struct Rayed
{
    float lit[8]; // By the sun, then by lamps
    float3 bounced;
    float share; // How much of the light from all around that is, as there's none far away
    float3 lean; // Which way most of that comes from, as seen from what faces that way
    float3 facing;
    bool isFound; // Or it's for another view, or something in front of this
};

// How unlike this surface what's at a spot is. Round a corner is as good as further away.
float compareSpot(float2 spot, float depth, float3 normal)
{
    const float4 solid = raySolidMap.SampleLevel(raySolidMapSampler, spot / raySize, 0.0);
    return abs(solid.w - depth) + (1.0 - saturate(dot(solid.xyz, normal))) * depth * 0.05;
}

// There's one spot for each pixel, so at edges it looks for a neighbour that's part of the same thing
Rayed readRayed(float2 pixel, float depth, float slope, float3 normal)
{
    Rayed rayed = (Rayed)0;
    if (rayPlace.z <= 0.0)
    {
        return rayed;
    }
    const float2 exact = (pixel - rayPlace.xy) * rayPlace.zw;
    const float2 middle = floor(exact) + 0.5;
    const float enough = 0.004 * depth + 1.5 * slope;
    float2 best = middle;
    float least = 1e9;
    for (int i = 0; i < 9 && least > enough; i++)
    {
        const int turn = (i + 4) % 9; // The middle comes first
        const float2 near = middle + float2(turn % 3 - 1, turn / 3 - 1);
        const float away = compareSpot(near, depth, normal);
        best = away < least ? near : best;
        least = min(least, away);
    }
    // Between spots of the same surface it blends them, or shadows' edges would be in steps when an upscaler enlarges them
    const float2 aside = exact - middle;
    if (all(best == middle) && dot(aside, aside) > 1e-4)
    {
        const float2 side = float2(aside.x < 0.0 ? -1.0 : 1.0, aside.y < 0.0 ? -1.0 : 1.0);
        const float worst = max(compareSpot(middle + side, depth, normal),
                                max(compareSpot(middle + float2(side.x, 0.0), depth, normal), compareSpot(middle + float2(0.0, side.y), depth, normal)));
        best = worst < enough * 2.0 ? exact : middle;
    }
    const float2 place = best / raySize;
    rayed.isFound = least < enough * 3.0 + 0.02;
    const float4 first = rayShadowMap.SampleLevel(rayShadowMapSampler, place, 0.0);
    const float4 rest = moreRayShadowMap.SampleLevel(moreRayShadowMapSampler, place, 0.0);
    for (int j = 0; j < 4; j++)
    {
        rayed.lit[j] = first[j];
        rayed.lit[j + 4] = rest[j];
    }
    if ((rayParts & RAYS_ARE_QUICK) == 0)
    {
        rayed.bounced = bounceMap.SampleLevel(bounceMapSampler, place, 0.0).rgb;
        rayed.share = rayed.isFound ? 1.0 : 0.0;
        return rayed;
    }
    // Its picture is twice as high, and the halves mustn't mix
    const float up = clamp(place.y, 0.5 / raySize.y, 1.0 - 0.5 / raySize.y) * 0.5;
    const float4 quick = bounceMap.SampleLevel(bounceMapSampler, float2(place.x, up), 0.0);
    rayed.bounced = quick.rgb;
    rayed.share = rayed.isFound ? quick.a : 0.0;
    rayed.lean = bounceMap.SampleLevel(bounceMapSampler, float2(place.x, up + 0.5), 0.0).rgb;
    rayed.facing = raySolidMap.SampleLevel(raySolidMapSampler, place, 0.0).xyz;
    return rayed;
}

// How much more light there is for what faces another way
float bendLight(float3 lean, float3 from, float3 to)
{
    return clamp((0.886227 + 1.023328 * dot(lean, to)) / max(0.886227 + 1.023328 * dot(lean, from), 0.1), 0.2, 2.5);
}

// How much of what's reflected is just the light from all around
float getEvenness(float roughness)
{
    return smoothstep(0.3, 0.7, roughness);
}

// Where less light gets in than under open sky, there's less of it to reflect
float dim(float3 around, float3 normal)
{
    return saturate(dot(around, 0.333) / max(dot(getAround(normal), 0.333), 1e-4));
}

// Pictures of rooms know nothing of bounced light, so they're as bright as under open sky. That part of theirs is put right,
// and what's brighter by itself stays, such as sunlight.
float3 relight(float3 pictured, float3 around, float3 normal)
{
    const float3 usual = max(getAround(normal), 1e-4);
    return bakedRange > 0.0 ? pictured : pictured - min(pictured, usual) * (1.0 - saturate(around / usual));
}

// The light from all around on something in a mirror, then how much of that patches know
float4 readSeenPatches(Met met)
{
    if (patchCell <= 0.0 || (rayParts & RAYS_FOR_BOUNCES) == 0)
    {
        return 0.0;
    }
    const uint number = findPatch(met.position, met.flatNormal);
    if (number == NO_PATCH)
    {
        return 0.0;
    }
    // New ones know little of the light yet
    return float4(readPatchAt(number, met.position, met.flatNormal, met.normal), saturate(patches[number].frames / FRAMES_IF_LIT));
}

// What's in the mirror, where the room's picture doesn't have it: up close, in the way, or moving
float4 followMirrored(Surface surface, float3 flatNormal, float3 bounced, float away, Rayed rayed)
{
    const float spread = surface.roughness * surface.roughness;
    // Bumps can point it into the surface itself
    const float into = dot(bounced, flatNormal);
    const float3 direction = into < 0.02 ? normalize(bounced + flatNormal * (0.02 - into)) : bounced;
    const Met met = findMet(leave(surface.position, flatNormal, away), direction, spread + 0.001);
    if (!met.isSolid)
    {
        // Through a window, say
        return float4(skyRow >= 0 ? readSky(direction, 0.0) * openAmount : getOpenSky(direction),
                      (rayParts & RAYS_ARE_RAW) != 0 ? 1.0 : 1.0 - smoothstep(0.02, 0.12, spread));
    }
    const float blur = spread * met.distance / (met.distance + away);
    const float share = (rayParts & RAYS_ARE_RAW) != 0 ? 1.0 : 1.0 - smoothstep(0.006, 0.03, blur);
    if (share <= 0.0)
    {
        return 0.0;
    }
    const Surface seen = toSurface(met, direction);
    float3 light = met.glow;
    const float4 known = readSeenPatches(met);
    float3 around = known.rgb;
    if (known.a < 1.0)
    {
        float3 guess = getAround(met.normal);
        if ((met.marks & SOLID_IS_BAKED) != 0)
        {
            const float3 baked = bakedMap.SampleLevel(bakedMapSampler, met.bakedPlace, 0.0).rgb;
            guess = baked * baked * bakedRange;
        }
        else if (bakedRange <= 0.0 && (rayParts & RAYS_FOR_BOUNCES) != 0 && rayed.share > 0.5 &&
                 isBlocked(leave(met.position, met.flatNormal, away + met.distance), met.normal, 30.0))
        {
            guess = rayed.bounced; // With a roof over it, it's about as bright there as here
        }
        around = lerp(guess, around, known.a);
    }
    light += around * seen.diffuse;
    const float3 again = reflect(direction, met.normal);
    const float4 room = getRoom(met.position, again, seen.roughness);
    float3 mirrored = lerp(getOutside(again, seen.roughness), room.rgb, room.a);
    if ((rayParts & RAYS_FOR_BOUNCES) != 0 && patchCell > 0.0)
    {
        mirrored = lerp(getOutside(again, seen.roughness) * dim(around, met.normal), relight(room.rgb, around, met.normal), room.a);
        mirrored = lerp(mirrored, around, getEvenness(seen.roughness));
    }
    light += mirrored * reflectAround(seen.mirror, seen.roughness, seen.facingEye);
    light += lightFromAll(seen, leave(met.position, met.flatNormal, away + met.distance), (met.marks & SOLID_IS_BAKED) != 0);
    return float4(addFog(light, surface.position, met.position), share);
}

// Clear mirrors are where rough edges would show, so they get several within each pixel
float4 getMirrored(Surface surface, float3 flatNormal, float3 bounced, float away, float importance, Rayed rayed)
{
    const float3 across = ddx(bounced);
    const float3 along = ddy(bounced);
    const bool isCurved = dot(across, across) + dot(along, along) > 0.01;
    const int count = surface.roughness < 0.35 && (importance > 0.15 || isCurved) ? 4 : 1;
    const float3 acrossPlace = ddx(surface.position);
    const float3 alongPlace = ddy(surface.position);
    const float2 places[4] = { float2(-0.125, -0.375), float2(0.375, -0.125), float2(-0.375, 0.125), float2(0.125, 0.375) };
    float4 total = 0.0;
    float weights = 0.0;
    for (int i = 0; i < count; i++)
    {
        const float2 place = count > 1 ? places[i] : 0.0;
        Surface near = surface;
        near.position += acrossPlace * place.x + alongPlace * place.y;
        const float4 found = followMirrored(near, flatNormal, normalize(bounced + across * place.x + along * place.y), away, rayed);
        // Very bright ones would leave the edge as rough as it was
        const float weight = 1.0 / (1.0 + max(found.r, max(found.g, found.b)));
        total += found * weight;
        weights += weight;
    }
    return total / weights;
}
#endif

#ifdef IS_RAISED
float4 main(LitVertex input, out float raisedAhead : SV_Depth) : SV_Target0
{
    input.texturePlace = raisePlace(input);
    raisedAhead = raisedDepth;
#else
float4 main(LitVertex input) : SV_Target0
{
#endif
    // Kept in range, as at the edges of far trees' tiny triangles the colour can be wildly out of it
#ifdef IS_RAISED
    const float4 base = keepApart(READ(texture0, input.texturePlace), input.texturePlace) * colDiffuse * saturate(input.color);
#elif defined(IS_PAINTED)
    const float4 base = 1.0;
#elif defined(IS_SOLID)
    // Nothing shows through, so the corners say instead how much of the picture shows
    const float3 pictured = lerp(1.0, (READ(texture0, input.texturePlace) * colDiffuse).rgb, saturate(input.color.a));
    const float4 base = float4(pictured * saturate(input.color.rgb), 1.0);
#else
    const float4 base = READ(texture0, input.texturePlace) * colDiffuse * saturate(input.color);
#endif
#if !defined(IS_SOLID) && !defined(IS_PAINTED) // Cards that could leave a pixel out have to light it before they know whether it's hidden
    if (base.a < surfaceNumbers.w)
    {
        discard;
    }
#endif
    float nooks;
#ifdef IS_PAINTED
    const float3 painted = paintGround(input);
    const Surface surface = readSurface(input, painted, nooks);
    const float3 shownColor = toScreen(painted);
#else
    const Surface surface = readSurface(input, toLight(base.rgb), nooks);
    const float3 shownColor = base.rgb;
#endif
#ifdef IS_SHOWN
    return float4(showPart(surface, input.seenFromSun, shownColor), 1.0);
#else
    const float depth = dot(input.position - viewPos, viewForward);
    const float seenNooks = getNooks(input.clipPosition.xy, depth);
    const float3 flatNormal = normalize(input.normal);
    const bool isBaked = (surfaceMaps & HAS_BAKED) != 0;
    nooks = min(nooks, isBaked ? lerp(1.0, seenNooks, 0.5) : seenNooks); // The larger ones are in the baked light

    // From all around
    const float3 cubeLight = getAround(surface.normal);
    float3 around = cubeLight;
    if (isBaked)
    {
        const float3 baked = bakedMap.Sample(bakedMapSampler, input.bakedPlace).rgb;
        // The picture knows nothing of the bumps, so they're shaded by what the air around is like
        const float3 bumped = cubeLight / max(getAround(flatNormal), 1e-4);
        around = baked * baked * bakedRange * clamp(bumped, 0.4, 1.6);
    }
    around *= 1.0 + MORE_SKY;
#ifdef IS_PAINTED
    around += paintedGrown * paintLook.w * getAround(-surface.normal); // Which comes through blades from below
#endif
    bool hasBounces = false; // In place of the baked light
#ifdef HAS_RAYS
    const float eyeDistance = length(input.position - viewPos);
    const Rayed rayed = readRayed(input.clipPosition.xy, depth, fwidth(depth), flatNormal);
    const float3 leaving = leave(input.position, flatNormal, eyeDistance);
    const bool hasRayShadows = (rayParts & RAYS_FOR_SHADOWS) != 0;
    if ((rayParts & RAYS_FOR_BOUNCES) != 0 && rayed.share > 0.0)
    {
        hasBounces = rayed.share > 0.5;
        if ((rayParts & RAYS_ARE_QUICK) != 0)
        {
            around = lerp(around, rayed.bounced * bendLight(rayed.lean, rayed.facing, surface.normal), rayed.share);
            nooks = lerp(nooks, 1.0, 0.5 * rayed.share); // Patches are too large for the smallest corners
        }
        else
        {
            around = rayed.bounced * clamp((cubeLight + 1e-3) / (getAround(flatNormal) + 1e-3), 0.4, 1.6);
            nooks = 1.0;
        }
    }
#endif
    if (!hasBounces && capsuleCount > 0)
    {
        nooks *= getCapsuleOpenness(surface.position, surface.normal);
    }
    const float3 bounced = reflect(-surface.toEye, surface.normal);
    const float4 room = getRoom(surface.position, bounced, surface.roughness);
    const float4 roomAround = getRoom(surface.position, surface.normal, 1.0);
    const float3 expected = lerp(getOutside(surface.normal, 1.0), roomAround.rgb, roomAround.a);
    // Where less light arrives than that, such as under a table, there's as little to reflect
    const float openness = saturate(dot(around, 0.333) / max(dot(expected, 0.333), 1e-4));
    const float3 mirrored = reflectAround(surface.mirror, surface.roughness, surface.facingEye);
    float3 outside = getOutside(bounced, surface.roughness) * openness;
#ifdef HAS_RAYS
    if (hasBounces && bakedRange <= 0.0)
    {
        outside *= dim(rayed.bounced, flatNormal);
    }
#endif
    float3 reflected = lerp(outside, room.rgb * lerp(1.0, openness, saturate(surface.roughness * 2.0)), room.a);
#ifdef HAS_RAYS
    if (hasBounces)
    {
        const float towards = (rayParts & RAYS_ARE_QUICK) != 0 ? bendLight(rayed.lean, rayed.facing, bounced) : 1.0;
        reflected = lerp(outside, relight(room.rgb, rayed.bounced, flatNormal), room.a);
        reflected = lerp(reflected, rayed.bounced * towards, getEvenness(surface.roughness));
    }
    const bool hasMirrored = (rayParts & RAYS_FOR_REFLECTIONS) != 0 && dot(mirrored, 0.333) > 0.004;
    if (hasMirrored && (rayParts & RAYS_ARE_RAW) != 0)
    {
        const float2 chances = getSpread((uint2)input.clipPosition.xy, 57, raySeed);
        const float3 direction = pickMirrored(surface.normal, surface.toEye, surface.roughness, chances);
        reflected = followMirrored(surface, flatNormal, direction, eyeDistance, rayed).rgb;
    }
    else if (hasMirrored && surface.roughness < 0.6)
    {
        const float4 met = getMirrored(surface, flatNormal, bounced, eyeDistance, dot(mirrored, 0.333), rayed);
        reflected = lerp(reflected, met.rgb, met.a);
    }
#endif
    reflected *= mirrored;
    const float shinyNooks = saturate(pow(surface.facingEye + nooks, exp2(-16.0 * surface.roughness - 1.0)) - 1.0 + nooks);
    float3 light = around * surface.diffuse * nooks + reflected * shinyNooks;
    const float through = surfaceGlow.a; // How much light from behind comes through
    if (through > 0.0)
    {
        light += through * getAround(-surface.normal) * surface.diffuse * nooks;
    }

    const float3 sunDir = normalize(sunDirection);
    if (any(sunColor > 0.0)) // Not at night
    {
        float sunLit = 1.0;
#ifdef READS_PAGES
        if (pageLast >= 0)
        {
            sunLit -= sunShadowFromPages(surface.position, flatNormal, sunDir, input.clipPosition.xy);
        }
        else
#endif
        {
            sunLit -= sunShadow(input.seenFromSun, flatNormal, sunDir, input.clipPosition.xy);
        }
        if (softShadows != 0)
        {
            sunLit = smoothInQuad(sunLit, input.clipPosition.xy, depth);
        }
        if (capsuleCount > 0 && isPastSunMap(input.seenFromSun, surface.position))
        {
            sunLit *= getCapsuleLight(surface.position, sunDir, tan(sunSize), 10000.0);
        }
#ifdef HAS_RAYS
        if (hasRayShadows)
        {
            sunLit = rayed.isFound ? rayed.lit[0] : (isBlocked(leaving, sunDir, FURTHEST_RAY) ? 0.0 : 1.0);
        }
#endif
#ifdef IS_PAINTED
        sunLit *= getSkimmed(flatNormal, sunDir);
#endif
        sunLit *= getCloudShade(input.position);
#ifdef IS_RAISED
        sunLit *= raisedLit;
#endif
        light += sunLit * (shine(surface, sunDir, sunColor, 0.0) + shineThrough(surface, sunDir, sunColor, through));
    }
#ifdef READS_PAGES
    const float3 acrossPixel = ddx(surface.position);
    const float3 downPixel = ddy(surface.position);
    float3 lampsGiven = 0.0; // From those with soft shadows, without and with them
    float3 lampsLit = 0.0;
#endif
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const Lamp lamp = getLamp(i);
        Surface lit = surface;
        if (lamp.isBaked && (!hasBounces || lamp.kind == LIGHT_TUBE))
        {
            lit.diffuse = 0.0; // Only its shine is left to do
        }
        float3 given = lightFromLamp(lit, lamp);
#ifdef HAS_RAYS
        if (hasRayShadows)
        {
            if (lamp.casts && any(given > 0.0))
            {
                given *= rayed.isFound && lamp.shadow >= 0 ? rayed.lit[lamp.shadow + 1] : (isLampBlocked(leaving, lamp, 0.5) ? 0.0 : 1.0);
            }
            light += given;
            continue;
        }
#endif
        // Shadows from a lamp that brightens this by less than a hundredth wouldn't show
        if (lamp.shadow >= 0 && any(given > 0.01 * light))
        {
#ifdef READS_PAGES
            if (hasLampPages != 0)
            {
                lampsGiven += given;
                lampsLit += given * lampShadowFromPages(surface, lamp, acrossPixel, downPixel, input.clipPosition.xy);
                continue;
            }
            given *= lampShadow(surface, lamp);
#else
            given *= lampShadow(surface, lamp);
#endif
        }
        else if (lamp.casts && capsuleCount > 0 && any(given > 0.0))
        {
            const float3 toLamp = lamp.position - surface.position;
            const float reach = max(length(toLamp), 1e-3);
            given *= getCapsuleLight(surface.position, toLamp / reach, max(lamp.size, 0.02) / reach, reach);
        }
        light += given;
    }
#ifdef READS_PAGES
    // Shares them with the pixels beside it as the sun's are, all at once
    const float3 lampsShare = lampsLit / max(lampsGiven, 1e-6);
    light += lampsGiven * float3(smoothInQuad(lampsShare.r, input.clipPosition.xy, depth), smoothInQuad(lampsShare.g, input.clipPosition.xy, depth),
                                 smoothInQuad(lampsShare.b, input.clipPosition.xy, depth));
#endif

    float3 glow = surfaceGlow.rgb;
    if ((surfaceMaps & HAS_GLOW) != 0)
    {
        glow *= toLight(READ(texture5, input.texturePlace).rgb);
    }
    light = addAir((light + glow) * exposure, viewPos, input.position);
    light = addMist(isUnbounded != 0 ? light : fitBrightness(light), viewPos, input.position);
    return float4(toScreen(light), base.a);
#endif
}
