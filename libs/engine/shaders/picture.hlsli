// What picture.vert.hlsl hands on to everything that's drawn over a whole picture
struct PictureVertex
{
    float2 place : TEXCOORD0; // In the picture being read
    float4 clipPosition : SV_Position;
};
