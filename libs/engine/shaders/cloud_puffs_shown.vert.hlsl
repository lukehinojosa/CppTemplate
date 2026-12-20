// The sky's cube, but as far off as it's told
cbuffer Uniforms : register(b0, space1)
{
    float4x4 matView;
    float4x4 matProjection;
    float puffsDepth;
};

struct Output
{
    float3 viewDirection : TEXCOORD0;
    float4 clipPosition : SV_Position;
};

Output main([[vk::location(0)]] float3 position : POSITION)
{
    const float4 clip = mul(float4(mul(position, (float3x3)matView), 1.0), matProjection);
    Output output;
    output.viewDirection = position;
    output.clipPosition = float4(clip.xy, clip.w * puffsDepth, clip.w);
    return output;
}
