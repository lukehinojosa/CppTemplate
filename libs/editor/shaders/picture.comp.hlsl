// Rings that spread from the middle. A shader like this paints a picture on the Shape beside it:
//  - work() is done to each pixel 60 times a second, and gives four numbers to keep for it, as large or small as you like.
//  - show() then gives its colour, as red, green, blue and one more that isn't used.
//  - at is which pixel it is from the top left, and size is how many there are each way.
//  - get(at + int2(1, 0)) is what was kept of the one to the right: the last time in work(), and just now in show().
//  - time, turn, which counts how often it has been done, and otherPixel, which is where the object it reacts to is.
// A line such as the next one says what suits it when it's put in a scene.
// Suits: width 256, height 256, smooth yes, glowing yes
// Values here are in the Inspector: what they are at first, from the least to the most, and what they're for.
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    float rings; // 8 from 1 to 60: From the middle to the edge
    float speed; // 0.5 from -5 to 5: How many go by each second
    float3 light; // #7fd6ff: The colour of a ring,
    float3 dark; // #101830: and between them
};
#include "canvas.hlsli"

float4 work(int2 at)
{
    const float away = length((float2(at) + 0.5) / size - 0.5) * 2.0;
    return float4(0.5 + 0.5 * sin((away * rings - time * speed) * 6.2831853), 0.0, 0.0, 0.0);
}

float4 show(int2 at)
{
    return float4(lerp(dark, light, get(at).x), 1.0);
}
