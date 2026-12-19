#include "picture.hlsli"

// Adds this frame's clouds to what was there before, moved to where it is now, which hides the steps they're made in
Texture2D nowMap : register(t0, space2);
SamplerState nowMapSampler : register(s0, space2);
Texture2D beforeMap : register(t1, space2);
SamplerState beforeMapSampler : register(s1, space2);
Texture2D farMap : register(t2, space2);
SamplerState farMapSampler : register(s2, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float4x4 toBefore;
    float3 moved; // How far the eye has gone past the clouds since then, in kilometres
    float kept; // How much of what was there is kept, and 0 for none
    float2 texel;
    float2 settlePad;
};

#define MOST_SLID 2.0 // Pixels in a frame
#define FAR_SHARE 4.0 // How much smaller the picture of distances is, the same as in CloudSky.cpp
#define NO_CLOUD 20.0 // How far off clear sky counts as, in kilometres

float4 main(PictureVertex input) : SV_Target0
{
    const float4 now = nowMap.SampleLevel(nowMapSampler, input.place, 0.0);
    if (kept <= 0.0)
    {
        return now;
    }
    float4 least = now;
    float4 most = now;
    float4 average = 0.0;
    float2 distances = 0.0; // Added up, and how many there are
    for (int i = 0; i < 9; i++)
    {
        const float2 beside = float2(i % 3 - 1, i / 3 - 1) * texel;
        const float4 near = nowMap.SampleLevel(nowMapSampler, input.place + beside, 0.0);
        const float distance = farMap.SampleLevel(farMapSampler, input.place + beside * FAR_SHARE, 0.0).r;
        distances += distance > 0.0 ? float2(distance, 1.0) : 0.0;
        average += near / 9.0;
        least = min(least, near);
        most = max(most, near);
    }
    const float3 dir = normalize(rayCorner + rayAcross * input.place.x + rayAlong * input.place.y);
    const float3 there = dir * (distances.y > 0.0 ? distances.x / distances.y : NO_CLOUD);
    const float4 seen = mul(float4(there + moved, 0.0), toBefore);
    const float2 place = seen.xy / max(seen.w, 1e-5) * 0.5 + 0.5;
    const float4 turned = mul(float4(there, 0.0), toBefore);
    if (seen.w <= 0.0 || any(place < 0.0) || any(place > 1.0))
    {
        return now;
    }
    // Near and far parts of the same spot slide past each other, so where that's a lot, less of it can be kept
    const float slid = saturate(length((turned.xy / max(turned.w, 1e-5) * 0.5 + 0.5 - place) / texel) / MOST_SLID);
    const float4 room = (most - least) * 0.25 * (1.0 - slid) + 0.002;
    const float4 before = clamp(beforeMap.SampleLevel(beforeMapSampler, place, 0.0), least - room, most + room);
    return lerp(lerp(now, average, slid), before, kept * (1.0 - 0.5 * slid));
}
