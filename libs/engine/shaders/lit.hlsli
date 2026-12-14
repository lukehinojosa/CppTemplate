// What the lit vertex shaders hand on to lit.frag.hlsl
struct LitVertex
{
    float3 position : TEXCOORD0; // In the world
    float2 texturePlace : TEXCOORD1;
    float4 color : TEXCOORD2;
    float3 normal : TEXCOORD3;
    float4 seenFromSun : TEXCOORD4;
    float4 clipPosition : SV_Position;
};
