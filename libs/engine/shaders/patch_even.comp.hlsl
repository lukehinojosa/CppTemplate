// Blends four by four spots of the same surface, which evens out the patterns of patch_show.comp.hlsl
#include "colors.hlsli"

#define LEAST_ALIKE 4.0 // Of sixteen

[[vk::image_format("rgba16f")]] RWTexture2D<float4> evenLight : register(u0, space1);
[[vk::image_format("rgba16f")]] RWTexture2D<float4> evenShape : register(u1, space1);

#ifdef HAS_RAYS
Texture2D solidMap : register(t0, space0);
SamplerState solidMapSampler : register(s0, space0);
Texture2D depthMap : register(t1, space0);
SamplerState depthMapSampler : register(s1, space0);
Texture2D halfLight : register(t2, space0);
SamplerState halfLightSampler : register(s2, space0);
Texture2D halfShape : register(t3, space0);
SamplerState halfShapeSampler : register(s3, space0);

cbuffer Settings : register(b0, space2)
{
#include "patch_screen_values.hlsli"
};
#include "ray_screen.hlsli"
#include "patch_half.hlsli"
#endif

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
#ifdef HAS_RAYS
    const int2 size = (int2)getHalfSize();
    if (any((int2)id.xy >= size))
    {
        return;
    }
    const float2 middle = getHalfPlace((int2)id.xy);
    const float4 solid = readSolid(middle);
    float4 light = 0.0;
    float4 shape = 0.0;
    float alike = 0.0;
    if (solid.w > 0.0)
    {
        const float3 place = getPlace(middle);
        for (int i = 0; i < 16; i++)
        {
            const int2 near = (int2)id.xy + int2(i % 4, i / 4) - 2;
            if (any(near < 0) || any(near >= size))
            {
                continue;
            }
            const float same = compareSurface(place, solid, getHalfPlace(near));
            alike += same;
            light += halfLight.Load(int3(near, 0)) * same;
            shape += halfShape.Load(int3(near, 0)) * same;
        }
    }
    // Too few have looked all around on narrow things, such as slanted edges, so patch_fill.comp.hlsl does that for each pixel
    evenLight[id.xy] = alike < LEAST_ALIKE ? 0.0 : light / max(light.a, 1e-5);
    evenShape[id.xy] = shape / max(light.a, 1e-5);
#endif
}
