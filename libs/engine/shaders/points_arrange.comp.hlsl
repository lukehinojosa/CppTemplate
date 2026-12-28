// Finds which of a scene's points can be seen, and how far off each is for sorting them
#include "scene_point.hlsli"

cbuffer Settings : register(b0, space2)
{
    float4x4 toWorld;
    float4x4 toPicture;
    float3 eye;
    float scale;
    float2 margin; // How much of the picture a metre covers, a metre away
    int count;
    int isFlat;
    int isCut; // Leaves out what's outside the picture
    int isSorted;
};
#include "seen.hlsli"

StructuredBuffer<Point> points : register(t0, space0);
RWStructuredBuffer<uint2> keys : register(u0, space1);
RWStructuredBuffer<uint> counts : register(u1, space1);

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    float away = 0.0;
    bool isSeen = false;
    if (id.x < uint(count))
    {
        const Point one = points[id.x];
        const float3 place = mul(float4(one.place, 1.0), toWorld).xyz;
        away = distance(eye, place);
        isSeen = one.size > 0.0 && one.color.a > 0.0 && (away > TOO_NEAR || isFlat != 0) && (isCut == 0 || isInside(place, one.size * scale));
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
