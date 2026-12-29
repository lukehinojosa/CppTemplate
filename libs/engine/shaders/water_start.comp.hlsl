// Fills everything below the level with water, with the sea's waves already under way
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
};
#include "water_swell.hlsli"

StructuredBuffer<float> bed : register(t0, space0); // How high the ground is
RWStructuredBuffer<WaterCell> next : register(u0, space1);
RWStructuredBuffer<float2> wet : register(u1, space1);

static const float WHOLE_FROM = 0.5; // Metres of depth, as they'd be higher than the water nearer the shore

float readBed(int x, int z)
{
    return bed[clamp(z, 0, across - 1) * across + clamp(x, 0, across - 1)];
}

float findShown(float low)
{
    return isSea != 0 ? saturate(-low / WHOLE_FROM) : 0.0;
}

// Through the side halfway to another cell, along one of the axes
float findSpeed(int x, int z, int2 on)
{
    const float low = 0.5 * (readBed(x, z) + readBed(x + on.x, z + on.y));
    const float swell = findSwell(findPlace(x + 0.5 * on.x, z + 0.5 * on.y)) * findShown(low);
    return x + on.x < across && z + on.y < across && low < 0.0 ? swell * sqrt(GRAVITY / clamp(-low, 0.05, mostDepth)) * dot(way, (float2)on) : 0.0;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int x = (int)id.x % across;
    const int z = (int)id.x / across;
    if (z >= across)
    {
        return;
    }
    const float low = bed[id.x];
    const float shown = findShown(low);
    WaterCell made;
    made.depth = low < 0.0 ? max((shown > 0.0 ? findSwell(findPlace(x, z)) * shown : 0.0) - low, 0.0) : 0.0;
    made.u = shown > 0.0 ? findSpeed(x, z, int2(1, 0)) : 0.0;
    made.w = shown > 0.0 ? findSpeed(x, z, int2(0, 1)) : 0.0;
    made.foam = 0.0;
    next[id.x] = made;
    wet[id.x] = float2(low < 0.0 ? 1.0 : 0.0, 0.0);
}
