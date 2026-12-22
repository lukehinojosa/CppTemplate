#include "picture.hlsli"
#include "raised_steps.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 along; // Which way this pass looks
    float across; // Pixels each way of this picture
    float repeats; // Each way in it
    float level; // Of the picture being read
    int isFirst; // It lays out heights rather than reading what the first pass made
};

float4 readAt(float2 pixel)
{
    const float2 place = pixel / across;
    return texture0.SampleLevel(texture0Sampler, isFirst != 0 ? toRepeat(place * repeats, repeats) : place, level);
}

// How far each spot is from the nearest part taller than each of three heights, in red, green and blue, and how tall it is
// itself. It takes two passes, one along each way.
float4 main(PictureVertex input) : SV_Target0
{
    const float2 here = floor(input.place * across) + 0.5;
    const float4 own = readAt(here);
    float3 nearest = FURTHEST_JUMP * FURTHEST_JUMP;
    for (int i = -FURTHEST_JUMP; i <= FURTHEST_JUMP; i++)
    {
        const float4 there = readAt(here + along * (float)i);
        const float3 aside = there.rgb * FURTHEST_JUMP;
        const float3 first = (1.0 - step(JUMP_HEIGHTS - 0.02, there.a)) * FURTHEST_JUMP * FURTHEST_JUMP;
        nearest = min(nearest, (isFirst != 0 ? first : aside * aside) + (float)(i * i));
    }
    return float4(min(sqrt(nearest) / FURTHEST_JUMP, 1.0), own.a);
}
