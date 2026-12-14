// Flat on the screen, as the engine draws its 2D shapes
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
    [[vk::location(3)]] float4 color : COLOR0;
};

struct Output
{
    float2 texturePlace : TEXCOORD0;
    float4 color : TEXCOORD1;
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.texturePlace = input.texturePlace;
    output.color = input.color;
    output.clipPosition = mul(float4(input.position, 1.0), mvp);
    return output;
}
