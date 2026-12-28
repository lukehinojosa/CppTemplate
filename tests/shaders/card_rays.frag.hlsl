// The same as card_rays.comp.hlsl for a pixel each, red where it finds the same as that did and green where it doesn't
#include "card_rays.hlsli"

struct Input
{
    float4 clipPosition : SV_Position;
    [[vk::location(0)]] float2 texCoord : TEXCOORD0;
};

#ifdef HAS_RAYS
[[vk::binding(4, RAY_SPACE)]] StructuredBuffer<float4> sharedStarts;
[[vk::binding(5, RAY_SPACE)]] StructuredBuffer<float4> sharedDrops;

float4 main(Input input) : SV_Target
{
    const uint which = (uint)input.clipPosition.x;
    const bool isSame = abs(findDrop(sharedStarts[which].xyz) - sharedDrops[which].x) < 0.001;
    return float4(isSame ? 1.0 : 0.0, isSame ? 0.0 : 1.0, 0.0, 1.0);
}
#else
float4 main(Input input) : SV_Target
{
    return float4(0.0, 0.0, 1.0, 1.0);
}
#endif
