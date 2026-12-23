#include "moved_mesh.hlsli"

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 mvpBefore;
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
};

MovedVertex main(Input input)
{
    const float4 place = float4(input.position, 1.0);
    return describeMoved(mul(place, mvp), mul(place, mvpBefore));
}
