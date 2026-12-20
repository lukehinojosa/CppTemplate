#include "lit.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 matModel;
    float4x4 lightViewProj;
#include "wind_values.hlsli"
    float sway; // How easily they bend
};

#include "wind.hlsli"

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
    [[vk::location(2)]] float3 normal : NORMAL;
    [[vk::location(3)]] float4 color : COLOR0;
    [[vk::location(5)]] float2 bakedPlace : TEXCOORD1;
    // The copy's transform. Each row's last number is always the same, so the copy's colour travels there instead.
    [[vk::location(9)]] float4 row0 : INSTANCE0;
    [[vk::location(10)]] float4 row1 : INSTANCE1;
    [[vk::location(11)]] float4 row2 : INSTANCE2;
    [[vk::location(12)]] float4 row3 : INSTANCE3;
};

LitVertex main(Input input)
{
    const float3x3 turn = float3x3(input.row0.xyz, input.row1.xyz, input.row2.xyz);
    const float3 tint = float3(input.row0.w, input.row1.w, input.row2.w);
    const float4 local = float4(bendInWind(mul(input.position, turn) + input.row3.xyz, input.row3.xyz, matModel[3].xyz, sway), 1.0);
    const float4 world = mul(local, matModel);

    // Undoes the scale, so stretched copies are still lit correctly
    const float3 scale = float3(dot(turn[0], turn[0]), dot(turn[1], turn[1]), dot(turn[2], turn[2]));

    LitVertex output;
    output.position = world.xyz;
    output.texturePlace = input.texturePlace;
    output.color = float4(input.color.rgb * tint, input.color.a);
    output.normal = turnNormal(mul(mul(input.normal / scale, turn), (float3x3)matModel), input.normal);
    output.bakedPlace = input.bakedPlace;
    output.seenFromSun = mul(world, lightViewProj);
    output.clipPosition = mul(local, mvp);
    return output;
}
