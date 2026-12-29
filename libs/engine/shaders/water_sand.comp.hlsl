// A picture of the sand around the eye, for the shader of painted ground: how much it was moved, how damp it is, and how much
// of a film of water lies on it
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int side; // Pixels each way
    int first; // The row that's done first
    int mapSide; // Of the sand's own picture, or 0 when there's none
    float pixel; // Metres
    float2 eye; // In pixels from the ground's middle, as are the next
    float2 mapMiddle;
    float2 waterMiddle; // In metres
};
#include "water_swell.hlsli"

Texture2D moved : register(t0, space0);
SamplerState movedSampler : register(s0, space0);
StructuredBuffer<float2> wet : register(t1, space0);
StructuredBuffer<WaterCell> cells : register(t2, space0);
[[vk::image_format("rgba8")]] RWTexture2D<float4> result : register(u0, space1);

// How damp it is, and how much it shines, which it does not under deeper water
float2 readWet(float2 place)
{
    const float2 at = clamp((place - waterMiddle) / cell + 0.5 * (float)(across - 1), 0.0, (float)(across - 1) - 0.001);
    const int2 low = (int2)at;
    const float2 along = at - (float2)low;
    const int index = low.y * across + low.x;
    const float2 here = lerp(lerp(wet[index], wet[index + 1], along.x), lerp(wet[index + across], wet[index + across + 1], along.x), along.y);
    const float deep = lerp(lerp(cells[index].depth, cells[index + 1].depth, along.x), lerp(cells[index + across].depth, cells[index + across + 1].depth, along.x), along.y);
    return float2(here.x, here.y * (1.0 - smoothstep(0.005, 0.05, deep)));
}

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int2 at = int2((int)id.x, (int)id.y + first);
    if (at.x >= side || at.y >= side)
    {
        return;
    }
    // Whichever of those that come round to it is nearest to the eye
    const int2 spot = at + side * (int2)round((eye - (float2)at) / (float)side);
    float4 state = 0.0;
    const float2 off = abs((float2)spot - mapMiddle);
    if (mapSide > 0 && max(off.x, off.y) < (float)(mapSide / 2 - 1))
    {
        state = moved.SampleLevel(movedSampler, ((float2)(spot & (mapSide - 1)) + 0.5) / (float)mapSide, 0.0);
    }
    const float2 now = readWet((float2)spot * pixel);
    result[at] = float4(state.r, max(state.g, now.x), now.y, 1.0);
}
