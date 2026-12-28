// Puts every patch into the table again by where it is, and lets go of those that nobody has looked at for long
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"

RWStructuredBuffer<uint2> patchTable : register(u0, space1);
RWStructuredBuffer<Patch> patches : register(u1, space1);
RWStructuredBuffer<PatchMark> marks : register(u2, space1);
RWStructuredBuffer<uint2> numbers : register(u3, space1); // Those that are free, and those that live
RWStructuredBuffer<uint> counts : register(u4, space1);
RWStructuredBuffer<WantedPatch> wanted : register(u5, space1);

cbuffer Settings : register(b0, space2)
{
#include "patch_pass_values.hlsli"
};
#include "patch_key.hlsli"

// Those behind the player are kept for when they turn around, unless there's little room
#define KEPT_FRAMES 1800
#define KEPT_IF_FULL 60
#define KEPT_ASKED 120

bool isStillWanted(PatchMark mark)
{
    const uint unseen = (uint)patchFrame - mark.seen;
    const uint unasked = (uint)patchFrame - mark.asked;
    const uint kept = counts[LIVE_BEFORE] > MOST_PATCHES * 3 / 4 ? KEPT_IF_FULL : KEPT_FRAMES;
    return unseen <= kept || unasked <= KEPT_ASKED;
}

// Two can end up in one place when they get further away, as patches are larger there. One of them goes.
bool putIn(uint number, float3 home, uint side)
{
    const PatchKey key = getPatchKey(home, unpackWay(patches[number].facing), side);
    for (uint i = 0; i < MOST_TRIES; i++)
    {
        const uint at = (key.place + i) % PATCH_PLACES;
        uint before;
        InterlockedCompareExchange(patchTable[at].x, 0, key.check, before);
        if (before == 0)
        {
            patchTable[at].y = number + 1;
            return true;
        }
        if (before == key.check)
        {
            return false;
        }
    }
    return false;
}

void moveWanted(uint number)
{
    if (number < MOST_WANTED)
    {
        wanted[number].position -= patchMoved;
    }
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const uint number = id.x;
    if (number >= MOST_PATCHES)
    {
        return;
    }
    moveWanted(number);
    const PatchMark mark = marks[number];
    uint place;
    if ((mark.state & PATCH_LIVES) != 0)
    {
        const float3 home = patches[number].home - patchMoved;
        if (isStillWanted(mark) && distance(home, patchCentre) < FURTHEST_PATCH && putIn(number, home, (mark.state & PATCH_IS_BEHIND) != 0 ? 1 : 0))
        {
            patches[number].home = home;
            patches[number].from -= patchMoved;
            marks[number].pick = NO_PICK;
            InterlockedAdd(counts[LIVE_COUNT], 1, place);
            numbers[place].y = number;
            return;
        }
        marks[number].state = 0;
    }
    InterlockedAdd(counts[FREE_COUNT], 1, place);
    numbers[place].x = number;
}
