// What every way of lighting things starts from: their pictures, the values they take, and reading them
#include "lit.hlsli"
#include "colors.hlsli"
#include "surface.hlsli"
#include "lights.hlsli"

#if defined(HAS_PAGES) && !defined(IS_PLAIN)
#define READS_PAGES // Only light that isn't plain has them
#endif

// What a surface has pictures for, the same numbers as in Surface.cpp
#define HAS_METALNESS 1
#define HAS_BUMPS 2
#define HAS_ROUGHNESS 4
#define HAS_OCCLUSION 8
#define HAS_GLOW 16
#define HAS_BAKED 32

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D texture1 : register(t1, space2); // How metallic it is
SamplerState texture1Sampler : register(s1, space2);
Texture2D texture2 : register(t2, space2); // Which way its bumps face
SamplerState texture2Sampler : register(s2, space2);
Texture2D texture3 : register(t3, space2); // How rough it is
SamplerState texture3Sampler : register(s3, space2);
Texture2D texture4 : register(t4, space2); // Its nooks, where less light reaches
SamplerState texture4Sampler : register(s4, space2);
Texture2D texture5 : register(t5, space2); // Its glow
SamplerState texture5Sampler : register(s5, space2);
Texture2D shadowMap : register(t6, space2);
SamplerComparisonState shadowMapSampler : register(s6, space2); // Compares for us, and blends the four nearest results
Texture2D lightShadowMap : register(t7, space2);
SamplerComparisonState lightShadowMapSampler : register(s7, space2);
Texture2D bakedMap : register(t8, space2);
SamplerState bakedMapSampler : register(s8, space2);
Texture2D nookMap : register(t9, space2); // Around each spot on the screen, and how far away it is
SamplerState nookMapSampler : register(s9, space2);
Texture2D reflectionMap : register(t10, space2); // A row for each room, from sharp to blurry
SamplerState reflectionMapSampler : register(s10, space2);

Texture2D mistMap : register(t12, space2); // From mist_sum.frag.hlsl
SamplerState mistMapSampler : register(s12, space2);

#ifdef HAS_RAYS // After all the others, which have to be in the same places with rays as without
Texture2D rayShadowMap : register(t16, space2); // How lit each spot on the screen is, by the sun and three lamps
SamplerState rayShadowMapSampler : register(s16, space2);
Texture2D moreRayShadowMap : register(t17, space2); // And by four more
SamplerState moreRayShadowMapSampler : register(s17, space2);
Texture2D bounceMap : register(t18, space2); // Light thrown onto it by everything else
SamplerState bounceMapSampler : register(s18, space2);
Texture2D raySolidMap : register(t19, space2); // How far away what those are about is, as the card stores it
SamplerState raySolidMapSampler : register(s19, space2);
#endif

cbuffer Uniforms : register(b0, space3)
{
    float4 colDiffuse;
    float4 surfaceNumbers; // Metalness, roughness, the height of its bumps, and how solid is solid enough
    float4 surfaceGlow;
#ifdef IS_RAISED
#include "raised_values.hlsli"
#endif
#ifdef IS_PAINTED
#include "painted_values.hlsli"
#endif
#ifdef IS_WATER
#include "water_look_values.hlsli"
#endif
#ifdef HAS_CHOICES
    int grassShines;
    int grassHasNooks;
    int grassHasLampShadows;
    int grassHasSoftShadows;
#endif
    float3 viewPos;
    int surfaceMaps;
    float3 viewForward;
    float exposure;
    int isUnbounded; // Screen effects come after, and fit the brightness to the screen
    int shadowsEnabled;
    float shadowTexel;
    float shadowSharpness;
    float4 nookPlace; // The corner of the view in pixels, then how many of the map's pixels there are to each, or 0
    float2 nookTexel; // Of the map's size
    float shadowTexelDepth; // How much of the map's depth is as long as a texel is wide
    float lightShadowTexel;
    float4 rayPlace; // As nookPlace, for the maps made by following rays
    float2 raySize; // Of the pictures rays left
    float2 shadowSpace; // How much of the sun's map each cascade has
    float4 shadowAreas[MOST_CASCADES]; // From the first cascade to each one
    int shadowCount;
    int softShadows; // From rays followed through the sun's map to its disc, at each shadow's edge
    int roomCount;
    float reflectionSize; // Of the sharpest, in pixels
    float reflectionRows; // How many rooms there's space for, and the sky
    int skyRow; // Which of them is the sky, or -1
    float4 surfaceWet; // It's wet below this plane,
    float surfaceWetness; // so much
    float surfaceDullness; // How much of the usual shine is missing
    float surfaceMoreSky; // How much more of the light from all around it catches than usual
    float4 roomPlace[MOST_ROOMS]; // Where its reflections were seen from
    float4 roomLow[MOST_ROOMS];
    float4 roomHigh[MOST_ROOMS];
    float4 lightShadowPlace[MOST_LIGHT_SHADOWS];
    float4 cloudShadePlace; // The corner of what it covers, one over its size, and how lit it is past its edges
    float4 cloudShadeLook; // How far the sun's way goes along for each metre up, the ground's height, and the clouds'
    float4 capsuleFrom[MOST_CAPSULES]; // One end, and how thick it is
    float4 capsuleTo[MOST_CAPSULES];
    float4 capsuleBodies[MOST_BODIES]; // Each one's middle, and how far off it darkens what's around
    float4 capsuleParts[MOST_BODIES]; // Its first capsule and how many there are, then its size
    int capsuleCount; // Of bodies
#ifndef IS_PLAIN
#include "water_light_values.hlsli"
#endif
#include "patch_values.hlsli"
#ifdef IS_SHOWN
    int shownPart; // See shown.hlsli
    float3 shownPad;
#endif
#ifdef READS_PAGES
#include "page_values.hlsli"
#endif
#include "mist_values.hlsli"
#include "light_values.hlsli"
};

#include "six.hlsli"
#ifdef READS_PAGES
#define PAGE_TABLE_PLACE t13
#define PAGE_TABLE_SAMPLER s13
#include "pages.hlsli"
#endif
#include "shadows.hlsli"
#ifdef READS_PAGES
#include "page_shadow.hlsli"
#endif
#include "capsules.hlsli"
#include "lamps.hlsli"
#ifdef READS_PAGES
#include "lamp_pages.hlsli"
#include "lamp_shadow.hlsli"
#endif
#include "fog.hlsli"
#include "mist.hlsli"
#include "cloud_shade.hlsli"
#ifndef IS_PLAIN
#include "water_light.hlsli"
#endif

#ifdef IS_RAISED
#include "raised.hlsli"
#define READ(map, place) map.SampleLevel(map##Sampler, place, pictureLevel)
#else
#define READ(map, place) map.Sample(map##Sampler, place)
#endif
#ifdef IS_PAINTED
#include "painted.hlsli"
#define MORE_SKY (surfaceMoreSky + paintedGrown * paintLook.z)
#else
#define MORE_SKY surfaceMoreSky
#endif

// Works out which way the picture lies from how it runs across the screen, so meshes needn't say
float3 addBumps(float3 normal, float3 position, float2 place, float height)
{
    float3 bump = (READ(texture2, place).xyz * 2.0 - 1.0) * float3(height, height, 1.0);
#ifndef IS_RAISED
    const float2 placeAcross = ddx(place);
    const float2 placeDown = ddy(place);
#endif
    const float3 across = ddx(position);
    const float3 down = ddy(position);
    const float3 downSide = cross(down, normal);
    const float3 acrossSide = cross(normal, across);
    const float3 tangent = downSide * placeAcross.x + acrossSide * placeDown.x;
    const float3 bitangent = downSide * placeAcross.y + acrossSide * placeDown.y;
    const float scale = rsqrt(max(max(dot(tangent, tangent), dot(bitangent, bitangent)), 1e-20)) * (dot(across, downSide) < 0.0 ? -1.0 : 1.0);
    return normalize(tangent * scale * bump.x - bitangent * scale * bump.y + normal * bump.z);
}

// Shiny things with fine bumps would sparkle as they move, so they're rougher where the bumps are too small to see
float calmRoughness(float roughness, float3 normal)
{
    const float3 across = ddx(normal);
    const float3 down = ddy(normal);
    const float variance = 0.25 * (dot(across, across) + dot(down, down));
    const float alpha = roughness * roughness;
    return sqrt(sqrt(saturate(alpha * alpha + min(variance, 0.18))));
}

// Water runs down unevenly, so the edge of what's wet is ragged
float findWetness(float3 position)
{
    const float3 at = position * 9.0;
    const float ragged = sin(at.x + 2.1 * sin(at.z * 0.7)) + sin(at.z * 1.3 + 1.7 * sin(at.x * 0.8 + at.y)) + 0.5 * sin((at.x + at.z) * 2.9 + at.y * 2.0);
    const float above = dot(position, surfaceWet.xyz) + surfaceWet.w + ragged * 0.012;
    return surfaceWetness * (1.0 - smoothstep(-0.02, 0.035, above));
}

float3 getReflected(float3 direction, float roughness)
{
    if (bakedRange > 0.0)
    {
        return getAround(direction); // Indoors there's a room out there rather than a horizon
    }
    const float3 above = lerp(skyLevel, skyAbove, sqrt(saturate(direction.y)));
    const float blur = 0.02 + roughness * roughness;
    return lerp(skyBelow, above, smoothstep(-blur, blur, direction.y));
}

#ifdef IS_SHOWN
static float shownMetalness;
#endif

Surface readSurface(LitVertex input, float3 color, out float nooks)
{
    float metalness = surfaceNumbers.x;
    float roughness = surfaceNumbers.y;
    nooks = 1.0;
    Surface surface;
    surface.position = input.position;
    surface.normal = normalize(input.normal);
#ifdef IS_RAISED
    surface.toEye = normalize(input.toEye);
    const float fine = getFineness();
#else
    surface.toEye = normalize(viewPos - input.position);
    const float fine = 1.0;
#endif
    if ((surfaceMaps & HAS_METALNESS) != 0)
    {
        metalness *= READ(texture1, input.texturePlace).r;
    }
    if ((surfaceMaps & HAS_ROUGHNESS) != 0 && fine > 0.0)
    {
        roughness *= lerp(1.0, READ(texture3, input.texturePlace).r, fine);
    }
    if ((surfaceMaps & HAS_OCCLUSION) != 0)
    {
        nooks = READ(texture4, input.texturePlace).r;
    }
#ifdef IS_RAISED
    nooks *= lerp(surfaceRaise.y, 1.0, raisedTo); // Less light reaches the bottom of what's raised
#endif
    if ((surfaceMaps & HAS_BUMPS) != 0 && fine > 0.0)
    {
        surface.normal = addBumps(surface.normal, input.position, input.texturePlace, surfaceNumbers.z * fine);
    }
#ifdef IS_PAINTED
    surface.normal = paintedNormal;
    roughness = paintedRoughness;
    nooks = paintedNooks;
#endif
    if (surfaceWetness > 0.0)
    {
        const float wet = findWetness(input.position);
        color *= lerp(1.0, 0.5, wet * (1.0 - metalness));
        roughness = lerp(roughness, min(roughness, 0.18), wet);
    }
    surface.roughness = calmRoughness(clamp(roughness, 0.08, 1.0), surface.normal);
#ifdef IS_SHOWN
    shownMetalness = metalness;
#endif
    surface.diffuse = color * (1.0 - metalness);
    surface.mirror = lerp(0.04 * (1.0 - surfaceDullness), color, metalness);
#ifdef IS_PAINTED
    surface.mirror *= 1.0 - paintedGrown; // As blades hide it from each other
#endif
    surface.facingEye = max(dot(surface.normal, surface.toEye), 1e-3);
    return surface;
}
