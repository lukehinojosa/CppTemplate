// What the lit vertex shaders hand on to lit.frag.hlsl
struct LitVertex
{
    float3 position : TEXCOORD0; // In the world
    float2 texturePlace : TEXCOORD1;
    // Centroid keeps these inside their triangle, as just outside the tiny ones of far trees they're wildly different
    centroid float4 color : TEXCOORD2;
    centroid float3 normal : TEXCOORD3;
    float4 seenFromSun : TEXCOORD4;
    float2 bakedPlace : TEXCOORD5; // In the picture of baked light
#ifdef IS_RAISED
    float3 toEye : TEXCOORD6; // From here, for whichever of a headset's eyes it's drawn for
    float3 toEyeFromSun : TEXCOORD7; // The same way, across the sun's map
    float2 ahead : TEXCOORD8; // How far ahead of the eye it is, and what the depth of the eye itself would be
#endif
    float4 clipPosition : SV_Position;
};

// Keeps the length the mesh gave it, which says how much that corner counts between it and the others
float3 turnNormal(float3 turned, float3 given)
{
    return normalize(turned) * length(given);
}
