// Water without an end, behind everything else in the view
#include "colors.hlsli"

cbuffer Uniforms : register(b0, space3)
{
    float3 deepColor;
    int isUnbounded;
};

struct Input
{
    float3 way : TEXCOORD0;
};

float4 main(Input input) : SV_Target0
{
    return float4(toScreen(isUnbounded != 0 ? deepColor : fitBrightness(deepColor)), 1.0);
}
