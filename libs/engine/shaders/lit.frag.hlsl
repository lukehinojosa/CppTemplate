#include "lit_surface.hlsli"
#include "rooms.hlsli"
#include "nook_map.hlsli"
#ifdef HAS_RAYS
#include "chance.hlsli"
#include "rays.hlsli"
#include "ray_light.hlsli"
#include "patch.hlsli"
[[vk::binding(4, RAY_SPACE)]] StructuredBuffer<uint2> patchTable;
[[vk::binding(5, RAY_SPACE)]] StructuredBuffer<Patch> patches;
#include "patch_key.hlsli"
#include "patches.hlsli"
#include "patch_gather.hlsli"
#include "rayed.hlsli"
#endif
#ifdef IS_SHOWN
#include "shown.hlsli"
#endif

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
#elif defined(IS_SOLID)
    // Nothing shows through, so the corners say instead how much of the picture shows
    const float3 pictured = lerp(1.0, (READ(texture0, input.texturePlace) * colDiffuse).rgb, saturate(input.color.a));
    const float4 base = float4(pictured * saturate(input.color.rgb), 1.0);
#else
    const float4 base = READ(texture0, input.texturePlace) * colDiffuse * saturate(input.color);
#endif
#if !defined(IS_SOLID) && !defined(IS_PAINTED) // Cards that could leave a pixel out have to light it before they know whether it's hidden
    if (base.a < surfaceNumbers.w)
    {
        discard;
    }
#endif
    float nooks;
#ifdef IS_PAINTED
    const float3 painted = paintGround(input);
    Surface surface = readSurface(input, painted, nooks);
    const float3 shownColor = toScreen(painted);
#else
    Surface surface = readSurface(input, toLight(base.rgb), nooks);
    const float3 shownColor = base.rgb;
#endif
#ifdef IS_SHOWN
    return float4(showPart(surface, input.seenFromSun, shownColor), 1.0);
#else
    const float depth = dot(input.position - viewPos, viewForward);
    const float seenNooks = getNooks(input.clipPosition.xy, depth);
    const float3 flatNormal = normalize(input.normal);
    const Sunk sunk = getSunk(input.position, normalize(sunDirection));
    surface.mirror *= sunk.shine;
    const bool isBaked = (surfaceMaps & HAS_BAKED) != 0;
    nooks = min(nooks, isBaked ? lerp(1.0, seenNooks, 0.5) : seenNooks); // The larger ones are in the baked light

    // From all around
    const float3 cubeLight = getAround(surface.normal);
    float3 around = cubeLight;
    if (isBaked)
    {
        const float3 baked = bakedMap.Sample(bakedMapSampler, input.bakedPlace).rgb;
        // The picture knows nothing of the bumps, so they're shaded by what the air around is like
        const float3 bumped = cubeLight / max(getAround(flatNormal), 1e-4);
        around = baked * baked * bakedRange * clamp(bumped, 0.4, 1.6);
    }
    around *= 1.0 + MORE_SKY;
#ifdef IS_PAINTED
    around += paintedGrown * paintLook.w * getAround(-surface.normal); // Which comes through blades from below
#endif
    bool hasBounces = false; // In place of the baked light
#ifdef HAS_RAYS
    const float eyeDistance = length(input.position - viewPos);
    const Rayed rayed = readRayed(input.clipPosition.xy, depth, fwidth(depth), flatNormal);
    const float3 leaving = leave(input.position, flatNormal, eyeDistance);
    const bool hasRayShadows = (rayParts & RAYS_FOR_SHADOWS) != 0;
    if ((rayParts & RAYS_FOR_BOUNCES) != 0 && rayed.share > 0.0)
    {
        hasBounces = rayed.share > 0.5;
        if ((rayParts & RAYS_ARE_QUICK) != 0)
        {
            around = lerp(around, rayed.bounced * bendLight(rayed.lean, rayed.facing, surface.normal), rayed.share);
            nooks = lerp(nooks, 1.0, 0.5 * rayed.share); // Patches are too large for the smallest corners
        }
        else
        {
            around = rayed.bounced * clamp((cubeLight + 1e-3) / (getAround(flatNormal) + 1e-3), 0.4, 1.6);
            nooks = 1.0;
        }
    }
#endif
    if (!hasBounces && capsuleCount > 0)
    {
        nooks *= getCapsuleOpenness(surface.position, surface.normal);
    }
    around *= sunk.around;
    const float3 bounced = reflect(-surface.toEye, surface.normal);
    const float4 room = getRoom(surface.position, bounced, surface.roughness);
    const float4 roomAround = getRoom(surface.position, surface.normal, 1.0);
    const float3 expected = lerp(getOutside(surface.normal, 1.0), roomAround.rgb, roomAround.a);
    // Where less light arrives than that, such as under a table, there's as little to reflect
    const float openness = saturate(dot(around, 0.333) / max(dot(expected, 0.333), 1e-4));
    const float3 mirrored = reflectAround(surface.mirror, surface.roughness, surface.facingEye);
    float3 outside = getOutside(bounced, surface.roughness) * openness;
#ifdef HAS_RAYS
    if (hasBounces && bakedRange <= 0.0)
    {
        outside *= dim(rayed.bounced, flatNormal);
    }
#endif
    float3 reflected = lerp(outside, room.rgb * lerp(1.0, openness, saturate(surface.roughness * 2.0)), room.a);
#ifdef HAS_RAYS
    if (hasBounces)
    {
        const float towards = (rayParts & RAYS_ARE_QUICK) != 0 ? bendLight(rayed.lean, rayed.facing, bounced) : 1.0;
        reflected = lerp(outside, relight(room.rgb, rayed.bounced, flatNormal), room.a);
        reflected = lerp(reflected, rayed.bounced * towards, getEvenness(surface.roughness));
    }
    const bool hasMirrored = (rayParts & RAYS_FOR_REFLECTIONS) != 0 && dot(mirrored, 0.333) > 0.004;
    if (hasMirrored && (rayParts & RAYS_ARE_RAW) != 0)
    {
        const float2 chances = getSpread((uint2)input.clipPosition.xy, 57, raySeed);
        const float3 direction = pickMirrored(surface.normal, surface.toEye, surface.roughness, chances);
        reflected = followMirrored(surface, flatNormal, direction, eyeDistance, rayed).rgb;
    }
    else if (hasMirrored && surface.roughness < 0.6)
    {
        const float4 met = getMirrored(surface, flatNormal, bounced, eyeDistance, dot(mirrored, 0.333), rayed);
        reflected = lerp(reflected, met.rgb, met.a);
    }
#endif
    reflected *= mirrored;
    const float shinyNooks = saturate(pow(surface.facingEye + nooks, exp2(-16.0 * surface.roughness - 1.0)) - 1.0 + nooks);
    float3 light = around * surface.diffuse * nooks + reflected * shinyNooks;
    const float through = surfaceGlow.a; // How much light from behind comes through
    if (through > 0.0)
    {
        light += through * getAround(-surface.normal) * surface.diffuse * nooks;
    }

    const float3 sunDir = normalize(sunDirection);
    if (any(sunColor > 0.0)) // Not at night
    {
        float sunLit = 1.0;
#ifdef READS_PAGES
        if (pageLast >= 0)
        {
            sunLit -= sunShadowFromPages(surface.position, flatNormal, sunDir, input.clipPosition.xy);
        }
        else
#endif
        {
            sunLit -= sunShadow(input.seenFromSun, flatNormal, sunDir, input.clipPosition.xy);
        }
        if (softShadows != 0)
        {
            sunLit = smoothInQuad(sunLit, input.clipPosition.xy, depth);
        }
        if (capsuleCount > 0 && isPastSunMap(input.seenFromSun, surface.position))
        {
            sunLit *= getCapsuleLight(surface.position, sunDir, tan(sunSize), 10000.0);
        }
#ifdef HAS_RAYS
        if (hasRayShadows)
        {
            sunLit = rayed.isFound ? rayed.lit[0] : (isBlocked(leaving, sunDir, FURTHEST_RAY) ? 0.0 : 1.0);
        }
#endif
#ifdef IS_PAINTED
        sunLit *= getSkimmed(flatNormal, sunDir);
#endif
        sunLit *= getCloudShade(input.position);
#ifdef IS_RAISED
        sunLit *= raisedLit;
#endif
        light += sunLit * sunk.sun * (shine(surface, sunDir, sunColor, 0.0) + shineThrough(surface, sunDir, sunColor, through));
    }
#ifdef READS_PAGES
    const float3 acrossPixel = ddx(surface.position);
    const float3 downPixel = ddy(surface.position);
    float3 lampsGiven = 0.0; // From those with soft shadows, without and with them
    float3 lampsLit = 0.0;
#endif
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const Lamp lamp = getLamp(i);
        Surface lit = surface;
        if (lamp.isBaked && (!hasBounces || lamp.kind == LIGHT_TUBE))
        {
            lit.diffuse = 0.0; // Only its shine is left to do
        }
        float3 given = lightFromLamp(lit, lamp);
#ifdef HAS_RAYS
        if (hasRayShadows)
        {
            if (lamp.casts && any(given > 0.0))
            {
                given *= rayed.isFound && lamp.shadow >= 0 ? rayed.lit[lamp.shadow + 1] : (isLampBlocked(leaving, lamp, 0.5) ? 0.0 : 1.0);
            }
            light += given;
            continue;
        }
#endif
        // Shadows from a lamp that brightens this by less than a hundredth wouldn't show
        if (lamp.shadow >= 0 && any(given > 0.01 * light))
        {
#ifdef READS_PAGES
            if (hasLampPages != 0)
            {
                lampsGiven += given;
                lampsLit += given * lampShadowFromPages(surface, lamp, acrossPixel, downPixel, input.clipPosition.xy);
                continue;
            }
            given *= lampShadow(surface, lamp);
#else
            given *= lampShadow(surface, lamp);
#endif
        }
        else if (lamp.casts && capsuleCount > 0 && any(given > 0.0))
        {
            const float3 toLamp = lamp.position - surface.position;
            const float reach = max(length(toLamp), 1e-3);
            given *= getCapsuleLight(surface.position, toLamp / reach, max(lamp.size, 0.02) / reach, reach);
        }
        light += given;
    }
#ifdef READS_PAGES
    // Shares them with the pixels beside it as the sun's are, all at once
    const float3 lampsShare = lampsLit / max(lampsGiven, 1e-6);
    light += lampsGiven * float3(smoothInQuad(lampsShare.r, input.clipPosition.xy, depth), smoothInQuad(lampsShare.g, input.clipPosition.xy, depth),
                                 smoothInQuad(lampsShare.b, input.clipPosition.xy, depth));
#endif

    float3 glow = surfaceGlow.rgb;
    if ((surfaceMaps & HAS_GLOW) != 0)
    {
        glow *= toLight(READ(texture5, input.texturePlace).rgb);
    }
    light = addAir((light + glow) * exposure, viewPos, input.position);
    light = addMist(isUnbounded != 0 ? light : fitBrightness(light), viewPos, input.position);
    return float4(toScreen(light), base.a);
#endif
}
