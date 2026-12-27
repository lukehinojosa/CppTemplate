// How thick the mist is in each cell of a grid in front of the eye, and how much light it sends on
#include "picture.hlsli"
#include "surface.hlsli"
#include "lights.hlsli"

Texture2D shadowMap : register(t0, space2);
SamplerComparisonState shadowMapSampler : register(s0, space2);
Texture2D lightShadowMap : register(t1, space2);
SamplerComparisonState lightShadowMapSampler : register(s1, space2);
Texture2D cloudNoise : register(t2, space2);
SamplerState cloudNoiseSampler : register(s2, space2);
Texture2D lastMap : register(t3, space2); // What this gave a frame ago
SamplerState lastMapSampler : register(s3, space2);

#ifdef HAS_PAGES
#define PAGE_TABLE_PLACE t5
#define PAGE_TABLE_SAMPLER s5
#endif

#define MOST_BANKS 16 // The same number as in Mist.h

cbuffer Uniforms : register(b0, space3)
{
    float4x4 lightViewProj;
    float3 viewPos;
    float exposure;
    int shadowsEnabled;
    float shadowTexel;
    float2 shadowSpace;
    float4 shadowAreas[MOST_CASCADES];
    int shadowCount;
    float lightShadowTexel;
    float2 mistShift; // From 0 to 1, different each frame
    float4 lightShadowPlace[MOST_LIGHT_SHADOWS];
    float4 cloudShadePlace;
    float4 cloudShadeLook;
#include "mist_values.hlsli"
    float3 mistCorner; // Towards the corner of what it sees, one metre ahead
    float mistSeed;
    float3 mistRight; // And from there to the other corners
    float mistPatches; // How uneven it is, from 0 to 1
    float3 mistUp;
    float mistForwards;
    float4 lastAcross; // As the mist's own, a frame ago. The last one's end is how much of that to keep.
    float4 lastUpward;
    float4 lastAhead;
    float3 lastEye;
    float mistFiner; // How many of its patterns there are in a metre
    float3 mistDrift; // Where the larger one has got to
    int mistBankCount;
    float3 mistSmallDrift;
    float mistLamps;
    float4 mistBankPlace[MOST_BANKS]; // And how thick it is
    float4 mistBankSize[MOST_BANKS]; // One over that, each way
#include "light_values.hlsli"
#ifdef HAS_PAGES
#include "page_values.hlsli"
#endif
};

#include "six.hlsli"
#include "lamps.hlsli"
#include "fog.hlsli"
#include "cloud_shade.hlsli"
#include "noise_block.hlsli"
#ifdef HAS_PAGES
#include "pages.hlsli"
#include "lamp_pages.hlsli"
#endif

#define LAMP_NEAREST 0.05 // The same number as in LightShadows.cpp
#define SMALLER 3.1 // How much finer the second look at the noise is
#define AWAY 0.16 // How much of the sun's light fog sends on, as in Sky.cpp
#define TOWARDS 0.32
#define NEW_LOOKS 8 // For cells just come into view, which have no earlier frames to add to

float3 toMistPlace(float2 place, float depth)
{
    return mistEye + (mistCorner + mistRight * place.x + mistUp * place.y) * depth;
}

// From 0 for clear to about 2 for twice as thick, with 1 being usual
float getUnevenness(float3 place, float cell, out float lumps)
{
    // Cut through at a tilt, so that its copies don't line up
    const float3 at = float3(place.x * 0.96 + place.z * 0.28, place.z * 0.96 - place.x * 0.28, place.y * 1.9 + place.x * 0.17);
    const float wide = readNoise(at * mistFiner + mistDrift).r;
    const float fine = readNoise(at.yxz * (mistFiner * SMALLER) + mistSmallDrift).r;
    const float seen = saturate(2.0 - cell * mistFiner * SMALLER * 12.0); // None too small for the cells to hold
    lumps = wide * 0.68 + lerp(0.5, fine, seen) * 0.32;
    return lerp(1.0, saturate((lumps - 0.33) * 3.0) * 2.0, mistPatches);
}

float getThickness(float3 place, float cell)
{
    float lumps;
    const float uneven = getUnevenness(place, cell, lumps);
    float thickness = fogThickness * exp(-max((place.y - fogFloor) * fogThinning, -4.0)) * uneven;
    for (int i = 0; i < MOST_BANKS && i < mistBankCount; i++)
    {
        const float3 inside = (place - mistBankPlace[i].xyz) * mistBankSize[i].xyz;
        const float out_ = dot(inside, inside);
        if (out_ < 2.0)
        {
            thickness += mistBankPlace[i].w * saturate((1.0 - sqrt(out_) + (lumps - 0.5) * 1.6 * mistPatches) * 2.2);
        }
    }
    return thickness;
}

// Looks its shadow up in one place with no way out before it, as Windows browsers crash on anything else
float getSunLit(float3 place)
{
#ifdef HAS_PAGES
    if (shadowsEnabled != 0 && pageLast >= 0)
    {
        // Air has no page of its own, so this starts from where there's always one
        return isPageLit(place - pageEye, min(max(getPageLevel(place - pageEye), 7), pageLast), 0.0);
    }
#endif
    const float4 seen = mul(float4(place, 1.0), lightViewProj);
    const float3 first = seen.xyz / seen.w * 0.5 + 0.5;
    const bool isShaded = shadowsEnabled != 0 && first.z <= 1.0;
    float3 found = -1.0; // In the finest one that has it
    for (int i = MOST_CASCADES - 1; i >= 0; i--)
    {
        const float2 at = (first.xy - 0.5) * shadowAreas[i].x + 0.5 + shadowAreas[i].yz;
        const float2 over = abs(at - 0.5);
        if (isShaded && i < shadowCount && max(over.x, over.y) < 0.5 - 2.0 * shadowTexel)
        {
            found = float3((float2(i % 2, i / 2) + at) * shadowSpace, first.z);
        }
    }
    const float lit = shadowMap.SampleCmpLevelZero(shadowMapSampler, max(found.xy, 0.0), found.z);
    return found.x < 0.0 ? 1.0 : lit;
}

float getLampLit(float3 place, Lamp lamp)
{
#ifdef HAS_PAGES
    if (hasLampPages != 0)
    {
        return isLampLit(getLampEye(lamp), place - lamp.position, LAMP_PAGE_MIPS - 1, 0.0); // There's always one of these
    }
#endif
    const float4 home = lightShadowPlace[lamp.shadow];
    const float3 from = place - lamp.position;
    float3 seen;
    float2 corner = home.xy;
    if (lamp.kind == LIGHT_POINT || lamp.kind == LIGHT_TUBE)
    {
        int face;
        seen = findInSix(from, face);
        corner += home.z * float2(face % 3, face / 3);
    }
    else
    {
        const float3 upright = abs(lamp.aim.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
        const float3 right = normalize(cross(lamp.aim, upright));
        seen = float3(dot(from, right), dot(from, cross(right, lamp.aim)), dot(from, lamp.aim));
    }
    const float2 inside = seen.xy / (max(seen.z, LAMP_NEAREST) * home.w) * 0.5 + 0.5;
    const bool isOutside = seen.z <= LAMP_NEAREST || any(inside < 0.0) || any(inside > 1.0);
    const float depth = lamp.range / (lamp.range - LAMP_NEAREST) * (1.0 - LAMP_NEAREST / max(seen.z, LAMP_NEAREST));
    const float lit = lightShadowMap.SampleCmpLevelZero(lightShadowMapSampler, clamp(corner + inside * home.z, corner + lightShadowTexel, corner + home.z - lightShadowTexel), depth);
    return isOutside ? 1.0 : lit;
}

// How much of the light going one way is sent on in another, next to the same every way
float sendOn(float along, float forwards)
{
    const float narrow = rsqrt(max(1.0 + forwards * forwards - 2.0 * forwards * along, 1e-4));
    return (1.0 - forwards * forwards) * narrow * narrow * narrow;
}

float3 lightFromLamp(float3 place, float3 seenAlong, float cell, Lamp lamp)
{
    float3 toLamp = lamp.position - place;
    if (lamp.kind == LIGHT_TUBE || lamp.kind == LIGHT_PANEL)
    {
        toLamp += lamp.side.xyz * clamp(-dot(toLamp, lamp.side.xyz) / max(dot(lamp.side.xyz, lamp.side.xyz), 1e-6), -1.0, 1.0);
    }
    const float distanceSquared = dot(toLamp, toLamp);
    const float part = distanceSquared / (lamp.range * lamp.range);
    const float window = saturate(1.0 - part * part);
    // A cell right by a lamp is as bright as its middle rather than as the bulb
    float amount = window * window / (distanceSquared + max(cell * cell * 0.3, max(lamp.size * lamp.size, 0.01)));
    const float3 towards = toLamp * rsqrt(max(distanceSquared, 1e-6));
    if (lamp.kind == LIGHT_SPOT)
    {
        const float cone = saturate((dot(-towards, lamp.aim) - lamp.side.x) * lamp.side.y);
        amount *= cone * cone;
    }
    else if (lamp.kind == LIGHT_PANEL)
    {
        amount *= saturate(-dot(towards, lamp.aim));
    }
    if (amount > 0.0 && lamp.shadow >= 0)
    {
        amount *= getLampLit(place, lamp);
    }
    return lamp.color * (amount * sendOn(dot(-towards, seenAlong), mistForwards) * 0.25);
}

float3 getLampLight(float3 place, float3 seenAlong, float cell)
{
    float3 light = 0.0;
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        light += lightFromLamp(place, seenAlong, cell, getLamp(i));
    }
    return light * (exposure * mistLamps);
}

// The colour even fog has this way, less what the sun would add where something is in its way
float3 getSkyLight(float3 way, float lit)
{
    const float3 sunDir = normalize(sunDirection);
    const float level = sqrt(dot(way, way) * dot(sunDir.xz, sunDir.xz));
    const float facing = level > 0.0001 ? saturate(dot(way.xz, sunDir.xz) / level) : 0.0;
    const float nearSun = saturate(dot(normalize(way), sunDir));
    const float3 around = max((ambientCube[0] + ambientCube[1] + ambientCube[2] + ambientCube[3] + ambientCube[4] + ambientCube[5]).rgb / 6.0, 1e-4);
    const float3 shaded = around / (around + sunColor * lerp(AWAY, TOWARDS, facing));
    return lerp(fogColor, fogSunColor, facing) * lerp(shaded, 1.0, lit) + fogGlow * (pow(nearSun, 12.0) * lit);
}

float4 readLastAt(float2 place, float slice)
{
    const float2 corner = float2(fmod(slice, mistTile.z), floor(slice / mistTile.z));
    return lastMap.SampleLevel(lastMapSampler, (corner + clamp(place, mistTile.xy * 0.5, 1.0 - mistTile.xy * 0.5)) / mistTile.zw, 0.0);
}

// What was at a place a frame ago, or under 0 where that wasn't in the grid
float4 readLast(float3 place)
{
    const float3 way = place - lastEye;
    const float depth = dot(way, lastAhead.xyz);
    const float2 there = 0.5 + 0.5 * float2(dot(way, lastAcross.xyz), dot(way, lastUpward.xyz)) / max(depth, 1e-4);
    if (depth <= 0.0 || depth * lastAcross.w > 1.0 || any(there < 0.0) || any(there > 1.0))
    {
        return -1.0;
    }
    const float at = clamp(sqrt(depth * lastAcross.w) * mistUpward.w - 0.5, 0.0, mistUpward.w - 1.0);
    const float before = floor(at);
    return lerp(readLastAt(there, before), readLastAt(there, min(before + 1.0, mistUpward.w - 1.0)), at - before);
}

// Mostly near the middle, and up to a whole cell off, so that each cell blends into the next
float spreadOut(float even)
{
    const float side = even * 2.0 - 1.0;
    return (1.0 - sqrt(1.0 - abs(side))) * sign(side);
}

// Somewhere in a cell, or a little outside it
float3 findPlace(float2 inside, float slice, float3 even, out float depth)
{
    const float2 place = (inside + 0.5 + float2(spreadOut(even.x), spreadOut(even.y))) * mistTile.xy;
    const float part = max(slice + 0.5 + spreadOut(even.z), 0.0) / mistUpward.w;
    depth = max(part * part / mistAcross.w, 0.01);
    return toMistPlace(place, depth);
}

float4 lookInto(float2 inside, float slice, float3 even, bool isNew)
{
    float depth;
    const float3 there = findPlace(inside, slice, even, depth);
    const float3 way = there - mistEye;
    // As deep as it is high, or nearly, so that lamps don't flare in a cell that only now and then lands beside one
    const float deep = 2.0 * sqrt(depth / mistAcross.w) / mistUpward.w;
    const float cell = length(mistUp) * mistTile.y * depth;
    const float thickness = getThickness(there, cell);
    float sunLit = getSunLit(there);
    if (isNew)
    {
        // Shade has the sharpest edges, so it's what most needs more than one look
        for (int i = 1; i < NEW_LOOKS; i++)
        {
            float unused;
            sunLit += getSunLit(findPlace(inside, slice, frac(even + i * float3(0.75487767, 0.56984029, 0.61803399)), unused));
        }
        sunLit /= NEW_LOOKS;
    }
    const float3 light = getSkyLight(way, any(sunColor > 0.0) ? sunLit * getCloudShade(there) : 1.0) + getLampLight(there, -normalize(way), max(cell, deep));
    return float4(light * thickness, thickness);
}

float4 main(PictureVertex input) : SV_Target0
{
    const float2 pixel = floor(input.place * mistTile.zw / mistTile.xy);
    const float2 tile = floor(pixel * mistTile.xy + 0.0001);
    const float2 inside = pixel - tile / mistTile.xy;
    const float slice = tile.y * mistTile.z + tile.x;
    const float middle = (slice + 0.5) / mistUpward.w;
    const float4 last = readLast(toMistPlace((inside + 0.5) * mistTile.xy, middle * middle / mistAcross.w));
    const float kept = last.a < 0.0 ? 0.0 : lastAhead.w;
    // A different place in each cell every frame, which add up to all of it
    const float3 even = float3(mistShift, frac(52.9829189 * frac(dot(inside, float2(0.06711056, 0.00583715))) + mistSeed));
    return lerp(lookInto(inside, slice, even, kept <= 0.0), last, kept);
}
