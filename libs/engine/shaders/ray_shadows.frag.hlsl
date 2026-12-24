#include "picture.hlsli"
#include "colors.hlsli"
#include "surface.hlsli"
#include "lights.hlsli"

// How lit each spot on the screen is, by up to four lights at once. One ray each, so it's grainy until it's smoothed.
#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space2);
SamplerState depthMapSampler : register(s0, space2);
Texture2D solidMap : register(t1, space2);
SamplerState solidMapSampler : register(s1, space2);
Texture2D sharedMap : register(t2, space2);
SamplerState sharedMapSampler : register(s2, space2);
Texture2D otherMap : register(t3, space2);
SamplerState otherMapSampler : register(s3, space2);
Texture2D solidOtherMap : register(t4, space2);
SamplerState solidOtherMapSampler : register(s4, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "eye_values.hlsli"
    float4 sources; // Which lamps these are, with -1 for the sun and -2 for none
    float2 texel;
    float isSharing;
    float shadowPad;
    float4x4 toOther;
#include "light_values.hlsli"
};

#include "lamps.hlsli"
#include "chance.hlsli"
#include "rays.hlsli"
#include "ray_light.hlsli"
#include "ray_screen.hlsli"
#include "ray_seen.hlsli"
#include "ray_shared.hlsli"

float isLitBy(int source, float3 from, float3 normal, uint2 pixel, int number)
{
    const float2 chances = getSpread(pixel, number, raySeed);
    if (source == -1)
    {
        const float3 toSun = pickOnSun(chances);
        return dot(normal, toSun) > -0.1 && !isBlocked(from, toSun, FURTHEST_RAY) ? 1.0 : 0.0;
    }
    const Lamp lamp = getLamp(source);
    const float3 toLamp = lamp.position - from;
    const float reach = lamp.range + length(lamp.side.xyz) * (lamp.kind == LIGHT_TUBE ? 1.0 : 0.0);
    if (dot(toLamp, toLamp) > reach * reach)
    {
        return 1.0; // No light gets here anyway
    }
    return isLampBlocked(from, lamp, chances) ? 0.0 : 1.0;
}
#endif

float4 main(PictureVertex input) : SV_Target0
{
#ifdef HAS_RAYS
    const float4 solid = readSolid(input.place);
    if (solid.w <= 0.0)
    {
        return 1.0;
    }
    const float3 place = getPlace(input.place);
    if (isShared(input.place))
    {
        float trust;
        return readOther(place, solid.xyz, trust);
    }
    const uint2 pixel = (uint2)input.clipPosition.xy;
    const float3 from = leave(place, solid.xyz, solid.w);
    float4 lit = 1.0;
    for (int i = 0; i < 4; i++)
    {
        const int source = (int)sources[i];
        if (source > -2)
        {
            lit[i] = isLitBy(source, from, solid.xyz, pixel, i);
        }
    }
    return lit;
#else
    return 1.0;
#endif
}
