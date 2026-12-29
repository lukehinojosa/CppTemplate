// Throws drops up where waves break
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int most; // Drops
    int turn; // Another number each time
    float throws; // How readily
};
#include "water.hlsli"
#include "chance.hlsli"
#include "water_drops.hlsli"

static const float LEAST = 0.45; // Metres a second that the surface has to rise at
static const float EACH = 6000.0; // A second for each square metre, where it rises far faster

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int x = (int)id.x % across;
    const int z = (int)id.x / across;
    if (z >= across || x == 0 || z == 0 || x >= across - 1 || z >= across - 1)
    {
        return;
    }
    const WaterCell here = cells[id.x];
    if (here.depth < 0.03 || here.foam < 0.2)
    {
        return;
    }
    const float rises = -(flowAcross(x, z) - flowAcross(x - 1, z) + flowDown(x, z) - flowDown(x, z - 1)) / cell;
    if (rises <= LEAST)
    {
        return;
    }
    uint chance = startChance(uint2(x, z), (uint)turn);
    const float2 flow = 0.5 * float2(here.u + sideAcross(x - 1, z), here.w + sideDown(x, z - 1));
    const float wanted = throws * EACH * cell * cell * seconds * saturate((rises - LEAST) / 1.6) * saturate(length(flow) - 0.4);
    const int count = min((int)(wanted + getChance(chance)), 6);
    for (int i = 0; i < count; i++)
    {
        const float2 off = getChances(chance) - 0.5;
        const float2 place = findPlace(x + off.x, z + off.y);
        const float2 aside = getChances(chance) - 0.5;
        const float up = getChance(chance);
        const float quick = 0.7 + 0.8 * getChance(chance);
        const float3 speed = float3(flow.x * quick + aside.x * 0.9, min(rises, 3.0) * (0.3 + 1.0 * up * up), flow.y * quick + aside.y * 0.9);
        addDrop(makeDrop(float3(place.x, readBed(x, z) + here.depth + 0.01, place.y), speed, 0.13, 0.03, chance), most);
    }
}
