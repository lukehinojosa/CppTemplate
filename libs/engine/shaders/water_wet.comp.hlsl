// How damp the water leaves the ground, and what the processor gets to know of it all, also where something still goes on
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int seeps; // Ground a little above the level is always damp
    int keepsLevel; // What the ground drinks is made up for
    float soaks; // How much of what the ground would drink it does
    float rises; // Metres a second that holes below the level fill from beneath
};
#include "water.hlsli"
#define TURNS t3
#include "water_turns.hlsli"

StructuredBuffer<float> soil : register(t2, space0); // As WaterSurface::Soil, two for each cell
RWStructuredBuffer<float2> wet : register(u0, space1); // How damp, and how much of a film lies on it
RWStructuredBuffer<uint2> told : register(u1, space1); // One block that's awake after the other

static const float FILM = 0.003; // Metres
static const float FILM_LASTS = 6.0; // Seconds
static const float DAMP_LASTS = 90.0;
static const float SEEPS = 0.12; // Metres above the level that ground draws water up
static const float SLOW = 0.006; // Metres a second, as nobody sees slower water move
static const float STEP = 0.0015; // Metres higher than water that's asleep, from where on it wakes that
static const float LEAST = 0.001; // Metres of water that matter

// Whether the ground drinks it, or lets more in from beneath
bool isGoing(int at, float depth)
{
    const float low = bed[at];
    const float drinks = soil[at * 2] * (soil[at * 2] > 0.0 ? soaks : 1.0);
    const bool isMadeUpFor = keepsLevel != 0 && low < 0.0 && drinks > 0.0;
    return (depth > LEAST && drinks != 0.0 && !isMadeUpFor) || (rises > 0.0 && -low - depth > LEAST);
}

bool isLeaningOn(int x, int z, float high, float depth)
{
    if (!isInside(x, z) || isAwake(x, z))
    {
        return false;
    }
    const float there = readCell(x, z).depth;
    const float over = high - readBed(x, z) - there;
    return (over > STEP && depth > LEAST) || (over < -STEP && there > LEAST);
}

bool isLeaning(int x, int z, float depth)
{
    const float high = readBed(x, z) + depth;
    return isLeaningOn(x + 1, z, high, depth) || isLeaningOn(x - 1, z, high, depth) || isLeaningOn(x, z + 1, high, depth) || isLeaningOn(x, z - 1, high, depth);
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 turnAt = findTurn(id.x);
    const int x = turnAt.x;
    const int z = turnAt.y;
    const int at = z * across + x;
    const WaterCell here = cells[at];
    const float2 before = wet[at];
    float2 state = before;
    state.y = max(saturate(here.depth / FILM), state.y - seconds / FILM_LASTS);
    state.x = here.depth > 0.001 ? min(state.x + seconds * 4.0, 1.0) : max(state.x - seconds / DAMP_LASTS, saturate(1.0 - bed[at] / SEEPS) * (float)seeps);
    wet[at] = state;
    const float2 speed = 0.5 * float2(here.u + sideAcross(x - 1, z), here.w + sideDown(x, z - 1));
    const bool isRestless = max(abs(here.u), abs(here.w)) > SLOW || here.foam > 0.01 || any(abs(state - before) > 1e-6) || isGoing(at, here.depth) || isLeaning(x, z, here.depth);
    const uint2 parts = uint2(saturate(float2(state.x, here.foam)) * 255.0 + 0.5);
    told[id.x] = uint2(f32tof16(here.depth) | (isRestless ? 0x8000u : 0u) | (parts.x << 16u) | (parts.y << 24u), f32tof16(speed.x) | (f32tof16(speed.y) << 16u));
}
