// Turns a scene's points that are seen into pictures
#include "scene_point.hlsli"

cbuffer Settings : register(b0, space2)
{
    float4x4 toWorld;
    float3 eye;
    float scale;
    float3 flatForward;
    int isFlat;
    float3 flatRight;
    int isGlowing;
    float4 part; // Of the whole picture
    float3 sunDirection;
    float valuesPad;
#include "fog_values.hlsli"
};
#include "fog.hlsli"
#include "sprites.hlsli"

StructuredBuffer<Point> points : register(t0, space0);
StructuredBuffer<uint2> keys : register(t1, space0);
StructuredBuffer<uint> counts : register(t2, space0);
RWStructuredBuffer<Sprite> sprites : register(u0, space1);

static const float TOO_NEAR = 0.15; // As in EffectDrawing.cpp
static const float NEAR = 0.8;

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (id.x >= counts[1])
    {
        return;
    }
    const Point one = points[keys[id.x].y];
    const float3 place = mul(float4(one.place, 1.0), toWorld).xyz;
    const Facing facing = face(eye, place, flatForward, flatRight, isFlat != 0);
    const float solid = saturate(one.color.a) * (isFlat != 0 ? 1.0 : saturate((distance(eye, place) - TOO_NEAR) / (NEAR - TOO_NEAR)));
    float4 color = float4(one.color.rgb * solid, isGlowing != 0 ? 0.0 : solid);
    if (isFlat == 0)
    {
        color = fadeIntoFog(color, eye, place);
    }
    Sprite made;
    made.place = place;
    made.high = one.size * scale * 0.5;
    made.right = facing.right * made.high;
    made.color = packColor(color);
    made.part = part;
    sprites[id.x] = made;
}
