// Moves water from each cell to those beside it, pours some in, and lets the ground drink it
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    float4 pours[16]; // Where from the middle, how wide, and how much deeper it gets there, all in metres
    float4 foams[16]; // Where from the middle, how wide, and how much foam there is afterwards
    int pourCount;
    float soaks; // How much of what the ground would drink it does
    float evens; // Metres a second that all of it below the level gets deeper
    float rises; // Metres a second that holes below the level fill from beneath
    int foamCount;
    float4 currents[4]; // Where from the middle, how wide or 0 for none, and how much of its speed is taken on
    float4 currentSpeeds[4];
};
#include "water.hlsli"
#define TURNS t4
#include "water_turns.hlsli"

StructuredBuffer<float2> wet : register(t2, space0); // How damp the ground is, and how much water still lies on it
StructuredBuffer<float> soil : register(t3, space0); // As WaterSurface::Soil, two for each cell
RWStructuredBuffer<WaterCell> next : register(u0, space1);

static const float DRY_DRINKS = 2.0; // The same as in WaterNumbers.h
static const float CALMS = 6.0;

// How much of what would leave a cell can, as it can't give more than it has
float findShare(int x, int z, float depth, float4 through)
{
    const float leaves = max(through.x, 0.0) + max(-through.y, 0.0) + max(through.z, 0.0) + max(-through.w, 0.0);
    const float has = depth * cell / seconds;
    return leaves > has ? has / leaves : 1.0;
}

// Through its sides towards +x, -x, +z and -z, all counted the way those axes go
float4 findFlows(int x, int z)
{
    return float4(flowAcross(x, z), flowAcross(x - 1, z), flowDown(x, z), flowDown(x, z - 1));
}

float findShareOf(int x, int z)
{
    return isInside(x, z) ? findShare(x, z, readCell(x, z).depth, findFlows(x, z)) : 1.0;
}

float soak(uint cellAt, WaterCell here)
{
    const float low = bed[cellAt];
    const float drinks = soil[cellAt * 2u];
    float depth = here.depth;
    if (depth > 0.0 && drinks < 0.0)
    {
        depth *= exp(drinks * seconds); // It's another water's
    }
    else if (depth > 0.0)
    {
        const float calm = lerp(1.0, 1.0 / (1.0 + (here.u * here.u + here.w * here.w) * CALMS), soil[cellAt * 2u + 1u]);
        depth = max(depth - (soaks * drinks * calm * lerp(DRY_DRINKS, 1.0, wet[cellAt].x) - (low < 0.0 ? evens : 0.0)) * seconds, 0.0);
    }
    const float missing = -low - depth;
    return missing > 0.0 && low < 0.0 ? depth + min(rises * seconds, missing) : depth;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 turnAt = findTurn(id.x);
    const int x = turnAt.x;
    const int z = turnAt.y;
    const int at = z * across + x;
    WaterCell here = cells[at];
    float4 through = findFlows(x, z);
    if (any(through != 0.0))
    {
        const float own = findShare(x, z, here.depth, through);
        through.x *= through.x > 0.0 ? own : findShareOf(x + 1, z);
        through.y *= through.y < 0.0 ? own : findShareOf(x - 1, z);
        through.z *= through.z > 0.0 ? own : findShareOf(x, z + 1);
        through.w *= through.w < 0.0 ? own : findShareOf(x, z - 1);
        here.depth = max(here.depth - seconds / cell * (through.x - through.y + through.z - through.w), 0.0);
    }
    const float2 place = findPlace(x, z);
    for (int i = 0; i < pourCount; i++)
    {
        const float2 off = (place - pours[i].xy) / pours[i].z;
        const float near = saturate(1.0 - dot(off, off));
        here.depth = max(here.depth + pours[i].w * near * near, 0.0);
    }
    for (int j = 0; j < foamCount; j++)
    {
        const float2 off = (place - foams[j].xy) / foams[j].z;
        here.foam = here.depth > DRY ? max(here.foam, foams[j].w * saturate(1.3 - 1.3 * dot(off, off))) : here.foam;
    }
    here.depth = soak((uint)at, here);
    here.foam = soil[at * 2] < 0.0 ? 0.0 : here.foam; // It would pile up where water goes over into another's
    for (int k = 0; k < 4 && currents[k].z > 0.0; k++)
    {
        const float2 off = (place - currents[k].xy) / currents[k].z;
        const float near = saturate(1.0 - dot(off, off));
        const float2 taken = lerp(float2(here.u, here.w), currentSpeeds[k].xy, currents[k].w * near * near);
        here.u = taken.x;
        here.w = taken.y;
    }
    // Nothing pushes back where it's always as high, so it's told how fast it leaves and has no foam of its own
    const float held = max(findMouth(place), findAhead(place));
    here.depth = lerp(here.depth, max(mouth.w - bed[at], 0.0), held);
    here.u = lerp(here.u, mouthWay.x * mouthSpeed, held);
    here.w = lerp(here.w, mouthWay.y * mouthSpeed, held);
    here.foam *= 1.0 - held;
    next[at] = here;
}
