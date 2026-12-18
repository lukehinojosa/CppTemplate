#include "picture.hlsli"
#include "colors.hlsli"

// The same picture of what rays from the ears find as Tracer.cpp in libs/acoustics fills in, which explains it. The two
// have to agree.
#ifdef HAS_RAYS
#define MOST_SOURCES 8
#define MATERIALS 8
#define MOST_REPEATS 3
#define LONG_ENOUGH 8.5
#define FURTHEST_SOUND 1000.0
#define OFF_SURFACE 0.002
#define NEAREST_SQUARED 0.25

cbuffer Uniforms : register(b0, space3)
{
    float4 soundSources[MOST_SOURCES];
    float4 materials[MATERIALS]; // What each gives back of a sound, then how rough it is
    float3 ears;
    float soundRays;
    float soundBounces;
    float sourceCount;
    float soundSeed;
    float soundPad;
};

#include "chance.hlsli"
#include "rays.hlsli"

float3 findDirection(uint ray)
{
    uint state = startChance(uint2((uint)soundSeed, 3), 5);
    const float2 shift = getChances(state);
    const float y = 1.0 - 2.0 * ((float)ray + shift.x) / soundRays;
    const float angle = frac((float)ray * 0.618034 + shift.y) * 6.28318531;
    const float flat = sqrt(max(1.0 - y * y, 0.0));
    return normalize(float3(cos(angle) * flat, y, sin(angle) * flat));
}

bool isHidden(float3 from, float3 to)
{
    const float3 way = to - from;
    const float away = length(way);
    return away > OFF_SURFACE * 2.0 && isBlocked(from, way / away, away - OFF_SURFACE);
}

// What a source sends by way of this spot
float4 hearFrom(Flat met, uint source, float travelled, float3 energy, bool isMirror)
{
    const float3 toSource = soundSources[source].xyz - met.position;
    const float away = length(toSource);
    const float facing = dot(met.normal, toSource) / max(away, OFF_SURFACE);
    if (facing <= 0.0 || isHidden(met.position + met.normal * OFF_SURFACE, soundSources[source].xyz))
    {
        return 0.0;
    }
    const float share = 4.0 / soundRays * (isMirror ? materials[met.marks].w : 1.0);
    return float4(travelled + away, energy * (share * facing / max(away * away, NEAREST_SQUARED)));
}

// Where a source seems to be in the mirrors the ray met, or how loud it is there
float4 findMirror(Flat chain[MOST_REPEATS], uint count, uint source, bool isLoudness)
{
    const float3 position = soundSources[source].xyz;
    float3 image = position;
    for (uint i = count; i > 0; i--)
    {
        const float before = dot(image - chain[i - 1].position, chain[i - 1].normal);
        if (before <= OFF_SURFACE)
        {
            return 0.0;
        }
        image -= chain[i - 1].normal * (2.0 * before);
    }
    const float path = distance(image, ears);
    float3 from = ears;
    float3 direction = (image - ears) / path;
    float left = path;
    float3 energy = 1.0;
    for (uint wall = 0; wall < count; wall++)
    {
        const Flat seen = findFlat(from, direction, left);
        if (!seen.isSolid || dot(seen.normal, chain[wall].normal) <= 0.999 ||
            abs(dot(seen.position - chain[wall].position, chain[wall].normal)) >= 0.01)
        {
            return 0.0;
        }
        const float4 feel = materials[seen.marks];
        energy *= feel.rgb * (1.0 - feel.w);
        left = max(left - seen.distance, 0.0);
        from = seen.position + seen.normal * OFF_SURFACE;
        direction = normalize(reflect(direction, seen.normal));
    }
    if (isHidden(from, position))
    {
        return 0.0;
    }
    return isLoudness ? float4(path, energy / max(path * path, NEAREST_SQUARED)) : float4(image, 1.0);
}

float4 findSpot(uint ray, uint row)
{
    const uint bounces = (uint)soundBounces;
    const uint sources = (uint)sourceCount;
    const bool isMirrorRow = row >= bounces * (1 + sources);
    const uint mirrorRow = row - bounces * (1 + sources);
    const uint pair = mirrorRow / 2;
    const uint wanted = isMirrorRow ? pair % MOST_REPEATS : row % bounces;
    Flat chain[MOST_REPEATS];
    bool isMirror = true; // Until it bounces off at random
    uint chance = startChance(uint2(ray, (uint)soundSeed), 11);
    float3 from = ears;
    float3 direction = findDirection(ray);
    float3 energy = 1.0;
    float travelled = 0.0;
    for (uint bounce = 0; bounce <= wanted; bounce++)
    {
        const Flat met = findFlat(from, direction, FURTHEST_SOUND);
        if (!met.isSolid)
        {
            return bounce == wanted && row < bounces ? float4(-1.0, 0.0, 0.0, 0.0) : 0.0;
        }
        travelled += met.distance;
        energy *= materials[met.marks].rgb;
        isMirror = isMirror && bounce < MOST_REPEATS && (bounce == 0 || met.distance >= LONG_ENOUGH);
        if (isMirror)
        {
            chain[bounce] = met;
        }
        if (bounce == wanted)
        {
            if (isMirrorRow)
            {
                return isMirror ? findMirror(chain, bounce + 1, pair / MOST_REPEATS, mirrorRow % 2 == 1) : 0.0;
            }
            return row < bounces ? float4(travelled, energy) : hearFrom(met, row / bounces - 1, travelled, energy, isMirror);
        }
        from = met.position + met.normal * OFF_SURFACE;
        const float3 scattered = pickAround(met.normal, getChances(chance));
        const bool isScattered = getChance(chance) < materials[met.marks].w;
        isMirror = isMirror && !isScattered;
        direction = isScattered ? scattered : normalize(reflect(direction, met.normal));
    }
    return 0.0;
}
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const uint2 spot = (uint2)input.clipPosition.xy;
    if (spot.x >= (uint)soundRays || spot.y >= (uint)(soundBounces * (1.0 + sourceCount) + sourceCount * MOST_REPEATS * 2.0))
    {
        return 0.0;
    }
    return findSpot(spot.x, spot.y);
#else
    return 0.0;
#endif
}
