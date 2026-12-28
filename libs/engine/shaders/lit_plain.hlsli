#define IS_PLAIN
#include "lit_surface.hlsli"
#include "nearest_lamp.hlsli"
#ifdef HAS_ROOMS
#include "rooms.hlsli"
#endif

// As lit.frag.hlsl for what's too slow for that, such as headsets that run games by themselves. Lamps only light from
// their nearest point. Holes, rooms and capsules have shaders of their own, as each makes such headsets slower.

struct Glossy
{
    float3 normal;
    float3 toEye;
    float3 diffuse;
    float3 mirror;
    float alpha;
};

// Light falling on something, with a highlight that's simpler to work out than shine()'s
float3 shineSimply(Glossy glossy, float3 towards, float3 light)
{
    const float facing = saturate(dot(glossy.normal, towards));
    const float3 halfway = normalize(towards + glossy.toEye);
    const float3 aside = cross(glossy.normal, halfway);
    const float alongHalf = saturate(dot(towards, halfway));
    const float facingHalf = saturate(dot(glossy.normal, halfway)) * glossy.alpha;
    const float spread = glossy.alpha / (dot(aside, aside) + facingHalf * facingHalf);
    const float highlight = min(spread * spread / (max(alongHalf * alongHalf, 0.1) * (glossy.alpha * 4.0 + 2.0)), 64.0);
    return light * facing * (glossy.diffuse + highlight * glossy.mirror);
}

float3 lightFromNearest(Glossy glossy, float3 toMiddle, int index)
{
    const Nearest nearest = findNearest(toMiddle, index);
    glossy.diffuse = ((int)lightColor[index].w & 64) != 0 ? (float3)0.0 : glossy.diffuse; // Only its shine is left to do
    return shineSimply(glossy, nearest.towards, nearest.light);
}

// What lit.frag.hlsl gives, but from one room alone and with steps between how blurry it can be
float3 reflectSimply(Surface surface, float3 bounced, float openness)
{
#ifdef HAS_ROOMS
    for (int i = 0; i < MOST_ROOMS && i < roomCount; i++)
    {
        if (all(surface.position > roomLow[i].xyz - 0.05) && all(surface.position < roomHigh[i].xyz + 0.05))
        {
            const float level = saturate((surface.roughness - SHARPEST_ROUGHNESS) / (1.0 - SHARPEST_ROUGHNESS)) * (REFLECTION_LEVELS - 1);
            const float3 seen = readRoom(i, seeFromMiddle(i, surface.position, bounced), floor(level + 0.5));
            return seen * lerp(1.0, openness, saturate(surface.roughness * 2.0));
        }
    }
#endif
    return getReflected(bounced, surface.roughness) * openness;
}

#ifdef IS_RAISED
float4 main(LitVertex input, out float raisedAhead : SV_Depth) : SV_Target0
{
    input.texturePlace = raisePlace(input);
    raisedAhead = raisedDepth;
#else
float4 main(LitVertex input) : SV_Target0
{
#endif
    // Kept in range, as at the edges of far trees' tiny triangles the colour can be wildly out of it
#ifdef IS_RAISED
    const float4 base = keepApart(READ(texture0, input.texturePlace), input.texturePlace) * colDiffuse * saturate(input.color);
#elif defined(IS_PAINTED)
    const float4 base = 1.0;
#else
    const float4 base = READ(texture0, input.texturePlace) * colDiffuse * saturate(input.color);
#endif
#ifdef HAS_HOLES
    if (base.a < surfaceNumbers.w)
    {
        discard;
    }
#endif
    float nooks;
#ifdef IS_PAINTED
    const Surface surface = readSurface(input, paintGround(input), nooks);
#else
    const Surface surface = readSurface(input, toLight(base.rgb), nooks);
#endif
    const float3 sunDir = normalize(sunDirection);
    const float3 flatNormal = normalize(input.normal);

    Glossy glossy;
    glossy.normal = surface.normal;
    glossy.toEye = surface.toEye;
    glossy.diffuse = surface.diffuse;
    glossy.mirror = surface.mirror;
    glossy.alpha = max(surface.roughness * surface.roughness, 0.03);
    float3 around = getAround(surface.normal);
    float openness = 1.0;
    if ((surfaceMaps & HAS_BAKED) != 0)
    {
        const float3 baked = bakedMap.Sample(bakedMapSampler, input.bakedPlace).rgb;
        const float3 cubeLight = around;
        around = baked * baked * bakedRange * clamp(cubeLight / max(getAround(flatNormal), 1e-4), 0.4, 1.6);
        openness = saturate(dot(around, 0.333) / max(dot(cubeLight, 0.333), 1e-4));
    }
    around *= 1.0 + MORE_SKY;
#ifdef IS_PAINTED
    around += paintedGrown * paintLook.w * getAround(-surface.normal); // Which comes through blades from below
#endif
    const float3 bounced = reflect(-surface.toEye, surface.normal);
    const float3 mirrored = reflectAround(surface.mirror, surface.roughness, surface.facingEye);
#ifdef HAS_CAPSULES
    nooks *= getCapsuleOpenness(surface.position, surface.normal);
#endif
    float3 light = (around * surface.diffuse + reflectSimply(surface, bounced, openness) * mirrored) * nooks;
    const float through = surfaceGlow.a; // How much light from behind comes through
    if (through > 0.0)
    {
        light += through * getAround(-surface.normal) * surface.diffuse * nooks;
    }
    if (any(sunColor > 0.0)) // Not at night
    {
        float sunLit = 1.0 - sunShadow(input.seenFromSun, flatNormal, sunDir, input.clipPosition.xy);
#ifdef IS_PAINTED
        sunLit *= getSkimmed(flatNormal, sunDir);
#endif
#ifdef HAS_CAPSULES
        if (isPastSunMap(input.seenFromSun, input.position))
        {
            sunLit *= getCapsuleLight(surface.position, sunDir, tan(sunSize), 10000.0);
        }
#endif
#ifdef IS_RAISED
        sunLit *= raisedLit;
#endif
        light += sunLit * getCloudShade(input.position) * (shineSimply(glossy, sunDir, sunColor) + shineThrough(surface, sunDir, sunColor, through));
    }
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const float3 toLamp = lightPlace[i].xyz - surface.position;
        if (dot(toLamp, toLamp) < lightPlace[i].w * lightPlace[i].w)
        {
            float3 given = lightFromNearest(glossy, toLamp, i);
#ifdef HAS_CAPSULES
            // Lamps have no shadow maps here, so the capsules are their only shadows
            if (lightColor[i].w >= 128.0 && any(given > 0.0))
            {
                const float reach = max(length(toLamp), 1e-3);
                given *= getCapsuleLight(surface.position, toLamp / reach, max(lightAim[i].w, 0.02) / reach, reach);
            }
#endif
            light += given;
        }
    }

    float3 glow = surfaceGlow.rgb;
    if ((surfaceMaps & HAS_GLOW) != 0)
    {
        glow *= toLight(READ(texture5, input.texturePlace).rgb);
    }
    light = addAir((light + glow) * exposure, viewPos, input.position);
    light = isUnbounded != 0 ? light : fitBrightness(light);
#ifdef HAS_MIST
    light = addMist(light, viewPos, input.position);
#else
    light = addFog(light, viewPos, input.position);
#endif
    return float4(toScreen(light), base.a);
}
