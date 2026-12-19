#include "octahedron.hlsli"

#define SHARPEST_ROUGHNESS 0.08 // The same numbers as in Reflections.cpp
#define REFLECTION_LEVELS 6
#define ROOM_EDGE 0.35 // Metres over which a room's reflections fade into the next

// What a room looks like this way from a place in it, and how much of the place is in it
float3 readRoom(int room, float3 direction, float level)
{
    const float size = exp2(-level);
    const float2 map = float2(2.0, reflectionRows); // In the largest squares
    const float pixels = reflectionSize * size;
    const float2 inside = (toSquare(direction) * (pixels - 2.0) + 1.0) / pixels;
    const float2 corner = float2(2.0 - 2.0 * size, (float)room);
    return reflectionMap.SampleLevel(reflectionMapSampler, (corner + inside * size) / map, 0.0).rgb;
}

// The sky as something this rough reflects it
float3 readSky(float3 direction, float roughness)
{
    const float level = saturate((roughness - SHARPEST_ROUGHNESS) / (1.0 - SHARPEST_ROUGHNESS)) * (REFLECTION_LEVELS - 1);
    const float lower = min(floor(level), REFLECTION_LEVELS - 2.0);
    return lerp(readRoom(skyRow, direction, lower), readRoom(skyRow, direction, lower + 1.0), level - lower);
}

float3 getOutside(float3 direction, float roughness)
{
    return skyRow >= 0 && bakedRange <= 0.0 ? readSky(direction, roughness) : getReflected(direction, roughness);
}

// Which way something reflected lies from where the room's picture was taken, if it's on the walls
float3 seeFromMiddle(int room, float3 position, float3 direction)
{
    const float3 way = float3(direction.x < 0.0 ? min(direction.x, -1e-5) : max(direction.x, 1e-5),
                              direction.y < 0.0 ? min(direction.y, -1e-5) : max(direction.y, 1e-5),
                              direction.z < 0.0 ? min(direction.z, -1e-5) : max(direction.z, 1e-5));
    const float3 reach = max((roomLow[room].xyz - position) / way, (roomHigh[room].xyz - position) / way);
    const float3 met = position + way * max(min(reach.x, min(reach.y, reach.z)), 0.0);
    return normalize(met - roomPlace[room].xyz);
}

float4 getRoom(float3 position, float3 direction, float roughness)
{
    float4 total = 0.0;
    const float level = saturate((roughness - SHARPEST_ROUGHNESS) / (1.0 - SHARPEST_ROUGHNESS)) * (REFLECTION_LEVELS - 1);
    const float lower = min(floor(level), REFLECTION_LEVELS - 2.0);
    for (int i = 0; i < MOST_ROOMS && i < roomCount; i++)
    {
        const float3 nearest = min(position - roomLow[i].xyz, roomHigh[i].xyz - position);
        const float depth = min(nearest.x, min(nearest.y, nearest.z)) + 0.05;
        const float share = saturate(depth / ROOM_EDGE) + (depth > 0.0 ? 0.001 : 0.0);
        if (share <= 0.0)
        {
            continue;
        }
        const float3 seen = seeFromMiddle(i, position, direction);
        const float3 found = lerp(readRoom(i, seen, lower), readRoom(i, seen, lower + 1.0), level - lower);
        total += float4(found, 1.0) * share;
    }
    return total.a > 0.0 ? float4(total.rgb / total.a, saturate(total.a * 4.0)) : 0.0;
}
