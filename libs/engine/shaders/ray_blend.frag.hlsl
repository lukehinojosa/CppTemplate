#include "picture.hlsli"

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

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float4x4 toBefore; // From the world to the picture before
    float2 texel;
    float isBounced; // Light rather than shadows, with how many frames it's from in the last part
    float hasBefore;
};

#include "ray_screen.hlsli"

// Blends only those of the four spots around that are as far away as they should be
float4 readBefore(float2 place, float depth, float3 normal, out float trust)
{
    const float2 spot = place / texel - 0.5;
    const float2 corner = floor(spot);
    const float2 part = spot - corner;
    float4 total = 0.0;
    trust = 0.0;
    for (int i = 0; i < 4; i++)
    {
        const float2 offset = float2(i % 2, i / 2);
        const float2 near = (corner + offset + 0.5) * texel;
        const float2 share = lerp(1.0 - part, part, offset);
        const float4 seen = solidBeforeMap.SampleLevel(solidBeforeMapSampler, near, 0.0);
        const bool isInside = all(near > 0.0) && all(near < 1.0);
        const float weight = isInside && abs(seen.w - depth) < 0.02 * depth + 0.01 && dot(seen.xyz, normal) > 0.7 ? share.x * share.y : 0.0;
        total += beforeMap.SampleLevel(beforeMapSampler, near, 0.0) * weight;
        trust += weight;
    }
    return total / max(trust, 1e-4);
}
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 now = texture0.SampleLevel(texture0Sampler, input.place, 0.0);
    const float4 solid = readSolid(input.place);
    const float4 fresh = isBounced > 0.0 ? float4(now.rgb, 1.0) : now;
    if (hasBefore <= 0.0 || solid.w <= 0.0)
    {
        return fresh;
    }
    const float4 moved = mul(float4(getPlace(input.place), 1.0), toBefore);
    const float2 place = moved.xy / moved.w * 0.5 + 0.5;
    float trust;
    float4 before = readBefore(place, moved.w, solid.xyz, trust);
    if (moved.w <= 0.0 || trust < 0.05)
    {
        return fresh;
    }
    if (isBounced > 0.0)
    {
        const float frames = min(before.a, 47.0) + 1.0;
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
