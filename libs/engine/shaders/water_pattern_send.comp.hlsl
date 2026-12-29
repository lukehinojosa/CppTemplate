// Sends light down through each spot of the small waves, and adds up where it arrives at four depths
cbuffer Settings : register(b0, space2)
{
    int side; // Pixels each way
    float strength; // How much steeper they are than their picture
    float2 settingsPad;
};
#include "water_ripples.hlsli"

static const float THROWS = 4.2; // Next to how far such small waves really bend it, as eyes expect more

Texture2D slopes : register(t0, space0);
SamplerState slopesSampler : register(s0, space0);
RWStructuredBuffer<uint> arrived : register(u0, space1); // One picture after another

void add(int2 at, int layer, float share)
{
    const int2 kept = at & (side - 1);
    InterlockedAdd(arrived[layer * side * side + kept.y * side + kept.x], (uint)(share * 256.0 + 0.5));
}

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x >= side || (int)id.y >= side)
    {
        return;
    }
    const float2 slope = slopes.SampleLevel(slopesSampler, ((float2)id.xy + 0.5) / (float)side, 0.0).xy * (strength * THROWS);
    for (int layer = 0; layer < 4; layer++)
    {
        const float deep = PATTERN_FIRST * exp2(PATTERN_GROWS * layer);
        const float2 to = (float2)id.xy + slope * ((1.0 - 1.0 / WATER_BENDS) * deep * (float)side / RIPPLES_WIDE);
        const int2 low = (int2)floor(to);
        const float2 part = to - (float2)low;
        add(low, layer, (1.0 - part.x) * (1.0 - part.y));
        add(low + int2(1, 0), layer, part.x * (1.0 - part.y));
        add(low + int2(0, 1), layer, (1.0 - part.x) * part.y);
        add(low + 1, layer, part.x * part.y);
    }
}
