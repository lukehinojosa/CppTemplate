// What casts shadows with holes in them, where its picture is see-through
struct HoledCaster
{
    float2 texturePlace : TEXCOORD0;
    float4 clipPosition : SV_Position;
};
