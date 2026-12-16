#include "picture.hlsli"

#define SLICES 3
#define STEPS 4
#define HALF_TURN 3.14159265

Texture2D texture0 : register(t0, space2); // How far away everything is, as the card stores it
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float4 toDepth; // Turns what the card stores back into metres
    float4 toPlace; // And a place on the screen into one in front of the eye
    float2 texel;
    float radius; // In metres
    float pixelsPerUnit; // How many pixels a metre takes up, a metre away
    float furthest;
};

float readDepth(float2 place)
{
    return toDepth.x / (toDepth.y - texture0.SampleLevel(texture0Sampler, place, 0.0).r);
}

float3 getPlace(float2 place)
{
    const float depth = readDepth(place);
    return float3((place * toPlace.xy + toPlace.zw) * depth, -depth);
}

float3 getNormal(float2 place, float3 middle)
{
    // From whichever neighbour is nearer on each side, so edges stay sharp
    const float3 right = getPlace(place + float2(texel.x, 0.0)) - middle;
    const float3 left = middle - getPlace(place - float2(texel.x, 0.0));
    const float3 up = getPlace(place + float2(0.0, texel.y)) - middle;
    const float3 down = middle - getPlace(place - float2(0.0, texel.y));
    return normalize(cross(abs(right.z) < abs(left.z) ? right : left, abs(up.z) < abs(down.z) ? up : down));
}

float findHorizon(float2 place, float2 way, float3 middle, float3 toEye, float least, float start)
{
    float horizon = least;
    for (int i = 0; i < STEPS; i++)
    {
        const float part = (i + start) / STEPS;
        const float3 offset = getPlace(place + way * part * part) - middle;
        const float away = length(offset);
        const float reach = saturate(2.0 - 2.0 * away / radius);
        // A little lower than it seems, as flat ground would otherwise shade itself where the depths are rounded
        horizon = max(horizon, lerp(least, dot(offset, toEye) / max(away, 1e-4) - 0.06, reach));
    }
    return horizon;
}

// Looks along a few lines for how much of the sky above a surface is hidden, after Jimenez
float4 main(PictureVertex input) : SV_Target0
{
    const float3 middle = getPlace(input.place);
    const float depth = -middle.z;
    if (depth > furthest)
    {
        return float4(1.0, min(depth, 60000.0), 0.0, 1.0);
    }
    const float3 toEye = normalize(-middle);
    const float3 normal = getNormal(input.place, middle);
    const float2 pixel = floor(input.clipPosition.xy);
    const float turn = frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
    const float start = 0.25 + 0.75 * frac(52.9829189 * frac(dot(pixel + 47.0, float2(0.00583715, 0.06711056))));
    const float reach = min(radius * pixelsPerUnit / depth, 160.0);
    float seen = 0.0;
    for (int slice = 0; slice < SLICES; slice++)
    {
        const float angle = (slice + turn) * HALF_TURN / SLICES;
        const float2 way = float2(cos(angle), sin(angle));
        const float3 along = float3(way, 0.0);
        const float3 flat = along - toEye * dot(along, toEye);
        const float3 axis = normalize(cross(flat, toEye));
        const float3 inSlice = normal - axis * dot(normal, axis);
        const float amount = max(length(inSlice), 1e-4);
        const float tilt = sign(dot(flat, inSlice)) * acos(clamp(dot(inSlice, toEye) / amount, -1.0, 1.0));
        const float2 offset = way * texel * reach;
        const float behind = acos(findHorizon(input.place, -offset, middle, toEye, cos(tilt - HALF_TURN * 0.5), start));
        const float ahead = acos(findHorizon(input.place, offset, middle, toEye, cos(tilt + HALF_TURN * 0.5), start));
        const float h0 = tilt + max(-behind - tilt, -HALF_TURN * 0.5);
        const float h1 = tilt + min(ahead - tilt, HALF_TURN * 0.5);
        const float a = -cos(2.0 * h0 - tilt) + cos(tilt) + 2.0 * h0 * sin(tilt);
        const float b = -cos(2.0 * h1 - tilt) + cos(tilt) + 2.0 * h1 * sin(tilt);
        seen += amount * 0.25 * (a + b);
    }
    const float nooks = saturate(seen / SLICES);
    return float4(lerp(nooks, 1.0, saturate(depth / furthest * 4.0 - 3.0)), depth, 0.0, 1.0);
}
