// Sorts each 256 keys by themselves, or finishes that after sort_far has moved them to the right ones
#include "sort_keys.hlsli"

cbuffer Settings : register(b0, space2)
{
    int isFirst;
};
RWStructuredBuffer<uint2> keys : register(u0, space1);
groupshared uint2 held[256];

void order(uint a, uint b)
{
    const uint2 one = held[a];
    const uint2 two = held[b];
    if (isAfter(one, two))
    {
        held[a] = two;
        held[b] = one;
    }
}

[numthreads(128, 1, 1)]
void main(uint3 group : SV_GroupID, uint at : SV_GroupIndex)
{
    const uint start = group.x * 256u;
    held[at * 2u] = keys[start + at * 2u];
    held[at * 2u + 1u] = keys[start + at * 2u + 1u];
    GroupMemoryBarrierWithGroupSync();
    for (uint span = isFirst != 0 ? 2u : 256u; span <= 256u; span *= 2u)
    {
        if (isFirst != 0)
        {
            const uint low = at / (span / 2u) * span;
            order(low + at % (span / 2u), low + span - 1u - at % (span / 2u));
            GroupMemoryBarrierWithGroupSync();
        }
        for (uint inner = isFirst != 0 ? span / 2u : span; inner > 1u; inner /= 2u)
        {
            const uint low = at / (inner / 2u) * inner + at % (inner / 2u);
            order(low, low + inner / 2u);
            GroupMemoryBarrierWithGroupSync();
        }
    }
    keys[start + at * 2u] = held[at * 2u];
    keys[start + at * 2u + 1u] = held[at * 2u + 1u];
}
