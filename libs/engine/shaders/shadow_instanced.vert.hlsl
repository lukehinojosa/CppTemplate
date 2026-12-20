#include "shadow.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 matModel;
#include "wind_values.hlsli"
    float sway; // How easily they bend
};

#include "wind.hlsli"

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    // The copy's transform, with its colour in each row's last number
    [[vk::location(9)]] float4 row0 : INSTANCE0;
    [[vk::location(10)]] float4 row1 : INSTANCE1;
    [[vk::location(11)]] float4 row2 : INSTANCE2;
    [[vk::location(12)]] float4 row3 : INSTANCE3;
};

Caster main(Input input)
{
    const float3x3 turn = float3x3(input.row0.xyz, input.row1.xyz, input.row2.xyz);
    Caster output;
    const float3 place = bendInWind(mul(input.position, turn) + input.row3.xyz, input.row3.xyz, matModel[3].xyz, sway);
    output.clipPosition = mul(float4(place, 1.0), mvp);
    return output;
}
