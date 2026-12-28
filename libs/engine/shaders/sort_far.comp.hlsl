// Swaps keys that are further apart than sort_near reaches
#include "sort_keys.hlsli"

cbuffer Settings : register(b0, space2)
{
    uint span;
    int isTurned;
};
RWStructuredBuffer<uint2> keys : register(u0, space1);

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const uint middle = span / 2u;
    const uint start = id.x / middle * span;
    const uint a = start + id.x % middle;
    const uint b = isTurned != 0 ? start + span - 1u - id.x % middle : a + middle;
    const uint2 one = keys[a];
    const uint2 two = keys[b];
    if (isAfter(one, two))
    {
        keys[a] = two;
        keys[b] = one;
    }
}
