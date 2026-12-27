// What's further off fades into a colour
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float3 color; // #c4d0dc: What things fade into
    float start; // 5 from 0 to 1000: Metres to where it begins
    float end; // 60 from 0.1 to 5000: Metres to where nothing else can be seen
    float amount; // 1 from 0 to 1: How much of it there is at the most
    int coversSky; // yes: Whether the sky is behind it too
};
#include "camera.hlsli"

float3 change(float2 place)
{
    const float far = readDistance(place);
    const float covered = smoothstep(start, max(end, start + 0.01), far) * amount;
    const bool isSky = far > 9e5;
    return lerp(readPicture(place), color, isSky && coversSky == 0 ? 0.0 : covered);
}
