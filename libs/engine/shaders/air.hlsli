// The same tables as AirTables.cpp, read the same way, with heights and distances in kilometres. Needs airTables, and
// air_values.hlsli in the block of values before it.

#define SHEET float2(256.0, 51.0) // The three tables side by side in one picture
#define SHEET_SCALE 0.015625 // AirSky.cpp multiplies them by 64, to keep the faintest
#define AIR_STEPS 32
#define ALL_AROUND 0.0795774715 // One over all directions

float3 readSheet(float2 corner, float2 size, float2 place)
{
    return airTables.SampleLevel(airTablesSampler, (corner + 0.5 + saturate(place) * (size - 1.0)) / SHEET, 0.0).rgb * SHEET_SCALE;
}

// What each kilometre does at a height: 0 for scattering evenly, 1 for forwards, and 2 for all that's lost
float3 getAir(float height, float row)
{
    return readSheet(float2(0.0, row), float2(256.0, 1.0), float2(sqrt(saturate(height / airTop)), 0.0));
}

float findTop(float height, float up)
{
    const float b = (airRadius + height) * up;
    return sqrt(max(b * b - (height - airTop) * (height + 2.0 * airRadius + airTop), 0.0)) - b;
}

// How far off the ground is, or less than 0 when it's missed
float findGround(float height, float up)
{
    const float b = (airRadius + height) * up;
    const float c = height * (height + 2.0 * airRadius);
    const float inside = b * b - c;
    return up < 0.0 && inside > 0.0 ? c / (sqrt(inside) - b) : -1.0;
}

// How much light gets in from space, coming from this far up
float3 getThrough(float height, float up)
{
    const float level = sqrt(height * (height + 2.0 * airRadius));
    const float widest = sqrt(airTop * (airTop + 2.0 * airRadius));
    const float nearest = airTop - height;
    const float far = findTop(height, max(up, -level / (airRadius + height)));
    return readSheet(float2(0.0, 3.0), float2(192.0, 48.0), float2((far - nearest) / (level + widest - nearest), level / widest));
}

float3 getSunThrough(float height, float sunUp)
{
    const float horizon = -sqrt(height * (height + 2.0 * airRadius)) / (airRadius + height);
    return getThrough(height, sunUp) * saturate((sunUp - horizon) / (2.0 * airSunSize) + 0.5);
}

// Light that has been scattered many times
float3 getSpread(float height, float sunUp)
{
    return readSheet(float2(192.0, 3.0), float2(32.0, 16.0), float2(sunUp * 0.5 + 0.5, sqrt(saturate(height / airTop))));
}

// Adds up the light the air sends back along a way, with the sun this far up where it starts. Steps grow with distance
// from inside the air, and are even from outside.
void followAir(float height, float up, float sunUp, float towardsSun, float far, bool isInside, out float3 light, out float3 through)
{
    const float from = airRadius + height;
    const float c = height * (height + 2.0 * airRadius);
    const float evenly = 0.75 * ALL_AROUND * (1.0 + towardsSun * towardsSun);
    const float ahead = ALL_AROUND * (1.0 - airForwards * airForwards) / pow(max(1.0 + airForwards * airForwards - 2.0 * airForwards * towardsSun, 1e-4), 1.5);
    light = 0.0;
    through = 1.0;
    float last = 0.0;
    for (int i = 0; i < AIR_STEPS; i++)
    {
        const float part = (i + 1.0) / AIR_STEPS;
        const float next = far * (isInside ? part * part : part);
        const float middle = (last + next) * 0.5;
        const float added = middle * (2.0 * from * up + middle);
        const float now = max((c + added) / (sqrt(max(from * from + added, 0.0)) + airRadius), 0.0);
        const float sunNow = clamp((from * sunUp + middle * towardsSun) / (airRadius + now), -1.0, 1.0);
        const float3 even = getAir(now, 0.0);
        const float3 forward = getAir(now, 1.0);
        const float3 all = getAir(now, 2.0);
        const float3 given = (even * evenly + forward * ahead) * getSunThrough(now, sunNow) + (even + forward) * getSpread(now, sunNow);
        const float3 left = exp(-all * (next - last));
        light += given * through * (1.0 - left) / max(all, 1e-9);
        through *= left;
        last = next;
    }
}
