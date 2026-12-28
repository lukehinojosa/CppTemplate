#define MOST_SQUEEZED 8.0 // More would bring the steps back
#define MOST_SLOPE 40.0
#define MOST_SPREAD 10.0 // Texels; more puts dark specks on ground seen from the side
#define MOST_ASIDE 1.5 // Texels
#define MOST_REACH 16.0 // Texels around a spot that may be read, which have to stay inside its cascade
#define CASCADE_BLEND 0.12 // The share of each cascade's width over which the next one takes over
#define LAMP_NEAREST 0.05 // The same number as in LightShadows.cpp
#define SHADOW_RAYS 8 // A fixed number, as Windows browsers can't build the shader with a varying one
#define RAY_STEPS 4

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

// Smooth normals hide how steep flat triangles really are, so this takes whichever is steeper
float findSlope(float facing, float3 across, float3 down)
{
    const float smoothed = sqrt(1.0 - min(facing * facing, 1.0)) / facing;
    float flat = getSlope(across, down);
#ifdef IS_PAINTED
    flat = min(flat, smoothed * 1.5 + 1.0); // Its triangles are small, and light would leak in behind those that are edge-on
#endif
#if defined(IS_PAINTED) && defined(IS_PLAIN)
    return min(max(smoothed, flat), 5.0); // Its map is coarser, so more would let light through whole banks of sand
#else
    return min(max(smoothed, flat), MOST_SLOPE);
#endif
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

// The same every frame for each pixel, but different from its neighbours
float getPixelTurn(float2 pixel)
{
    return frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
}

// The sun's shadow on level ground, for what's too small and too many for its edge to show much, such as blades of grass
float sunShadowOnMany(float4 seenFromSun, float3 lightDir, float2 pixel)
{
    const float3 first = seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5;
    if (shadowsEnabled == 0 || shadowCount == 0 || first.z > 1.0)
    {
        return 0.0;
    }
    const float usable = 1.0 - 2.0 * MOST_REACH * shadowTexel;
    const float nearest = getOut(0, first.xy);
    int which = nearest >= usable && shadowCount > 1 ? 1 : 0;
    float far = which == 0 ? nearest : getOut(1, first.xy);
#ifdef HAS_CHOICES
    if (far >= usable && shadowCount > 2)
    {
        which = 2;
        far = getOut(2, first.xy);
    }
    if (far >= usable && shadowCount > 3)
    {
        which = 3;
        far = getOut(3, first.xy);
    }
#endif
    if (far >= usable)
    {
        return 0.0;
    }
    const float4 area = shadowAreas[which];
    const float slope = min(sqrt(max(1.0 - lightDir.y * lightDir.y, 0.0)) / max(lightDir.y, 1e-3), MOST_SLOPE);
    const float bias = shadowTexelDepth / area.x * (2.0 + 2.5 * slope);
    const float3 place = float3((first.xy - 0.5) * area.x + 0.5 + area.yz, first.z - bias);
    const float2 corner = float2(which % 2, which / 2);
    float hidden = 0.0;
#ifdef HAS_CHOICES
    if (grassHasSoftShadows != 0)
    {
        const float turn = getPixelTurn(pixel);
        for (int i = 0; i < 3; i++)
        {
            const float angle = (i + turn) * 2.0943951;
            hidden += (1.0 - isLit(place, float3(float2(cos(angle), sin(angle)) * 0.75 * shadowTexel, 0.0), corner)) / 3.0;
        }
    }
    else
#endif
    {
        hidden = 1.0 - isLit(place, 0.0, corner);
    }
    return which + 1 < shadowCount ? hidden : hidden * saturate((usable - far) / CASCADE_BLEND);
}

// Spread evenly over a disc of radius 1, turned for each pixel. All the way round, or shadows would lean to one side.
float2 getInDisc(int number, int count, float turn)
{
    const float angle = number * 2.39996323 + turn * 6.2831853;
    return float2(cos(angle), sin(angle)) * sqrt((number + 0.5) / count);
}

// How much of the sun's disc a spot sees, from rays followed through one cascade's depths towards points across it, so
// shadows are sharp where things touch and soften further from what casts them, as the sun is wide
float traceCascade(int which, float3 first, float3 firstAcross, float3 firstDown, float slope, float2 aside, float2 pixel)
{
    const float4 area = shadowAreas[which];
    const float3 place = float3((first.xy - 0.5) * area.x + 0.5 + area.yz, first.z);
    const float2 corner = float2(which % 2, which / 2);
    const float bias = shadowTexelDepth / area.x * (1.0 + 2.5 * slope);
    const float3 start = float3(place.xy + aside * shadowTexel, place.z - bias);
    const float spread = tan(sunSize);
    // In widths of the first cascade's texels, as far towards the sun as stays inside this cascade's margin
    const float sideways = MOST_REACH - MOST_ASIDE - 0.5 * MOST_SPREAD;
    const float furthest = max(min(sideways / max(spread * area.x, 1e-6), start.z / max(shadowTexelDepth, 1e-9)), 1.0);
    const float widest = furthest * spread * area.x * shadowTexel;
    const float turn = getPixelTurn(pixel);
    // A first look across the widest any ray goes, above the slope of the ground there: all lit or all hidden needs no more
    const float rise = slope * widest / shadowTexel * shadowTexelDepth / area.x;
    float hidden = 1.0 - isLit(start, 0.0, corner);
    for (int i = 0; i < 8; i++)
    {
        const float2 way = getInDisc(i, 8, turn);
        hidden += 1.0 - isLit(start, float3(way * widest, -rise * length(way)), corner);
    }
    if (hidden < 0.01 || hidden > 8.99)
    {
        return hidden < 0.01 ? 1.0 : 0.0;
    }
    // Each ray starts somewhere else in the pixel, so far edges don't turn into steps
    const float2 perPixel = abs(firstAcross.xy * area.x) + abs(firstDown.xy * area.x);
    const float pixelSpread = min(1.0, MOST_SPREAD * shadowTexel / max(max(perPixel.x, perPixel.y), 1e-7));
    float lit = 0.0;
    for (int ray = 0; ray < SHADOW_RAYS; ray++)
    {
        const float2 within = getInDisc(ray, SHADOW_RAYS, 1.0 - turn) * 0.5 * pixelSpread;
        // Never any deeper than the spot itself, or it would shade itself
        const float3 from = start + float3(within.x * firstAcross.xy * area.x + within.y * firstDown.xy * area.x, min(within.x * firstAcross.z + within.y * firstDown.z, 0.0));
        const float2 aim = getInDisc(ray, SHADOW_RAYS, turn) * spread * area.x * shadowTexel;
        // Something is met where the ray passes from in front of a surface to behind it between two steps
        float seen = 1.0;
        float before = 0.0;
        float litNow = 1.0;
        // Kept a loop rather than written out, which halves how long Windows browsers take to build the shader
        for (int step = 0; step < RAY_STEPS + min(softShadows, 0); step++)
        {
            const float along = (step + 0.5 + 0.5 * turn) / RAY_STEPS;
            const float gone = 1.0 + (furthest - 1.0) * along * along;
            const float2 side = aim * gone;
            litNow = isLit(from, float3(side, -gone * shadowTexelDepth), corner);
            const float litBefore = isLit(from, float3(side, -before * shadowTexelDepth), corner);
            seen *= 1.0 - saturate(litNow - litBefore);
            before = gone;
        }
        // Still behind something past the last step, which shades it from further away
        lit += seen * litNow;
    }
    return lit / SHADOW_RAYS;
}

// Where the sun's map has nothing, so capsules shade from it instead
bool isPastSunMap(float4 seenFromSun, float3 position)
{
#ifdef READS_PAGES
    if (pageLast >= 0)
    {
        return distance(position, pageEye) >= pageReach;
    }
#endif
    const float3 place = seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5;
    return shadowsEnabled == 0 || shadowCount == 0 || place.z > 1.0 || getOut(shadowCount - 1, place.xy) >= 1.0 - 2.0 * MOST_REACH * shadowTexel;
}


#ifdef IS_RAISED
static float3 raisedInMap; // How far across the sun's map a raised part is from the face below it
#endif

float sunShadow(float4 seenFromSun, float3 normal, float3 lightDir, float2 pixel)
{
    float3 place = seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5;
    const float3 across = ddx(place); // Every pixel has to ask for these, so before any of them leave
    const float3 down = ddy(place);
#ifdef IS_RAISED
    place += raisedInMap; // After those, as it jumps from one blade to the next
#endif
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
    const float slope = findSlope(facing, across, down);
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
    const float slope = findSlope(facing, across, down);
    // Away from the surface where sunlight only grazes it, as the foot of a steep part would shade what's just past it
    const float3 upright = abs(lightDir.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
    const float3 right = normalize(cross(upright, lightDir));
    const float2 aside = float2(dot(normal, right), dot(normal, cross(lightDir, right))) * MOST_ASIDE * saturate(slope * 0.25);
    float lit = softShadows != 0 ? traceCascade(which, place, across, down, slope, aside, pixel) : readCascade(which, place, across, down, slope, aside);
    const float blend = saturate((far - usable + CASCADE_BLEND) / CASCADE_BLEND);
    if (blend > 0.0)
    {
        // Past the last one it's all lit. Edges this far off are no wider than the map's texels, so they need no rays.
        const float next = which + 1 < shadowCount ? readCascade(which + 1, place, across, down, slope, aside) : 1.0;
        lit = lerp(lit, next, blend);
    }
    return 1.0 - lit;
#endif
}

// Shares traced shadows with the pixels beside and above or below in the same 2x2 block, where they're on the same
// surface, for more rays each. Leaving out the one across the corner keeps the block from showing as one.
float smoothInQuad(float value, float2 pixel, float depth)
{
    const float2 side = float2((uint(pixel.x) & 1u) == 0u ? 1.0 : -1.0, (uint(pixel.y) & 1u) == 0u ? 1.0 : -1.0);
    const float near = 0.03 * depth + 0.02;
    const float acrossWeight = abs(ddx(depth)) < near ? 1.0 : 0.0;
    const float downWeight = abs(ddy(depth)) < near ? 1.0 : 0.0;
    const float across = value + side.x * ddx(value);
    const float down = value + side.y * ddy(value);
    return (value + acrossWeight * across + downWeight * down) / (1.0 + acrossWeight + downWeight);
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
