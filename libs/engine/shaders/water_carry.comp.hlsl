// Water takes its speed along with it, and the foam on it
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
};
#include "water.hlsli"
#define TURNS t2
#include "water_turns.hlsli"

RWStructuredBuffer<WaterCell> next : register(u0, space1);

// How much a speed changes over half a cell, where those around it bend no other way
float limitSlope(float behind, float here, float ahead)
{
    const float one = here - behind;
    const float other = ahead - here;
    return one * other <= 0.0 ? 0.0 : one * other / (one + other);
}

// How a side's speed changes as faster or slower water comes over it, by the speeds around it and what flows in and out
float bring(float a, float b, float c, float d, float e, float before, float after)
{
    const float left = before > 0.0 ? b + limitSlope(a, b, c) : c - limitSlope(b, c, d);
    const float right = after > 0.0 ? c + limitSlope(b, c, d) : d - limitSlope(c, d, e);
    return before * (left - c) - after * (right - c);
}

float turn(float speed, float gains, float deep)
{
    return deep > DRY ? speed + clamp(gains * seconds / (cell * deep), -mostSpeed, mostSpeed) : speed;
}

static const float RISES_AGAIN = 0.75;

// How much foam goes through a side at that speed, from what lies before and after it
float carryFoam(float speed, float a, float b, float c, float d)
{
    return speed * (speed > 0.0 ? b + limitSlope(a, b, c) : c - limitSlope(b, c, d));
}

float foamAcross(int x, int z)
{
    return carryFoam(sideAcross(x, z), readCell(x - 1, z).foam, readCell(x, z).foam, readCell(x + 1, z).foam, readCell(x + 2, z).foam);
}

float foamDown(int x, int z)
{
    return carryFoam(sideDown(x, z), readCell(x, z - 1).foam, readCell(x, z).foam, readCell(x, z + 1).foam, readCell(x, z + 2).foam);
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 turnAt = findTurn(id.x);
    const int x = turnAt.x;
    const int z = turnAt.y;
    const int at = z * across + x;
    WaterCell here = cells[at];
    // Where water spreads out more bubbles come up, so it thins out less than it would
    const float spreads = max(sideAcross(x, z) - sideAcross(x - 1, z) + sideDown(x, z) - sideDown(x, z - 1), 0.0);
    const float foamGoes = foamAcross(x, z) - foamAcross(x - 1, z) + foamDown(x, z) - foamDown(x, z - 1) - spreads * here.foam * RISES_AGAIN;
    const float beside = readCell(x + 1, z).depth;
    const float below = readCell(x, z + 1).depth;
    here.u = isShutAcross(x, z) ? 0.0 : here.u;
    here.w = isShutDown(x, z) ? 0.0 : here.w;
    if (x < across - 1 && max(here.depth, beside) > DRY && !isShutAcross(x, z))
    {
        const float deep = 0.5 * (min(here.depth, mostDepth) + min(beside, mostDepth));
        const float through = flowAcross(x, z);
        const float2 along = 0.5 * float2(flowAcross(x - 1, z) + through, through + flowAcross(x + 1, z));
        const float2 aside = 0.5 * float2(flowDown(x, z - 1) + flowDown(x + 1, z - 1), flowDown(x, z) + flowDown(x + 1, z));
        const float gains = bring(sideAcross(x - 2, z), sideAcross(x - 1, z), here.u, sideAcross(x + 1, z), sideAcross(x + 2, z), along.x, along.y) +
                            bring(sideAcross(x, z - 2), sideAcross(x, z - 1), here.u, sideAcross(x, z + 1), sideAcross(x, z + 2), aside.x, aside.y);
        here.u = turn(here.u, gains, deep);
    }
    if (z < across - 1 && max(here.depth, below) > DRY && !isShutDown(x, z))
    {
        const float deep = 0.5 * (min(here.depth, mostDepth) + min(below, mostDepth));
        const float through = flowDown(x, z);
        const float2 along = 0.5 * float2(flowDown(x, z - 1) + through, through + flowDown(x, z + 1));
        const float2 aside = 0.5 * float2(flowAcross(x - 1, z) + flowAcross(x - 1, z + 1), flowAcross(x, z) + flowAcross(x, z + 1));
        const float gains = bring(sideDown(x, z - 2), sideDown(x, z - 1), here.w, sideDown(x, z + 1), sideDown(x, z + 2), along.x, along.y) +
                            bring(sideDown(x - 2, z), sideDown(x - 1, z), here.w, sideDown(x + 1, z), sideDown(x + 2, z), aside.x, aside.y);
        here.w = turn(here.w, gains, deep);
    }
    here.foam = clamp(here.foam - seconds / cell * foamGoes, 0.0, MOST_FOAM);
    next[at] = here;
}
