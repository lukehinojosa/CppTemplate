// Falling water with all the light there is, which goes right through what's full of air
#define IS_WATER
#include "lit_surface.hlsli"
#include "rooms.hlsli"
#include "water_falling.hlsli"
#include "water_sun.hlsli"

float4 main(FallingInput input) : SV_Target0
{
    const Falling falling = findFalling(input);
    clip(falling.solid - 0.004);
    const float3 position = input.place.xyz;
    const float3 toEye = normalize(viewPos - position);
    const float3 sunDir = normalize(sunDirection);
    const float3 up = float3(0.0, 1.0, 0.0);
    const float3 given = normalize(input.look.xyz);
    const float3 normal = dot(given, toEye) < 0.0 ? -given : given;
    const float sunLit = any(sunColor > 0.0) ? findSunLit(position, sunDir, sunDir, input.clipPosition.xy, 0.0) : 0.0;
    const float ahead = saturate(-dot(toEye, sunDir));
    const float turned = 0.5 + 0.5 * dot(normal, sunDir);
    const float3 foamy = (getAround(up) * 0.45 + getAround(normal) * 0.3 + sunColor * (sunLit * (0.14 + 0.16 * turned + 0.35 * ahead * ahead * ahead))) * falling.bright;

    Surface surface;
    surface.position = position;
    surface.normal = normal;
    surface.toEye = toEye;
    surface.diffuse = 0.0;
    surface.mirror = 0.02;
    surface.roughness = 0.3;
    surface.facingEye = max(dot(normal, toEye), 1e-3);
    const float mirrors = 0.02 + 0.98 * pow(1.0 - surface.facingEye, 5.0);
    const float3 over = reflect(-toEye, normal);
    float3 clear = waterColor * (getAround(up) * 0.9 + sunColor * (sunLit * 0.35));
    clear = lerp(clear, getOutside(float3(over.x, abs(over.y), over.z), 0.15), mirrors) + sunLit * 0.35 * shine(surface, sunDir, sunColor, 0.0);

    float3 light = lerp(clear, foamy, falling.white);
    light = addAir(light * exposure, viewPos, position);
    light = addMist(isUnbounded != 0 ? light : fitBrightness(light), viewPos, position);
    return float4(toScreen(light), falling.solid);
}
