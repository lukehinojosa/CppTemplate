// For points that a ComputeShader in a scene shows. Write start(), which says where each one begins, and move(), which is
// then done to each of them every frame.
#include "scene_point.hlsli"

void start(inout Point one, uint number);
void move(inout Point one, uint number);

StructuredBuffer<Point> before : register(t0, space0);
RWStructuredBuffer<Point> points : register(u0, space1);

// Any of the others, as it was a step ago
Point getPoint(uint number)
{
    return before[number];
}

// From 0 to 1, and always the same for the same two numbers
float random(uint number, uint which)
{
    uint mixed = (number * 747796405u + which * 2654435769u) ^ 2891336453u;
    mixed = ((mixed >> ((mixed >> 28u) + 4u)) ^ mixed) * 277803737u;
    mixed = (mixed >> 22u) ^ mixed;
    mixed = mixed * 747796405u + 2891336453u;
    return float((mixed ^ (mixed >> 15u)) >> 8u) / 16777216.0;
}

float3 randomWay(uint number, uint which)
{
    const float height = random(number, which) * 2.0 - 1.0;
    const float turned = random(number, which + 1u) * 6.2831853;
    return float3(float2(cos(turned), sin(turned)) * sqrt(max(1.0 - height * height, 0.0)), height).xzy;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= uint(count))
    {
        return;
    }
    Point one = before[id.x];
    if (turn == 0)
    {
        one.place = 0.0;
        one.size = 0.05;
        one.velocity = 0.0;
        one.kept = 0.0;
        one.color = 1.0;
        start(one, id.x);
    }
    else
    {
        move(one, id.x);
    }
    points[id.x] = one;
}
