// Finds and reads patches. Needs patch_key.hlsli, rays.hlsli, and lists called patches and patchTable before it.

uint findPatchAt(PatchKey key)
{
    for (uint i = 0; i < MOST_TRIES; i++)
    {
        const uint2 entry = patchTable[(key.place + i) % PATCH_PLACES];
        if (entry.x == key.check)
        {
            return entry.y - 1; // None while it's still being made
        }
        if (entry.x == 0)
        {
            break;
        }
    }
    return NO_PATCH;
}

// Whether nothing stands between two spots, going from just off one to just off the other
bool isInSight(float3 from, float3 fromNormal, float3 to, float3 toNormal, float size)
{
    const float off = 0.12 * size;
    const float3 start = from + fromNormal * off;
    const float3 way = to + toNormal * off - start;
    const float away = length(way);
    return away < 0.01 || !isBlocked(start, way / away, away);
}

// Whether one is close enough to a wall or anything else for light to leak through
bool isByWall(uint number)
{
    return (patches[number].nearSeen & ALL_CLEAR) != ALL_CLEAR;
}

bool isPatchInSight(float3 position, float3 normal, uint number)
{
    return !isByWall(number) || isInSight(position, normal, patches[number].home, unpackWay(patches[number].facing), getPatchSize(position));
}

// The one that a spot belongs to, if there is one
uint findPatch(float3 position, float3 normal)
{
    const uint first = findPatchAt(getPatchKey(position, normal, 0));
    if (first == NO_PATCH || isPatchInSight(position, normal, first))
    {
        return first;
    }
    return findPatchAt(getPatchKey(position, normal, 1));
}

float getBrightness(float4 shape, float3 normal)
{
    return max(0.886227 * shape.x + 1.023328 * dot(shape.yzw, normal), 0.0);
}

// The light on something in a patch that faces a little differently
float3 readPatch(uint number, float3 normal)
{
    const Patch found = patches[number];
    const float usual = getBrightness(found.smoothShape, unpackWay(found.turned));
    return found.smoothOwn * (usual > 1e-6 ? clamp(getBrightness(found.smoothShape, normal) / usual, 0.0, 4.0) : 1.0);
}

// The same at one spot of it, so that the edges between them hardly show
float3 readPatchAt(uint number, float3 position, float3 flatNormal, float3 normal)
{
    const float3 middle = max(patches[number].smoothOwn, 1e-5);
    const float3 there = middle + unpackSlopes(patches[number].slopes, getPlaceInPatch(position, flatNormal));
    return readPatch(number, normal) * clamp(there / middle, 0.3, 3.0);
}
