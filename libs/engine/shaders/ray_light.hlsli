// The light on what rays meet. Needs light_values.hlsli, lights.hlsli, lamps.hlsli, chance.hlsli and rays.hlsli before it.

float3 getOpenSky(float3 direction)
{
    const float3 above = lerp(openLevel, openAbove, sqrt(saturate(direction.y)));
    return lerp(openBelow, above, smoothstep(-0.02, 0.02, direction.y));
}

// A place on a lamp, so that larger ones have softer shadows. Chances of a half give its middle.
float3 pickOnLamp(Lamp lamp, float3 from, float2 chances)
{
    if (lamp.kind == LIGHT_PANEL)
    {
        const float3 upward = normalize(cross(lamp.aim, lamp.side.xyz)) * lamp.side.w;
        return lamp.position + lamp.side.xyz * (chances.x * 2.0 - 1.0) + upward * (chances.y * 2.0 - 1.0);
    }
    if (lamp.kind == LIGHT_TUBE)
    {
        return lamp.position + lamp.side.xyz * (chances.x * 2.0 - 1.0);
    }
    if (lamp.size <= 0.0)
    {
        return lamp.position;
    }
    float3 across;
    float3 along;
    findSides(normalize(lamp.position - from), across, along);
    const float2 flat = pickInDisc(float2(chances.x, max(chances.y - 0.5, 0.5 - chances.y) * 2.0)) * lamp.size;
    return lamp.position + across * flat.x + along * flat.y;
}

bool isLampBlocked(float3 from, Lamp lamp, float2 chances)
{
    const float3 toLamp = pickOnLamp(lamp, from, chances) - from;
    const float away = length(toLamp);
    // The lamp itself may be in the scene too, such as a bulb
    const float gap = max(lamp.size, 0.02) * 1.5;
    return away > gap && isBlocked(from, toLamp / away, away - gap);
}

float3 pickOnSun(float2 chances)
{
    float3 across;
    float3 along;
    findSides(sunDirection, across, along);
    const float2 flat = pickInDisc(float2(chances.x, abs(chances.y - 0.5) * 2.0)) * sunSize;
    return normalize(sunDirection + across * flat.x + along * flat.y);
}

Surface toSurface(Met met, float3 direction)
{
    Surface surface;
    surface.position = met.position;
    surface.normal = met.normal;
    surface.toEye = -direction;
    surface.diffuse = met.color * (1.0 - met.metalness);
    surface.mirror = lerp(0.04, met.color, met.metalness);
    surface.roughness = met.roughness;
    surface.facingEye = max(dot(met.normal, -direction), 1e-3);
    return surface;
}

// From every lamp and the sun, with shadows that have hard edges. It needs no smoothing afterwards.
float3 lightFromAll(Surface surface, float3 from, bool isBaked)
{
    float3 light = 0.0;
    if (any(sunColor > 0.0) && dot(surface.normal, sunDirection) > 0.0 && !isBlocked(from, sunDirection, FURTHEST_RAY))
    {
        light += shine(surface, sunDirection, sunColor, 0.0);
    }
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const Lamp lamp = getLamp(i);
        Surface lit = surface;
        if (lamp.isBaked)
        {
            lit.diffuse = 0.0;
        }
        const float3 given = lightFromLamp(lit, lamp);
        if (any(given > 0.001) && (!lamp.casts || !isLampBlocked(from, lamp, 0.5)))
        {
            light += given;
        }
    }
    return light;
}

// The light at one place on a lamp, as if all of it were there
float3 lightFromPlace(Surface surface, Lamp lamp, float3 place, float3 from)
{
    const float3 toPlace = place - from;
    const float awaySquared = dot(toPlace, toPlace);
    const float3 towards = toPlace * rsqrt(max(awaySquared, 1e-8));
    float3 light = lamp.color;
    const float part = awaySquared / (lamp.range * lamp.range);
    const float window = saturate(1.0 - part * part);
    light *= window * window / max(awaySquared, 0.01);
    if (lamp.kind == LIGHT_SPOT)
    {
        const float cone = saturate((dot(-towards, lamp.aim) - lamp.side.x) * lamp.side.y);
        light *= cone * cone;
    }
    if (lamp.kind == LIGHT_PANEL)
    {
        light *= saturate(dot(-towards, lamp.aim));
    }
    return shine(surface, towards, light, 0.0);
}

// One ray to the sun and one to a lamp picked by how much it matters, which evens out over many frames
float3 lightFromSome(Surface surface, float3 from, bool isBaked, inout uint chance)
{
    float3 light = 0.0;
    if (any(sunColor > 0.0))
    {
        const float3 toSun = pickOnSun(getChances(chance));
        if (dot(surface.normal, toSun) > 0.0 && !isBlocked(from, toSun, FURTHEST_RAY))
        {
            light += shine(surface, toSun, sunColor, 0.0);
        }
    }
    float total = 0.0;
    float kept = 0.0;
    float3 given = 0.0;
    float3 place = 0.0;
    Lamp picked = (Lamp)0;
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const Lamp lamp = getLamp(i);
        if (lamp.isBaked && (isBaked || lamp.kind == LIGHT_TUBE))
        {
            continue; // A baked tube stands for something that glows, which rays meet by themselves
        }
        const float3 candidate = pickOnLamp(lamp, from, getChances(chance));
        const float3 found = lightFromPlace(surface, lamp, candidate, from);
        const float worth = dot(found, 0.333);
        total += worth;
        if (worth > 0.0 && getChance(chance) * total <= worth)
        {
            kept = worth;
            given = found;
            place = candidate;
            picked = lamp;
        }
    }
    if (kept <= 0.0)
    {
        return light;
    }
    const float3 toPlace = place - from;
    const float away = length(toPlace);
    const float gap = max(picked.size, 0.02) * 1.5;
    if (picked.casts && away > gap && isBlocked(from, toPlace / away, away - gap))
    {
        return light;
    }
    return light + given * (total / kept);
}
