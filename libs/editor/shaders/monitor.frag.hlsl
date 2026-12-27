// An old monitor, with its lines and its stripes of red, green and blue
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float lines; // 240 from 60 to 1080: From top to bottom
    float darkness; // 0.35 from 0 to 1: Between the lines
    float stripes; // 0.2 from 0 to 1: How much the red, green and blue parts show
    float glow; // 1.25 from 1 to 2: Makes up for what the lines take away
    float flicker; // 0.02 from 0 to 0.2: How much its brightness wavers
};
#include "camera.hlsli"

float3 change(float2 place)
{
    const float turn = 6.2831853;
    const float row = place.y * lines;
    const float3 color = lerp(readPicture(place), readPicture(float2(place.x, (floor(row) + 0.5) / lines)), 0.6);
    // Too many lines for the window would make patterns that aren't there
    const float room = saturate(size.y / lines - 1.0);
    const float between = 1.0 - darkness * room * (0.5 + 0.5 * cos(row * turn));
    const float which = floor(place.x * size.x) % 3.0;
    const float3 part = float3(which < 0.5 ? 1.0 : 0.0, abs(which - 1.0) < 0.5 ? 1.0 : 0.0, which > 1.5 ? 1.0 : 0.0);
    const float wavers = 1.0 - flicker * (0.5 + 0.5 * sin(time * 50.0));
    return color * between * lerp(1.0, part * 1.8, stripes) * glow * wavers;
}
