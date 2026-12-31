// Puts one picture into a corner of a larger one
cbuffer Settings : register(b0, space2)
{
    int wide; // Pixels each way
    int right; // Where it goes
    int down;
};

Texture2D from : register(t0, space0);
SamplerState fromSampler : register(s0, space0);
[[vk::image_format("rgba16f")]] RWTexture2D<float4> result : register(u0, space1);

[numthreads(8, 8, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x < wide && (int)id.y < wide)
    {
        result[int2((int)id.x + right, (int)id.y + down)] = from.SampleLevel(fromSampler, ((float2)id.xy + 0.5) / (float)wide, 0.0);
    }
}
