#include "moved_mesh.hlsli"

// The same number as MOST_BONES in Model.cpp
#define MOST_BONES 72

cbuffer Uniforms : register(b0, space1)
{
    float4x4 mvp;
    float4x4 mvpBefore;
    float4 boneRows[MOST_BONES * 3]; // How each bone has moved, in three rows
    float4 boneRowsBefore[MOST_BONES * 3];
};

struct Input
{
    [[vk::location(0)]] float3 position : POSITION;
    [[vk::location(7)]] float4 bones : BLENDINDICES;
    [[vk::location(8)]] float4 weights : BLENDWEIGHT;
};

float3x4 getMove(float bone)
{
    const int row = (int)bone * 3;
    return float3x4(boneRows[row], boneRows[row + 1], boneRows[row + 2]);
}

float3x4 getMoveBefore(float bone)
{
    const int row = (int)bone * 3;
    return float3x4(boneRowsBefore[row], boneRowsBefore[row + 1], boneRowsBefore[row + 2]);
}

MovedVertex main(Input input)
{
    // What no bone holds stays put
    const float3x4 rest = float3x4(1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0) * (1.0 - dot(input.weights, 1.0));
    float3x4 now = rest;
    now += getMove(input.bones.x) * input.weights.x;
    now += getMove(input.bones.y) * input.weights.y;
    now += getMove(input.bones.z) * input.weights.z;
    now += getMove(input.bones.w) * input.weights.w;
    float3x4 before = rest;
    before += getMoveBefore(input.bones.x) * input.weights.x;
    before += getMoveBefore(input.bones.y) * input.weights.y;
    before += getMoveBefore(input.bones.z) * input.weights.z;
    before += getMoveBefore(input.bones.w) * input.weights.w;
    const float4 place = float4(input.position, 1.0);
    return describeMoved(mul(float4(mul(now, place), 1.0), mvp), mul(float4(mul(before, place), 1.0), mvpBefore));
}
