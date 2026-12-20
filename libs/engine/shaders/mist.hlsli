// Fog from the grid that Mist.cpp fills, and the even fog of fog.hlsli past its end. Needs mistMap, and mist_values.hlsli and
// what fog.hlsli needs in the block of values before it.

// One picture, which holds the light and what's left of things behind, from the eye to its far side
float4 readMistAt(float2 place, float slice)
{
    if (slice < 0.0)
    {
        return float4(0.0, 0.0, 0.0, 1.0);
    }
    const float2 corner = float2(fmod(slice, mistTile.z), floor(slice / mistTile.z));
    const float2 inside = clamp(place, mistTile.xy * 0.5, 1.0 - mistTile.xy * 0.5);
    return mistMap.SampleLevel(mistMapSampler, (corner + inside) / mistTile.zw, 0.0);
}

// All of it up to a place
float4 readMist(float3 way, float depth)
{
    const float2 place = 0.5 + 0.5 * float2(dot(way, mistAcross.xyz), dot(way, mistUpward.xyz)) / max(depth, 1e-4);
    // Three of them, as straight lines between two would show as stripes
    const float at = sqrt(saturate(depth * mistAcross.w)) * mistUpward.w - 1.0;
    const float nearest = floor(at + 0.5);
    const float past = at - nearest;
    const float4 before = readMistAt(place, nearest - 1.0) * (0.5 * (0.5 - past) * (0.5 - past));
    const float4 after = readMistAt(place, min(nearest + 1.0, mistUpward.w - 1.0)) * (0.5 * (0.5 + past) * (0.5 + past));
    return before + readMistAt(place, nearest) * (0.75 - past * past) + after;
}

// For clouds, which are dimmed by all of that even fog and drawn over a sky that has mist in front of it. This far is in metres.
float4 swapForMist(float4 found, float3 from, float3 direction, float far)
{
    if (mistAhead.w <= 0.0)
    {
        return found;
    }
    const float facing = max(dot(direction, mistAhead.xyz), 0.01);
    const float depth = min(1.0 / mistAcross.w, far * facing);
    const float3 way = direction * (depth / facing);
    const float4 mist = readMist(way, depth);
    const float change = min(mist.a / max(getClearness(from, from + way), 0.01), 1.0 / max(found.a, 0.01));
    return float4(found.rgb * change + mist.rgb * (found.a * change), found.a * change);
}

// Where the grid ends on the way to a place, which is where even fog takes over, or the place itself when that's nearer
float3 findMistEnd(float3 from, float3 to)
{
    if (mistAhead.w <= 0.0)
    {
        return from;
    }
    const float3 way = to - mistEye;
    return mistEye + way * min(1.0 / max(dot(way, mistAhead.xyz) * mistAcross.w, 1e-6), 1.0);
}

// Only what the grid holds, in front of something that's had any even fog past it added
float3 putMistBefore(float3 light, float3 to)
{
    if (mistAhead.w <= 0.0)
    {
        return light;
    }
    const float3 way = to - mistEye;
    const float4 mist = readMist(way, dot(way, mistAhead.xyz));
    return light * mist.a + mist.rgb;
}

float3 addMist(float3 light, float3 from, float3 to)
{
    return putMistBefore(addFog(light, findMistEnd(from, to), to), to);
}
