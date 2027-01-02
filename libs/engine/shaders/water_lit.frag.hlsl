// Water from above, where there's a picture of everything under it: that's seen bent and dimmed by how much water is in
// between, with what's around mirrored on top. water.frag.hlsl is the simple way.
#define IS_WATER
#include "lit_surface.hlsli"
#include "rooms.hlsli"
#include "water_foam.hlsli"
#include "water_foam_look.hlsli"
#include "wind.hlsli"
#include "whitecaps.hlsli"
#include "water_sun.hlsli"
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
#include "water_see.hlsli"
#include "water_waves.hlsli"

static const float MIRRORS = 0.02; // How much it reflects straight down
static const float EASES_OVER = 3.0; // Times as far as something is bent, towards the picture's edges
static const int STEPS_DOWN = 8;
static const float DEEPEST = 20.0; // Metres, as WaterSheet has it

// How much of its depth is only there to hide where the ground ends, as water_mesh.comp.hlsl has it
float findMurky(float3 position, float deep)
{
    const float2 off = abs(position.xz - deepens.xy);
    const float past = deepens.w > 0.0 ? 1.0 - smoothstep(0.0, deepens.w, deepens.z - max(off.x, off.y)) : 0.0;
    const float share = past * past * past;
    return share > 0.99 ? deep : clamp(deep - (deep - DEEPEST * share) / (1.0 - share), 0.0, deep);
}

float3 findMirrored(Surface surface, float3 upward, Here here, float away)
{
    float3 direction = reflect(-surface.toEye, surface.normal);
    // Lower ones would meet the water again, and of rough water it's the sides facing the eye that show
    direction.y = abs(direction.y) + 0.005 + 2.5 * surface.roughness * surface.roughness;
    direction = normalize(direction);
    const float4 room = getRoom(surface.position, direction, surface.roughness);
    // The sky blurred that much would have ground from under the horizon in it, which water never mirrors
    const float3 higher = normalize(direction + float3(0.0, surface.roughness * surface.roughness, 0.0));
    float3 mirrored = lerp(getOutside(higher, surface.roughness * 0.5), room.rgb, room.a);
#ifdef HAS_RAYS
    if ((rayParts & RAYS_FOR_REFLECTIONS) != 0)
    {
        const float4 met = followMirrored(surface, upward, direction, away, (Rayed)0);
        return lerp(mirrored, met.rgb, met.a);
    }
#endif
    if (distanceScale.x != 0.0)
    {
        const Followed followed = follow(here, surface.position + upward * 0.01, direction, 0.6 * here.ahead + 4.0, STEPS_AWAY, 0.15 + 0.02 * here.ahead, 0.0);
        if (followed.isMet)
        {
            const float2 edge = min(followed.pixel - sceneEnds.xy, sceneEnds.zw - followed.pixel) / abs(sceneSpan.zw);
            mirrored = lerp(mirrored, readScene(followed.pixel) / max(exposure, 1e-4), saturate(min(edge.x, edge.y) * 8.0));
        }
    }
    return mirrored;
}

float3 findLamps(Surface surface, float2 pixel)
{
    float3 light = 0.0;
#ifdef READS_PAGES
    const float3 across = ddx(surface.position);
    const float3 down = ddy(surface.position);
#endif
    for (int i = 0; i < MOST_LIGHTS && i < lightCount; i++)
    {
        const Lamp lamp = getLamp(i);
        float3 given = lightFromLamp(surface, lamp);
        if (lamp.shadow >= 0 && any(given > 0.002))
        {
#ifdef READS_PAGES
            given *= hasLampPages != 0 ? lampShadowFromPages(surface, lamp, across, down, pixel) : lampShadow(surface, lamp);
#else
            given *= lampShadow(surface, lamp);
#endif
        }
        light += given;
    }
    return light;
}

float4 main(Input input) : SV_Target0
{
    // Where it's dry the sheet goes on under the ground, and over things that stand in the water
    clip(input.place.w - 0.0001);
    const float3 position = input.place.xyz;
    const float away = length(viewPos - position);
    const float3 toEye = (viewPos - position) / away;
    const float3 given = normalize(input.normal);
    clip(isFromBelow(input) ? -1.0 : 1.0);

    // The smallest waves need some water to be in, and quick water has more of them
    const float2 flow = (input.look.yz * 2.0 - 1.0) * MOST_FLOW;
    const float2 blows = capWind > 0.0 ? getWind(position) : 0.0;
    const float steep = ripplesSteep * findGusty(blows) * saturate((input.place.w - 0.005) / 0.06) * (1.0 + saturate(length(flow) * 0.5));
    const float4 ripples = readRipples(position.xz, input.drift);
    const float2 slope = -given.xz / max(given.y, 0.1) + ripples.xy * steep;
    const float2 rough = max(ripples.zw - ripples.xy * ripples.xy, 0.0) * (steep * steep);
    float3 normal = normalize(float3(-slope.x, 1.0, -slope.y));
    normal = normalize(normal + toEye * max(0.03 - dot(normal, toEye), 0.0));
    const float spread = sqrt(SMOOTHEST * SMOOTHEST + rough.x + rough.y);

    Surface surface;
    surface.position = position;
    surface.normal = normal;
    surface.toEye = toEye;
    surface.diffuse = 0.0;
    surface.mirror = MIRRORS;
    surface.roughness = clamp(calmRoughness(sqrt(spread), normal), 0.05, ROUGHEST);
    surface.facingEye = max(dot(normal, toEye), 1e-3);

    Here here;
    const float4 clip = mul(float4(position, 1.0), toClip);
    here.pixel = input.clipPosition.xy;
    here.middle = clip.xy / clip.w;
    here.ahead = clip.w;

    // What's behind it, by the way light bends
    const float3 upward = float3(0.0, 1.0, 0.0);
    const float3 bent = refract(-toEye, normal, 1.0 / WATER_BENDS);
    float deep = input.place.w;
    const float murky = findMurky(position, deep);
    if (distanceScale.x != 0.0)
    {
        // Water that doesn't flow knows nothing of the ground, but it's about as deep as what's straight behind it
        const float behind = readDistance(here.pixel) / here.ahead - 1.0;
        deep = behind > -0.05 ? min(deep, max(behind, 0.0) * away * max(toEye.y, 0.0) + 0.02 + murky) : deep; // Far nearer, it's in front
    }
    float inWater = deep / max(-bent.y, 0.2);
    float2 pixel = findOnScreen(position + bent * min(inWater, 30.0), here).xy;
    // Thin water bends it by less than a pixel or two, and through deep water nothing's seen, so neither has to be looked for
    const bool isThin = all(abs(pixel - here.pixel) < 1.5) && inWater < 0.25;
    const bool isSolid = all(exp(-lookTakes * inWater) < 0.003);
    if (distanceScale.x != 0.0 && !isThin && !isSolid)
    {
        const Followed followed = follow(here, position, bent, min(inWater * 1.6 + 0.1, 30.0), STEPS_DOWN, 1e6, here.ahead);
        inWater = followed.isMet ? followed.far + murky / max(-bent.y, 0.2) : inWater;
        pixel = followed.isMet ? followed.pixel : pixel;
    }
    // Nothing is known past the picture's edges, so it's bent less and less towards the one it would go over
    const float2 apart = pixel - here.pixel;
    const float2 left = float2(apart.x < 0.0 ? here.pixel.x - sceneEnds.x : sceneEnds.z - here.pixel.x, apart.y < 0.0 ? here.pixel.y - sceneEnds.y : sceneEnds.w - here.pixel.y);
    pixel = here.pixel + apart * saturate(left / max(abs(apart) * EASES_OVER, 0.001));
    pixel = distanceScale.x != 0.0 && findNearest(pixel) < here.ahead ? here.pixel : pixel; // Something in front of the water is there
    const float3 ground = distanceScale.x != 0.0 && !isSolid && isLost(pixel, here) ? findGround(position, here) : float3(pixel, 1.0);

    const float grazing = pow(1.0 - surface.facingEye, 5.0 * exp(-1.9 * spread)) / (1.0 + 13.5 * spread * sqrt(spread));
    const float mirrors = MIRRORS + (1.0 - MIRRORS) * grazing;
    const float3 sunDir = normalize(sunDirection);
    const float sunLit = any(sunColor > 0.0) ? findSunLit(position, upward, sunDir, input.clipPosition.xy, here.ahead) : 0.0;
    // Water with foam on it is full of small bubbles too, which throw light back
    const float2 caps = findCaps(texture3, texture3Sampler, position.xz, blows, input.place.w);
    const float carried = 1.0 - input.look.x > 0.012 ? (1.0 - input.look.x) * 1.15 : 0.0;
    const float amount = max(carried, caps.x);
    const float bubbly = max(carried, caps.x * caps.x * 0.6);
    Foam foam = (Foam)0;
    float3 foamLight = 0.0;
    if (amount > 0.0 || caps.y > 0.0)
    {
        foam = findFoam(texture3, texture3Sampler, position.xz - foamLeans * position.y, input.drift, waterTurn, amount);
        foam.cover = lerp(foam.cover, 1.0, caps.y);
        const float3 facing = normalize(given + float3(foam.slope.x, 0.0, foam.slope.y) * 0.6);
        const float wrapped = saturate((dot(facing, sunDir) + 0.15) / 1.15);
        foamLight = (getAround(facing) * lerp(0.55, 1.0, foam.thick) + sunColor * (sunLit * wrapped)) * lerp(0.42, 0.72, foam.thick);
        const float fallen = saturate((0.95 - given.y) * 4.0);
        if (fallen > 0.0)
        {
            // It comes down in lumps, which are lighter on top
            const float2 lumpAt = (position.xz - foamLeans * position.y) * 0.2 / FOAM_WIDE;
            const float lump = texture3.Sample(texture3Sampler, lumpAt).r - texture3.Sample(texture3Sampler, lumpAt + foamLeans * 0.025).r;
            foamLight *= 1.0 + fallen * clamp(lump * 1.2, -0.35, 0.45);
        }
    }
    const float milky = saturate(bubbly) * 0.45;
    const float3 bodyColor = lerp(waterColor, float3(0.36, 0.44, 0.42), milky);
    const float3 through = exp(-(lookTakes + bubbly * 2.5) * inWater) * ground.z;
    const float3 own = bodyColor * (getAround(float3(0.0, 1.0, 0.0)) * 0.9 + sunColor * (sunLit * saturate(sunDir.y) * 0.5));

    float3 light = own * (1.0 - through) * (1.0 - mirrors);
    light += findMirrored(surface, upward, here, away) * mirrors;
    light += sunLit * shine(surface, sunDir, sunColor, 0.0) + findLamps(surface, input.clipPosition.xy);
    light = lerp(light, foamLight, foam.cover);

    // What's under it already has the air in front of it
    const float3 shows = (1.0 - mirrors) * through * (1.0 - foam.cover);
    const float3 hides = max(1.0 - shows, 0.001);
    light = addAir(light / hides * exposure, viewPos, position);
    light = addMist(isUnbounded != 0 ? light : fitBrightness(light), viewPos, position);
    // None at all where it thins out, so that no edge can be seen
    return float4(toScreen(light * hides + readScene(ground.xy) * (shows * ground.z)), saturate(input.place.w / 0.004) * input.look.w);
}
