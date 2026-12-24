#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    int isShown; // From amounts of light to how they look, rather than the other way round
    int isUnbounded;
};

// Turns the 3D scene's colours into amounts of light, or back
float4 main(PictureVertex input) : SV_Target0
{
    const float3 color = texture0.SampleLevel(texture0Sampler, input.place, 0.0).rgb;
    if (isShown == 0)
    {
        return float4(min(toLightUnbounded(color), 60000.0), 1.0);
    }
    const float3 light = max(color, 0.0);
    return float4(toScreen(isUnbounded != 0 ? light : fitBrightness(light)), 1.0);
}
