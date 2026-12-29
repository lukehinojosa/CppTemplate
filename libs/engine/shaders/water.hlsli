// Water that has one height at every spot, as deep as it is there, with its speeds kept on the sides between cells. After
// Chentanez and Mueller 2010, but for how it carries its own speed along, which is after Stelling and Duinmeijer 2003.
// tests/WaterModel.h does the same without a graphics card. Needs water_values.hlsli.
#include "water_swell.hlsli"

StructuredBuffer<WaterCell> cells : register(t0, space0);
StructuredBuffer<float> bed : register(t1, space0); // How high the ground is

static const float DRY = 1e-5;

WaterCell readCell(int x, int z)
{
    return cells[clamp(z, 0, across - 1) * across + clamp(x, 0, across - 1)];
}

float readBed(int x, int z)
{
    return bed[clamp(z, 0, across - 1) * across + clamp(x, 0, across - 1)];
}

bool isInside(int x, int z)
{
    return x >= 0 && z >= 0 && x < across && z < across;
}

// Square metres a second through a metre of a side, with the depth it comes from
float passThrough(float speed, float here, float there)
{
    return speed * min(speed > 0.0 ? here : there, mostDepth);
}

// What goes out through a side of the grid
float leaveBy(int x, int z, float2 outwards)
{
    const float facing = dot(way, outwards);
    if (isSea == 0 || abs(facing) < 0.5)
    {
        return 0.0;
    }
    const float low = readBed(x, z);
    const float depth = readCell(x, z).depth;
    const float swell = facing < 0.0 ? findSwell(findPlace(x + outwards.x * 0.5, z + outwards.y * 0.5)) : 0.0;
    const float outside = max(swell - low, 0.0);
    const float rate = sqrt(GRAVITY / clamp(-low, 0.05, mostDepth));
    const float speed = clamp(swell * rate * facing + rate * (depth - outside), -mostSpeed, mostSpeed);
    return low < 0.0 || depth > 0.0 ? passThrough(speed, depth, outside) : 0.0;
}

// Through the side of a cell towards +x, where -1 is the grid's first side
float flowAcross(int x, int z)
{
    if (z < 0 || z >= across || x < -1 || x >= across)
    {
        return 0.0;
    }
    if (x == -1)
    {
        return -leaveBy(0, z, float2(-1.0, 0.0));
    }
    if (x == across - 1)
    {
        return leaveBy(x, z, float2(1.0, 0.0));
    }
    const WaterCell here = cells[z * across + x];
    return passThrough(here.u, here.depth, cells[z * across + x + 1].depth);
}

float flowDown(int x, int z)
{
    if (x < 0 || x >= across || z < -1 || z >= across)
    {
        return 0.0;
    }
    if (z == -1)
    {
        return -leaveBy(x, 0, float2(0.0, -1.0));
    }
    if (z == across - 1)
    {
        return leaveBy(x, z, float2(0.0, 1.0));
    }
    const WaterCell here = cells[z * across + x];
    return passThrough(here.w, here.depth, cells[(z + 1) * across + x].depth);
}

// Speeds on sides, with none through the grid's own
float sideAcross(int x, int z)
{
    return x < 0 || x >= across - 1 ? 0.0 : readCell(x, z).u;
}

float sideDown(int x, int z)
{
    return z < 0 || z >= across - 1 ? 0.0 : readCell(x, z).w;
}
