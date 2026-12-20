// Puts the picture of CloudPuffs over the scene, by which way each pixel looks, so both eyes can share it
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D mistMap : register(t1, space2);
SamplerState mistMapSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4x4 puffToClip;
    float exposure;
    int isUnbounded;
    float shownShare;
    float shownPart; // How much of the picture has anything in it, each way
    float2 shownTexel;
    float2 shownPad;
    float3 sunDirection;
    float sunPad;
    float3 eye;
    float eyePad;
#include "fog_values.hlsli"
#include "mist_values.hlsli"
};

#include "fog.hlsli"
#include "mist.hlsli"

#define FAR 1e5 // Metres, as they're seldom nearer than the mist goes

float4 main(float3 viewDirection : TEXCOORD0, float4 pixel : SV_Position) : SV_Target0
{
    const float4 clip = mul(float4(viewDirection, 0.0), puffToClip);
    // What's drawn ends on a whole pixel, which can be a little short of shownPart
    const float2 place = min((clip.xy / max(clip.w, 1e-4) * 0.5 + 0.5) * shownPart, shownPart - shownTexel);
    const float4 found = texture0.SampleLevel(texture0Sampler, place, 0.0);
    if (found.a < 0.002 || clip.w <= 0.0)
    {
        discard;
    }
    const float3 light = found.rgb / found.a;
    const float4 fitted = float4((isUnbounded != 0 ? light : fitBrightness(light)) * found.a, found.a);
    const float4 misted = swapForMist(fitted, eye, normalize(viewDirection), FAR);
    const float noise = frac(52.9829189 * frac(dot(pixel.xy, float2(0.06711056, 0.00583715)))) - 0.5;
    const float3 color = toScreen(misted.rgb / max(misted.a, 1e-5)) + noise / 255.0;
    return float4(color * misted.a, misted.a) * shownShare;
}
