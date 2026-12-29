// The water between the eye and everything solid, wherever the lens is under it, with the line where the surface crosses that
#define IS_WATER
#include "lit_surface.hlsli"
#include "water_see.hlsli"
#include "air_lit.hlsli"
#include "water_inside.hlsli"

struct Input
{
    float3 way : TEXCOORD0; // From the eye, one metre ahead
    float4 clipPosition : SV_Position;
};

static const float CLINGS = 0.02; // How far water climbs up the lens, next to how much of the world it covers

// As the surface is drawn, in triangles between the places it's known at
float findLevelExactly(float2 place)
{
    const float size = insideAcross;
    const float2 at = (place - waterLightPlace.xy) * waterLightPlace.z * size - 0.5;
    const float2 low = floor(at);
    const float2 past = at - low;
    if (waterLightPlace.z <= 0.0 || size < 2.0 || any(low < 0.0) || any(low + 1.0 >= size))
    {
        return findLevel(place);
    }
    const float4 first = waterLightMap.SampleLevel(waterLightMapSampler, (low + 0.5) / size, 0.0);
    const float4 right = waterLightMap.SampleLevel(waterLightMapSampler, (low + float2(1.5, 0.5)) / size, 0.0);
    const float4 down = waterLightMap.SampleLevel(waterLightMapSampler, (low + float2(0.5, 1.5)) / size, 0.0);
    const float4 last = waterLightMap.SampleLevel(waterLightMapSampler, (low + 1.5) / size, 0.0);
    if (min(min(first.a, right.a), min(down.a, last.a)) < 0.5)
    {
        return -1e6;
    }
    const float near = first.g + (right.g - first.g) * past.x + (down.g - first.g) * past.y;
    const float far = last.g + (down.g - last.g) * (1.0 - past.x) + (right.g - last.g) * (1.0 - past.y);
    return (past.x + past.y < 1.0 ? near : far) + waterLightPlace.w;
}

float4 main(Input input) : SV_Target0
{
    const float2 pixel = input.clipPosition.xy;
    const float longer = length(input.way);
    const float3 direction = input.way / longer;
    const float3 start = viewPos + input.way * insideNearest;
    const float under = findLevelExactly(start.xz) - start.y;
    const float tall = insideNearest * CLINGS;
    clip(under + tall);
    // Right at the line it's a thick edge of water, which bends what's behind it a lot
    const float edge = 1.0 - saturate(abs(under) / tall);
    const float2 aside = float2(0.0, edge * edge * sceneSpan.w * 0.12);
    const float ahead = distanceScale.x != 0.0 ? readDistance(pixel) : 1e4;
    Inside inside = (Inside)0;
    inside.clear = 1.0;
    if (under > 0.0)
    {
        inside = lookInside(start, direction, max(ahead - insideNearest, 0.0) * longer, pixel);
    }
    const float3 light = inside.light * exposure;
    const float3 seen = readScene(pixel + aside) * inside.clear + (isUnbounded != 0 ? light : fitBrightness(light));
    return float4(toScreen(seen * (1.0 - 0.45 * edge)), 1.0);
}
