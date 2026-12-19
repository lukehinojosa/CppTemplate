// Puts clouds over the sky, and over anything behind them with HAS_DEPTH: flat ones, or with IS_PICTURED the ones in a picture
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D texture1 : register(t1, space2);
SamplerState texture1Sampler : register(s1, space2);
#define cloudMap texture0
#define cloudMapSampler texture0Sampler
#define cloudNoise texture1
#define cloudNoiseSampler texture1Sampler
#ifdef IS_PICTURED
Texture2D texture2 : register(t2, space2); // Of this view, or of every way as it was
SamplerState texture2Sampler : register(s2, space2);
Texture2D nextMap : register(t3, space2); // How far off they are, or every way as it was later
SamplerState nextMapSampler : register(s3, space2);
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
#ifdef IS_PICTURED
    float4 shownPlace; // The corner of the view in pixels, then one over its size
    float3 shownMoved; // How far the eye has gone past the clouds since the first picture of every way
    float shownPart; // How far it is from that to the next
    float3 nextMoved;
    float isEveryWay;
#endif
};

#include "fog.hlsli"
#include "clouds.hlsli"
#include "cloud_sky.hlsli"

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

float4 readPicture(float3 dir, float2 pixel, out float distance)
{
    if (isEveryWay > 0.0)
    {
        distance = findLayer(dir);
        const float far = max(distance, 1.0);
        const float4 first = shownMap.SampleLevel(shownMapSampler, toKeptPlace(normalize(dir * far + shownMoved)), 0.0);
        const float4 next = nextMap.SampleLevel(nextMapSampler, toKeptPlace(normalize(dir * far + nextMoved)), 0.0);
        return lerp(first, next, shownPart);
    }
    const float2 place = (pixel - shownPlace.xy) * shownPlace.zw;
    distance = nextMap.SampleLevel(nextMapSampler, place, 0.0).r;
    return shownMap.SampleLevel(shownMapSampler, place, 0.0);
}
#endif

Shown main(float3 viewDirection : TEXCOORD0, float4 pixel : SV_Position)
{
    const float3 dir = normalize(viewDirection);
    float distance;
#ifdef IS_PICTURED
    const float4 found = readPicture(dir, pixel.xy, distance);
#else
    const float4 found = seeSheets(dir, distance);
#endif
    if (found.a < 0.002)
    {
        discard;
    }
    const float3 light = found.rgb / found.a;
    const float noise = frac(52.9829189 * frac(dot(pixel.xy, float2(0.06711056, 0.00583715)))) - 0.5;
    const float3 color = toScreen(isUnbounded != 0 ? light : fitBrightness(light)) + noise / 255.0;
    Shown shown;
    shown.color = float4(color * found.a, found.a);
#ifdef HAS_DEPTH
    shown.depth = toStoredDepth(dir, distance);
#endif
    return shown;
}
