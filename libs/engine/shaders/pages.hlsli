// Looks things up in the sun's shadow map once it's cut into pages. Only builds with our own renderer have it.
#define PAGE_CELLS 64
#define PAGE_TEXELS 128.0
#define PAGE_BORDER 2.0
#define PAGE_INSIDE 124.0
#define PAGE_FINEST (1.0 / 2048.0)

Texture2D pageTable : register(PAGE_TABLE_PLACE, space2);
SamplerState pageTableSampler : register(PAGE_TABLE_SAMPLER, space2);

// The level that's fine enough for this far from the eye
int getPageLevel(float3 seen)
{
    return clamp((int)floor(log2(max(length(seen), 1e-3) * pageFineness) + 0.5), 0, pageLast);
}

float getPageTexel(int level)
{
    return PAGE_FINEST * exp2(level);
}

float3 getPagePlace(float3 seen, int level)
{
    const float4 spot = float4(seen, 1.0);
    return float3(dot(spot, pageRows[level * 3]), dot(spot, pageRows[level * 3 + 1]), dot(spot, pageRows[level * 3 + 2]));
}

int3 getPageCell(float3 place, int level)
{
    const int2 cell = (int2)floor(place.xy) & (PAGE_CELLS - 1);
    return int3(cell.x + level * PAGE_CELLS, cell.y, 0);
}

// Where a spot is in the pool in texels, and how deep. The level may end up a coarser one, or past the last when no page has it.
float3 findInPages(float3 seen, inout int level)
{
    for (int i = 0; i < 4 && level <= pageLast; i++)
    {
        const float3 place = getPagePlace(seen, level);
        const float4 entry = pageTable.Load(getPageCell(place, level));
        const int up = (int)(entry.z * 255.0 + 0.5);
        if (up == 0)
        {
            const float2 page = floor(entry.xy * 255.0 + 0.5);
            return float3(page * PAGE_TEXELS + PAGE_BORDER + frac(place.xy) * PAGE_INSIDE, place.z);
        }
        level += up;
    }
    level = pageLast + 1;
    return 0.0;
}

// The slack is how deep a spot may be behind what's in the map and still be lit, or the texels read around it would shade it
float isPageLit(float3 seen, int level, float slack)
{
    const float3 found = findInPages(seen, level);
    if (level > pageLast)
    {
        return 1.0;
    }
    return shadowMap.SampleCmpLevelZero(shadowMapSampler, found.xy * pageShare / PAGE_TEXELS, found.z - slack * pageDepth);
}
