#include "picture.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D depths : register(t1, space2); // Smaller, and as the card stores it
SamplerState depthsSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 toDepths; // From a place in one to the same in the other
};

struct Output
{
    float4 color : SV_Target0;
    float depth : SV_Depth;
};

// Puts a finished picture of the world where more can be drawn in it
Output main(PictureVertex input)
{
    Output output;
    output.color = float4(texture0.SampleLevel(texture0Sampler, input.place, 0.0).rgb, 1.0);
    output.depth = depths.SampleLevel(depthsSampler, input.place * toDepths, 0.0).r;
    return output;
}
