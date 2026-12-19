// What Lighting tells every shader that works out light, inside its block of values
    float4 ambientCube[6]; // Light arriving from +x, -x, +y, -y, +z and -z
    float3 sunDirection;
    float sunSize; // How far its edge is from its middle, as an angle
    float3 sunColor;
    float bakedRange;
    float3 skyAbove; // What shiny things reflect
    int lightCount;
    float3 skyLevel;
    int rayParts; // What rays are followed for
    float3 skyBelow;
    float raySeed; // Another number every frame
    float3 openAbove; // What there is past everything solid, which rays reach when they meet nothing
    float openAmount; // How much of the sky's light there is
    float3 openLevel;
    float openPad1;
    float3 openBelow;
    float openPad2;
#include "fog_values.hlsli"
    float4 lightPlace[MOST_LIGHTS]; // And how far each reaches
    float4 lightColor[MOST_LIGHTS]; // And its kind and shadow
    float4 lightAim[MOST_LIGHTS]; // And its size
    float4 lightSide[MOST_LIGHTS];
