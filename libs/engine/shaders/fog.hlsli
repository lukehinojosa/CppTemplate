// The same fog as Fog.cpp. Needs fog_values.hlsli and sunDirection in the block of values before it.

float getAverage(float from, float to, float floor, float thinning)
{
    const float low = max((from - floor) * thinning, -4.0);
    const float high = max((to - floor) * thinning, -4.0);
    const float climb = high - low;
    return abs(climb) > 0.001 ? (exp(-low) - exp(-high)) / climb : exp(-low);
}

float getClearness(float3 from, float3 to)
{
    return exp(-fogThickness * length(to - from) * getAverage(from.y, to.y, fogFloor, fogThinning));
}

// Clear air in front of something, which turns far hills blue
float3 addAir(float3 light, float3 from, float3 to)
{
    if (airHides.g <= 0.0)
    {
        return light;
    }
    const float3 way = to - from;
    const float far = max(length(way), 0.001);
    const float towardsSun = dot(way, sunDirection) / far;
    const float narrow = rsqrt(max(1.0 + airAhead * airAhead - 2.0 * airAhead * towardsSun, 1e-4));
    const float ahead = (1.0 - airAhead * airAhead) * narrow * narrow * narrow;
    const float3 air = airEven * (1.0 + towardsSun * towardsSun) + airForward * ahead + airAround;
    return lerp(air, light, exp(-airHides * (far * getAverage(from.y, to.y, airFloor, airThinning))));
}

float3 getFogColor(float3 way)
{
    // Less of either way up or down, where all ways round meet
    const float level = sqrt(dot(way, way) * dot(sunDirection.xz, sunDirection.xz));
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
