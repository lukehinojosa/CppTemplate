// The sea past the grid, in rings that get wider the further out they are
cbuffer Settings : register(b0, space2)
{
#include "water_values.hlsli"
    int rings;
    float furthest; // Next to how far the grid goes
    float deepest; // Metres
    float4 beds[8]; // Straight pieces of riverbeds that it goes under, from where to where
    float4 bedHalves[8]; // Metres from their middle that those go
    int bedCount;
};
#include "water_corner.hlsli"
#include "water_swell.hlsli"

StructuredBuffer<float4> shown : register(t0, space0);
RWStructuredBuffer<WaterCorner> corners : register(u0, space1);

static const int FINE = 12; // Rings that begin as close together as cells
static const float GROWS = 1.3; // Each of those next to the one before
static const float GOES_ON = 0.4; // How far the water at the edge does, next to how far the grid goes

float3 readShown(int2 at)
{
    const int2 kept = clamp(at, 0, across - 1);
    return shown[kept.y * across + kept.x].xyz;
}

// Between the ones around it, counted in cells
float3 readBetween(float2 at)
{
    const float2 kept = clamp(at, 0.0, (float)(across - 1));
    const int2 low = (int2)floor(kept);
    const float2 share = kept - (float2)low;
    return lerp(lerp(readShown(low), readShown(low + int2(1, 0)), share.x), lerp(readShown(low + int2(0, 1)), readShown(low + 1), share.x), share.y);
}

// How far from the grid's middle a ring is, next to how far the grid goes: as close together as cells at first
float findWide(int ring, float reach)
{
    const float first = 1.0 + cell / reach * (pow(GROWS, (float)min(ring, FINE)) - 1.0) / (GROWS - 1.0);
    const float outwards = (float)max(ring - FINE, 0) / (rings - 1 - FINE);
    return first * pow(furthest / first, outwards * outwards * 0.4 + outwards * 0.6);
}

// The edge's water at a cell along it, evened out as far as rings are apart
float3 readEdge(float2 at, float2 along, float evened)
{
    float3 sum = 0.0;
    for (int i = -6; i <= 6; i++)
    {
        const float3 water = readBetween(at + along * (evened * i / 6.0));
        sum += float3(water.x, water.y > 0.0 ? water.y : -1000.0, water.z) * (7.0 - abs(i)) / 49.0;
    }
    return sum;
}

// How far under riverbeds it goes, as WaterSurface::findUnder() has it
float findUnder(float2 place, float apart)
{
    const float beside = clamp(apart, 0.5, 6.0);
    float under = 0.0;
    for (int i = 0; i < bedCount; i++)
    {
        const float2 along = beds[i].zw - beds[i].xy;
        const float share = saturate(dot(place - beds[i].xy, along) / max(dot(along, along), 0.0001));
        under = max(under, saturate(1.0 - (distance(place, beds[i].xy + along * share) - bedHalves[i].x - beside) / beside));
    }
    return 5.0 * under;
}

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    const int each = (int)id.x / (across * rings);
    if (each >= 4)
    {
        return;
    }
    const int inside = (int)id.x % (across * rings);
    const int ring = inside / across;
    const float reach = 0.5 * (across - 1) * cell;
    const float wide = findWide(ring, reach);
    const float apart = reach * (findWide(ring + 1, reach) - wide);
    // The same corners as the grid has where they meet
    const int aside = inside % across;
    const int last = across - 1;
    const int2 onSide = each == 0 ? int2(aside, 0) : each == 1 ? int2(last, aside) : each == 2 ? int2(last - aside, last) : int2(0, last - aside);
    const float2 onEdge = (float2)onSide / (float)last * 2.0 - 1.0;
    // The first ring has exactly the grid's numbers, or light would come through between them
    const float2 place = ring == 0 ? ((float2)onSide - 0.5 * (across - 1)) * cell : onEdge * reach * wide;

    float sum = 0.0;
    float2 climbs = 0.0;
    const float2 sideways = float2(-way.y, way.x);
    const float at = dot(place, way);
    const float beside = dot(place, sideways);
    for (int i = 0; i < 6; i++)
    {
        // Waves that corners are too far apart for would only flicker
        const float seen = waves[i].x * saturate(2.0 - apart * waves[i].y * 0.8);
        const float turn = waves[i].y * (at + SLANTS[i] * beside) - waves[i].z;
        sum += seen * cos(turn);
        climbs -= (way + sideways * SLANTS[i]) * (seen * waves[i].y * sin(turn));
    }
    const float2 bent = bendBigWave(beside);
    const float past = at + bent.x - bigWave.z;
    const float steep = exp(-abs(bigWave.y * past));
    const float hump = 2.0 * steep / (1.0 + steep * steep);
    sum += bigWave.x * bent.y * hump * hump;
    climbs -= way * (2.0 * bigWave.x * bent.y * bigWave.y * hump * hump * (1.0 - steep * steep) / (1.0 + steep * steep) * sign(past));

    // The edge's water goes straight on, so that a wave's crest does too
    const float2 near = clamp(place / cell + 0.5 * last, 0.0, (float)last);
    const float2 along = each % 2 == 0 ? float2(1.0, 0.0) : float2(0.0, 1.0);
    const float to = dot(near, along);
    const float evened = ring == 0 ? 0.0 : min(1.5 * apart / cell, min(to, last - to)); // Not past corners, where two sides meet
    const float3 water = readEdge(near, along, evened);
    const float before = max(to - 1.0, 0.0);
    const float after = min(to + 1.0, (float)last);
    const float3 left = readEdge(near + along * (before - to), along, evened);
    const float3 right = readEdge(near + along * (after - to), along, evened);
    const float2 inwards = (each == 0 || each == 3 ? 1.0 : -1.0) * (1.0 - along);
    const float3 behind = readBetween(near + inwards);
    const float slope = (right.x - left.x) / ((after - before) * cell);
    const float slopeOut = (behind.x - water.x) / cell / (1.0 + (wide - 1.0) * reach);
    const bool isMet = min(min(water.y, behind.y), min(left.y, right.y)) > 0.0;
    const float open = isMet ? smoothstep(0.0, 1.0, saturate((wide - 1.0) / GOES_ON)) : 1.0;
    const float looksDeep = isMet ? max(water.y, deepest * saturate(water.y / 0.4)) : deepest;
    const float height = ring == 0 ? readShown(onSide).x : lerp(water.x, sum, open) - findUnder(place, apart);
    corners[id.x] = makeCorner(float3(place.x, height, place.y), lerp(looksDeep, deepest, saturate((wide - 1.0) / 0.2)), lerp(along * slope + inwards * slopeOut, climbs, open), isMet ? saturate(water.z) * (1.0 - open) : 0.0, (float2)0.0, (float4)0.0, 1.0);
}
