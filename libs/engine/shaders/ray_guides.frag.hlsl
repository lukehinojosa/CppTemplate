#include "picture.hlsli"
#include "colors.hlsli"
#include "surface.hlsli"

#define NORMALS 0 // The same numbers as in Rays.cpp
#define DIFFUSE 1
#define MIRROR 2
#define REFLECTED 3

// What surfaces are like without any light, which helps to tell their looks from the grain of the light on them
#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space2);
SamplerState depthMapSampler : register(s0, space2);
Texture2D solidMap : register(t1, space2);
SamplerState solidMapSampler : register(s1, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    int what;
    float spread; // How much wider a pixel gets with each metre
    float2 guidePad;
};

#include "rays.hlsli"
#include "ray_screen.hlsli"

float findReflected(Met met, float3 position, float3 toEye, float away)
{
    if (met.roughness > 0.5)
    {
        return 0.0; // Too rough to see anything move in it
    }
    const Flat seen = findFlat(leave(position, met.flatNormal, away), reflect(-toEye, met.normal), FURTHEST_RAY);
    return seen.isSolid ? seen.distance : 65504.0;
}
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 solid = readSolid(input.place);
    if (solid.w <= 0.0)
    {
        return what == DIFFUSE ? 0.5 : what == REFLECTED ? 65504.0 : 0.0;
    }
    const float3 position = getPlace(input.place);
    const float away = length(position - eye);
    const float3 toEye = (eye - position) / away;
    const float margin = 0.01 + 0.003 * away;
    Met met = findMetPast(eye, -toEye, spread, away - margin);
    if (!met.isSolid || met.distance > away + margin)
    {
        // Rays know nothing of it, so it's taken for something plain
        met.color = 0.5;
        met.normal = solid.xyz;
        met.flatNormal = solid.xyz;
        met.metalness = 0.0;
        met.roughness = 1.0;
    }
    if (what == NORMALS)
    {
        return float4(met.normal, met.roughness);
    }
    if (what == DIFFUSE)
    {
        return float4(met.color * (1.0 - met.metalness), 1.0);
    }
    if (what == MIRROR)
    {
        return float4(reflectAround(lerp(0.04, met.color, met.metalness), met.roughness, max(dot(met.normal, toEye), 1e-3)), 1.0);
    }
    return findReflected(met, position, toEye, away);
#else
    return 0.0;
#endif
}
