#include "moved_mesh.hlsli"

Texture2D texture0 : register(t0, space2); // How far away everything is, as the card stores it
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel;
};

float4 main(MovedVertex input) : SV_Target0
{
    // Only where it's what shows, give or take how the card rounds
    const float seen = texture0.SampleLevel(texture0Sampler, input.clipPosition.xy * texel, 0.0).r;
    if (input.clipPosition.z > seen + 0.00002)
    {
        discard;
    }
    const float2 now = input.now.xy / input.now.z;
    const float2 before = input.before.xy / max(input.before.z, 1e-4);
    return float4((before - now) * 0.5, 0.0, 1.0);
}
