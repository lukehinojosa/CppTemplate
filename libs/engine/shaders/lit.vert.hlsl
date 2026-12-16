#include "lit.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 matModel;
    float4x4 matNormal;
    float4x4 lightViewProj;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
    [[vk::location(2)]] float3 normal : NORMAL;
    [[vk::location(3)]] float4 color : COLOR0;
    [[vk::location(5)]] float2 bakedPlace : TEXCOORD1;
};

LitVertex main(Input input)
{
    const float4 world = mul(float4(input.position, 1.0), matModel);
    LitVertex output;
    output.position = world.xyz;
    output.texturePlace = input.texturePlace;
    output.color = input.color;
    output.normal = turnNormal(mul(float4(input.normal, 0.0), matNormal).xyz, input.normal);
    output.bakedPlace = input.bakedPlace;
    output.seenFromSun = mul(world, lightViewProj);
    output.clipPosition = mul(float4(input.position, 1.0), mvp);
    return output;
}
