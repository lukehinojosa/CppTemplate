// How the surface is shown: evened out along z too, and close to the ground where it's only a film
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
};
#include "water.hlsli"
#define TURNS t3
#include "water_turns.hlsli"
#include "water_shown.hlsli"

StructuredBuffer<float2> rows : register(t2, space0);
RWStructuredBuffer<float4> shown : register(u0, space1); // How high it is, how deep or 0 where it's dry, foam and speed

float2 readRow(int x, int z)
{
    return rows[clamp(z, 0, across - 1) * across + clamp(x, 0, across - 1)];
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 turnAt = findTurn(id.x);
    const int x = turnAt.x;
    const int z = turnAt.y;
    const int at = z * across + x;
    const WaterCell here = cells[at];
    const float low = bed[at];
    const float speed = length(float2(here.u, here.w));
    float depths = 0.0;
    float2 around = 0.0;
    for (int i = 0; i < 9; i++)
    {
        const int2 off = int2(i % 3 - 1, i / 3 - 1);
        const float2 row = readRow(x + off.x, z + off.y);
        depths += readCell(x + off.x, z + off.y).depth * (2 - abs(off.x)) * (2 - abs(off.y)) / 16.0;
        around += row.y > 0.0 ? float2(row.x, 1.0) : 0.0;
    }
    // Bare in the middle of water is only a hole for a moment
    const bool isHole = here.depth <= THIN && around.y > 5.0;
    if (here.depth <= THIN && !isHole)
    {
        // Just under the ground where it's dry, so that the ground cuts the water off rather than the grid
        shown[at] = float4(around.y > 0.0 ? min(low - 0.004, around.x / around.y) : low - 0.03, 0.0, here.foam, speed);
        return;
    }
    const float highHere = isHole ? around.x / around.y : readRow(x, z).x;
    float2 sum = 0.0;
    for (int j = -EVENED; j <= EVENED; j++)
    {
        const float2 row = readRow(x, z + j);
        sum += findPart(row.x, row.y, highHere) * (EVENED + 1 - abs(j));
    }
    const float high = max(lerp(low + depths, sum.x / max(sum.y, 0.001), saturate(depths / DEEP)), low + THIN);
    shown[at] = float4(high, high - low, here.foam, speed);
}
