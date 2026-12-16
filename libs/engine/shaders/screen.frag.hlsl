#include "picture.hlsli"
#include "colors.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D bloomMap : register(t1, space2);
SamplerState bloomMapSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel;
    float2 furthest; // The last place in the picture that was drawn
    float2 whole; // How much of it was, counted from its corner
    float bloom;
    float exposure;
    float3 tint;
    float contrast;
    float saturation;
    float vignette;
    float sharpening;
    float grain;
    float seed;
};

float3 read(float2 place)
{
    return texture0.Sample(texture0Sampler, clamp(place, texel * 0.5, furthest)).rgb;
}

// Looks random without any pattern to it
float scatter(float2 pixel)
{
    return frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
}

float4 main(PictureVertex input) : SV_Target0
{
    float3 shown = read(input.place);
    if (sharpening > 0.0)
    {
        const float3 up = read(input.place + float2(0.0, texel.y));
        const float3 down = read(input.place - float2(0.0, texel.y));
        const float3 left = read(input.place - float2(texel.x, 0.0));
        const float3 right = read(input.place + float2(texel.x, 0.0));
        // Never past what's around it, or edges would get bright outlines
        const float3 least = min(shown, min(min(up, down), min(left, right)));
        const float3 most = max(shown, max(max(up, down), max(left, right)));
        shown = clamp(shown + (shown * 4.0 - up - down - left - right) * 0.25 * sharpening, least, most);
    }
    float3 light = toLightUnbounded(shown);
    const float2 across = input.place / whole;
    if (bloom > 0.0)
    {
        light += bloomMap.Sample(bloomMapSampler, across).rgb * bloom;
    }
    const float2 fromMiddle = across * 2.0 - 1.0;
    light *= tint * exposure * (1.0 - vignette * smoothstep(0.2, 2.0, dot(fromMiddle, fromMiddle)));
    const float gray = dot(light, float3(0.2126, 0.7152, 0.0722));
    light = max(lerp(gray.xxx, light, saturation), 0.0);
    if (contrast != 1.0)
    {
        light = 0.18 * pow(light / 0.18, contrast);
    }
    shown = toScreen(fitBrightness(light));
    // A little noise also hides the steps in smooth skies
    const float noise = scatter(input.clipPosition.xy + seed * 5.588238) - 0.5;
    shown += noise * (1.0 / 255.0 + grain * 0.12 * (1.0 - 0.6 * gray / (gray + 0.3)));
    return float4(shown, 1.0);
}
