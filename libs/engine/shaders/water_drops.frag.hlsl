// Drops of water with plain light; water_drops_lit.frag.hlsl is the full way
cbuffer Uniforms : register(b0, space3)
{
    float3 viewPos;
    float exposure;
    float3 sunColor;
    int isUnbounded;
    float3 skyAbove;
    float valuePad1;
    float3 skyLevel;
    float valuePad2;
    float3 sunDirection;
    float valuePad3;
#include "fog_values.hlsli"
};
#include "colors.hlsli"
#include "fog.hlsli"
#include "water_foam.hlsli"
#include "water_drops_shape.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

float4 main(DropInput input) : SV_Target0
{
    const DropShape drop = findShape(input, texture0, texture0Sampler);
    clip(drop.solid - 0.004);
    float3 light = drop.isClump ? skyAbove * 0.75 + sunColor * 0.4 : lerp(skyAbove, skyLevel, drop.normal.y * 0.5 + 0.5) * 0.8 + sunColor * 0.15;
    light = addAir(light * exposure, viewPos, input.place.xyz);
    light = addFog(isUnbounded != 0 ? light : fitBrightness(light), viewPos, input.place.xyz);
    return float4(toScreen(light), drop.solid);
}
