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

static const float FALLS_OVER = 1.25; // Metres

// A breaking wave falls over forwards, so what's in front of a steep one lies under its foam. How high that is.
float findFallen(int x, int z, float high)
{
    const int reach = min((int)(FALLS_OVER / cell), 20);
    float highest = high;
    for (int i = 1; i <= 4; i++)
    {
        const int2 behind = int2(x, z) - (int2)round(way * (reach * i / 4));
        highest = max(highest, readBed(behind.x, behind.y) + readCell(behind.x, behind.y).depth);
    }
    // Further at some spots than at others
    const float2 place = findPlace(x, z);
    const float aside = dot(place, float2(-way.y, way.x));
    const float uneven = 1.35 + 0.22 * sin(aside * 2.1 + dot(place, way) * 0.8 + 2.0 * sin(aside * 0.7)) + 0.13 * sin(aside * 5.3 - dot(place, way) * 1.9);
    for (int j = 1; j <= reach && highest > high + 0.05; j++)
    {
        const int2 behind = int2(x, z) - (int2)round(way * j);
        const float far = j * cell * uneven;
        const WaterCell water = readCell(behind.x, behind.y);
        high = water.depth > THIN ? max(high, readBed(behind.x, behind.y) + water.depth - far * (0.6 + 0.45 * far)) : high;
    }
    return high;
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
    const float level = max(lerp(low + depths, sum.x / max(sum.y, 0.001), saturate(depths / DEEP)), low + THIN);
    const float high = isSea != 0 ? findFallen(x, z, level) : level;
    shown[at] = float4(high, high - low, here.foam, speed);
}
