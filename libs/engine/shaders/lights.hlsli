#define MOST_LIGHTS 32 // The same numbers as in Lighting.h
#define MOST_LIGHT_SHADOWS 8
#define MOST_CASCADES 4 // The same number as in Cascades.h
#define MOST_ROOMS 4
#define MOST_CAPSULES 96 // The same numbers as in Capsules.h
#define MOST_BODIES 16

#define LIGHT_POINT 0
#define LIGHT_SPOT 1
#define LIGHT_PANEL 2
#define LIGHT_TUBE 3

struct Lamp
{
    float3 position;
    float range;
    float3 color;
    int kind;
    int shadow; // Which of the shadow map's places it has, or -1
    float3 aim;
    float4 side; // Half its length as a direction, then half its height; for a spot, how its edge fades
    float size;
    bool isBaked; // Its light is in the baked light already
    bool casts; // Shadows
};

// Fades with distance as real light does, easing to nothing where its range ends
float fade(float distanceSquared, float range, float size)
{
    const float part = distanceSquared / (range * range);
    const float window = saturate(1.0 - part * part);
    return window * window / max(distanceSquared, max(size * size, 0.01));
}

float3 nearestOnLine(float3 middle, float3 side, float3 from, float3 direction)
{
    // Where the line comes nearest to a ray
    const float3 toMiddle = middle - from;
    const float sideAlong = dot(side, direction);
    const float below = dot(side, side) - sideAlong * sideAlong;
    const float along = (dot(direction, toMiddle) * sideAlong - dot(toMiddle, side)) / max(below, 1e-5);
    return middle + side * clamp(along, -1.0, 1.0);
}

float edgeTerm(float3 a, float3 b)
{
    const float x = dot(a, b);
    const float y = abs(x);
    const float top = 0.8543985 + (0.4965155 + 0.0145206 * y) * y;
    const float bottom = 3.4175940 + (4.1616724 + y) * y;
    const float ratio = top / bottom;
    return x > 0.0 ? ratio : 0.5 * rsqrt(max(1.0 - x * x, 1e-7)) - ratio;
}

// How much of what a spot can see is the panel
float3 seePanel(float3 position, float3 middle, float3 across, float3 upward)
{
    const float3 a = normalize(middle - across - upward - position);
    const float3 b = normalize(middle + across - upward - position);
    const float3 c = normalize(middle + across + upward - position);
    const float3 d = normalize(middle - across + upward - position);
    return cross(a, b) * edgeTerm(a, b) + cross(b, c) * edgeTerm(b, c) + cross(c, d) * edgeTerm(c, d) + cross(d, a) * edgeTerm(d, a);
}

float3 lightFromPanel(Surface surface, Lamp lamp)
{
    const float3 toMiddle = lamp.position - surface.position;
    const float behind = -dot(toMiddle, lamp.aim);
    const float distanceSquared = dot(toMiddle, toMiddle);
    if (behind <= 0.0 || distanceSquared > lamp.range * lamp.range)
    {
        return 0.0;
    }
    const float3 across = lamp.side.xyz;
    const float3 upward = normalize(cross(lamp.aim, across)) * lamp.side.w;
    float3 seen = seePanel(surface.position, lamp.position, across, upward);
    seen = dot(seen, toMiddle) < 0.0 ? -seen : seen;
    const float amount = length(seen);
    const float formFactor = max((amount * amount + dot(surface.normal, seen)) / (amount + 1.0), 0.0);
    const float part = distanceSquared / (lamp.range * lamp.range);
    const float window = saturate(1.0 - part * part);
    const float area = 4.0 * length(across) * lamp.side.w;
    float3 total = surface.diffuse * lamp.color * formFactor * PI / max(area, 1e-4);

    // The highlight comes from where a mirror would show the panel, or its nearest edge
    const float3 bounced = reflect(-surface.toEye, surface.normal);
    const float towards = dot(bounced, lamp.aim);
    const float reach = towards < -1e-3 ? dot(toMiddle, lamp.aim) / towards : sqrt(distanceSquared);
    const float3 from = surface.position + bounced * reach - lamp.position;
    const float x = clamp(dot(from, across) / max(dot(across, across), 1e-6), -1.0, 1.0);
    const float y = clamp(dot(from, upward) / max(dot(upward, upward), 1e-6), -1.0, 1.0);
    const float3 toNearest = lamp.position + across * x + upward * y - surface.position;
    const float nearest = max(length(toNearest), 1e-3);
    Surface shiny = surface;
    shiny.diffuse = 0.0;
    const float facing = saturate(dot(-toNearest / nearest, lamp.aim));
    const float widening = saturate(sqrt(area) * 0.25 / nearest);
    total += shine(shiny, toNearest / nearest, lamp.color * facing / max(nearest * nearest, 0.01), widening);
    return total * window * window;
}

float3 lightFromLamp(Surface surface, Lamp lamp)
{
    if (lamp.kind == LIGHT_PANEL)
    {
        return lightFromPanel(surface, lamp);
    }
    const float3 toMiddle = lamp.position - surface.position;
    const float distanceSquared = dot(toMiddle, toMiddle);
    const float halfLength = lamp.kind == LIGHT_TUBE ? max(length(lamp.side.xyz), 1e-3) : 0.0;
    const float reach = lamp.range + halfLength;
    if (distanceSquared > reach * reach)
    {
        return 0.0;
    }
    const float3 bounced = reflect(-surface.toEye, surface.normal);
    float3 from = lamp.position;
    float3 shinyFrom = lamp.position;
    float lengthening = 1.0;
    if (lamp.kind == LIGHT_TUBE)
    {
        // Adds up the light from all along it
        const float3 along = lamp.side.xyz / halfLength;
        const float middle = -dot(toMiddle, along);
        const float away = max(sqrt(max(distanceSquared - middle * middle, 0.0)), max(lamp.size, 0.05));
        from = lamp.position + along * clamp(middle, -halfLength, halfLength);
        const float3 toFrom = from - surface.position;
        const float whole = (atan((halfLength - middle) / away) + atan((halfLength + middle) / away)) / (2.0 * halfLength * away);
        lengthening = whole * max(dot(toFrom, toFrom), max(lamp.size * lamp.size, 0.01));
        shinyFrom = nearestOnLine(lamp.position, lamp.side.xyz, surface.position, bounced);
    }
    const float3 toNearest = from - surface.position;
    const float nearestSquared = dot(toNearest, toNearest);
    float3 light = lamp.color * fade(nearestSquared, lamp.range, lamp.size) * lengthening;
    const float3 towards = toNearest * rsqrt(max(nearestSquared, 1e-6));
    if (lamp.kind == LIGHT_SPOT)
    {
        const float cone = saturate((dot(-towards, lamp.aim) - lamp.side.x) * lamp.side.y);
        light *= cone * cone;
    }
    if (lamp.size <= 0.0 && lamp.kind != LIGHT_TUBE)
    {
        return shine(surface, towards, light, 0.0);
    }
    // A ball's highlight comes from the part of it nearest to where a mirror would show it
    const float3 toShiny = shinyFrom - surface.position;
    const float3 toRay = dot(toShiny, bounced) * bounced - toShiny;
    const float3 toBall = toShiny + toRay * saturate(lamp.size * rsqrt(max(dot(toRay, toRay), 1e-8)));
    const float ballDistance = max(length(toBall), 1e-3);
    Surface matte = surface;
    matte.mirror = 0.0;
    Surface shiny = surface;
    shiny.diffuse = 0.0;
    return shine(matte, towards, light, 0.0) + shine(shiny, toBall / ballDistance, light, saturate(lamp.size * 0.5 / ballDistance));
}
