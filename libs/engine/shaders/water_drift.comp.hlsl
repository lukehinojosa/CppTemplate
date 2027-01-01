// How far each spot's water has come since two moments, so that what's drawn on it moves along with it. They take turns to
// start over, as it would be pulled out of shape.
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int startsFirst; // Over, now
    int startsSecond;
};
#include "water_swell.hlsli"
#define TURNS t2
#include "water_turns.hlsli"

StructuredBuffer<WaterCell> cells : register(t0, space0);
StructuredBuffer<float4> before : register(t1, space0);
RWStructuredBuffer<float4> drift : register(u0, space1);

float4 readBefore(float2 at)
{
    const float2 kept = clamp(at, 0.0, (float)(across - 1) - 0.001);
    const int2 low = (int2)kept;
    const float2 share = kept - (float2)low;
    const int index = low.y * across + low.x;
    return lerp(lerp(before[index], before[index + 1], share.x), lerp(before[index + across], before[index + across + 1], share.x), share.y);
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 turnAt = findTurn(id.x);
    const int x = turnAt.x;
    const int z = turnAt.y;
    const int at = z * across + x;
    const WaterCell here = cells[at];
    const float2 speed = here.depth > 0.0 ? 0.5 * float2(here.u + (x > 0 ? cells[at - 1].u : 0.0), here.w + (z > 0 ? cells[at - across].w : 0.0)) : 0.0;
    const float2 way = speed * seconds;
    const float4 now = readBefore(float2(x, z) - way / cell) + way.xyxy;
    drift[at] = float4(startsFirst != 0 ? 0.0 : now.xy, startsSecond != 0 ? 0.0 : now.zw);
}
