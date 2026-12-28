// Points in a ball that sway a little. A shader like this can have thousands of points do anything:
//  - start() says where each one begins, how large it is and its colour. Places are in metres from the middle of the object.
//  - move() is done to each of them every frame after that.
//  - number is which one it is, from 0 to count - 1, and random(number, 1) is always the same from 0 to 1 for it.
//  - getPoint(5) is another point as it was a frame ago, such as to follow it.
//  - time, seconds since the last frame, and other, where the object it reacts to is when hasOther isn't 0.
// A line such as the next one says what suits it when it's put in a scene.
// Suits: count 20000, picture glow, glowing yes
// Values here are in the Inspector: what they are at first, from the least to the most, and what they're for.
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    float radius; // 1 from 0 to 20: Metres from the middle to the edge
    float width; // 0.02 from 0 to 1: Of each point, in metres
    float swaying; // 0.1 from 0 to 5: Metres each way
    float3 tint; // #66ccff: Of all of them
};
#include "points.hlsli"

void start(inout Point one, uint number)
{
    one.velocity = randomWay(number, 1) * (radius * pow(random(number, 3), 1.0 / 3.0)); // Keeps where its middle is
    one.place = one.velocity;
    one.size = width;
    one.color = float4(tint, 1.0);
}

void move(inout Point one, uint number)
{
    const float own = random(number, 4) * 6.2831853;
    one.place = one.velocity + float3(sin(time + own), sin(time * 1.3 + own), cos(time * 0.8 + own)) * swaying;
    one.size = width;
    one.color.rgb = tint;
}
