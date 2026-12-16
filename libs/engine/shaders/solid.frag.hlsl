#include "shadow.hlsli"

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float2 texel;
    float2 solidPad;
};

#include "solid.hlsli"

float4 main(Caster input) : SV_Target0
{
    return getSolid(input.clipPosition);
}
