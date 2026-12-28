// Brings the patches' light to the full size of the screen. Where none of the spots beside a pixel are of the same surface,
// such as on a wire, it reads patches itself.
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"
#include "colors.hlsli"

#define FADES_OVER 60.0 // Metres, into the usual light from all around

[[vk::image_format("rgba16f")]] RWTexture2D<float4> shownLight : register(u0, space1); // And above it, where most of that comes from

#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space0);
SamplerState depthMapSampler : register(s0, space0);
Texture2D solidMap : register(t1, space0);
SamplerState solidMapSampler : register(s1, space0);
Texture2D evenLight : register(t2, space0);
SamplerState evenLightSampler : register(s2, space0);
Texture2D evenShape : register(t3, space0);
SamplerState evenShapeSampler : register(s3, space0);
StructuredBuffer<uint2> patchTable : register(t4, space0);
StructuredBuffer<Patch> patches : register(t5, space0);

cbuffer Settings : register(b0, space2)
{
#include "patch_screen_values.hlsli"
};
#include "rays.hlsli"
#include "ray_screen.hlsli"
#include "patch_key.hlsli"
#include "patches.hlsli"
#include "patch_gather.hlsli"
#include "patch_half.hlsli"
#endif

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
#ifdef HAS_RAYS
    if (any(id.xy >= (uint2)sightSize))
    {
        return;
    }
    const float2 middle = (id.xy + 0.5) / sightSize;
    const float4 solid = readSolid(middle);
    float3 light = 0.0;
    float4 shape = 0.0;
    float weights = 0.0;
    if (solid.w > 0.0 && solid.w < FURTHEST_PATCH)
    {
        const float3 place = getPlace(middle);
        const float2 exact = (id.xy + 0.5) * 0.5 - 0.5;
        const int2 first = (int2)floor(exact);
        const float2 part = exact - first;
        const int2 last = (int2)getHalfSize() - 1;
        for (int i = 0; i < 4; i++)
        {
            const int2 corner = int2(i & 1, i >> 1);
            const int2 near = clamp(first + corner, 0, last);
            const float2 close = lerp(1.0 - part, part, (float2)corner);
            const float4 found = evenLight.Load(int3(near, 0));
            const float weight = found.a * close.x * close.y * compareSurface(place, solid, getHalfPlace(near));
            light += found.rgb * weight;
            shape += evenShape.Load(int3(near, 0)) * weight;
            weights += weight;
        }
        if (weights < 0.02)
        {
            const float3 normal = normalize(solid.xyz);
            const Gathered gathered = gatherAll(place, normal, normal);
            light = gathered.light;
            shape = gathered.shape;
            weights = gathered.found;
        }
    }
    const float share = weights > 0.0 ? saturate((FURTHEST_PATCH - solid.w) / FADES_OVER) : 0.0;
    shownLight[id.xy] = float4(light / max(weights, 1e-5), share);
    shownLight[id.xy + uint2(0, (uint)sightSize.y)] = float4(shape.yzw / max(shape.x, 1e-5), 1.0);
#endif
}
