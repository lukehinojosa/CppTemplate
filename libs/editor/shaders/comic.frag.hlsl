// A printed comic: few colours, dots in the shadows, and ink where one thing ends and another begins
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float dots; // 7 from 3 to 30: From one dot to the next, in pixels
    float shades; // 5 from 2 to 12: How many there are of each colour
    float ink; // 1 from 0 to 1: How dark the lines are
    float inkWidth; // 1.5 from 0.5 to 6: In pixels
    float3 inkColor; // #1a1420: Of the lines and dots
};
#include "camera.hlsli"

float readEdge(float2 place, float2 by)
{
    const float before = readDistance(place - by);
    const float after = readDistance(place + by);
    const float here = readDistance(place);
    // Goes by how far off it is, so floors that lean away have none
    const float bends = abs(1.0 / before + 1.0 / after - 2.0 / here) * here;
    const float changes = abs(getBrightness(readPicture(place - by)) - getBrightness(readPicture(place + by)));
    return max(smoothstep(0.04, 0.12, bends), smoothstep(0.25, 0.5, changes));
}

float3 change(float2 place)
{
    const float3 color = readPicture(place);
    const float light = getBrightness(color);
    const float shown = (floor(light * shades) + 0.5) / shades;
    const float3 few = saturate(color * (shown / max(light, 0.02)));
    const float2 at = place * size / dots;
    const float2 turned = float2(at.x + at.y, at.y - at.x) * 0.70710678;
    const float fromDot = length(frac(turned) - 0.5);
    const float dotSize = saturate(0.45 - light) * 1.1;
    const float isDot = 1.0 - smoothstep(dotSize - 1.0 / dots, dotSize + 0.5 / dots, fromDot);
    const float edge = max(readEdge(place, float2(pixel.x * inkWidth, 0.0)), readEdge(place, float2(0.0, pixel.y * inkWidth)));
    return lerp(lerp(few, inkColor, isDot * 0.6), inkColor, edge * ink);
}
