cbuffer Uniforms : register(b0, space3)
{
    float3 sunDirection;
    float3 skyColors[6]; // dayZenith, dayHorizon, sunsetHorizon, nightZenith, nightHorizon, ground
};

float4 main(float3 viewDirection : TEXCOORD0) : SV_Target0
{
    const float3 dir = normalize(viewDirection);
    const float3 sun = normalize(sunDirection);

    // 1 at noon, 0 once the sun is a little below the horizon
    const float day = smoothstep(-0.15, 0.35, sun.y);
    // Peaks while the sun is near the horizon
    const float sunset = saturate(1.0 - abs(sun.y) * 3.0) * smoothstep(-0.2, 0.05, sun.y);

    const float3 zenith = lerp(skyColors[3], skyColors[0], day);
    float3 horizon = lerp(skyColors[4], skyColors[1], day);
    // Sunset tint is strongest on the side of the sky facing the sun
    const float facingSun = max(dot(normalize(float3(dir.x, 0.0, dir.z)), normalize(float3(sun.x, 0.0, sun.z))), 0.0);
    horizon = lerp(horizon, skyColors[2], sunset * (0.35 + 0.65 * facingSun));

    const float height = max(dir.y, 0.0);
    float3 color = lerp(horizon, zenith, pow(height, 0.45));
    if (dir.y < 0.0)
    {
        color = lerp(horizon, skyColors[5] * (0.3 + 0.7 * day), smoothstep(0.0, 0.08, -dir.y));
    }

    const float angle = acos(clamp(dot(dir, sun), -1.0, 1.0));
    const float disc = 1.0 - smoothstep(0.02, 0.03, angle);
    const float glow = pow(max(dot(dir, sun), 0.0), 64.0) * 0.6;
    const float sunVisible = smoothstep(-0.05, 0.02, sun.y);
    color += float3(1.0, 0.92, 0.75) * (disc * 2.0 + glow) * sunVisible;
    return float4(color, 1.0);
}
