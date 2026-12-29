// The surface evened out along x, so that steep fronts don't come in steps. water_shown.comp.hlsl does the rest.
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
};
#include "water.hlsli"
#include "water_shown.hlsli"

RWStructuredBuffer<float2> rows : register(u0, space1); // How high, and how much water there is to go by, or 0 where it's bare

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int x = (int)id.x % across;
    const int z = (int)id.x / across;
    if (z >= across)
    {
        return;
    }
    const float low = bed[id.x];
    const float depth = cells[id.x].depth;
    if (depth <= THIN)
    {
        rows[id.x] = float2(low, 0.0);
        return;
    }
    float2 sum = 0.0;
    for (int i = -EVENED; i <= EVENED; i++)
    {
        const float there = readCell(x + i, z).depth;
        const float ground = readBed(x + i, z);
        sum += findPart(ground + max(there, 0.0), findWeight(there), low + depth) * (EVENED + 1 - abs(i));
    }
    rows[id.x] = float2(sum.x / sum.y, findWeight(depth));
}
