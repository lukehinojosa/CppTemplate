// As through goggles for the dark, which make one colour of everything
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float3 color; // #70ff80: What it all is seen in
    float boost; // 3 from 1 to 16: How much brighter dark places get
    float grain; // 0.12 from 0 to 0.5: Specks that change all the time
    float reach; // 0.48 from 0.1 to 1: How wide the round part that can be seen through is
    int isRound; // yes: Whether it's black outside that
};
#include "camera.hlsli"

float3 change(float2 place)
{
    const float light = getBrightness(readPicture(place));
    const float seen = 1.0 - pow(1.0 - saturate(light), boost);
    const float specks = (scatter(floor(place * size * 0.5) + floor(time * 24.0) % 97.0) - 0.5) * grain;
    const float2 fromMiddle = (place - 0.5) * float2(size.x / size.y, 1.0);
    const float edge = isRound != 0 ? 1.0 - smoothstep(reach * 0.85, reach, length(fromMiddle)) : 1.0;
    return color * saturate(seen + specks) * edge;
}
