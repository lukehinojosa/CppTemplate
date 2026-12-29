#include "colors.hlsli"

cbuffer Uniforms : register(b0, space3)
{
    float3 speckColor;
    int isUnbounded;
};

struct Input
{
    float2 across : TEXCOORD0;
    float4 look : TEXCOORD1;
};

float4 main(Input input) : SV_Target0
{
    const float round = saturate((1.0 - dot(input.across, input.across)) * 1.5);
    const float3 light = speckColor * input.look.rgb;
    return float4(toScreen(isUnbounded != 0 ? light : fitBrightness(light)), round * input.look.a);
}
