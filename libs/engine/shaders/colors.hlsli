// Light adds up in amounts, while pictures and the screen hold colours as they look. The 3D scene is kept the way the
// screen wants it, but without a most, so anything unlit can be drawn as it is.
float3 toLight(float3 shown)
{
    return shown * (shown * (shown * 0.305306011 + 0.682171111) + 0.012522878);
}

// For colours brighter than white too
float3 toLightUnbounded(float3 shown)
{
    return lerp(shown / 12.92, pow(max((shown + 0.055) / 1.055, 0.0), 2.4), step(0.04045, shown));
}

float3 toScreen(float3 light)
{
    return max(1.055 * pow(max(light, 0.0), 0.416666667) - 0.055, 0.0);
}

// Leaves ordinary colours alone and eases very bright ones towards white, after Khronos's PBR Neutral
float3 fitBrightness(float3 color)
{
    const float start = 0.76;
    const float peak = max(color.r, max(color.g, color.b));
    if (peak < start)
    {
        return color;
    }
    const float room = 1.0 - start;
    const float newPeak = 1.0 - room * room / (peak + room - start);
    const float3 kept = color * newPeak / peak;
    const float3 whitened = lerp(newPeak.xxx, kept, 1.0 / (0.15 * (peak - newPeak) + 1.0));
    // Film takes each colour by itself, which turns bright orange yellow rather than pink
    const float3 filmed = lerp(color, 1.0 - room * room / (max(color, start) + room - start), step(start, color));
    return lerp(whitened, filmed, 0.7);
}
