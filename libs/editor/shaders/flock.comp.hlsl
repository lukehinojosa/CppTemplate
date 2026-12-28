// A flock that keeps together, turns together and doesn't bump into itself. It flees from whatever it reacts to.
// Suits: count 3000, picture dot, glowing no
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    float radius; // 5 from 0.5 to 100: Metres from the middle that they keep within
    float speed; // 2.5 from 0 to 20: Metres a second
    float together; // 1 from 0 to 5: How much each goes by those around it
    float apart; // 0.5 from 0 to 5: Metres each keeps from the others
    float fear; // 2 from 0 to 20: Metres it keeps from what it reacts to
    float width; // 0.09 from 0.01 to 2: Of each one, in metres
    float3 slow; // #3a4a66: The colour of those that are slow,
    float3 fast; // #ffb070: and of those that are fast
};
#include "points.hlsli"

void start(inout Point one, uint number)
{
    one.place = randomWay(number, 1) * (radius * 0.7 * random(number, 3));
    one.velocity = randomWay(number, 4) * speed;
    one.size = width * (0.7 + 0.6 * random(number, 6));
    one.color = float4(slow, 1.0);
}

void move(inout Point one, uint number)
{
    // Some of the others each time, which over a few frames comes to the same as looking at all of them
    const uint looks = min(uint(count), 256u);
    const uint stride = uint(count) / looks;
    const uint first = uint(random(number, uint(turn)) * float(count));
    float3 middle = 0.0;
    float3 heading = 0.0;
    float3 away = 0.0;
    float near = 0.0;
    for (uint i = 0u; i < looks; i++)
    {
        const uint which = (first + i * stride) % uint(count);
        const Point seen = getPoint(which);
        const float3 way = one.place - seen.place;
        const float far = length(way);
        const float weight = which == number ? 0.0 : saturate(1.0 - far / (radius * 0.4));
        middle += seen.place * weight;
        heading += seen.velocity * weight;
        away += far > 0.0001 && far < apart ? way / far * (1.0 - far / apart) : 0.0;
        near += weight;
    }
    away *= float(stride) * 5.0;
    float3 push = away * min(1.0, 25.0 / max(length(away), 0.001));
    if (near > 0.0)
    {
        push += (middle / near - one.place) * (0.5 * together) + (heading / near - one.velocity) * together;
    }
    // Wide turns of the whole flock, and back before the edge
    push += float3(sin(time * 0.37), sin(time * 0.53) * 0.4, cos(time * 0.29)) * speed * 0.6;
    push -= one.place * (max(length(one.place) - radius * 0.7, 0.0) * 1.5 / max(length(one.place), 0.001));
    const float3 flee = one.place - other;
    if (hasOther != 0 && length(flee) < fear)
    {
        push += normalize(flee + 0.0001) * (fear - length(flee)) * 20.0;
    }
    one.velocity += push * seconds;
    const float now = max(length(one.velocity), 0.0001);
    one.velocity *= clamp(now, speed * 0.5, speed * 2.0) / now;
    one.place += one.velocity * seconds;
    one.size = width * (0.7 + 0.6 * random(number, 6));
    one.color.rgb = lerp(slow, fast, saturate(now / max(speed, 0.001) - 0.6));
}
