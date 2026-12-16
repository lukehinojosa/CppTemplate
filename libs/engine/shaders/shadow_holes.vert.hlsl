#include "shadow_holes.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
};

HoledCaster main(Input input)
{
    HoledCaster output;
    output.texturePlace = input.texturePlace;
    output.clipPosition = mul(float4(input.position, 1.0), mvp);
    return output;
}
