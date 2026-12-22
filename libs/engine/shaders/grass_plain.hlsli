#define IS_PLAIN
#include "lit_surface.hlsli"
#include "nearest_lamp.hlsli"

// As lit_plain.hlsli for blades of grass and the floor under them. There are so many blades, each so small, that this only
// does what shows on them: they've no bumps, nothing is seen in them, they have no shine of their own, and they're too near
// for clear air to show in front of them.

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
    float3 light = getAround(normal) * (1.0 + surfaceMoreSky) + through * getAround(-normal);
#ifdef HAS_CAPSULES
    light *= getCapsuleOpenness(input.position, normal);
#endif
    if (any(sunColor > 0.0)) // Not at night
    {
        const float3 sunDir = normalize(sunDirection);
        // As the ground is, or blades facing away from the sun would let none of it through
        float sunLit = 1.0 - sunShadowSimply(input.seenFromSun, sunDir);
#ifdef HAS_CAPSULES
        if (isPastSunMap(input.seenFromSun))
        {
            sunLit *= getCapsuleLight(input.position, sunDir, tan(sunSize), 10000.0);
        }
#endif
        const float facing = dot(normal, sunDir);
        light += sunColor * (sunLit * getCloudShade(input.position) * (saturate(facing) + through * saturate(-facing)));
    }
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const float3 toLamp = lightPlace[i].xyz - input.position;
        if (dot(toLamp, toLamp) < lightPlace[i].w * lightPlace[i].w)
        {
            const Nearest nearest = findNearest(toLamp, i);
            const float facing = dot(normal, nearest.towards);
            light += nearest.light * (saturate(facing) + through * saturate(-facing));
        }
    }
    light *= base * exposure;
    light = isUnbounded != 0 ? light : fitBrightness(light);
#ifdef HAS_MIST
    light = addMist(light, viewPos, input.position);
#else
    light = addFog(light, viewPos, input.position);
#endif
    return float4(toScreen(light), 1.0);
}
