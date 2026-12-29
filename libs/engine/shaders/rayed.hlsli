// What following rays found, for things that are lit by it, and what they see mirrored. Needs what lit.frag.hlsl includes first.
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
