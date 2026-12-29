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
    float lookPad1;
    float3 lookTakes; // How much of each colour a metre of it takes
    float lookPad2;
#include "whitecap_values.hlsli"
