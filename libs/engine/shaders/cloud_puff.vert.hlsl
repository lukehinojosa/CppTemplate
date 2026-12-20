// One card of CloudPuffs. Places start from the eye, and its light changes slowly enough to find at its corners.
cbuffer Uniforms : register(b0, space1)
{
    float4x4 puffToClip;
#include "cloud_values.hlsli"
    float3 sunDirection;
    int puffLayer;
#include "fog_values.hlsli"
    float3 eye;
    float puffPad;
};

#include "fog.hlsli"
#include "cloud_lighting.hlsli"

#define LUMP 0.09 // The same as in cloud_puff.frag.hlsl

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float2 texturePlace : TEXCOORD0;
    [[vk::location(2)]] float3 normal : NORMAL;
};

struct Output
{
    float2 side : TEXCOORD0;
    float3 from : TEXCOORD1;
    float3 cloud : TEXCOORD2;
    float3 spreads : TEXCOORD3;
    float4 sunlight : TEXCOORD4; // What the air leaves of it, and how much of the shade is on the side that's seen
    float4 left : TEXCOORD5; // Of any light from there, and then how much small lumps show
    float4 place : TEXCOORD6; // In the noise, and how far up it's seen towards
    float3 towards : TEXCOORD7; // How far it is to where a lump is shaded from, in the noise
    float4 clipPosition : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.side = input.texturePlace;
    output.from = input.position * 0.001;
    output.cloud = input.normal;
    const float far = length(output.from);
    const float towardsSun = dot(output.from / max(far, 1e-4), sunDirection);
    const float3 left = getAirThrough(cloudHeight + output.from.y, far);
    output.spreads = getSpreads(towardsSun);
    // The side that's seen from above is the one the sun's on, and the cards only know what's in the middle
    const float facing = -dot(output.from / max(far, 1e-4), sunDirection * float3(0.4, 1.0, 0.4));
    output.sunlight = float4(getSunlight(puffLayer, far, towardsSun) * left, lerp(1.15, 0.32, saturate(0.5 + 2.5 * facing)));
    output.left = float4(left, cloudSpans[puffLayer].w * saturate(2.0 - far / 8.0) * 0.7);
    const float3 middle = findInNoise(puffLayer, 0.0, 0.0);
    output.place = float4(findInNoise(puffLayer, turnAlong(puffLayer, output.from.xz), cloudHeight + output.from.y - cloudSpans[puffLayer].x), output.from.y / max(far, 1e-4));
    output.towards = findInNoise(puffLayer, turnAlong(puffLayer, sunDirection.xz) * LUMP, sunDirection.y * LUMP) - middle;
    // Never too near or too far to be drawn
    const float4 clip = mul(float4(input.position, 1.0), puffToClip);
    output.clipPosition = float4(clip.xy, 0.5 * clip.w, clip.w);
    return output;
}
