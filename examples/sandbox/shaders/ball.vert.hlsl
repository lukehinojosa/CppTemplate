// One sphere mesh drawn once per ball through instancing, coloured by height
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(2)]] float3 normal : NORMAL;
    [[vk::location(9)]] float4 row0 : INSTANCE0; // The ball's transform
    [[vk::location(10)]] float4 row1 : INSTANCE1;
    [[vk::location(11)]] float4 row2 : INSTANCE2;
    [[vk::location(12)]] float4 row3 : INSTANCE3;
};

struct Output
{
    float3 normal : TEXCOORD0;
    float height : TEXCOORD1;
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    const float4x4 place = float4x4(input.row0, input.row1, input.row2, input.row3);
    const float4 world = mul(float4(input.position, 1.0), place);
    Output output;
    output.normal = mul(input.normal, (float3x3)place);
    output.height = world.y;
    output.clipPosition = mul(world, mvp);
    return output;
}
