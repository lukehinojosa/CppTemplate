// Moves water from each cell to those beside it, pours some in, and lets sand drink it
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    float4 pours[8]; // Where from the middle, how wide, and how much deeper it gets there, all in metres
    float4 foams[8]; // Where from the middle, how wide, and how much foam there is afterwards
    int pourCount;
    float drinks; // Metres a second that dry sand takes, or 0 where none is
    float rises; // Metres a second that holes below the level fill from beneath
    int foamCount;
};
#include "water.hlsli"

StructuredBuffer<float2> wet : register(t2, space0); // How damp the ground is, and how much water still lies on it
RWStructuredBuffer<WaterCell> next : register(u0, space1);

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

float soak(float depth, float low, float damp)
{
    if (low < 0.0)
    {
        const float missing = -low - depth;
        return missing > 0.0 ? depth + min(rises * seconds, missing) : depth;
    }
    return max(depth - drinks * lerp(1.0, 0.05, damp) * seconds, 0.0);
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
    WaterCell here = cells[id.x];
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
    here.depth = drinks > 0.0 || rises > 0.0 ? soak(here.depth, bed[id.x], wet[id.x].x) : here.depth;
    next[id.x] = here;
}
