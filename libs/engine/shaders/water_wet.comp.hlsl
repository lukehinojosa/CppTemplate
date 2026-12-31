// How damp the water leaves the ground, and what the processor gets to know of it all
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int seeps; // Ground a little above the level is always damp
};
#include "water.hlsli"

RWStructuredBuffer<float2> wet : register(u0, space1); // How damp, and how much of a film lies on it
RWStructuredBuffer<uint2> told : register(u1, space1);

static const float FILM = 0.003; // Metres
static const float FILM_LASTS = 6.0; // Seconds
static const float DAMP_LASTS = 90.0;
static const float SEEPS = 0.12; // Metres above the level that ground draws water up

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int x = (int)id.x % across;
    const int z = (int)id.x / across;
    if (z >= across)
    {
        return;
    }
    const WaterCell here = cells[id.x];
    float2 state = wet[id.x];
    state.y = max(saturate(here.depth / FILM), state.y - seconds / FILM_LASTS);
    state.x = here.depth > 0.001 ? min(state.x + seconds * 4.0, 1.0) : max(state.x - seconds / DAMP_LASTS, saturate(1.0 - bed[id.x] / SEEPS) * (float)seeps);
    wet[id.x] = state;
    const float2 speed = 0.5 * float2(here.u + sideAcross(x - 1, z), here.w + sideDown(x, z - 1));
    const uint2 parts = uint2(saturate(float2(state.x, here.foam)) * 255.0 + 0.5);
    told[id.x] = uint2(f32tof16(here.depth) | (parts.x << 16u) | (parts.y << 24u), f32tof16(speed.x) | (f32tof16(speed.y) << 16u));
}
