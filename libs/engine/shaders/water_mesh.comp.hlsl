// The water's surface as squares of corners, each with its own along the edges it shares
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int side; // Cells of a square
    int squares; // Each way
    int turnCount; // How many of them have changed
    float deepest; // Metres, of the sea past the edges
};
#include "water_corner.hlsli"
#include "water_swell.hlsli"

StructuredBuffer<float4> shown : register(t0, space0);
StructuredBuffer<WaterCell> cells : register(t1, space0);
StructuredBuffer<float4> drift : register(t2, space0);
StructuredBuffer<int> squareTurns : register(t3, space0); // Which those are
RWStructuredBuffer<WaterCorner> corners : register(u0, space1);

static const float LIFTS = 0.04; // Metres over other water where it fades into that, so that neither shows through the other
static const float TUMBLES = 1.0; // Metres
static const float FADES = 0.3; // Of its width from the edges, where it begins to look as deep as the sea past them

// Dry past the edges, so that slopes there are only from what's inside
float2 readShown(int x, int z)
{
    return x < 0 || z < 0 || x >= across || z >= across ? 0.0 : shown[z * across + x].xy;
}

// From one side to the other, but not up onto what's dry
float findSlope(float2 before, float2 here, float2 after, int apart)
{
    const float left = before.y > 0.0 ? here.x - before.x : 0.0;
    const float right = after.y > 0.0 ? after.x - here.x : 0.0;
    const float sides = (before.y > 0.0 ? 1.0 : 0.0) + (after.y > 0.0 ? 1.0 : 0.0);
    return sides > 0.0 ? (left + right) / (sides * apart * cell) : 0.0;
}

float2 findSlopes(int x, int z, float2 here, int apart)
{
    return float2(findSlope(readShown(x - apart, z), here, readShown(x + apart, z), apart), findSlope(readShown(x, z - apart), here, readShown(x, z + apart), apart));
}

// Foam tumbles down the front of a breaking wave, so there it's as much as further up
float tumble(int x, int z, float foam, float2 slopes)
{
    const float steep = length(slopes);
    const float falls = smoothstep(0.35, 0.9, steep);
    for (int i = 1; i <= 6 && falls > 0.0; i++)
    {
        const int2 at = clamp(int2(x, z) + (int2)round(slopes / steep * (TUMBLES * i / (6.0 * cell))), 0, across - 1);
        foam = max(foam, shown[at.y * across + at.x].z * falls * (1.0 - 0.06 * i));
    }
    return foam;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int row = side + 1;
    const int turnAt = (int)id.x / (row * row);
    if (turnAt >= turnCount)
    {
        return;
    }
    const int square = squareTurns[turnAt];
    const int inside = (int)id.x % (row * row);
    const int x = min(square % squares * side + inside % row, across - 1);
    const int z = min(square / squares * side + inside / row, across - 1);
    const float4 here = shown[z * across + x];
    // Thin water lies over every crease of the ground, which would show as lines
    const float2 slopes = lerp(findSlopes(x, z, here.xy, 4), findSlopes(x, z, here.xy, 1), saturate(here.y / 0.06));
    const float away = (float)min(min(x, z), across - 1 - max(x, z)) * cell;
    const float past = isSea != 0 ? (1.0 - smoothstep(0.0, FADES * (float)across * cell, away)) * saturate(here.y / 0.4) : 0.0;
    const float2 place = (float2(x, z) - 0.5 * (across - 1)) * cell;
    const WaterCell moving = cells[z * across + x];
    const float slows = 1.0 - past; // Out there none is known
    const float gone = findFaded(place);
    corners[square * row * row + inside] = makeCorner(float3(place.x, here.x + LIFTS * gone * (1.0 - gone), place.y), lerp(here.y, max(here.y, deepest), past * past * past), slopes, tumble(x, z, here.z, slopes), float2(moving.u, moving.w) * slows, drift[z * across + x] * slows, 1.0 - gone);
}
