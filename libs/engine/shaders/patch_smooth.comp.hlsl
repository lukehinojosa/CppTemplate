// Shares each patch's light with those beside it that are in plain sight, which takes most of the noise away
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"
#include "colors.hlsli"

#define OWN_SHARE 3.0 // Against 1 for each neighbour, which keeps small shadows and leaves hardly any more noise

#ifdef HAS_RAYS
StructuredBuffer<uint2> patchTable : register(t0, space0);
StructuredBuffer<uint2> numbers : register(t1, space0);
StructuredBuffer<uint> counts : register(t2, space0);
StructuredBuffer<PatchMark> marks : register(t3, space0);
RWStructuredBuffer<Patch> patches : register(u0, space1);

cbuffer Settings : register(b0, space2)
{
#include "patch_pass_values.hlsli"
};
#include "rays.hlsli"
#include "patch_key.hlsli"
#include "patches.hlsli"

// Looks at one of them again each frame, or at all of them the first time. The spot beside it counts as well as the patch
// there, which can be just this side of a wall that the rest of its cell is behind.
uint lookBeside(uint number, uint beside, uint which, float3 place, float3 normal, float size, uint before)
{
    const uint clear = 1u << (FIRST_CLEAR + which);
    const uint bits = clear | (1u << which);
    if ((before & WAS_CHECKED) != 0 && which != (uint)patchFrame % 8)
    {
        return before & bits;
    }
    const float3 home = patches[number].home;
    uint seen = isInSight(home, normal, place, normal, size) ? clear : 0;
    if (beside != NO_PATCH && isInSight(home, normal, patches[beside].home, unpackWay(patches[beside].facing), size))
    {
        seen |= 1u << which;
    }
    return seen;
}

void smoothen(uint number)
{
    const float3 home = patches[number].home;
    const float3 normal = unpackWay(patches[number].facing);
    const float size = getPatchSize(home);
    const float frames = patches[number].frames;
    const uint before = patches[number].nearSeen;
    float3 across;
    float3 along;
    findSides(normal, across, along);
    float3 own = patches[number].own * OWN_SHARE;
    float4 shape = patches[number].shape * OWN_SHARE;
    float share = OWN_SHARE;
    float3 slopeAcross = 0.0;
    float3 slopeAlong = 0.0;
    float2 steps = 0.7; // More than nothing, as one side alone says little
    uint seen = WAS_CHECKED;
    // Around things that keep moving it takes what those have from their own neighbours, and so from further around. That
    // comes late, so it isn't for where a lamp has just changed.
    const float further = saturate(1.0 - abs(frames - FRAMES_IF_MOVED - 1.0) / FRAMES_IF_MOVED);
    for (uint i = 0; i < 8; i++)
    {
        const uint cell = i < 4 ? i : i + 1; // Of nine, without the one in the middle
        const float3 place = home + (across * ((float)(cell % 3) - 1.0) + along * ((float)(cell / 3) - 1.0)) * size;
        const uint beside = findPatchAt(getPatchKey(place, normal, 0));
        const uint found = lookBeside(number, beside, i, place, normal, size, before);
        seen |= found;
        if ((found & (1u << i)) != 0 && beside != NO_PATCH && beside != number && patches[beside].frames > 0.0)
        {
            own += lerp(patches[beside].own, patches[beside].smoothOwn, further);
            shape += lerp(patches[beside].shape, patches[beside].smoothShape, further);
            share += 1.0;
            const float3 more = patches[beside].smoothOwn - patches[number].smoothOwn;
            const float2 away = float2((float)(cell % 3) - 1.0, (float)(cell / 3) - 1.0);
            slopeAcross += more * away.x;
            slopeAlong += more * away.y;
            steps += away * away;
        }
    }
    const float blend = lerp(clamp(8.0 / max(frames, 1.0), 0.125, 1.0), 0.15, further);
    patches[number].smoothOwn = lerp(patches[number].smoothOwn, own / share, blend);
    patches[number].smoothShape = lerp(patches[number].smoothShape, shape / share, blend);
    patches[number].slopes = packSlopes(slopeAcross / steps.x, slopeAlong / steps.y);
    patches[number].nearSeen = seen;
}
#endif

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
#ifdef HAS_RAYS
    if (id.x < counts[LIVE_COUNT])
    {
        const uint number = numbers[id.x].y;
        // Only those that were lit just now
        if ((marks[number].state >> 2) == ((uint)patchFrame & 0x3fffffff))
        {
            smoothen(number);
        }
    }
#endif
}
