// Covers all of both eyes' pictures. The first row is the one the graphics library stores first.
struct Corner
{
    float2 place : TEXCOORD0;
    float4 position : SV_Position;
};

Corner main(uint number : SV_VertexID)
{
    Corner corner;
    corner.place = float2((number << 1) & 2, number & 2);
    corner.position = float4(corner.place * 2.0 - 1.0, 0.0, 1.0);
    return corner;
}
