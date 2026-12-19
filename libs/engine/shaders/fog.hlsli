// The same fog as Fog.cpp. Needs fog_values.hlsli and sunDirection in the block of values before it.

float getClearness(float3 from, float3 to)
{
    const float low = max((from.y - fogFloor) * fogThinning, -4.0);
    const float high = max((to.y - fogFloor) * fogThinning, -4.0);
    const float climb = high - low;
    const float average = abs(climb) > 0.001 ? (exp(-low) - exp(-high)) / climb : exp(-low);
    return exp(-fogThickness * length(to - from) * average);
}

float3 getFogColor(float3 way)
{
    const float level = sqrt(dot(way.xz, way.xz) * dot(sunDirection.xz, sunDirection.xz));
    const float facing = level > 0.0001 ? saturate(dot(way.xz, sunDirection.xz) / level) : 0.0;
    const float nearSun = saturate(dot(normalize(way), sunDirection));
    return lerp(fogColor, fogSunColor, facing) + fogGlow * pow(nearSun, 12.0);
}

// What's left of something seen through it, and the fog in front
float3 addFog(float3 light, float3 from, float3 to)
{
    if (fogThickness <= 0.0)
    {
        return light;
    }
    return lerp(getFogColor(to - from), light, getClearness(from, to));
}
