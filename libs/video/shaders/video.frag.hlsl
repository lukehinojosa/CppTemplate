// A video frame put back together from its brightness and its two colour planes
Texture2D texture0 : register(t0, space2); // brightness
SamplerState texture0Sampler : register(s0, space2);
Texture2D texture1 : register(t1, space2); // how blue
SamplerState texture1Sampler : register(s1, space2);
Texture2D texture2 : register(t2, space2); // how red
SamplerState texture2Sampler : register(s2, space2);

float4 main(float2 texturePlace : TEXCOORD0, float4 color : TEXCOORD1) : SV_Target0
{
    const float luma = (texture0.Sample(texture0Sampler, texturePlace).r - 16.0 / 255.0) * 1.16438;
    const float blue = texture1.Sample(texture1Sampler, texturePlace).r - 0.5;
    const float red = texture2.Sample(texture2Sampler, texturePlace).r - 0.5;
    const float3 mixed = float3(luma + 1.59603 * red, luma - 0.39176 * blue - 0.81297 * red, luma + 2.01723 * blue);
    return float4(saturate(mixed), 1.0) * color;
}
