#include "shadow.hlsli"

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
#include "page_values.hlsli"
    float2 texel;
    float2 markPad;
};

#include "page_marks.hlsli"

float4 main(Caster input) : SV_Target0
{
    return markPage(input.clipPosition);
}
