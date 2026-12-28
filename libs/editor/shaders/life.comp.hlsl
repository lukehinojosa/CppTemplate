// Conway's Game of Life: cells that live or die by how many live around them.
// Suits: width 128, height 128, smooth no
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    int every; // 6 from 1 to 60: Sixtieths of a second between one generation and the next
    float full; // 0.3 from 0 to 1: How many live at the start
    float fading; // 0.9 from 0 to 0.99: How long what died can still be seen
    float3 living; // #b8ff9a: The colour of a cell that lives,
    float3 fallen; // #274a8c: of one that has just died,
    float3 empty; // #080a12: and where there has been none
};
#include "canvas.hlsli"

// Whether it lives, and how much is left to see of it
float4 work(int2 at)
{
    if (turn == 0)
    {
        const float alive = random(at, 1u) < full ? 1.0 : 0.0;
        return float4(alive, alive, 0.0, 0.0);
    }
    const float4 now = get(at);
    if (turn % max(every, 1) != 0)
    {
        return now;
    }
    float around = -now.x;
    for (int y = -1; y <= 1; y++)
    {
        for (int x = -1; x <= 1; x++)
        {
            around += get(at + int2(x, y)).x;
        }
    }
    bool isAlive = (around > 2.5 && around < 3.5) || (now.x > 0.5 && around > 1.5 && around < 2.5);
    // What it reacts to stirs it up
    if (hasOther != 0 && otherAway < 0.5 && length(float2(at) + 0.5 - otherPixel) < 3.0)
    {
        isAlive = random(at, uint(turn)) < 0.5;
    }
    return float4(isAlive ? 1.0 : 0.0, isAlive ? 1.0 : now.y * fading, 0.0, 0.0);
}

float4 show(int2 at)
{
    const float4 now = get(at);
    return float4(now.x > 0.5 ? living : lerp(empty, fallen, now.y), 1.0);
}
