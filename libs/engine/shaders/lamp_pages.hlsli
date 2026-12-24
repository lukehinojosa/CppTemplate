// Looks things up in lamps' pages. Places here are from the lamp, in metres. Needs six.hlsli and pages.hlsli before it.
#include "lamp_sizes.hlsli"

#define LAMP_FACES 6
#define LAMP_ROWS 64 // Of the table, for each way a lamp looks
#define PAST_BULB 1.5 // The same number as in ShadowLamp.h
#define NOTHING_MET 1e6

// How a lamp's shadow map sees
struct LampEye
{
    float3 right;
    float3 up;
    float3 ahead;
    float reach;
    float nearest;
    float range;
    int firstFace;
    bool isSix;
};

LampEye getLampEye(Lamp lamp)
{
    LampEye lens;
    const float3 upright = abs(lamp.aim.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
    lens.ahead = lamp.aim;
    lens.right = normalize(cross(lamp.aim, upright));
    lens.up = cross(lens.right, lamp.aim);
    lens.reach = lampPageReach[lamp.shadow / 4][lamp.shadow % 4];
    lens.nearest = clamp(lamp.size * PAST_BULB, 0.05, max(lamp.range * 0.5, 0.05));
    lens.range = lamp.range;
    lens.firstFace = lamp.shadow * LAMP_FACES;
    lens.isSix = lamp.kind == LIGHT_POINT || lamp.kind == LIGHT_TUBE;
    return lens;
}

float3 seeFromLamp(LampEye lens, float3 from, out int face)
{
    face = 0;
    if (lens.isSix)
    {
        return findInSix(from, face);
    }
    return float3(dot(from, lens.right), dot(from, lens.up), dot(from, lens.ahead));
}

// Where a spot is in the pool in texels, and how far ahead. The mip may end up a coarser one, or past the last when no page has it.
float3 findInLampPages(LampEye lens, float3 from, inout int mip)
{
    int face;
    const float3 seen = seeFromLamp(lens, from, face);
    const float2 inside = seen.xy / (max(seen.z, 1e-6) * lens.reach) * 0.5 + 0.5;
    if (seen.z <= lens.nearest || any(inside < 0.0) || any(inside >= 1.0))
    {
        mip = LAMP_PAGE_MIPS;
        return float3(0.0, 0.0, seen.z);
    }
    face += lens.firstFace;
    const int2 corner = int2(face % 32 * LAMP_PAGE_CELLS, PAGE_CELLS + face / 32 * LAMP_ROWS + LAMP_ROWS);
    for (int i = 0; i < 2 && mip < LAMP_PAGE_MIPS; i++)
    {
        const float2 place = inside * getLampCells(mip);
        const int2 cell = corner + int2(0, -(getLampCells(mip) * 2)) + (int2)place;
        const float4 entry = pageTable.Load(int3(cell, 0));
        const int up = (int)(entry.b * 255.0 + 0.5);
        if (up == 0)
        {
            return float3(floor(entry.rg * 255.0 + 0.5) * PAGE_TEXELS + PAGE_BORDER + frac(place) * PAGE_INSIDE, seen.z);
        }
        mip += up;
    }
    mip = LAMP_PAGE_MIPS;
    return float3(0.0, 0.0, seen.z);
}

float toLampDepth(LampEye lens, float ahead)
{
    return lens.range / (lens.range - lens.nearest) * (1.0 - lens.nearest / max(ahead, lens.nearest));
}

// How far from the lamp the first thing in this direction is
float getLampHit(LampEye lens, float3 from, inout int mip)
{
    const float3 found = findInLampPages(lens, from, mip);
    if (mip >= LAMP_PAGE_MIPS)
    {
        return NOTHING_MET;
    }
    const float stored = shadowMap.Load(int3(found.xy, 0)).r;
    const float ahead = lens.nearest / max(1.0 - stored * (lens.range - lens.nearest) / lens.range, 1e-6);
    return stored >= 1.0 ? NOTHING_MET : ahead * length(from) / found.z;
}

// How lit a spot is by one place in the lamp's middle. The slack is how much nearer to the lamp it counts as.
float isLampLit(LampEye lens, float3 from, int mip, float slack)
{
    const float3 found = findInLampPages(lens, from, mip);
    if (mip >= LAMP_PAGE_MIPS)
    {
        return 1.0;
    }
    return shadowMap.SampleCmpLevelZero(shadowMapSampler, found.xy * pageShare / PAGE_TEXELS, toLampDepth(lens, found.z - slack));
}

// For what's too small for its edges to show, such as blades of grass
float lampShadowOnMany(float3 position, Lamp lamp)
{
    const LampEye lens = getLampEye(lamp);
    const float3 from = position - lamp.position;
    int face;
    const float ahead = seeFromLamp(lens, from, face).z;
    const int mip = min(getLampMip(max(ahead, lens.nearest), lens.reach, position - pageEye) + 1, LAMP_PAGE_MIPS - 1);
    return isLampLit(lens, from, mip, 3.0 * getLampTexel(mip, lens.reach, ahead));
}
