// Reads the block of lumpy noise that CloudNoise.h makes. Needs cloudNoise before it.
#define NOISE_SIZE 64.0 // The same numbers as in CloudNoise.h
#define NOISE_ACROSS 8.0
#define NOISE_ROOM 66.0

// Large lumps, then small ones. Heights are the third way.
float2 readNoise(float3 place)
{
    const float3 at = frac(place);
    const float up = at.z * NOISE_SIZE;
    const float slice = min(floor(up), NOISE_SIZE - 1.0);
    const float2 corner = float2(fmod(slice, NOISE_ACROSS), floor(slice / NOISE_ACROSS)) * NOISE_ROOM + 1.0;
    const float4 both = cloudNoise.SampleLevel(cloudNoiseSampler, (corner + at.xy * NOISE_SIZE) / (NOISE_ROOM * NOISE_ACROSS), 0.0);
    return lerp(both.rg, both.ba, up - slice);
}
