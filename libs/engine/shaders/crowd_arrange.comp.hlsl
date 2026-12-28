// Finds which of a crowd's particles can be seen, and how far off each is for sorting them
#include "crowd.hlsli"

cbuffer Settings : register(b0, space2)
{
    float4x4 toPicture;
    float3 eye;
    float reach; // 0 for no end
    float2 margin; // How much of the picture a metre covers, a metre away
    float stretch;
    int isFlat;
    int isCut; // Leaves out what's outside the picture
    int isSorted;
};
#include "seen.hlsli"

StructuredBuffer<Particle> particles : register(t0, space0);
StructuredBuffer<float4> looks : register(t1, space0);
RWStructuredBuffer<uint2> keys : register(u0, space1);
RWStructuredBuffer<uint> counts : register(u1, space1);

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const Particle one = particles[id.x];
    const float away = distance(eye, one.place);
    bool isSeen = one.age < one.life && (away > TOO_NEAR || isFlat != 0) && (reach <= 0.0 || away < reach);
    if (isSeen && isCut != 0)
    {
        const float growth = looks[GROWTH + min(uint(one.age / one.life * float(STEPS - 1u)), STEPS - 1u)].x;
        isSeen = isInside(one.place, one.size * growth + length(one.velocity) * stretch);
    }
    uint which = id.x;
    if (isSeen)
    {
        uint before;
        InterlockedAdd(counts[1], 1u, before);
        which = isSorted != 0 ? id.x : before;
    }
    if (isSeen || isSorted != 0)
    {
        keys[which] = makeKey(isSeen, away, id.x);
    }
}
