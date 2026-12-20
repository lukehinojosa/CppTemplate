// What's behind the cards on one face of the picture of every way: clouds too thin or too far off to need any
#include "picture.hlsli"

Texture2D cloudMap : register(t0, space2);
SamplerState cloudMapSampler : register(s0, space2);
Texture2D cloudNoise : register(t1, space2);
SamplerState cloudNoiseSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "cloud_values.hlsli"
    float3 sunDirection;
    float facePad;
    float3 eye;
    float eyePad;
#include "fog_values.hlsli"
    float2 cardsHidden; // Kilometres within which so many of the lowest layers are left out
    float2 hiddenPad;
};

#include "fog.hlsli"
#include "clouds.hlsli"
#include "cloud_faces.hlsli"

float4 main(PictureVertex input) : SV_Target0
{
    float distance;
    return seeSheets(fromFacePlace(input.place), cardsHidden, distance);
}
