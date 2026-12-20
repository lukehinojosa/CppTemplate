#include "colors.hlsli"

Texture2D texture0 : register(t0, space2); // Once round across, and from straight up to straight down
SamplerState texture0Sampler : register(s0, space2);
Texture2D mistMap : register(t1, space2);
SamplerState mistMapSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
    // Sky.cpp works these out, as they're the same all over the sky
    float3 sunDirection;
    float2 sunHeading; // The way to the sun along the ground
    float3 zenith;
    float3 horizon;
    float3 below;
    float3 sunsetColor;
    float sunsetAmount;
    float3 sunGlow;
    float discAmount; // Without one it's only for what it lights
    float pictureAmount; // How bright the picture is, or 0 without one
    float pictureTurn;
    float3 eye;
    float skyPad;
#include "fog_values.hlsli"
#include "mist_values.hlsli"
};

#include "fog.hlsli"
#include "mist.hlsli"

#define FAR 60000.0 // How far off the sky seems
#define MOST_LIGHT 8.0 // Leaves out the sun in a picture, as a sun of its own does that. The same number as in SkyPicture.cpp.

float3 readPicture(float3 dir)
{
    const float2 place = float2(atan2(dir.x, -dir.z) / 6.28318531 + 0.5 + pictureTurn, acos(clamp(dir.y, -1.0, 1.0)) / 3.14159265);
    const float3 light = texture0.SampleLevel(texture0Sampler, place, 0.0).rgb;
    return (discAmount > 0.0 ? light : min(light, MOST_LIGHT)) * pictureAmount;
}

float4 main(float3 viewDirection : TEXCOORD0) : SV_Target0
{
    const float3 dir = normalize(viewDirection);

    if (pictureAmount > 0.0)
    {
        return float4(toScreen(addMist(readPicture(dir), eye, eye + dir * FAR)), 1.0);
    }
    float3 level = horizon;
    if (sunsetAmount > 0.0)
    {
        // Strongest on the side of the sky facing the sun
        const float facingSun = max(dot(dir.xz, sunHeading), 0.0) / max(length(dir.xz), 0.0001);
        level = lerp(horizon, sunsetColor, sunsetAmount * (0.35 + 0.65 * facingSun));
    }

    float3 color;
    if (dir.y < 0.0)
    {
        color = lerp(level, below, smoothstep(0.0, 0.08, -dir.y));
    }
    else
    {
        color = lerp(level, zenith, pow(dir.y, 0.45));
    }

    const float towardsSun = dot(dir, sunDirection);
    if (towardsSun > 0.9) // The glow is too faint to see any further out
    {
        const float angle = sqrt(2.0 * max(1.0 - towardsSun, 0.0)); // Close enough this near the sun
        const float disc = 1.0 - smoothstep(0.02, 0.03, angle);
        color += sunGlow * (disc * 2.0 * discAmount + pow(towardsSun, 64.0) * 0.6);
    }
    return float4(fogThickness > 0.0 || mistAhead.w > 0.0 ? toScreen(addMist(toLightUnbounded(color), eye, eye + dir * FAR)) : color, 1.0);
}
