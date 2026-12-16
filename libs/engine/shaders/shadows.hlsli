#define MOST_SQUEEZED 8.0 // More would bring the steps back
#define MOST_SLOPE 8.0
#define MOST_SPREAD 10.0 // Texels; more puts dark specks on ground seen from the side
#define LAMP_NEAREST 0.05 // The same number as in LightShadows.cpp

// Never any deeper than the spot itself, as ground that curves would shade itself
float isLit(float3 place, float3 offset)
{
    return shadowMap.SampleCmp(shadowMapSampler, place.xy + offset.xy, place.z + min(offset.z, 0.0));
}

float sunShadow(float4 seenFromSun, float3 normal, float3 lightDir)
{
    const float3 place = seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5;
    const float3 across = ddx(place); // Every pixel has to ask for these, so before any of them leave
    const float3 down = ddy(place);
    if (shadowsEnabled == 0)
    {
        return 0.0;
    }
    const float facing = dot(normal, lightDir);
    if (facing <= 0.0)
    {
        return 1.0;
    }
    if (place.z > 1.0 || any(place.xy < 0.0) || any(place.xy > 1.0))
    {
        return 0.0;
    }

    // Enough for the texels read around the spot, or it would shade itself; any more and shadows come away from feet
    const float slope = min(sqrt(1.0 - min(facing * facing, 1.0)) / facing, MOST_SLOPE);
    const float bias = shadowTexelDepth * (1.0 + 2.5 * slope);
    const float depth = place.z - bias;
    const float reach = shadowTexel * 0.75;
    const float3 near = float3(place.xy, depth);
    const float2 perPixel = abs(across.xy) + abs(down.xy);
    const float widest = max(max(perPixel.x, perPixel.y), 1e-7);
    // Spread over the whole pixel as well as the map's texels, so far edges don't turn into steps
    const float spread = min(1.0, MOST_SPREAD * shadowTexel / widest);
    const float3 most = 0.56 * spread * across;
    const float3 least = 0.19 * spread * across;
    const float3 mostDown = 0.56 * spread * down;
    const float3 leastDown = 0.19 * spread * down;
    float lit = isLit(near, least + mostDown + float3(-reach, -reach, 0.0));
    lit += isLit(near, most - leastDown + float3(reach, -reach, 0.0));
    lit += isLit(near, leastDown - most + float3(-reach, reach, 0.0));
    lit += isLit(near, float3(reach, reach, 0.0) - least - mostDown);
    lit *= 0.25;

    // Squeezes the soft edge to about a pixel and a half, which hides the steps between the map's texels
    const float softEdge = 2.5 * shadowTexel;
    const float wanted = clamp(1.5 * widest, softEdge / MOST_SQUEEZED, softEdge);
    const float squeeze = lerp(1.0, softEdge / wanted, shadowSharpness);
    return 1.0 - saturate((lit - 0.5) * squeeze + 0.5);
}

float lampShadow(Surface surface, Lamp lamp)
{
    const float4 home = lightShadowPlace[lamp.shadow]; // Its corner and size in the map, then how wide it sees
    const float3 from = surface.position - lamp.position;
    const float texelsAcross = home.z / lightShadowTexel;
    const float texel = 2.0 * home.w * length(from) / texelsAcross;
    const float slant = 1.0 - saturate(dot(surface.normal, -normalize(from)));
    const float3 moved = from + surface.normal * texel * (1.2 + 2.0 * slant);
    float3 seen;
    float2 corner = home.xy;
    if (lamp.kind == LIGHT_POINT || lamp.kind == LIGHT_TUBE)
    {
        int face;
        seen = findInSix(moved, face);
        corner += home.z * float2(face % 3, face / 3);
    }
    else
    {
        const float3 upright = abs(lamp.aim.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
        const float3 right = normalize(cross(lamp.aim, upright));
        seen = float3(dot(moved, right), dot(moved, cross(right, lamp.aim)), dot(moved, lamp.aim));
    }
    if (seen.z <= LAMP_NEAREST)
    {
        return 1.0;
    }
    const float2 inside = seen.xy / (seen.z * home.w) * 0.5 + 0.5;
    if (any(inside < 0.0) || any(inside > 1.0))
    {
        return 1.0;
    }
    const float nearer = max(seen.z - texel * 1.5, LAMP_NEAREST);
    const float depth = lamp.range / (lamp.range - LAMP_NEAREST) * (1.0 - LAMP_NEAREST / nearer);
    const float2 least = corner + lightShadowTexel;
    const float2 most = corner + home.z - lightShadowTexel;
    const float2 middle = corner + inside * home.z;
    // A ring round the middle, so that edges seen up close are smooth rather than stepped
    const float reach = lightShadowTexel * 1.7;
    float lit = lightShadowMap.SampleCmpLevelZero(lightShadowMapSampler, clamp(middle, least, most), depth) * 1.5;
    for (int i = 0; i < 8; i++)
    {
        const float2 offset = float2(cos(i * 0.7853982 + 0.2), sin(i * 0.7853982 + 0.2)) * (i % 2 == 0 ? 1.0 : 0.6);
        lit += lightShadowMap.SampleCmpLevelZero(lightShadowMapSampler, clamp(middle + offset * reach, least, most), depth);
    }
    return lit / 9.5;
}
