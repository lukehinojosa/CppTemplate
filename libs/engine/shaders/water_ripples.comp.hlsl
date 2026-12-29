// Small waves as slopes, from many that each go their own way. Their squares are kept too, so that how rough it is stays known
// once they're blended together far off.
cbuffer Settings : register(b0, space2)
{
    int side; // Pixels each way
    int count;
    float2 settingsPad;
    float4 ripples[48]; // How many times each repeats along x and z, how steep it is, and where in its turn it is
};
[[vk::image_format("rgba16f")]] RWTexture2D<float4> result : register(u0, space1);

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x >= side || (int)id.y >= side)
    {
        return;
    }
    const float2 place = ((float2)id.xy + 0.5) / (float)side * 6.2831853;
    float2 slope = 0.0;
    for (int i = 0; i < count; i++)
    {
        const float4 one = ripples[i];
        slope += normalize(one.xy) * (one.z * cos(dot(one.xy, place) + one.w));
    }
    result[id.xy] = float4(slope, slope * slope);
}
