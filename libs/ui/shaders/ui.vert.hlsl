cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 place : TEXCOORD0;
    [[vk::location(2)]] float3 shape : NORMAL;
    [[vk::location(3)]] float4 color : COLOR0;
};

struct Output
{
    float2 place : TEXCOORD0;
    float3 shape : TEXCOORD1;
    float kind : TEXCOORD2;
    float4 color : TEXCOORD3;
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.place = input.place;
    output.shape = input.shape;
    output.kind = input.position.z;
    output.color = input.color;
    output.clipPosition = mul(float4(input.position.xy, 0.0, 1.0), mvp);
    return output;
}
