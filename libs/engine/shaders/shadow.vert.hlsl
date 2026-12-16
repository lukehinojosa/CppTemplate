#include "shadow.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
};

Caster main(Input input)
{
    Caster output;
    output.clipPosition = mul(float4(input.position, 1.0), mvp);
    return output;
}
