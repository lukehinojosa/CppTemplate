// The pictures that compute shaders made, each facing the eye
cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4 eye; // Or the way they all face, with 0 last
};

struct Input
{
    [[vk::location(0)]] float4 place : POSITION; // And half its height
    [[vk::location(1)]] float4 part : TEXCOORD0;
    [[vk::location(2)]] float3 right : NORMAL;
    [[vk::location(3)]] float4 color : COLOR0;
    uint corner : SV_VertexID;
};

struct Output
{
    float2 texturePlace : TEXCOORD0;
    float4 color : TEXCOORD1;
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    static const float2 CORNERS[6] = { float2(-1, 1), float2(-1, -1), float2(1, -1), float2(-1, 1), float2(1, -1), float2(1, 1) };
    const float2 corner = CORNERS[input.corner];
    const float3 forward = normalize(eye.xyz - input.place.xyz * eye.w);
    const float3 up = cross(forward, input.right * rsqrt(max(dot(input.right, input.right), 1e-12))) * input.place.w;
    Output output;
    output.texturePlace = input.part.xy + input.part.zw * float2(corner.x * 0.5 + 0.5, 0.5 - corner.y * 0.5);
    output.color = input.color;
    output.clipPosition = mul(float4(input.place.xyz + input.right * corner.x + up * corner.y, 1.0), mvp);
    return output;
}
