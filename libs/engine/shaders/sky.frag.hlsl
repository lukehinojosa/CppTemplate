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
};

float4 main(float3 viewDirection : TEXCOORD0) : SV_Target0
{
    const float3 dir = normalize(viewDirection);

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
        color += sunGlow * (disc * 2.0 + pow(towardsSun, 64.0) * 0.6);
    }
    return float4(color, 1.0);
}
