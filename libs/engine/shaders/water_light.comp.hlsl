// How large waves gather light on the ground under them, and how high the surface is, next to how much that's known. It's
// known a little way into what stands in the water too, as its sides are under it. Third comes how much it counts, which is less
// where it fades into other water.
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
};
#include "water_ripples.hlsli"
#include "water_swell.hlsli"

StructuredBuffer<float4> shown : register(t0, space0);
[[vk::image_format("rgba16f")]] RWTexture2D<float4> result : register(u0, space1);

static const int APART = 2; // Cells
static const float FILM = 0.004; // Metres. What's thinner takes no light, and sand in it may be lower than the grid knows.

// How high it is next to a spot, or as high as there where it's dry
float readHigh(int x, int z, float here)
{
    const float4 there = shown[clamp(z, 0, across - 1) * across + clamp(x, 0, across - 1)];
    return there.y > 0.0 ? there.x : here;
}

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int x = (int)id.x;
    const int z = (int)id.y;
    if (x >= across || z >= across)
    {
        return;
    }
    const float4 here = shown[z * across + x];
    const float counts = 1.0 - findFaded((float2(x, z) - 0.5 * (across - 1)) * cell);
    if (here.y <= FILM)
    {
        float2 beside = 0.0;
        for (int i = 0; i < 25; i++)
        {
            const float4 there = shown[clamp(z + (i / 5 - 2) * 2, 0, across - 1) * across + clamp(x + (i % 5 - 2) * 2, 0, across - 1)];
            beside += there.y > FILM ? float2(there.x, 1.0) : 0.0;
        }
        result[id.xy] = beside.y > 0.0 ? float4(1.0, beside.x / beside.y, counts, 1.0) : float4(1.0, 0.0, 0.0, 0.0);
        return;
    }
    const float apart = APART * cell;
    const float bent = (1.0 - 1.0 / WATER_BENDS) * here.y / (apart * apart);
    const float alongX = (readHigh(x - APART, z, here.x) + readHigh(x + APART, z, here.x) - 2.0 * here.x) * bent;
    const float alongZ = (readHigh(x, z - APART, here.x) + readHigh(x, z + APART, here.x) - 2.0 * here.x) * bent;
    const float cross = (readHigh(x + APART, z + APART, here.x) + readHigh(x - APART, z - APART, here.x) - readHigh(x + APART, z - APART, here.x) - readHigh(x - APART, z + APART, here.x)) * 0.25 * bent;
    const float spread = (1.0 + alongX) * (1.0 + alongZ) - cross * cross;
    result[id.xy] = float4(clamp(1.0 / max(spread, 0.3), 0.5, 3.0), here.x, counts, 1.0);
}
