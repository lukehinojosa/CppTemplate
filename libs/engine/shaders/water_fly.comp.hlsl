// Moves drops on through the air, until they land. The sand gets damp where they do.
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int most;
};
#include "water_swell.hlsli"
#include "chance.hlsli"
#include "water_drops.hlsli"

StructuredBuffer<WaterCell> cells : register(t0, space0);
StructuredBuffer<float> bed : register(t1, space0); // How high the ground is
StructuredBuffer<WaterDrop> before : register(t2, space0);
StructuredBuffer<uint> countsBefore : register(t3, space0);
RWStructuredBuffer<float2> wet : register(u2, space1); // How damp, and how much of a film lies on it

static const float CLUMP_FALLS = 2.6; // Metres a second at most, as air holds spray back
static const float CLUMP_GROWS = 0.1; // Metres a second

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= min(countsBefore[1], (uint)most))
    {
        return;
    }
    WaterDrop one = before[id.x];
    const bool isClump = one.look.y > 0.5;
    // The larger the drop, the faster it can fall
    const float fastest = isClump ? CLUMP_FALLS : 9.0 * sqrt(saturate(one.place.w / 0.0035) + 0.05);
    float3 speed = one.speed.xyz;
    speed.y -= GRAVITY * seconds;
    speed /= 1.0 + GRAVITY / (fastest * fastest) * length(speed) * seconds;
    one.speed = float4(speed, one.speed.w + seconds);
    one.place.xyz += speed * seconds;
    one.place.w += isClump ? CLUMP_GROWS * seconds : 0.0;
    if (one.speed.w > one.look.x)
    {
        return;
    }
    const int2 at = (int2)round(one.place.xz / cell + 0.5 * (across - 1));
    if (at.x < 0 || at.y < 0 || at.x >= across || at.y >= across)
    {
        if (one.place.y > -0.3)
        {
            addDrop(one, most);
        }
        return;
    }
    const int index = at.y * across + at.x;
    const float depth = cells[index].depth;
    if (one.place.y > bed[index] + depth || speed.y > 0.0)
    {
        addDrop(one, most);
        return;
    }
    if (depth < 0.001)
    {
        wet[index] = float2(min(wet[index].x + (isClump ? 0.12 : 0.04), 1.0), wet[index].y);
    }
}
