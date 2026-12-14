cbuffer Uniforms : register(b0, space1)
{
    float4x4 matView;
    float4x4 matProjection;
};

struct Output
{
    float3 viewDirection : TEXCOORD0;
    float4 clipPosition : SV_Position;
};

Output main([[vk::location(0)]] float3 position : POSITION)
{
    // Rotation only, so the sky stays centered on the camera; z = w puts it on the far plane
    const float4 clip = mul(float4(mul(position, (float3x3)matView), 1.0), matProjection);
    Output output;
    output.viewDirection = position;
    output.clipPosition = clip.xyww;
    return output;
}
