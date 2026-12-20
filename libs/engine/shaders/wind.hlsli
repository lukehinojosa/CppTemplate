// The same wind as Wind.cpp. Needs wind_values.hlsli in the block of values before it.

float2 getWind(float3 at)
{
    const float2 place = at.xz;
    float2 gust = 0.0;
    for (int i = 0; i < 8; i++)
    {
        float across;
        float along;
        sincos(dot(windWaves[i].xy, place) + windWaves[i].z, across, along);
        gust += float2(across, windWaves[i].x > 0.0 ? along : -along) * windWaves[i].w;
    }
    float3 blow = windBlow.xyz;
    for (int layer = 0; layer < 4; layer++)
    {
        blow = lerp(blow, windHigher[layer].xyz, saturate((at.y - windSpans[layer].x) * windSpans[layer].y));
    }
    gust = clamp(gust, -1.0, 1.0) * blow.z;
    return blow.xy * (1.0 + gust.x) + float2(-blow.y, blow.x) * (gust.y * 0.35);
}

// Leans something over from its foot, as far as the wind pushes it, without making it longer. Each copy rocks in its own time.
// How far everything has been moved since then is only for which gust it's in.
float3 bendInWind(float3 position, float3 foot, float3 moved, float sway)
{
    const float height = position.y - foot.y;
    if (sway <= 0.0 || height <= 0.0)
    {
        return position;
    }
    const float2 wind = getWind(foot + moved);
    // Light things rock faster, and tops follow their stems
    const float beat = windBlow.w * (1.3 + 0.4 * min(sway, 5.0)) - 0.2 * height + dot(foot.xz, float2(1.7, 2.3));
    const float shiver = sin(windBlow.w * 8.0 + dot(position, float3(5.1, 3.7, 4.3)));
    const float2 pushed = wind * (1.0 + 0.3 * sin(beat) + 0.06 * shiver) + float2(-wind.y, wind.x) * (0.2 * sin(beat * 0.73 + 1.3));
    float2 lean = pushed * (0.01 * sway * height * height);
    // However hard it blows, it never lies flat
    const float far = dot(lean, lean) / (height * height);
    lean *= rsqrt(1.0 + far * 2.5);
    const float left = sqrt(max(height * height - dot(lean, lean), 0.0));
    return float3(position.x + lean.x, foot.y + left, position.z + lean.y);
}
