// Drops of water with all the light there is: small ones turn what's behind them upside down, as balls of water do
#define IS_WATER
#include "lit_surface.hlsli"
#include "rooms.hlsli"
#include "water_foam.hlsli"
#include "water_drops_shape.hlsli"
#include "water_sun.hlsli"

static const float BENDS = 1.333;

// Of what's under the horizon there's only water to see, which is darker
float3 readAround(float3 way)
{
    return getOutside(float3(way.x, abs(way.y), way.z), 0.15) * (way.y < 0.0 ? 0.45 : 1.0);
}

float4 main(DropInput input) : SV_Target0
{
    const DropShape drop = findShape(input, texture0, texture0Sampler);
    clip(drop.solid - 0.004);
    const float3 position = input.place.xyz;
    const float3 toEye = normalize(viewPos - position);
    const float3 sunDir = normalize(sunDirection);
    const float3 up = float3(0.0, 1.0, 0.0);
    const float sunLit = any(sunColor > 0.0) ? findSunLit(position, sunDir, sunDir, input.clipPosition.xy, 0.0) : 0.0;
    // Spray lets through far more light than it throws back
    const float ahead = saturate(-dot(toEye, sunDir));
    float3 light = getAround(up) * 0.7 + sunColor * (sunLit * (0.16 + 0.4 * ahead * ahead * ahead));
    if (!drop.isClump)
    {
        Surface surface;
        surface.position = position;
        surface.normal = drop.normal;
        surface.toEye = toEye;
        surface.diffuse = 0.0;
        surface.mirror = 0.02;
        surface.roughness = 0.12;
        surface.facingEye = max(dot(drop.normal, toEye), 1e-3);
        const float3 inside = refract(-toEye, drop.normal, 1.0 / BENDS);
        const float3 through = normalize(2.0 * dot(-toEye, inside) * inside + toEye);
        const float mirrors = 0.02 + 0.98 * pow(1.0 - surface.facingEye, 5.0);
        const float3 bent = lerp(readAround(through), readAround(reflect(-toEye, drop.normal)), mirrors);
        light = lerp(light, bent, 0.7) + sunLit * shine(surface, sunDir, sunColor, 0.0);
    }
    light = addAir(light * exposure, viewPos, position);
    light = addMist(isUnbounded != 0 ? light : fitBrightness(light), viewPos, position);
    return float4(toScreen(light), drop.solid);
}
