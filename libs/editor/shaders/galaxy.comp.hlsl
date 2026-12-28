// A galaxy: most of its stars are in arms that turn together, and the rest go round faster near its middle
// Suits: count 60000
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    float radius; // 3 from 0.1 to 50: Metres from the middle to the edge
    int arms; // 3 from 1 to 8: How many it has
    float winding; // 5 from 0 to 20: How far round they go, in radians
    float speed; // 0.3 from -3 to 3: How fast it turns
    float thickness; // 0.12 from 0 to 1: Next to its radius
    float width; // 0.03 from 0.001 to 1: Of each star, in metres
    float3 middle; // #ffd9a0: The colour there,
    float3 edge; // #5a78ff: and at its edge
};
#include "points.hlsli"

bool isLoose(uint number)
{
    return random(number, 8) < 0.35;
}

float3 findPlace(uint number, float share, float turned)
{
    const float arm = isLoose(number) ? random(number, 7) * 6.2831853 : float(number % uint(max(arms, 1))) / float(max(arms, 1)) * 6.2831853;
    const float3 aside = randomWay(number, 2) * (pow(random(number, 4), 2.0) * (0.1 + 0.45 * share));
    const float angle = arm + share * winding + turned;
    const float bulge = exp(-share * 5.0);
    return (float3(cos(angle), 0.0, sin(angle)) * share + aside * float3(1.0, thickness * (1.0 + 4.0 * bulge), 1.0)) * radius;
}

void start(inout Point one, uint number)
{
    one.kept = 0.0;
    one.place = findPlace(number, pow(random(number, 1), 0.7), 0.0);
    move(one, number);
}

void move(inout Point one, uint number)
{
    const float share = pow(random(number, 1), 0.7);
    one.kept += speed * seconds * (isLoose(number) ? 1.0 / (0.25 + share) : 1.0);
    one.place = findPlace(number, share, one.kept);
    one.size = width * (0.4 + 1.4 * pow(random(number, 5), 4.0));
    const float twinkle = 0.75 + 0.25 * sin(time * 3.0 + random(number, 6) * 100.0);
    one.color = float4(lerp(middle, edge, saturate(share * 1.4)), 0.7 * twinkle);
}
