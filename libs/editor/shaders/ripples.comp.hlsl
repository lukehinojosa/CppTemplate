// Water that ripples where rain falls on it, and where the object it reacts to touches it
// Suits: glowing no
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    float rain; // 3 from 0 to 60: Drops each second
    float calming; // 0.4 from 0 to 5: How quickly ripples die down
    float strength; // 1 from 0 to 4: How high they are
    float touch; // 0.5 from 0 to 10: Metres from the water that the other object still touches it
    float3 deep; // #0a2a44: The colour of the water,
    float3 bright; // #bfe9ff: and of where the light catches it
};
#include "canvas.hlsli"

float drop(int2 at, float2 middle, float wide)
{
    const float2 way = float2(at) + 0.5 - middle;
    return exp(-dot(way, way) / (wide * wide));
}

// How high the water is, and how fast it rises
float4 work(int2 at)
{
    const float4 now = get(at);
    const float around = get(at + int2(1, 0)).x + get(at - int2(1, 0)).x + get(at + int2(0, 1)).x + get(at - int2(0, 1)).x;
    float rising = now.y + (around * 0.25 - now.x) * 0.9;
    rising *= exp(-calming * seconds);
    if (random(int2(turn, 7), 1u) < rain * seconds)
    {
        const float2 where = float2(random(int2(turn, 3), 2u), random(int2(turn, 5), 3u)) * size;
        rising -= drop(at, where, 4.0) * 1.2;
    }
    if (hasOther != 0 && otherAway < touch)
    {
        rising -= drop(at, otherPixel, 6.0) * 0.15;
    }
    const float high = clamp((now.x + rising) * 0.9995, -4.0, 4.0);
    return float4(high, clamp(rising, -4.0, 4.0), 0.0, 0.0);
}

float4 show(int2 at)
{
    const float2 slope = float2(get(at + int2(1, 0)).x - get(at - int2(1, 0)).x, get(at + int2(0, 1)).x - get(at - int2(0, 1)).x) * strength;
    const float3 normal = normalize(float3(-slope.x, 0.12, -slope.y));
    const float shine = pow(saturate(dot(normal, normalize(float3(0.5, 0.8, 0.35)))), 24.0);
    const float sky = saturate(0.5 + slope.x * 2.5 + slope.y * 1.5);
    return float4(deep * (0.6 + 0.8 * sky) + bright * shine * 0.8, 1.0);
}
