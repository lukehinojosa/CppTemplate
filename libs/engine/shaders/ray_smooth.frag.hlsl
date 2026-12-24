#include "picture.hlsli"

// Blends neighbours on the same surface, further apart each time it's run
#ifdef HAS_RAYS
Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D depthMap : register(t1, space2);
SamplerState depthMapSampler : register(s1, space2);
Texture2D solidMap : register(t2, space2);
SamplerState solidMapSampler : register(s2, space2);
Texture2D sharedMap : register(t3, space2);
SamplerState sharedMapSampler : register(s3, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float2 texel;
    float reach; // In pixels
    float isBounced;
    float isSharing; // With the other eye, whose light is already smooth
    float3 smoothPad;
};

#include "ray_screen.hlsli"
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 middle = texture0.SampleLevel(texture0Sampler, input.place, 0.0);
    const float4 solid = readSolid(input.place);
    // Light that only just came into view is still grainy, even when the other eye shares it
    const bool isSettled = isBounced <= 0.0 || middle.a > 24.0;
    if (solid.w <= 0.0 || (isSharing > 0.0 && isSettled && sharedMap.SampleLevel(sharedMapSampler, input.place, 0.0).r > 0.9))
    {
        return middle;
    }
    const float3 place = getPlaceAt(input.place, solid.w);
    // Shadows that are fully lit or dark are sure of it, so only their soft edges get blended
    const float4 sureness = 1.0 / (sqrt(max(middle * (1.0 - middle), 0.0)) * 0.9 + 0.015);
    const float brightness = dot(middle.rgb, 0.333);
    // Light that has had few frames to settle needs its neighbours more
    const float settling = isBounced > 0.0 ? 1.0 / (brightness * (0.6 + 6.0 / middle.a) + 0.02) : 0.0;
    float4 total = middle * 0.25;
    float4 weights = 0.25;
    for (int i = 0; i < 9; i++)
    {
        const int2 offset = int2(i % 3 - 1, i / 3 - 1);
        if (offset.x == 0 && offset.y == 0)
        {
            continue;
        }
        const float2 near = input.place + offset * reach * texel;
        const float4 nearSolid = readSolid(near);
        if (any(near < 0.0) || any(near > 1.0) || nearSolid.w <= 0.0)
        {
            continue;
        }
        const float4 found = texture0.SampleLevel(texture0Sampler, near, 0.0);
        const float offPlane = abs(dot(getPlaceAt(near, nearSolid.w) - place, solid.xyz)) / (0.003 * solid.w + 0.002);
        const float alike = pow(saturate(dot(nearSolid.xyz, solid.xyz)), 24.0);
        const float same = (offset.x != 0 ? 0.25 : 0.5) * (offset.y != 0 ? 0.25 : 0.5) * exp(-offPlane) * alike;
        const float4 close = isBounced > 0.0 ? exp(-abs(dot(found.rgb, 0.333) - brightness) * settling).xxxx : exp(-abs(found - middle) * sureness);
        total += found * close * same;
        weights += close * same;
    }
    const float4 blended = total / weights;
    return isBounced > 0.0 ? float4(blended.rgb, middle.a) : blended;
#else
    return 1.0;
#endif
}
