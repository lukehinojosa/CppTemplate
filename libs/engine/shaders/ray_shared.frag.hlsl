#include "picture.hlsli"

// Which spots of the second eye's picture the first eye saw well enough to share what was found there
#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space2);
SamplerState depthMapSampler : register(s0, space2);
Texture2D solidMap : register(t1, space2);
SamplerState solidMapSampler : register(s1, space2);
Texture2D solidOtherMap : register(t2, space2);
SamplerState solidOtherMapSampler : register(s2, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float4x4 toOther; // From the world to the first eye's picture
};

#include "ray_screen.hlsli"
#include "ray_seen.hlsli"
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 solid = readSolid(input.place);
    if (solid.w <= 0.0)
    {
        return 1.0;
    }
    const float4 moved = mul(float4(getPlace(input.place), 1.0), toOther);
    if (moved.w <= 0.0)
    {
        return 0.0;
    }
    float2 size;
    solidOtherMap.GetDimensions(size.x, size.y);
    const float2 place = moved.xy / moved.w * 0.5 + 0.5;
    float trust;
    readSeen(solidOtherMap, solidOtherMapSampler, solidOtherMap, solidOtherMapSampler, place, moved.w, solid.xyz, size, 0.01 * moved.w + 0.005, trust);
    // By the end of what the first eye sees it's still smoothed, or a line would show there
    const float2 inside = min(place, 1.0 - place) * size;
    const float sureness = min(inside.x, inside.y) < 40.0 ? 0.75 : 1.0;
    return trust > 0.4 ? sureness : 0.0;
#else
    return 0.0;
#endif
}
