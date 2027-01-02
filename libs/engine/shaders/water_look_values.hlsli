// What WaterSheet tells water_lit.frag.hlsl, inside its block of values
    float4x4 toClip;
    float4x4 lightViewProj;
    float4 sceneSpan; // One over the size of the picture so far, then half of the view's in pixels, less than none when its top comes first
    float4 sceneEnds; // The view's lowest and highest pixels in it
    float4 distancePlace; // From its pixels to places in the picture of how far off things are
    float2 distanceScale; // From what that stores to metres, or 0 without one
    float ripplesSteep;
    float waterTurn; // How often what drifts along has started over
    float3 waterColor;
    float insideNearest; // How far ahead a view under water begins to see, or 0 for none
    float3 lookTakes; // How much of each colour a metre of it takes
    float insideAcross; // How many places waterLightMap has each way
    float3 insideLevel; // How high the surface is right over the eye, and how that rises along x and z
    float insidePlain; // Lighting::fog is the water already
    float4 deepens; // Around where, how far the sheet goes from there, and how far from its edges it looks deeper than it is
    float2 foamLeans; // Which way waves go, as their foam runs down their fronts, or none
#include "whitecap_values.hlsli"
