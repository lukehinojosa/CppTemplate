// Follows a few rays from each patch to see how much light gets there, and blends that into what it had
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"
#include "colors.hlsli"
#include "surface.hlsli"
#include "lights.hlsli"

#define MOST_CHANGES 16 // The same number as in Changes.h
#define RESTS_AFTER 60 // Frames that nobody has looked at it
#define HURRY_RAYS 3 // Times as many
#define FRAMES_IF_LIT 5.0 // How much of what it had counts where a lamp has just changed
#define BRIGHTEST 64.0 // Of one ray, as a few very bright ones would leave spots

#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space0);
SamplerState depthMapSampler : register(s0, space0);
Texture2D solidMap : register(t1, space0);
SamplerState solidMapSampler : register(s1, space0);
Texture2D bakedMap : register(t2, space0);
SamplerState bakedMapSampler : register(s2, space0);
StructuredBuffer<uint2> patchTable : register(t3, space0);
StructuredBuffer<uint2> numbers : register(t4, space0);
RWStructuredBuffer<Patch> patches : register(u0, space1);
RWStructuredBuffer<PatchMark> marks : register(u1, space1);
RWStructuredBuffer<uint> counts : register(u2, space1);
RWStructuredBuffer<WantedPatch> wanted : register(u3, space1);

cbuffer Settings : register(b0, space2)
{
#include "eye_values.hlsli"
#include "patch_sight_values.hlsli"
#include "patch_pass_values.hlsli"
    int rayCount;
    float mostBlend; // How many frames go into the light of one that has settled
    int movedCount;
    int litCount;
    float4 moved[MOST_CHANGES]; // Where, and how far around that
    float4 lit[MOST_CHANGES];
#include "light_values.hlsli"
};
#include "lamps.hlsli"
#include "rays.hlsli"
#include "ray_light.hlsli"
#include "ray_screen.hlsli"
#include "patch_key.hlsli"
#include "patches.hlsli"
#include "patch_spot.hlsli"

// Has the next frame make one there
void ask(float3 position, float3 flatNormal)
{
    uint place;
    InterlockedAdd(counts[WANTED_COUNT], 1, place);
    if (place < MOST_WANTED)
    {
        wanted[place].position = position;
        wanted[place].facing = packWay(flatNormal);
    }
}

// Mirrors show places that nothing on the screen may get light from, and those need patches too
void askForMirrored(float3 position, float3 from, float3 normal)
{
    const Flat seen = findFlat(from, reflect(normalize(position - eye), normal), FURTHEST_PATCH);
    if (!seen.isSolid)
    {
        return;
    }
    const uint found = findPatch(seen.position, seen.normal);
    if (found == NO_PATCH)
    {
        ask(seen.position, seen.normal);
        return;
    }
    marks[found].asked = (uint)patchFrame;
}

// What comes back along a ray, with the asker's own light for places that nothing is known about yet
float3 follow(float3 from, float3 direction, float3 standIn, bool isAsking, bool isFirst, inout uint chance)
{
    const Met met = findMet(from, direction, 0.5);
    if (!met.isSolid)
    {
        return getOpenSky(direction);
    }
    Surface surface = toSurface(met, direction);
    // Metal has nothing else to give, so it's taken for paint of the same colour
    surface.diffuse = met.color;
    surface.mirror = 0.0;
    const bool isBaked = (met.marks & SOLID_IS_BAKED) != 0 && bakedRange > 0.0;
    float3 light = (met.marks & SOLID_IS_LAMP) == 0 ? met.glow : 0.0;
    light += lightFromSome(surface, leave(met.position, met.flatNormal, met.distance), isBaked, chance);
    if (isBaked)
    {
        const float3 baked = bakedMap.SampleLevel(bakedMapSampler, met.bakedPlace, 0.0).rgb;
        return light + surface.diffuse * baked * baked * bakedRange;
    }
    const uint found = findPatch(met.position, met.flatNormal);
    if (found != NO_PATCH && isAsking)
    {
        marks[found].asked = (uint)patchFrame;
    }
    else if (found == NO_PATCH && isAsking && isFirst)
    {
        ask(met.position, met.flatNormal);
    }
    const bool isKnown = found != NO_PATCH && patches[found].frames > 0.0;
    return light + surface.diffuse * (isKnown ? readPatch(found, met.normal) : standIn);
}

// A new one begins with the light of one beside it, rather than with none
void begin(inout Patch one, float3 normal)
{
    float3 across;
    float3 along;
    findSides(normal, across, along);
    const float size = getPatchSize(one.home);
    for (int i = 0; i < 4; i++)
    {
        const float3 way = (i < 2 ? across : along) * ((i & 1) != 0 ? size : -size);
        const uint beside = findPatchAt(getPatchKey(one.home + way, normal, 0));
        if (beside != NO_PATCH && patches[beside].frames > 4.0 && isInSight(one.home, normal, patches[beside].home, unpackWay(patches[beside].facing), size))
        {
            one.own = patches[beside].smoothOwn;
            one.shape = patches[beside].smoothShape;
            one.smoothOwn = one.own;
            one.frames = 4.0;
            return;
        }
    }
}

// How many frames may count there, as few as it takes to keep up with what has just changed
float getMostFrames(float3 home)
{
    float most = 1e6;
    for (int i = 0; i < MOST_CHANGES; i++)
    {
        most = i < movedCount && distance(home, moved[i].xyz) < moved[i].w ? min(most, FRAMES_IF_MOVED) : most;
        most = i < litCount && distance(home, lit[i].xyz) < lit[i].w ? min(most, FRAMES_IF_LIT) : most;
    }
    return most;
}

void lightPatch(uint number)
{
    const PatchMark mark = marks[number];
    const bool isSeen = (uint)patchFrame - mark.seen <= RESTS_AFTER;
    if (!isSeen && (uint)patchFrame - mark.asked > RESTS_AFTER)
    {
        return;
    }
    Patch one = patches[number];
    float3 normal = unpackWay(one.turned);
    if (mark.pick != NO_PICK)
    {
        const Spot spot = getSpot(mark.pick & ((1u << PICK_BITS) - 1));
        one.from = spot.position;
        normal = spot.normal;
    }
    if (one.frames <= 0.0)
    {
        begin(one, normal);
    }
    const uint before = mark.state >> 2;
    const bool wasResting = one.frames > 0.0 && (((uint)patchFrame - before) & 0x3fffffff) > RESTS_AFTER;
    one.frames = min(one.frames, wasResting ? FRAMES_IF_LIT : getMostFrames(one.home));
    uint chance = startChance(uint2(number, 5), (uint)patchFrame);
    const float3 from = leave(one.from, normal, distance(one.from, eye));
    if (mark.pick != NO_PICK)
    {
        askForMirrored(one.from, from, normal);
    }
    float3 across;
    float3 along;
    findSides(normal, across, along);
    float3 own = 0.0;
    float4 shape = 0.0;
    // More where few frames count, as it would be grainier there
    const int rays = one.frames <= FRAMES_IF_MOVED ? rayCount * HURRY_RAYS : rayCount;
    for (int i = 0; i < rays; i++)
    {
        const float2 chances = getSpread(uint2(number, i), 97, (float)(patchFrame % 1024));
        const float up = (i + chances.x) / rays;
        const float2 flat = pickInDisc(float2(chances.y, 1.0 - up * up));
        const float3 direction = across * flat.x + along * flat.y + normal * up;
        float3 light = follow(from, direction, one.smoothOwn, isSeen, i == 0, chance);
        light *= min(1.0, BRIGHTEST / max(max(light.r, max(light.g, light.b)), 1e-4));
        own += light * up;
        shape += dot(light, 0.333) * float4(0.282095, 0.488603 * direction);
    }
    one.frames = min(one.frames + 1.0, mostBlend * 3.0);
    const float blend = min(1.0, 3.0 / (one.frames + 2.0));
    patches[number].from = one.from;
    patches[number].turned = packWay(normalize(lerp(unpackWay(one.turned), normal, one.frames < 2.0 ? 1.0 : 0.1)));
    patches[number].own = lerp(one.own, own * (2.0 / rays), blend);
    patches[number].shape = lerp(one.shape, shape * (6.2831853 / rays), blend);
    patches[number].frames = one.frames;
    marks[number].state = (mark.state & 3) | ((uint)patchFrame << 2);
}
#endif

[numthreads(32, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
#ifdef HAS_RAYS
    if (id.x < counts[LIVE_COUNT])
    {
        lightPatch(numbers[id.x].y);
    }
#endif
}
