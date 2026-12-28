// One part of what a surface is like, or of how it's shaded, for looking for mistakes. The numbers are those of SurfaceView.
#define SHOWS_NORMALS 1
#define SHOWS_COLORS 2
#define SHOWS_ROUGHNESS 3
#define SHOWS_METALNESS 4
#define SHOWS_SUN_SHADOWS 5
#define SHOWS_LAMP_SHADOWS 6
#define SHOWS_PATCHES 7
#define SHOWS_BOUNCED_LIGHT 8

#define NOTHING_THERE float3(0.16, 0.16, 0.17)

#ifdef HAS_RAYS
#include "patch.hlsli"
[[vk::binding(4, RAY_SPACE)]] StructuredBuffer<uint2> patchTable;
[[vk::binding(5, RAY_SPACE)]] StructuredBuffer<Patch> patches;
#include "patch_key.hlsli"
#include "patches.hlsli"
#endif

// From blue for the finest to red for the coarsest, as far apart as they can be next to each other
float3 getLevelColor(int level)
{
    const float3 colors[8] = { float3(0.20, 0.42, 0.95), float3(0.15, 0.75, 0.90), float3(0.15, 0.72, 0.42), float3(0.62, 0.80, 0.20),
                               float3(0.96, 0.82, 0.18), float3(0.96, 0.55, 0.14), float3(0.90, 0.24, 0.20), float3(0.80, 0.25, 0.70) };
    return colors[level & 7];
}

// Each of them a little lighter or darker, to tell them apart
float shadeCell(int2 cell)
{
    const uint mixed = ((uint)cell.x * 73856093u) ^ ((uint)cell.y * 19349663u);
    return 0.62 + 0.38 * ((mixed >> 5) % 8u) / 7.0;
}

// The finest cascade that covers a spot, from its place in the first one, or -1
int findCascade(float3 first)
{
    const float usable = 1.0 - 2.0 * MOST_REACH * shadowTexel;
    int which = -1;
    for (int i = MOST_CASCADES - 1; i >= 0; i--)
    {
        which = i < shadowCount && getOut(i, first.xy) < usable ? i : which;
    }
    return first.z > 1.0 ? -1 : which;
}

float3 showSunShadows(Surface surface, float4 seenFromSun)
{
    if (dot(surface.normal, normalize(sunDirection)) <= 0.0 || !any(sunColor > 0.0))
    {
        return NOTHING_THERE; // Its own shade, which needs no map
    }
#ifdef READS_PAGES
    if (pageLast >= 0)
    {
        const float3 seen = surface.position - pageEye;
        int level = getPageLevel(seen);
        findInPages(seen, level);
        return level > pageLast || length(seen) >= pageReach ? NOTHING_THERE : getLevelColor(level) * shadeCell((int2)floor(getPagePlace(seen, level).xy));
    }
#endif
    if (shadowsEnabled == 0)
    {
        return NOTHING_THERE;
    }
    const int cascade = findCascade(seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5);
    return cascade < 0 ? NOTHING_THERE : getLevelColor(cascade * 2);
}

float3 showLampShadows(Surface surface)
{
    int brightest = -1;
    float most = 1e-4;
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const Lamp each = getLamp(i);
        const float given = each.shadow >= 0 ? dot(lightFromLamp(surface, each), 0.333) : 0.0;
        brightest = given > most ? i : brightest;
        most = max(most, given);
    }
    if (brightest < 0)
    {
        return NOTHING_THERE;
    }
    const Lamp lamp = getLamp(brightest);
#ifdef READS_PAGES
    if (hasLampPages != 0)
    {
        const LampEye lens = getLampEye(lamp);
        const float3 from = surface.position - lamp.position;
        int face;
        const float3 seen = seeFromLamp(lens, from, face);
        int mip = getLampMip(max(seen.z, lens.nearest), lens.reach, surface.position - pageEye);
        findInLampPages(lens, from, mip);
        const float2 inside = seen.xy / (max(seen.z, 1e-6) * lens.reach) * 0.5 + 0.5;
        return mip >= LAMP_PAGE_MIPS ? NOTHING_THERE : getLevelColor(mip) * shadeCell((int2)(inside * getLampCells(mip)) + (face + lens.firstFace) * 31);
    }
#endif
    return getLevelColor(lamp.shadow);
}

#ifdef HAS_RAYS
// Which way the triangle itself faces, as that's what patches go by
float3 getFlatNormal(Surface surface)
{
    const float3 found = normalize(cross(ddx(surface.position), ddy(surface.position)));
    return dot(found, surface.toEye) < 0.0 ? -found : found;
}

float3 showPatch(float3 position, float3 flatNormal)
{
    const uint number = patchCell > 0.0 ? findPatch(position, flatNormal) : NO_PATCH;
    return number == NO_PATCH ? NOTHING_THERE : getLevelColor(getPatchLevel(position)) * shadeCell(int2(number, 0));
}

// Evenly from all around each spot, so that the edges between patches don't show
float3 showBouncedLight(float3 position, float3 normal, float3 flatNormal)
{
    if (patchCell <= 0.0)
    {
        return NOTHING_THERE;
    }
    float3 across;
    float3 along;
    findSides(flatNormal, across, along);
    const float size = getPatchSize(position);
    const uint own = findPatch(position, flatNormal);
    const bool isNearWall = own == NO_PATCH || isByWall(own);
    float3 light = 0.0;
    float found = 0.0;
    for (int i = 0; i < 16; i++)
    {
        const float2 away = (float2(i % 4, i / 4) + 0.5) * 0.5 - 1.0;
        const float3 place = position + (across * away.x + along * away.y) * size;
        const float3 facing = normalize(flatNormal + (across * away.x + along * away.y) * 0.4); // Curved things have steps otherwise
        const uint number = findPatch(place, facing);
        if (number != NO_PATCH && ((!isNearWall && !isByWall(number)) || isInSight(position, flatNormal, place, flatNormal, size)))
        {
            light += readPatch(number, normal);
            found += 1.0;
        }
    }
    if (found == 0.0 && own != NO_PATCH) // Right in a corner
    {
        light = readPatch(own, normal);
        found = 1.0;
    }
    return found > 0.0 ? toScreen(fitBrightness(light / found * exposure)) : NOTHING_THERE;
}
#endif

// The colour is as the screen has it
float3 showPart(Surface surface, float4 seenFromSun, float3 color)
{
    const float shape = 0.55 + 0.45 * surface.facingEye; // Or flat colours would hide what's what
    switch (shownPart)
    {
        case SHOWS_NORMALS:
            return surface.normal * 0.5 + 0.5;
        case SHOWS_COLORS:
            return color;
        case SHOWS_ROUGHNESS:
            return surface.roughness;
        case SHOWS_METALNESS:
            return shownMetalness;
        case SHOWS_SUN_SHADOWS:
            return showSunShadows(surface, seenFromSun) * shape;
        case SHOWS_LAMP_SHADOWS:
            return showLampShadows(surface) * shape;
#ifdef HAS_RAYS
        case SHOWS_PATCHES:
            return showPatch(surface.position, getFlatNormal(surface)) * shape;
        case SHOWS_BOUNCED_LIGHT:
            return showBouncedLight(surface.position, surface.normal, getFlatNormal(surface));
#endif
        default:
            return NOTHING_THERE * shape;
    }
}
