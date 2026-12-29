// Over the whole view, for water_inside.frag.hlsl
cbuffer Uniforms : register(b0, space1)
{
    float3 insideCorner; // From the eye to the lowest left corner of what it sees, one metre ahead
    float spare0;
    float3 insideRight; // And from there to the others
    float spare1;
    float3 insideUp;
    float spare2;
};

struct Output
{
    float3 way : TEXCOORD0; // From the eye, one metre ahead
    float4 clipPosition : SV_Position;
};

Output main([[vk::location(0)]] float4 corner : POSITION)
{
    Output output;
    output.way = insideCorner + insideRight * (corner.x * 0.5 + 0.5) + insideUp * (corner.y * 0.5 + 0.5);
    output.clipPosition = float4(corner.xy, 0.99999, 1.0); // Behind everything, where that counts
    return output;
}
