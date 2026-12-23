// What redraws whatever has moved by itself into the picture of how everything has moved
struct MovedVertex
{
    float3 now : TEXCOORD0; // Across, up and depth, before dividing
    float3 before : TEXCOORD1;
    float4 clipPosition : SV_Position;
};

MovedVertex describeMoved(float4 now, float4 before)
{
    MovedVertex output;
    output.now = now.xyw;
    output.before = before.xyw;
    output.clipPosition = now;
    return output;
}
