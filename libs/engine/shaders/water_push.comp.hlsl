// Water runs down towards where it's lower, and the ground slows it. Where it runs into itself it foams.
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    float roughness; // Of the ground, after Manning
    float foams; // How readily, from 0 for never
};
#include "water.hlsli"
#define TURNS t2
#include "water_turns.hlsli"

RWStructuredBuffer<WaterCell> next : register(u0, space1);

static const float STICKS = 3e-6; // How much water sticks to the ground it's on, which only thin films notice
static const float SETTLES = 0.3; // How much slow water loses by itself in a second, so that it comes to rest while nobody sees it move
static const float SLOW = 0.03; // Metres a second, from where on it loses none

float push(float speed, float aside, float here, float there, float low, float lowThere)
{
    const float high = low + here;
    const float highThere = lowThere + there;
    if ((here <= DRY && low >= highThere) || (there <= DRY && lowThere >= high))
    {
        return 0.0; // The ground is a wall
    }
    const float pushed = speed - GRAVITY * seconds / cell * (highThere - high);
    const float deep = max(max(high, highThere) - max(low, lowThere), 1e-4);
    const float drag = GRAVITY * roughness * roughness * sqrt(pushed * pushed + aside * aside) / pow(deep, 4.0 / 3.0) + STICKS / (deep * deep);
    const float settles = SETTLES * saturate(1.0 - abs(pushed) / SLOW);
    return clamp(pushed / (1.0 + seconds * (drag + settles)), -mostSpeed, mostSpeed);
}

static const float CALM = 1.8; // How much quicker it can get in a metre without foaming
static const float DEEP_CALM = 0.1; // Of how quick waves are there, from one cell to the next, as only strong ones break in deep water
static const float TURNING = 0.35; // How much of it comes from water that only slides past other water
static const float FOAM_FADES = 0.05; // How much of it is gone in a second,
static const float FOAM_FALLS = 0.75; // how much more where it lies thick,
static const float FOAM_ENDS = 0.035; // and how much whatever there is

float foam(int x, int z, WaterCell here)
{
    const float2 before = float2(sideAcross(x - 1, z), sideDown(x, z - 1));
    const float closing = -(here.u - before.x + here.w - before.y) / cell;
    const float turning = abs(sideDown(x + 1, z) - here.w - sideAcross(x, z + 1) + here.u) / cell;
    // Films have none to give, and calm water none to make it with
    const float calm = max(CALM, DEEP_CALM * sqrt(GRAVITY * max(here.depth, 0.0)) / cell);
    const float rough = max(closing + turning * TURNING - calm, 0.0) * saturate((here.depth - 0.004) / 0.03);
    const float quick = saturate(length(float2(here.u, here.w)) * 1.4 - 0.25);
    const float made = foams * rough * (0.3 + quick) * 0.7 * saturate(1.1 - here.foam);
    return max(here.foam + seconds * (made - here.foam * (FOAM_FADES + here.foam * FOAM_FALLS) - FOAM_ENDS), 0.0);
}

static const float EDDIES = 0.25; // How much water that turns on the spot is held back by what's around it, or it never came to rest
static const float MOST_EDDIES = 0.2;
static const float EDDY_DEEP = 0.02; // Metres. Shores don't hold it.

// How much it turns around the corner past a cell, for that
float eddy(int x, int z)
{
    if (x < 0 || z < 0 || x >= across - 1 || z >= across - 1)
    {
        return 0.0;
    }
    const WaterCell here = readCell(x, z);
    const WaterCell right = readCell(x + 1, z);
    const WaterCell below = readCell(x, z + 1);
    const float turns = sideDown(x + 1, z) - here.w - sideAcross(x, z + 1) + here.u;
    const bool isDeep = min(min(here.depth, right.depth), min(below.depth, readCell(x + 1, z + 1).depth)) > EDDY_DEEP;
    return isDeep ? turns * min(EDDIES * seconds / cell * abs(turns), MOST_EDDIES) : 0.0;
}

static const float SQUEEZES = 1.5; // How much water that runs into itself pushes back, or breaking waves went jagged
static const float MOST_SQUEEZE = 0.2;

// How much that is in a cell, but for those at the sides, where the sea goes on
float squeeze(int x, int z)
{
    if (min(x, z) <= 0 || max(x, z) >= across - 1)
    {
        return 0.0;
    }
    const WaterCell here = readCell(x, z);
    const float closing = max(sideAcross(x - 1, z) - sideAcross(x, z) + sideDown(x, z - 1) - sideDown(x, z), 0.0);
    return here.depth > EDDY_DEEP ? closing * min(SQUEEZES * seconds / cell * closing, MOST_SQUEEZE) : 0.0;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 turnAt = findTurn(id.x);
    const int x = turnAt.x;
    const int z = turnAt.y;
    const int at = z * across + x;
    WaterCell here = cells[at];
    here.foam = foam(x, z, here);
    const float low = bed[at];
    const float down = 0.25 * (sideDown(x, z) + sideDown(x + 1, z) + sideDown(x, z - 1) + sideDown(x + 1, z - 1));
    const float aside = 0.25 * (sideAcross(x, z) + sideAcross(x, z + 1) + sideAcross(x - 1, z) + sideAcross(x - 1, z + 1));
    const float turns = eddy(x, z);
    const float squeezed = squeeze(x, z);
    here.u = x < across - 1 && !isShutAcross(x, z) ? push(here.u - turns + eddy(x, z - 1) + squeezed - squeeze(x + 1, z), down, here.depth, readCell(x + 1, z).depth, low, readBed(x + 1, z)) : 0.0;
    here.w = z < across - 1 && !isShutDown(x, z) ? push(here.w + turns - eddy(x - 1, z) + squeezed - squeeze(x, z + 1), aside, here.depth, readCell(x, z + 1).depth, low, readBed(x, z + 1)) : 0.0;
    next[at] = here;
}
