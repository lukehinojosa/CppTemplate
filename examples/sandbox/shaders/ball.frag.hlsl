cbuffer Uniforms : register(b0, space3)
{
    float3 sunDirection;
    float2 heightRange;
};

float4 main(float3 normal : TEXCOORD0, float height : TEXCOORD1) : SV_Target0
{
    const float t = saturate((height - heightRange.x) / (heightRange.y - heightRange.x));
    const float3 base = lerp(float3(0.15, 0.45, 0.95), float3(1.0, 0.55, 0.15), t);
    const float light = 0.3 + 0.7 * max(dot(normalize(normal), normalize(sunDirection)), 0.0);
    return float4(base * light, 1.0);
}
