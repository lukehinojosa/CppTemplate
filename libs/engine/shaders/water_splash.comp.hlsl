// Throws drops up around something that hits the water, in a ring
cbuffer Settings : register(b0, space2)
{
    float3 middle; // Where it goes through the surface, from the water's middle
    float radius;
    float3 speed; // Its own, in metres a second
    int count;
    int most;
    int turn;
};
#include "chance.hlsli"
#include "water_drops.hlsli"

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x >= count)
    {
        return;
    }
    uint chance = startChance(uint2(id.x, 77u), (uint)turn);
    const float angle = getChance(chance) * 6.2831853;
    const float2 outwards = float2(cos(angle), sin(angle));
    // The ring goes up in fingers, higher at some angles than others
    const float finger = 0.75 + 0.25 * sin(angle * 9.0 + 2.0 * sin(angle * 4.0 + speed.y));
    const float hard = min(length(speed), 8.0);
    const float share = getChance(chance);
    const float up = hard * (0.12 + 0.68 * share * sqrt(share)) * finger;
    const float away = hard * (0.08 + 0.34 * getChance(chance));
    const float2 aside = (getChances(chance) - 0.5) * hard * 0.12;
    const float ring = radius * (0.92 + 0.22 * getChance(chance));
    addDrop(makeDrop(middle + float3(outwards.x * ring, 0.01, outwards.y * ring), float3(outwards.x * away + aside.x + speed.x * 0.4, up, outwards.y * away + aside.y + speed.z * 0.4), 0.17, clamp(radius * 0.13, 0.012, 0.07), chance), most);
}
