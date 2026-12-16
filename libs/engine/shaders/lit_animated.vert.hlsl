#include "lit.hlsli"

// The same number as MOST_BONES in Model.cpp, about as many as every phone has room for
#define MOST_BONES 72

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 matModel;
    float4x4 matNormal;
    float4x4 lightViewProj;
    float4 boneRows[MOST_BONES * 3]; // How each bone has moved, in three rows
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
    [[vk::location(2)]] float3 normal : NORMAL;
    [[vk::location(3)]] float4 color : COLOR0;
    [[vk::location(5)]] float2 bakedPlace : TEXCOORD1;
    [[vk::location(7)]] float4 bones : BLENDINDICES;
    [[vk::location(8)]] float4 weights : BLENDWEIGHT;
};

float3x4 getMove(int bone)
{
    return float3x4(boneRows[bone * 3], boneRows[bone * 3 + 1], boneRows[bone * 3 + 2]);
}

LitVertex main(Input input)
{
    // What no bone holds stays put
    float3x4 move = float3x4(1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0) * (1.0 - dot(input.weights, 1.0));
    move += getMove((int)input.bones.x) * input.weights.x;
    move += getMove((int)input.bones.y) * input.weights.y;
    move += getMove((int)input.bones.z) * input.weights.z;
    move += getMove((int)input.bones.w) * input.weights.w;

    const float4 local = float4(mul(move, float4(input.position, 1.0)), 1.0);
    const float4 world = mul(local, matModel);
    LitVertex output;
    output.position = world.xyz;
    output.texturePlace = input.texturePlace;
    output.color = input.color;
    output.normal = turnNormal(mul(float4(mul((float3x3)move, input.normal), 0.0), matNormal).xyz, input.normal);
    output.bakedPlace = input.bakedPlace;
    output.seenFromSun = mul(world, lightViewProj);
    output.clipPosition = mul(local, mvp);
    return output;
}
