#define MOST_SQUEEZED 8.0 // More would bring the steps back
#define MOST_SLOPE 40.0
#define MOST_SPREAD 10.0 // Texels; more puts dark specks on ground seen from the side
#define MOST_ASIDE 1.5 // Texels
#define MOST_REACH 10.0 // Texels around a spot that may be read, which have to stay inside its cascade
#define CASCADE_BLEND 0.12 // The share of each cascade's width over which the next one takes over
#define LAMP_NEAREST 0.05 // The same number as in LightShadows.cpp

// Never any deeper than the spot itself, as ground that curves would shade itself
float isLit(float3 place, float3 offset, float2 corner)
{
    return shadowMap.SampleCmpLevelZero(shadowMapSampler, (corner + place.xy + offset.xy) * shadowSpace, place.z + min(offset.z, 0.0));
}

// How steeply a flat surface falls away from the sun, from the steps to the next pixels
float getSlope(float3 across, float3 down)
{
    const float spread = across.x * down.y - across.y * down.x;
    const float2 falls = float2(across.z * down.y - across.y * down.z, across.x * down.z - across.z * down.x);
    return length(falls) / max(abs(spread), 1e-12) * shadowTexel / shadowTexelDepth;
}

// How lit a spot is by the sun, from one cascade. The place in it and the step to the next pixels are as the first one has them.
float readCascade(int which, float3 first, float3 firstAcross, float3 firstDown, float slope, float2 aside)
{
    const float4 area = shadowAreas[which];
    const float3 place = float3((first.xy - 0.5) * area.x + 0.5 + area.yz, first.z);
    const float3 across = float3(firstAcross.xy * area.x, firstAcross.z);
    const float3 down = float3(firstDown.xy * area.x, firstDown.z);
    const float2 corner = float2(which % 2, which / 2);

    // Enough for the texels read around the spot, or it would shade itself; any more and shadows come away from feet
    const float bias = shadowTexelDepth / area.x * (1.0 + 2.5 * slope);
    const float reach = shadowTexel * 0.75;
    const float3 near = float3(place.xy + aside * shadowTexel, place.z - bias);
    const float2 perPixel = abs(across.xy) + abs(down.xy);
    const float widest = max(max(perPixel.x, perPixel.y), 1e-7);
    // Spread over the whole pixel as well as the map's texels, so far edges don't turn into steps
    const float spread = min(1.0, MOST_SPREAD * shadowTexel / widest);
    const float3 most = 0.56 * spread * across;
    const float3 least = 0.19 * spread * across;
    const float3 mostDown = 0.56 * spread * down;
    const float3 leastDown = 0.19 * spread * down;
    float lit = isLit(near, least + mostDown + float3(-reach, -reach, 0.0), corner);
    lit += isLit(near, most - leastDown + float3(reach, -reach, 0.0), corner);
    lit += isLit(near, leastDown - most + float3(-reach, reach, 0.0), corner);
    lit += isLit(near, float3(reach, reach, 0.0) - least - mostDown, corner);
    lit *= 0.25;

    // Squeezes the soft edge to about a pixel and a half, which hides the steps between the map's texels
    const float softEdge = 2.5 * shadowTexel;
    const float wanted = clamp(1.5 * widest, softEdge / MOST_SQUEEZED, softEdge);
    const float squeeze = lerp(1.0, softEdge / wanted, shadowSharpness);
    return saturate((lit - 0.5) * squeeze + 0.5);
}

// How far across a cascade a spot is, from 0 in the middle to 1 at its edge
float getOut(int which, float2 first)
{
    const float4 area = shadowAreas[which];
    const float2 over = abs((first - 0.5) * area.x + area.yz);
    return max(over.x, over.y) * 2.0;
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
    if (place.z > 1.0)
    {
        return 0.0;
    }
#ifdef IS_PLAIN
    // Two cascades at most, with nothing in between, as phones and headsets have little time to spare
    const float usable = 1.0 - 2.0 * MOST_REACH * shadowTexel;
    const float nearest = getOut(0, place.xy);
    const int which = nearest >= usable && shadowCount > 1 ? 1 : 0;
    const float far = which == 0 ? nearest : getOut(1, place.xy);
    if (far >= usable)
    {
        return 0.0;
    }
    const float slope = min(max(sqrt(1.0 - min(facing * facing, 1.0)) / facing, getSlope(across, down)), MOST_SLOPE);
    const float lit = readCascade(which, place, across, down, slope, 0.0);
    return which + 1 < shadowCount ? 1.0 - lit : (1.0 - lit) * saturate((usable - far) / CASCADE_BLEND);
#else
    const float usable = 1.0 - 2.0 * MOST_REACH * shadowTexel;
    int which = 0;
    float far = getOut(0, place.xy);
    // Written out, as browsers on Windows can't compile this as a loop
    if (far >= usable && shadowCount > 1)
    {
        which = 1;
        far = getOut(1, place.xy);
    }
    if (far >= usable && shadowCount > 2)
    {
        which = 2;
        far = getOut(2, place.xy);
    }
    if (far >= usable && shadowCount > 3)
    {
        which = 3;
        far = getOut(3, place.xy);
    }
    if (far >= usable)
    {
        return 0.0;
    }
    // Smooth normals hide how steep flat triangles really are, so this takes whichever is steeper
    const float smoothSlope = sqrt(1.0 - min(facing * facing, 1.0)) / facing;
    const float slope = min(max(smoothSlope, getSlope(across, down)), MOST_SLOPE);
    // Away from the surface where sunlight only grazes it, as the foot of a steep part would shade what's just past it
    const float3 upright = abs(lightDir.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
    const float3 right = normalize(cross(upright, lightDir));
    const float2 aside = float2(dot(normal, right), dot(normal, cross(lightDir, right))) * MOST_ASIDE * saturate(slope * 0.25);
    float lit = readCascade(which, place, across, down, slope, aside);
    const float blend = saturate((far - usable + CASCADE_BLEND) / CASCADE_BLEND);
    if (blend > 0.0)
    {
        // Past the last one it's all lit
        const float next = which + 1 < shadowCount ? readCascade(which + 1, place, across, down, slope, aside) : 1.0;
        lit = lerp(lit, next, blend);
    }
    return 1.0 - lit;
#endif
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
