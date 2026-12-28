// Finds a spot's patch, or makes it one. Needs patches.hlsli and the lists called marks, numbers and counts before it.

uint startPatch(uint at, float3 position, float3 normal, uint side)
{
    uint taken;
    InterlockedAdd(counts[TAKEN_COUNT], 1, taken);
    if (taken >= counts[FREE_COUNT])
    {
        return NO_PATCH;
    }
    const uint number = numbers[taken].x;
    Patch made = (Patch)0;
    made.home = position;
    made.from = position;
    made.facing = packWay(normal);
    made.turned = made.facing;
    patches[number] = made;
    marks[number].state = PATCH_LIVES | (side != 0 ? PATCH_IS_BEHIND : 0);
    marks[number].seen = 0;
    marks[number].asked = 0;
    marks[number].pick = NO_PICK;
    uint live;
    InterlockedAdd(counts[LIVE_COUNT], 1, live);
    numbers[live].y = number;
    InterlockedAdd(counts[NEW_COUNT], 1);
    DeviceMemoryBarrier(); // So that whoever finds it finds all of it
    patchTable[at].y = number + 1;
    return number;
}

// None when it's just being made by another thread, which the next frame puts right
uint claimSide(float3 position, float3 normal, uint side)
{
    const PatchKey key = getPatchKey(position, normal, side);
    for (uint i = 0; i < MOST_TRIES; i++)
    {
        const uint at = (key.place + i) % PATCH_PLACES;
        uint before;
        InterlockedCompareExchange(patchTable[at].x, 0, key.check, before);
        if (before == 0)
        {
            return startPatch(at, position, normal, side);
        }
        if (before == key.check)
        {
            return patchTable[at].y - 1;
        }
    }
    return NO_PATCH;
}

uint claimPatch(float3 position, float3 normal)
{
    const uint first = claimSide(position, normal, 0);
    return first == NO_PATCH || isPatchInSight(position, normal, first) ? first : claimSide(position, normal, 1);
}
