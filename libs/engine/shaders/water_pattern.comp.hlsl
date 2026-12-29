// The light that arrived as a picture, a depth in each colour, smoothed as the sun's own width does
cbuffer Settings : register(b0, space2)
{
    int side; // Pixels each way
    float3 settingsPad;
};
StructuredBuffer<uint> arrived : register(t0, space0);
[[vk::image_format("rgba16f")]] RWTexture2D<float4> result : register(u0, space1);

float readArrived(int2 at, int layer)
{
    const int2 kept = at & (side - 1);
    return (float)arrived[layer * side * side + kept.y * side + kept.x];
}

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x >= side || (int)id.y >= side)
    {
        return;
    }
    float4 total = 0.0;
    for (int i = 0; i < 9; i++)
    {
        const int2 off = int2(i % 3 - 1, i / 3 - 1);
        const float share = (float)((2 - abs(off.x)) * (2 - abs(off.y))) / (16.0 * 256.0);
        const int2 at = (int2)id.xy + off;
        total += float4(readArrived(at, 0), readArrived(at, 1), readArrived(at, 2), readArrived(at, 3)) * share;
    }
    result[id.xy] = min(total, 8.0);
}
