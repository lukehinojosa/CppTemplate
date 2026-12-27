#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel; // Of the picture being read
    float2 furthest; // The last place in it that was drawn
    int isFirst; // It's the scene, which holds colours rather than light
    float brightest; // Without spilling
};

float3 read(float2 place)
{
    const float3 found = texture0.Sample(texture0Sampler, min(place, furthest)).rgb;
    if (isFirst == 0)
    {
        return found;
    }
    // Only what's brighter than paper in the sun spills, or the whole picture would turn hazy
    const float3 light = toLightUnbounded(min(found, 24.0));
    const float peak = max(light.r, max(light.g, light.b));
    const float above = max(peak - brightest, 0.0);
    return light * above / max(peak, 1e-4) * saturate(above * 2.0);
}

// One tiny bright spot mustn't flicker in and out, so the brighter part counts for less
float4 weigh(float3 light)
{
    const float weight = isFirst != 0 ? 1.0 / (1.0 + max(light.r, max(light.g, light.b))) : 1.0;
    return float4(light * weight, weight);
}

float4 main(PictureVertex input) : SV_Target0
{
    const float2 at = input.place;
    const float3 a = read(at + texel * float2(-2.0, 2.0));
    const float3 b = read(at + texel * float2(0.0, 2.0));
    const float3 c = read(at + texel * float2(2.0, 2.0));
    const float3 d = read(at + texel * float2(-2.0, 0.0));
    const float3 e = read(at);
    const float3 f = read(at + texel * float2(2.0, 0.0));
    const float3 g = read(at + texel * float2(-2.0, -2.0));
    const float3 h = read(at + texel * float2(0.0, -2.0));
    const float3 i = read(at + texel * float2(2.0, -2.0));
    const float3 j = read(at + texel * float2(-1.0, 1.0));
    const float3 k = read(at + texel * float2(1.0, 1.0));
    const float3 l = read(at + texel * float2(-1.0, -1.0));
    const float3 m = read(at + texel * float2(1.0, -1.0));
    float4 total = weigh((j + k + l + m) * 0.25) * 0.5;
    total += weigh((a + b + d + e) * 0.25) * 0.125;
    total += weigh((b + c + e + f) * 0.25) * 0.125;
    total += weigh((d + e + g + h) * 0.25) * 0.125;
    total += weigh((e + f + h + i) * 0.25) * 0.125;
    return float4(total.rgb / total.w, 1.0);
}
