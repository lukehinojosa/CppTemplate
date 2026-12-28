// Reads four patches for each spot at half the size of the screen. Every four by four spots look in sixteen patterns, so
// together they have all that's around them once patch_even.comp.hlsl has blended them.
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"
#include "colors.hlsli"

[[vk::image_format("rgba16f")]] RWTexture2D<float4> halfLight : register(u0, space1);
[[vk::image_format("rgba16f")]] RWTexture2D<float4> halfShape : register(u1, space1);

#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space0);
SamplerState depthMapSampler : register(s0, space0);
Texture2D solidMap : register(t1, space0);
SamplerState solidMapSampler : register(s1, space0);
StructuredBuffer<uint2> patchTable : register(t2, space0);
StructuredBuffer<Patch> patches : register(t3, space0);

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
    if (any(id.xy >= getHalfSize()))
    {
        return;
    }
    const float2 place = getHalfPlace((int2)id.xy);
    const float4 solid = readSolid(place);
    Gathered gathered = (Gathered)0;
    if (solid.w > 0.0 && solid.w < FURTHEST_PATCH)
    {
        const float3 position = getPlace(place);
        const float3 normal = normalize(solid.xyz);
        const uint own = findPatch(position, normal);
        const GatherSpot spot = getGatherSpot(position, normal, own);
        const float2 pattern = ((id.xy & 3) + 0.5) * 0.25;
        for (int i = 0; i < 4; i++)
        {
            gather(gathered, spot, int2(i & 1, i >> 1) + pattern - 1.0, normal);
        }
        if (gathered.found == 0.0 && own != NO_PATCH)
        {
            addPatch(gathered, own, normal, 0.01); // Others nearby know better
        }
    }
    halfLight[id.xy] = float4(gathered.light, gathered.found);
    halfShape[id.xy] = gathered.shape;
#endif
}
