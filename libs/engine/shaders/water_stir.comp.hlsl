// Pushes water aside where something moves through it, lets it back in behind, and drags it along
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int stirCount;
};
#include "water_swell.hlsli"

struct Stir
{
    int at; // Which cell
    float rises; // Metres
    float u; // How fast what's in it goes
    float w;
    float share; // How much of that the water takes on
};
StructuredBuffer<Stir> stirs : register(t0, space0);
RWStructuredBuffer<WaterCell> stirred : register(u0, space1);

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x >= stirCount)
    {
        return;
    }
    const Stir stir = stirs[id.x];
    WaterCell here = stirred[stir.at];
    here.depth = max(here.depth + stir.rises, 0.0);
    here.u = clamp(lerp(here.u, stir.u, stir.share), -mostSpeed, mostSpeed);
    here.w = clamp(lerp(here.w, stir.w, stir.share), -mostSpeed, mostSpeed);
    stirred[stir.at] = here;
}
