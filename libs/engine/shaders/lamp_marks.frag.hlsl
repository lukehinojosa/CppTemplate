#include "picture.hlsli"

#define MOST_LAMP_PAGES 15

Texture2D texture0 : register(t0, space2); // How far away what was marked for the sun is, as the card stores it
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
#include "page_values.hlsli"
    float4 lampPlaces[MOST_LAMP_PAGES]; // And how far each reaches, or 0
    float4 lampAims[MOST_LAMP_PAGES]; // For those that only look one way, then how far aside
    float2 texel; // Of what's read
    float2 aside; // Which of the four pixels under each of these to read
    int turn; // Another number every frame
    int markPad;
    float2 markPad2;
};

#include "six.hlsli"
#include "lamp_sizes.hlsli"

// Which page of a lamp's shadow map a spot needs, packed as VirtualShadows::readLamps() takes it, or 0
float markLamp(int which, float3 position, int coarser)
{
    const float3 from = position - lampPlaces[which].xyz;
    if (length(from) >= lampPlaces[which].w)
    {
        return 0.0;
    }
    const float3 ahead = lampAims[which].xyz;
    const float reach = lampAims[which].w;
    int face = 0;
    float3 seen;
    if (any(ahead != 0.0))
    {
        const float3 upright = abs(ahead.y) > 0.99 ? float3(0.0, 0.0, 1.0) : float3(0.0, 1.0, 0.0);
        const float3 right = normalize(cross(ahead, upright));
        seen = float3(dot(from, right), dot(from, cross(right, ahead)), dot(from, ahead));
    }
    else
    {
        seen = findInSix(from, face);
    }
    const float2 inside = seen.xy / (max(seen.z, 1e-3) * reach) * 0.5 + 0.5;
    if (seen.z <= 1e-3 || any(inside < 0.0) || any(inside >= 1.0))
    {
        return 0.0;
    }
    const int mip = min(getLampMip(seen.z, reach, position - pageEye) + coarser, LAMP_PAGE_MIPS - 1);
    const int2 page = (int2)(inside * getLampCells(mip));
    return 1.0 + which + 16.0 * (face + 8.0 * (mip + 8.0 * (page.x + 32.0 * page.y)));
}

float4 main(PictureVertex input) : SV_Target0
{
    const int2 pixel = (int2)input.clipPosition.xy;
    const int2 from = pixel * 2 + (int2)aside;
    const float stored = texture0.Load(int3(from, 0)).r;
    float4 marks = 0.0;
    if (stored >= 1.0)
    {
        return marks;
    }
    const float2 across = (from + 0.5) * texel;
    const float3 position = eye + (rayCorner + rayAcross * across.x + rayAlong * across.y) * (depthScale / (depthEnd - stored));
    // Now and then a coarser one, for the soft edges that read from those
    const int turned = pixel.x + pixel.y * 2 + turn;
    const int coarser = (turned & 7) == 0 ? 2 : (turned & 7) == 4 ? 1 : 0;
    // There may be more than four lamps here, so each time it starts with another
    const int first = (pixel.x + pixel.y * 3 + turn * 4) % MOST_LAMP_PAGES;
    int found = 0;
    for (int i = 0; i < MOST_LAMP_PAGES; i++)
    {
        const float mark = markLamp((first + i) % MOST_LAMP_PAGES, position, coarser);
        if (mark > 0.0 && found < 4)
        {
            marks[found] = mark;
            found++;
        }
    }
    return marks;
}
