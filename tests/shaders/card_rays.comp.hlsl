// Finds how far down the first solid is from each of a list of places
#include "card_rays.hlsli"

StructuredBuffer<float4> starts : register(t0, space0);
RWStructuredBuffer<float4> drops : register(u0, space1);

cbuffer Settings : register(b0, space2)
{
    uint count;
    float added;
};

[numthreads(8, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (id.x < count)
    {
        drops[id.x] = float4(findDrop(starts[id.x].xyz) + added, 0.0, 0.0, 0.0);
    }
}
