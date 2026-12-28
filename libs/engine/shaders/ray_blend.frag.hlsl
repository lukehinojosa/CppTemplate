#include "picture.hlsli"

#define MOST_CHANGES 16 // The same number as in Changes.h
#define COUNT_IF_LIT 4.0

// Adds what this frame's rays found to what earlier ones did, wherever the same spot could be seen then
#ifdef HAS_RAYS
Texture2D texture0 : register(t0, space2); // This frame's
SamplerState texture0Sampler : register(s0, space2);
Texture2D beforeMap : register(t1, space2);
SamplerState beforeMapSampler : register(s1, space2);
Texture2D depthMap : register(t2, space2);
SamplerState depthMapSampler : register(s2, space2);
Texture2D solidMap : register(t3, space2);
SamplerState solidMapSampler : register(s3, space2);
Texture2D solidBeforeMap : register(t4, space2);
SamplerState solidBeforeMapSampler : register(s4, space2);
Texture2D sharedMap : register(t5, space2);
SamplerState sharedMapSampler : register(s5, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float4x4 toBefore; // From the world to the picture before
    float2 texel;
    float isBounced; // Light rather than shadows, with how many frames it's from in the last part
    float hasBefore;
    float isSharing; // With the other eye, whose light has already settled
    int litCount;
    float2 blendPad;
    float4 lit[MOST_CHANGES]; // Where light has just changed, with how far around each place
};

#include "ray_screen.hlsli"
#include "ray_seen.hlsli"

// How many frames of bounced light still count at a spot
float getMostFrames(float3 position)
{
    for (int i = 0; i < litCount; i++)
    {
        if (distance(position, lit[i].xyz) < lit[i].w)
        {
            return COUNT_IF_LIT;
        }
    }
    return 47.0;
}

#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 now = texture0.SampleLevel(texture0Sampler, input.place, 0.0);
    const float4 solid = readSolid(input.place);
    const float4 fresh = isBounced > 0.0 ? float4(now.rgb, 1.0) : now;
    const bool isShared = isSharing > 0.0 && sharedMap.SampleLevel(sharedMapSampler, input.place, 0.0).r > 0.5;
    if (isShared && (isBounced <= 0.0 || hasBefore <= 0.0))
    {
        return now;
    }
    if (hasBefore <= 0.0 || solid.w <= 0.0)
    {
        return fresh;
    }
    const float3 position = getPlace(input.place);
    const float4 moved = mul(float4(position, 1.0), toBefore);
    const float2 place = moved.xy / moved.w * 0.5 + 0.5;
    float trust;
    float4 before = readSeen(beforeMap, beforeMapSampler, solidBeforeMap, solidBeforeMapSampler, place, moved.w, solid.xyz, 1.0 / texel, 0.02 * moved.w + 0.01, trust);
    if (moved.w <= 0.0 || trust < 0.05)
    {
        return isShared ? now : fresh;
    }
    if (isBounced > 0.0)
    {
        before.a = min(before.a, getMostFrames(position));
    }
    if (isShared)
    {
        // What came into view of the other eye a moment ago may have been in view of this one for longer. The other
        // eye's light is smoothed already, so it's worth more than as many frames of this one's.
        const float worth = now.a * 8.0;
        return float4(lerp(before.rgb, now.rgb, worth / max(worth + before.a, 1.0)), max(now.a, before.a));
    }
    if (isBounced > 0.0)
    {
        const float frames = before.a + 1.0;
        return float4(lerp(before.rgb, now.rgb, 1.0 / frames), frames);
    }
    // Where everything near is now lit or now dark, a shadow has just come or gone
    float4 least = now;
    float4 most = now;
    for (int i = 0; i < 25; i++)
    {
        const float4 near = texture0.SampleLevel(texture0Sampler, input.place + float2(i % 5 - 2, i / 5 - 2) * texel, 0.0);
        least = min(least, near);
        most = max(most, near);
    }
    return lerp(clamp(before, least, most), now, 0.08);
#else
    return 1.0;
#endif
}
