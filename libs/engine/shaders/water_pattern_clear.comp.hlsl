// Nothing has arrived yet
cbuffer Settings : register(b0, space2)
{
    int count;
    float3 settingsPad;
};
RWStructuredBuffer<uint> arrived : register(u0, space1);

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if ((int)id.x < count)
    {
        arrived[id.x] = 0u;
    }
}
