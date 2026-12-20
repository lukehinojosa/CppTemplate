// Light on its way to clouds and from them. Needs cloud_values.hlsli, fog_values.hlsli, sunDirection and eye in the block of
// values before it, and fog.hlsli.

#define SUN_HEIGHTS 8 // The same number as in CloudSky.h
#define AROUND 0.0795774715 // One over all directions
#define CLOSEST 0.9994 // To the sun, where what's behind is so bright that nobody can tell

float spread(float towardsSun, float ahead)
{
    return AROUND * (1.0 - ahead * ahead) / pow(max(1.0 + ahead * ahead - 2.0 * ahead * towardsSun, 1e-4), 1.5);
}

// Along the wind and across it, with streaks squeezed the first way
float2 turnAlong(int which, float2 from)
{
    const float4 ways = which < 2 ? cloudWays : cloudMoreWays;
    const float2 way = which % 2 == 0 ? ways.xy : ways.zw;
    return float2(dot(from, way) * cloudMaps[which].w, dot(from, float2(-way.y, way.x)));
}

// The noise is cut through at a tilt, so that its copies don't line up with the ground and show. The same numbers as in CloudNoise.h.
float3 findInNoise(int which, float2 along, float up)
{
    const float3 from = float3(along, up) * cloudShapes[which].w;
    const float3 tilted = float3(dot(from, float3(0.9941954, 0.0580857, -0.0905622)), dot(from, float3(-0.1075893, 0.5367493, -0.8368540)), dot(from, float3(0.0, 0.8417400, 0.5398831)));
    return cloudShapes[which].xyz + tilted;
}

// How much goes each way after one bounce inside a cloud, then a few, then many. The first is what drops of water really do, from
// Jendersie and d'Eon's "An Approximate Mie Scattering Function for Fog and Cloud Rendering". The rest is fitted to light
// followed path by path through heaps, blankets and storms.
float3 getSpreads(float towardsSun)
{
    const float near = min(towardsSun, CLOSEST);
    const float drops = 0.5018 * spread(near, 0.9946) + 0.4982 * spread(near, 0.5938) * (0.0609 + 1.6522 * near * near);
    return float3(drops, 1.8703 * spread(near, 0.5598) + 0.2300 * spread(near, -0.2444), 0.3701 * spread(near, 0.1076));
}

// What's left of each of those with this much cloud in the way of the sun
float3 getSunThrough(float depth)
{
    return exp(-depth * float3(1.0, 0.1969, 0.014));
}

// Light from the sky, with this much of it seen, and from the ground
float3 getAround(float part, float open)
{
    return cloudAbove * (open * 1.25) + cloudBelow * (0.18 * saturate(1.0 - part * 1.5) + 0.3 * saturate(1.0 - part * 7.0));
}

// About how much of the sky a place sees, where nothing has worked it out
float getUsualOpen(float part)
{
    return 0.15 + 0.6 * saturate(part);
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
