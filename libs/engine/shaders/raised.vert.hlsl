#define IS_RAISED
#include "lit.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 matModel;
    float4x4 matNormal;
    float4x4 lightViewProj;
    float4x4 toClip; // From the world
    float3 viewPos;
    float eyeSide; // 0 with one eye, and -1 or 1 for the left or right of two drawn at once, which that shader's ending sets
    float3 eyeApart; // From between the eyes to the right one
    float eyePad;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
    [[vk::location(2)]] float3 normal : NORMAL;
    [[vk::location(3)]] float4 color : COLOR0;
    [[vk::location(5)]] float2 bakedPlace : TEXCOORD1;
};

// The face stays where it is, and says which way the eye is, as whatever rises from it is on the way there
LitVertex main(Input input)
{
    const float3 position = mul(float4(input.position, 1.0), matModel).xyz;
    const float3 eye = viewPos + eyeApart * eyeSide;

    LitVertex output;
    output.position = position;
    output.texturePlace = input.texturePlace;
    output.color = input.color;
    output.normal = turnNormal(mul(float4(input.normal, 0.0), matNormal).xyz, input.normal);
    output.bakedPlace = input.bakedPlace;
    output.seenFromSun = mul(float4(position, 1.0), lightViewProj);
    output.toEye = eye - position;
    output.toEyeFromSun = mul(float4(output.toEye, 0.0), lightViewProj).xyz;
    output.clipPosition = mul(float4(input.position, 1.0), mvp);
    output.ahead = float2(output.clipPosition.w, mul(float4(eye, 1.0), toClip).z);
    return output;
}
