// Sand up close: ripples that wind left where nothing has moved it, grains with a few that glint, and where it's damp.
// Needs texture5, which says how much it was moved and how damp it is, and painted_values.hlsli.
#define RIPPLE_APART 0.095 // Metres
#define RIPPLE_HEIGHT 0.009
#define RIPPLE_CREST 0.68 // How far along each one that is, as the side towards the wind is the longer one

struct SandLook
{
    float3 color; // Next to that of dry sand
    float3 slope;
    float roughness;
    float foam; // How much of it is under what waves left
};

float pickSand(int2 cell, uint seed)
{
    uint mixed = (uint)cell.x * 73856093u ^ (uint)cell.y * 19349663u ^ seed * 83492791u;
    mixed = (mixed ^ (mixed >> 15u)) * 2246822519u;
    mixed = (mixed ^ (mixed >> 13u)) * 3266489917u;
    return ((mixed ^ (mixed >> 16u)) >> 8u) / 16777216.0;
}

// Smooth lumps from -1 to 1 that never repeat, after which way they're steep
float3 findSandLumps(float2 at, uint seed)
{
    const float2 corner = floor(at);
    const int2 cell = (int2)corner;
    const float2 inside = at - corner;
    const float2 eased = inside * inside * (3.0 - 2.0 * inside);
    const float2 easing = 6.0 * inside * (1.0 - inside);
    const float a = pickSand(cell, seed);
    const float b = pickSand(cell + int2(1, 0), seed);
    const float c = pickSand(cell + int2(0, 1), seed);
    const float d = a - b - c + pickSand(cell + int2(1, 1), seed);
    const float2 slope = easing * (float2(b - a, c - a) + d * eased.yx);
    return float3(slope * 2.0, (a + (b - a) * eased.x + (c - a) * eased.y + d * eased.x * eased.y) * 2.0 - 1.0);
}

// How steep the ripples are at a spot, and how high from 0 to 1
float3 findRipples(float2 place, float2 across, float2 down)
{
    const float2 way = paintSand[1].zw;
    const float3 bent = findSandLumps(place * 1.05, 3u);
    const float3 bentMore = findSandLumps(place * 3.1, 5u);
    const float along = dot(place, way) / RIPPLE_APART + bent.z * 1.5 + bentMore.z * 0.32;
    const float2 climbs = way / RIPPLE_APART + bent.xy * (1.05 * 1.5) + bentMore.xy * (3.1 * 0.32);
    const float wide = abs(dot(climbs, across)) + abs(dot(climbs, down)); // Of a pixel, in ripples
    const float shows = 1.0 - smoothstep(0.25, 0.7, wide);
    if (shows <= 0.0)
    {
        return float3(0.0, 0.0, 0.4);
    }
    const float strength = 0.4 + 0.6 * saturate(findSandLumps(place * 0.8, 7u).z * 0.9 + 0.55);
    const float at = frac(along);
    const float up = saturate(at / RIPPLE_CREST);
    const float falls = saturate((at - RIPPLE_CREST) / (1.0 - RIPPLE_CREST));
    const float rounded = max(0.05, wide * 0.5);
    const float isPast = smoothstep(RIPPLE_CREST - rounded, RIPPLE_CREST + rounded, at);
    const float steepness = lerp(2.0 * up / RIPPLE_CREST, -2.0 * (1.0 - falls) / (1.0 - RIPPLE_CREST), isPast);
    const float height = lerp(up * up, (1.0 - falls) * (1.0 - falls), isPast);
    return float3(climbs * (steepness * RIPPLE_HEIGHT * strength * shows), lerp(0.4, height, strength * shows));
}

// Lumps of one size, given in metres, that fade out once a pixel is nearly as large
float3 findCrumbs(float2 place, float size, float pixel, uint seed)
{
    const float shows = 1.0 - smoothstep(0.35, 1.0, pixel / size);
    return shows > 0.0 ? findSandLumps(place / size, seed) * shows : 0.0;
}

// The grain that's on top at a spot, as they lie every which way: which way its side faces, and how near its middle that is.
// Gives the cell it's from as well.
float3 findGrain(float2 fine, out int2 which)
{
    const int2 cell = (int2)floor(fine);
    float nearest = 9.0;
    float2 facing = 0.0;
    which = cell;
    for (int i = 0; i < 9; i++)
    {
        const int2 beside = cell + int2(i % 3 - 1, i / 3 - 1);
        const float wide = 0.45 + 0.3 * pickSand(beside, 43u);
        const float2 off = (fine - (float2)beside - float2(pickSand(beside, 37u), pickSand(beside, 41u))) / wide;
        const float away = dot(off, off);
        if (away < nearest)
        {
            nearest = away;
            facing = off;
            which = beside;
        }
    }
    return float3(facing, 1.0 - smoothstep(0.5, 1.3, nearest));
}

// What water and feet did to a spot of any ground
struct GroundState
{
    float moved;
    float damp;
    float film; // How much of a film of water lies on it
    float foam;
};

GroundState readState(float2 place)
{
    float4 state = 0.0;
    const float2 near = place - paintSand[0].xy;
    if (paintSand[1].x > 0.0)
    {
        const float2 off = abs(near - paintSand[0].zw);
        const float isIn = 1.0 - smoothstep(0.85, 1.0, max(off.x, off.y) / paintSand[1].y);
        state = texture5.SampleLevel(texture5Sampler, near * paintSand[1].x, 0.0) * isIn;
    }
    GroundState result;
    result.moved = state.r;
    result.damp = state.g;
    result.film = state.b;
    result.foam = state.a;
    return result;
}

SandLook findSandLook(float3 position, float3 across, float3 down, float3 flatNormal, float isFlat, GroundState ground)
{
    const float2 place = position.xz;
    const float longer = max(length(across), length(down));
    const float pixel = max(min(length(across), length(down)), longer * 0.3);
    const float3 state = float3(ground.moved, ground.damp, ground.film);
    const float foam = ground.foam;
    const float moved = smoothstep(0.05, 0.6, state.r);

    float2 slope = 0.0;
    float light = 1.0;
    const float rippled = (1.0 - moved) * isFlat;
    if (rippled > 0.0)
    {
        const float3 ripple = findRipples(place, across.xz, down.xz) * rippled;
        slope += ripple.xy;
        light += (ripple.z - 0.4 * rippled) * 0.12;
    }
    // Damp sand that was moved lies in crumbs, while dry sand runs down smoothly
    const float crumbles = moved * lerp(0.25, 1.0, state.g) * flatNormal.y;
    const float3 crumbs = findCrumbs(place, 0.03, pixel, 11u);
    slope += crumbs.xy * lerp(0.03, 0.12, crumbles);
#ifndef IS_PLAIN
    const float3 smaller = findCrumbs(place, 0.011, pixel, 13u);
    slope += smaller.xy * lerp(0.05, 0.13, crumbles);
    light += smaller.z * 0.03;
#endif
    const float3 grains = findCrumbs(place, 0.004, pixel, 17u);
    slope += grains.xy * 0.1;
    light += grains.z * 0.05 + crumbs.z * lerp(0.015, 0.05, crumbles);

    SandLook look;
    look.roughness = paintLayers[3].a;
#ifndef IS_PLAIN
    // Single grains, or as many together as a pixel covers
    const float level = max(log2(pixel * 1.4 / 0.0011), 0.0);
    const float size = 0.0011 * exp2(floor(level));
    const float2 fine = place / size;
    const float one = lerp(findSandLumps(fine, 19u).z, findSandLumps(fine * 0.5, 19u).z, frac(level));
    light += one * 0.2 * exp2(-0.35 * level);
    const float isSingle = saturate(size / pixel * 0.5 - 1.2); // Close enough to see each one
    int2 grain = (int2)floor(fine);
    float3 round = float3(0.0, 0.0, 1.0);
    if (isSingle > 0.0)
    {
        round = findGrain(fine, grain);
        slope += round.xy * round.z * (0.55 * isSingle);
        light *= 1.0 - (1.0 - round.z) * 0.35 * isSingle;
    }
    const float shape = lerp(1.0, round.z, isSingle);
    const float chance = pickSand(grain, 23u);
    light *= 1.0 + (frac(chance * 97.0) - 0.5) * 0.3 * isSingle;
    // Far less of both once a pixel holds several grains, or they'd blink as the eye moves
    const float seen = saturate(1.0 - level * 0.5);
    const float shine = seen * (1.0 - state.g) * shape;
    if (chance < 0.004 && shine > 0.0)
    {
        slope += (float2(pickSand(grain, 29u), pickSand(grain, 31u)) * 2.0 - 1.0) * (lerp(0.5, 1.4, isSingle) * shine);
        look.roughness = lerp(look.roughness, 0.28, shine);
    }
    else if (chance > 0.992)
    {
        light *= lerp(1.0, 0.55, seen * shape); // Darker minerals
    }
#endif
    // Water fills the gaps between grains, with a ragged edge
    const float damp = smoothstep(0.05, 0.75, state.g + crumbs.z * 0.15 * state.g);
    look.color = light * lerp(1.0, float3(0.47, 0.44, 0.42), damp);
    look.roughness = lerp(look.roughness, 0.62, damp);
    look.color *= lerp(1.0, 0.88, state.b);
    look.roughness = lerp(look.roughness, 0.12, state.b); // Which fills in between the grains
    look.slope = float3(slope.x, 0.0, slope.y) * (1.0 - 0.8 * state.b);
    // The last foam lies in threads and single bubbles, and sinks away
    look.foam = 0.0;
    if (foam > 0.02)
    {
        const float3 large = findSandLumps(place * 14.0, 47u);
        const float3 small = findSandLumps(place * 41.0 + large.xy * 0.3, 53u);
        const float thread = abs(large.z + small.z * 0.45);
        look.foam = smoothstep(thread - 0.05, thread + 0.2 + pixel * 20.0, foam * 0.9) * saturate(foam * 5.0) * 0.8;
        look.slope *= 1.0 - look.foam * 0.6;
        look.roughness = lerp(look.roughness, 0.5, look.foam);
    }
    return look;
}
