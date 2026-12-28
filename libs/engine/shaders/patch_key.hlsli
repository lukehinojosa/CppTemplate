// Where in the table a patch is. Needs patch.hlsli, chance.hlsli and patch_values.hlsli before it.

// Which cell something is in, then a second number that tells apart those that end up in the same place
struct PatchKey
{
    uint place;
    uint check;
};

int getPatchLevel(float3 position)
{
    return clamp((int)floor(log2(max(distance(position, patchCentre) / 8.0, 1.0))), 0, PATCH_SIZES - 1);
}

float getPatchSize(float3 position)
{
    return patchCell * exp2((float)getPatchLevel(position));
}

float3 getPatchCell(float3 position, float3 normal, float size)
{
    // Off by a little, as floors and walls are often right between two cells
    return floor((position + 0.0137 + 0.3 * size * normal) / size);
}

// How far something is from the middle of its patch, in patches along the two sides that findSides() gives
float2 getPlaceInPatch(float3 position, float3 normal)
{
    const float size = getPatchSize(position);
    const float3 away = position + 0.0137 + 0.3 * size * normal - (getPatchCell(position, normal, size) + 0.5) * size;
    float3 across;
    float3 along;
    findSides(normal, across, along);
    return float2(dot(away, across), dot(away, along)) / size;
}

// The side is 1 for what's behind something, seen from the patch that was there first
PatchKey getPatchKey(float3 position, float3 normal, uint side)
{
    const uint level = (uint)getPatchLevel(position);
    const float size = patchCell * exp2((float)level);
    const uint3 cell = (uint3)(int3)getPatchCell(position, normal, size);
    // One of 26 ways, with floors, walls and even slopes in the middle of theirs
    const uint3 way = (uint3)(round(normal * 1.31) + 1.0);
    const uint rest = level | (way.x << 3) | (way.y << 5) | (way.z << 7) | (side << 9);
    PatchKey key;
    key.place = mixBits(cell.x + mixBits(cell.y + mixBits(cell.z + mixBits(rest))));
    key.check = max(mixBits(rest + 0x9e3779b9u + mixBits(cell.z ^ 0x5bd1e995u) + mixBits(cell.x * 0x27d4eb2fu + mixBits(cell.y ^ 0x165667b1u))), 1u);
    return key;
}
