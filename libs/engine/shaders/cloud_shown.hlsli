// Puts clouds over the sky, and over anything behind them with HAS_DEPTH: flat ones, or with IS_PICTURED the ones in a picture.
// With IS_EVERY_WAY it's always the picture of every way, and nothing solid is in them, which is quicker.
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D texture1 : register(t1, space2);
SamplerState texture1Sampler : register(s1, space2);
Texture2D mistMap : register(t5, space2);
SamplerState mistMapSampler : register(s5, space2);
#define cloudMap texture0
#define cloudMapSampler texture0Sampler
#define cloudNoise texture1
#define cloudNoiseSampler texture1Sampler
#ifdef IS_PICTURED
#define CLOSE 1.0 // Kilometres
#define NOWHERE 1e6 // As far off as something that isn't there
Texture2D texture2 : register(t2, space2); // Of this view, or of every way as it was
SamplerState texture2Sampler : register(s2, space2);
Texture2D nextMap : register(t3, space2); // How far off they are, or every way as it was later
SamplerState nextMapSampler : register(s3, space2);
#ifndef IS_EVERY_WAY
Texture2D solidMap : register(t4, space2); // How far off solid things are, as the graphics card stores it
SamplerState solidMapSampler : register(s4, space2);
#endif
#define shownMap texture2
#define shownMapSampler texture2Sampler
#endif

cbuffer Uniforms : register(b0, space3)
{
#include "cloud_values.hlsli"
    float3 sunDirection;
    int isUnbounded;
    float3 eye;
    float exposure;
#include "fog_values.hlsli"
#include "mist_values.hlsli"
    float4 shownShare; // How much of them to show, as the first number, then kilometres within which so many of the lowest layers are left out
#ifdef IS_PICTURED
    float4 shownPlace; // The corner of the view in pixels, then one over its size
    float3 shownMoved; // How far the eye has gone past the clouds since the first picture of every way
    float shownPart; // How far it is from that to the next
    float3 nextMoved;
    float isEveryWay;
    float2 solidTexel; // Of that picture
    int shownSlice; // 0 for all of it, or with solidMap, 1 for what's in front of solid things there and 2 for the rest
    float areFaces; // Whether the pictures of every way are as in cloud_faces.hlsli
    float2 farSize; // Of the picture of distances
    float2 farPad;
#endif
};

#include "fog.hlsli"
#include "mist.hlsli"
#include "clouds.hlsli"
#include "cloud_sky.hlsli"
#include "cloud_faces.hlsli"

struct Shown
{
    float4 color : SV_Target0;
#ifdef HAS_DEPTH
    float depth : SV_Depth;
#endif
};

#ifdef IS_PICTURED
// How far off the nearest layer is this way, when nothing has measured it
float findLayer(float3 dir)
{
    for (int i = 0; i < 4; i++)
    {
        const int which = getNext(i, dir.y);
        float near;
        float far;
        if (which < cloudCount && cloudSpans[which].z > 0.0 && findSpan(dir.y, cloudSpans[which].x, cloudSpans[which].x + cloudSpans[which].y, near, far))
        {
            return near + min((far - near) * 0.4, cloudSpans[which].y);
        }
    }
    return 0.0;
}

float2 findInPicture(float3 dir)
{
    return areFaces > 0.0 ? toFacePlace(dir) : toKeptPlace(normalize(dir));
}

float4 readKept(float3 dir, float distance)
{
    if (distance <= 0.0)
    {
        return 0.0; // There are none this way, and what's in the pictures is from lower down or higher up
    }
    const float far = max(distance, 1.0);
    const float4 first = shownMap.SampleLevel(shownMapSampler, findInPicture(dir * far + shownMoved), 0.0);
    const float4 next = nextMap.SampleLevel(nextMapSampler, findInPicture(dir * far + nextMoved), 0.0);
    return lerp(first, next, shownPart);
}

#ifndef IS_EVERY_WAY
// Distances to clouds. Where some places have none, it's only from those that do.
float3 readFar(float2 place)
{
    const float2 at = place * farSize - 0.5;
    const float2 corner = floor(at);
    const float2 part = at - corner;
    float3 total = 0.0;
    float all = 0.0;
    for (int i = 0; i < 4; i++)
    {
        const float2 beside = float2(i % 2, i / 2);
        const float3 found = nextMap.SampleLevel(nextMapSampler, (corner + beside + 0.5) / farSize, 0.0).rgb;
        const float2 shares = lerp(1.0 - part, part, beside);
        const float share = found.r > 0.0 ? shares.x * shares.y + 0.001 : 0.0;
        total += found * share;
        all += share;
    }
    return all > 0.0 ? total / all : 0.0;
}

float4 readPicture(float3 dir, float2 pixel, out float3 distance)
{
    if (isEveryWay > 0.0)
    {
        distance = findLayer(dir);
        return readKept(dir, distance.x);
    }
    const float2 place = (pixel - shownPlace.xy) * shownPlace.zw;
    distance = readFar(place);
    return shownMap.SampleLevel(shownMapSampler, place, 0.0);
}

// How much of what's seen is nearer than this
float getShareBefore(float at, float3 distance)
{
    return at < distance.x ? 0.5 * saturate((at - distance.y) / max(distance.x - distance.y, 1e-4)) : 0.5 + 0.5 * saturate((at - distance.x) / max(distance.z - distance.x, 1e-4));
}

// The nearest and furthest solid things round a pixel, in kilometres, then the furthest that isn't just sky
float3 findSolids(float3 dir, float2 pixel)
{
    const float2 place = (pixel - shownPlace.xy) * shownPlace.zw;
    float nearest = 1.0;
    float2 furthest = 0.0;
    for (int i = 0; i < 9; i++)
    {
        const float stored = solidMap.SampleLevel(solidMapSampler, place + float2(i % 3 - 1, i / 3 - 1) * solidTexel, 0.0).r;
        nearest = min(nearest, stored);
        furthest = max(furthest, float2(stored, stored < 1.0 ? stored : 0.0));
    }
    const float3 metres = cloudToDepth.x / max(cloudToDepth.y - float3(nearest, furthest), 1e-9) / max(dot(dir, cloudForward), 0.001);
    return float3(nearest < 1.0 ? metres.x * 0.001 : NOWHERE, furthest.x < 1.0 ? metres.y * 0.001 : NOWHERE, metres.z * 0.001);
}

// Takes one side of the solid things there out of the cloud, and gives how far off to draw it
float4 slice(float4 found, float3 dir, float2 pixel, float3 distance, out float at)
{
    const float3 solids = findSolids(dir, pixel);
    if (solids.x >= NOWHERE && distance.y < CLOSE)
    {
        // Something too thin for that picture can still be here, so it goes behind the cloud a half at a time
        const float share = shownSlice == 1 ? 0.5 : 0.5 / (1.0 - 0.5 * found.a);
        at = shownSlice == 1 ? (distance.x + distance.y) * 0.5 : (distance.x + distance.z) * 0.5;
        return found * share;
    }
    const float front = solids.x < NOWHERE ? found.a * getShareBefore(solids.x, distance) : 0.0;
    if (shownSlice == 1)
    {
        at = min(distance.x, solids.x * 0.97);
        return found * (front / found.a);
    }
    const float all = solids.y < NOWHERE ? found.a * getShareBefore(solids.y, distance) : found.a;
    const float behind = saturate((all - front) / max(1.0 - front, 0.001));
    const float edge = solids.y < NOWHERE ? solids.y * 0.97 : max(distance.x, solids.z * 1.03);
    at = solids.x < NOWHERE ? edge : distance.x;
    return found * (behind / found.a);
}
#endif
#endif

Shown main(float3 viewDirection : TEXCOORD0, float4 pixel : SV_Position)
{
    const float3 dir = normalize(viewDirection);
    float distance;
#if defined(IS_EVERY_WAY)
    distance = findLayer(dir);
    const float4 found = readKept(dir, distance);
#elif defined(IS_PICTURED)
    float3 distances;
    float4 found = readPicture(dir, pixel.xy, distances);
    distance = distances.x;
    if (shownSlice > 0 && found.a >= 0.002)
    {
        found = slice(found, dir, pixel.xy, distances, distance);
    }
#else
    const float4 found = seeSheets(dir, shownShare.yz, distance);
#endif
    if (found.a < 0.002)
    {
        discard;
    }
    const float3 seen = found.rgb / found.a;
    const float4 fitted = float4((isUnbounded != 0 ? seen : fitBrightness(seen)) * found.a, found.a);
    const float4 misted = swapForMist(fitted, eye, dir, distance * 1000.0);
    const float noise = frac(52.9829189 * frac(dot(pixel.xy, float2(0.06711056, 0.00583715)))) - 0.5;
    const float3 color = toScreen(misted.rgb / max(misted.a, 1e-5)) + noise / 255.0;
    Shown shown;
    shown.color = float4(color * misted.a, misted.a) * shownShare.x;
#ifdef HAS_DEPTH
    shown.depth = toStoredDepth(dir, distance);
#endif
    return shown;
}
