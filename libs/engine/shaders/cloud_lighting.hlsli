// Light on its way to clouds and from them. Needs cloud_values.hlsli, fog_values.hlsli, sunDirection and eye in the block of
// values before it, and fog.hlsli.

#define SUN_HEIGHTS 8 // The same number as in CloudSky.h
#define AROUND 0.0795774715 // One over all directions

float spread(float towardsSun, float ahead)
{
    return AROUND * (1.0 - ahead * ahead) / pow(max(1.0 + ahead * ahead - 2.0 * ahead * towardsSun, 1e-4), 1.5);
}

// How much goes each way after one bounce inside a cloud, then a few, then many
float3 getSpreads(float towardsSun)
{
    const float3 ahead = float3(spread(towardsSun, 0.8), spread(towardsSun, 0.4), spread(towardsSun, 0.2));
    const float3 back = float3(spread(towardsSun, -0.25), spread(towardsSun, -0.12), spread(towardsSun, -0.06));
    return lerp(back, ahead, 0.6);
}

// Sunlight that reaches a layer this far off, where the sun may be higher or lower than it is here
float3 getSunlight(int which, float far, float towardsSun)
{
    const float from = cloudRadius + cloudHeight;
    const float up = clamp((from * sunDirection.y + far * towardsSun) / from, -1.0, 1.0);
    const float at = (sign(up) * pow(abs(up), 1.0 / 3.0) * 0.5 + 0.5) * (SUN_HEIGHTS - 1.0);
    const int first = min((int)at, SUN_HEIGHTS - 2);
    return lerp(cloudSuns[which * SUN_HEIGHTS + first].rgb, cloudSuns[which * SUN_HEIGHTS + first + 1].rgb, at - first);
}

// What's left of something this far off, with air in the way
float3 getAirThrough(float height, float far)
{
    const float metres = far * 1000.0;
    const float there = eye.y + (height - cloudHeight) * 1000.0;
    float3 left = airHides.g > 0.0 ? exp(-airHides * (metres * getAverage(eye.y, there, airFloor, airThinning))) : exp(-cloudHaze * far);
    if (fogThickness > 0.0)
    {
        left *= exp(-fogThickness * metres * getAverage(eye.y, there, fogFloor, fogThinning));
    }
    return left;
}
