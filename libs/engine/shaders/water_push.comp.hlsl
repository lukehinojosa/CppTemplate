// Water runs down towards where it's lower, and the ground slows it
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    float roughness; // Of the ground, after Manning
};
#include "water.hlsli"

RWStructuredBuffer<WaterCell> next : register(u0, space1);

static const float STICKS = 3e-6; // How much water sticks to the ground it's on, which only thin films notice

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
    return clamp(pushed / (1.0 + seconds * drag), -mostSpeed, mostSpeed);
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
    const float low = bed[id.x];
    const float down = 0.25 * (sideDown(x, z) + sideDown(x + 1, z) + sideDown(x, z - 1) + sideDown(x + 1, z - 1));
    const float aside = 0.25 * (sideAcross(x, z) + sideAcross(x, z + 1) + sideAcross(x - 1, z) + sideAcross(x - 1, z + 1));
    here.u = x < across - 1 ? push(here.u, down, here.depth, readCell(x + 1, z).depth, low, readBed(x + 1, z)) : 0.0;
    here.w = z < across - 1 ? push(here.w, aside, here.depth, readCell(x, z + 1).depth, low, readBed(x, z + 1)) : 0.0;
    next[id.x] = here;
}
