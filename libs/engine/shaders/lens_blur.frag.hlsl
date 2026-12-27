#include "picture.hlsli"

Texture2D texture0 : register(t0, space2); // From lens_prepare.frag.hlsl
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 reach; // Across the picture, as far as light can spread
    float reachPixels; // The same in its pixels
};

#define PLACES 64
#define GOLDEN_ANGLE 2.39996323

// Gathers what spreads as far as here, after Gustafsson. What's behind only spreads where it's blurred here as well.
float4 main(PictureVertex input) : SV_Target0
{
    const float4 middle = texture0.SampleLevel(texture0Sampler, input.place, 0.0);
    const float turn = frac(52.9829189 * frac(dot(floor(input.clipPosition.xy), float2(0.06711056, 0.00583715)))) * 6.2831853;
    float3 total = middle.rgb;
    float count = 1.0;
    float inFront = 0.0;
    for (int i = 0; i < PLACES; i++)
    {
        const float away = sqrt((i + 0.5) / PLACES);
        const float angle = i * GOLDEN_ANGLE + turn;
        const float4 found = texture0.SampleLevel(texture0Sampler, input.place + float2(cos(angle), sin(angle)) * away * reach, 0.0);
        const float spread = found.a > middle.a ? min(abs(found.a), max(abs(middle.a), 0.0)) : abs(found.a);
        const float arrives = smoothstep(-1.0, 1.0, (spread - away) * reachPixels);
        total += lerp(total / count, found.rgb, arrives);
        count += 1.0;
        inFront += found.a < 0.0 ? arrives : 0.0;
    }
    return float4(total / count, saturate(inFront / PLACES * 3.0));
}
