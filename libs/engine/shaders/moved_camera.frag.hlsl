#include "picture.hlsli"

Texture2D texture0 : register(t0, space2); // How far away everything is, as the card stores it
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4x4 toEyeBefore; // From in front of the eye now to where that was from the last frame's
    float4 toDepth; // Turns what the card stores back into metres
    float4 toPlace; // And a place on the screen into one in front of the eye
    float4 lensBefore;
    float2 shift; // How far this frame was drawn from where it should be
    float2 whole; // How much of the texture is in use
};

// Where everything that stood still was in the last frame, going by how the camera has moved
float4 main(PictureVertex input) : SV_Target0
{
    const float stored = texture0.SampleLevel(texture0Sampler, input.place, 0.0).r;
    const float depth = toDepth.x / (toDepth.y - stored);
    const float2 place = input.place / whole - shift;
    const float3 here = float3(place * toPlace.xy + toPlace.zw, -1.0);
    // The sky is too far off for the camera's own movement to show
    const bool isSky = stored >= 1.0;
    const float3 before = mul(float4(isSky ? here : here * depth, isSky ? 0.0 : 1.0), toEyeBefore).xyz;
    const float2 screen = (before.xy * lensBefore.xy + before.z * lensBefore.zw) / max(-before.z, 1e-4);
    return float4(screen * 0.5 + 0.5 - place, 0.0, 1.0);
}
