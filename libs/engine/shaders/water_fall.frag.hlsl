// Falling water with plain light; water_fall_lit.frag.hlsl is the full way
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
    float3 waterColor;
    float valuePad4;
#include "fog_values.hlsli"
};
#include "colors.hlsli"
#include "fog.hlsli"
#include "water_falling.hlsli"

float4 main(FallingInput input) : SV_Target0
{
    const Falling falling = findFalling(input);
    clip(falling.solid - 0.004);
    const float3 toEye = normalize(viewPos - input.place.xyz);
    const float facing = abs(dot(normalize(input.look.xyz), toEye));
    const float mirrors = 0.05 + 0.6 * pow(1.0 - facing, 4.0);
    const float3 clear = waterColor * (skyAbove * 0.9 + sunColor * 0.3) + skyLevel * mirrors;
    const float3 foamy = (skyAbove * 0.75 + sunColor * 0.4) * falling.bright;
    float3 light = lerp(clear, foamy, falling.white);
    light = addAir(light * exposure, viewPos, input.place.xyz);
    light = addFog(isUnbounded != 0 ? light : fitBrightness(light), viewPos, input.place.xyz);
    return float4(toScreen(light), falling.solid);
}
