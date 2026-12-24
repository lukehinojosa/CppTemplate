#if defined(HAS_PAGES) && !defined(HAS_CHOICES)
#undef HAS_PAGES // Headsets are slower for even having them
#endif
#include "lit_surface.hlsli"
#include "nearest_lamp.hlsli"
#ifdef HAS_CHOICES
#include "rooms.hlsli"
#include "nook_map.hlsli"
#endif

// Light on blades of grass and the floor under them. There are so many blades, each so small, that it leaves out what
// can't show on one, such as bumps, pictures of its parts and rooms seen in it. With HAS_CHOICES each part of
// Lighting::grassLight can be on, and without it none are, as headsets are slower for even having them.

#ifdef HAS_CHOICES
Surface findSurface(LitVertex input, float3 base, float3 normal)
{
    Surface surface;
    surface.position = input.position;
    surface.normal = normal;
    surface.toEye = normalize(viewPos - input.position);
    surface.roughness = calmRoughness(clamp(surfaceNumbers.y, 0.08, 1.0), normal);
    surface.diffuse = base;
    surface.mirror = 0.04 * (1.0 - surfaceDullness);
    surface.facingEye = max(dot(normal, surface.toEye), 1e-3);
    return surface;
}
#endif

float4 main(LitVertex input) : SV_Target0
{
    const float through = surfaceGlow.a; // How much light from behind comes through
    float3 shown = colDiffuse.rgb;
    if (through <= 0.0) // Only the floor has a picture, and none comes through that
    {
        shown = lerp(1.0, shown * texture0.Sample(texture0Sampler, input.texturePlace).rgb, input.color.a);
    }
    const float3 base = toLight(shown * saturate(input.color.rgb));
    const float3 normal = normalize(input.normal);
    float3 light = base * (getAround(normal) * (1.0 + surfaceMoreSky) + through * getAround(-normal));
#ifdef HAS_CHOICES
    const Surface surface = findSurface(input, base, normal);
    if (grassShines != 0)
    {
        light += getOutside(reflect(-surface.toEye, normal), surface.roughness) * reflectAround(surface.mirror, surface.roughness, surface.facingEye);
    }
    if (grassHasNooks != 0)
    {
        light *= getNooks(input.clipPosition.xy, dot(input.position - viewPos, viewForward));
    }
#endif
#ifdef HAS_CAPSULES
    light *= getCapsuleOpenness(input.position, normal);
#endif
    if (any(sunColor > 0.0)) // Not at night
    {
        const float3 sunDir = normalize(sunDirection);
        // As the ground is, or blades facing away from the sun would let none of it through
        float sunLit = 1.0;
#ifdef READS_PAGES
        if (pageLast >= 0)
        {
            sunLit -= pageShadowOnMany(input.position, sunDir, input.clipPosition.xy, grassHasSoftShadows != 0);
        }
        else
#endif
        {
            sunLit -= sunShadowOnMany(input.seenFromSun, sunDir, input.clipPosition.xy);
        }
#ifdef HAS_CAPSULES
        if (isPastSunMap(input.seenFromSun, input.position))
        {
            sunLit *= getCapsuleLight(input.position, sunDir, tan(sunSize), 10000.0);
        }
#endif
        sunLit *= getCloudShade(input.position);
        const float facing = dot(normal, sunDir);
#ifdef HAS_CHOICES
        if (grassShines != 0)
        {
            light += sunLit * (shine(surface, sunDir, sunColor, 0.0) + shineThrough(surface, sunDir, sunColor, through));
        }
        else
#endif
        {
            light += base * sunColor * (sunLit * (saturate(facing) + through * saturate(-facing)));
        }
    }
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const float3 toLamp = lightPlace[i].xyz - input.position;
        if (dot(toLamp, toLamp) < lightPlace[i].w * lightPlace[i].w)
        {
            const Nearest nearest = findNearest(toLamp, i);
            const float facing = dot(normal, nearest.towards);
            float3 given = base * nearest.light * (saturate(facing) + through * saturate(-facing));
#ifdef HAS_CHOICES
            const Lamp lamp = getLamp(i);
            if (grassShines != 0)
            {
                given = lightFromLamp(surface, lamp);
            }
            if (grassHasLampShadows != 0 && lamp.shadow >= 0 && any(given > 0.0))
            {
#ifdef READS_PAGES
                given *= hasLampPages != 0 ? lampShadowOnMany(input.position, lamp) : lampShadow(surface, lamp);
#else
                given *= lampShadow(surface, lamp);
#endif
            }
#endif
            light += given;
        }
    }
    light *= exposure;
#ifdef HAS_CHOICES
    light = addAir(light, viewPos, input.position); // Blades can go on far enough for it to show
#endif
    light = isUnbounded != 0 ? light : fitBrightness(light);
#ifdef HAS_MIST
    light = addMist(light, viewPos, input.position);
#else
    light = addFog(light, viewPos, input.position);
#endif
    return float4(toScreen(light), 1.0);
}
