#include "colors.hlsli"

Texture2D texture0 : register(t0, space2); // From air_table.frag.hlsl
SamplerState texture0Sampler : register(s0, space2);
Texture2D texture1 : register(t1, space2);
SamplerState texture1Sampler : register(s1, space2);
Texture2D mistMap : register(t2, space2);
SamplerState mistMapSampler : register(s2, space2);

cbuffer Uniforms : register(b0, space3)
{
#include "air_values.hlsli"
    float3 sunDirection;
    float discAmount; // Without one it's only for what it lights
    float2 sunHeading;
    float stars;
    int isUnbounded;
    float3 sunlight; // Above the air
    float airPad1;
    float3 groundColor;
    float airPad2;
    float3 nightAbove;
    float airPad3;
    float3 nightLevel;
    float airPad4;
    float3 eye;
    float airPad5;
#include "fog_values.hlsli"
#include "mist_values.hlsli"
};

#include "fog.hlsli"
#include "mist.hlsli"
#define airTables texture1
#define airTablesSampler texture1Sampler
#include "air.hlsli"
#include "air_view.hlsli"

#define FAR 60.0 // How far off the sky seems, to fog
#define DISC 60.0 // Far less than a real one, but white all the same

float3 scramble(float3 cell)
{
    float3 p = frac(cell * float3(0.1031, 0.1030, 0.0973));
    p += dot(p, p.yxz + 33.33);
    return frac((p.xxy + p.yxx) * p.zyx);
}

// At most one in each cell of a ball cut into a grid
float3 getStars(float3 dir, float pixel)
{
    const float CELLS = 120.0;
    const float3 cell = floor(dir * CELLS);
    const float3 chance = scramble(cell + 200.0);
    const float3 place = cell + 0.2 + 0.6 * scramble(cell + 500.0);
    const float3 star = normalize(place);
    const float size = max(pixel * 0.8, 0.0006);
    const float brightness = (0.02 + 1.5 * pow(chance.x, 40.0)) * step(0.5, chance.z) * step(abs(length(place) - CELLS), 0.2);
    const float seen = saturate(1.5 - length(dir - star) / size);
    return lerp(float3(1.0, 0.75, 0.55), float3(0.7, 0.82, 1.0), chance.y) * (brightness * seen);
}

// From inside fog it's in front of the air, and from above it's under it
float getInFog()
{
    return fogThickness > 0.0 ? saturate(exp((fogFloor - eye.y) * fogThinning)) : 1.0;
}

float4 main(float3 viewDirection : TEXCOORD0, float4 pixel : SV_Position) : SV_Target0
{
    const float3 dir = normalize(viewDirection);
    const float pixelSize = length(fwidth(dir));
    const float towardsSun = dot(dir, sunDirection);
    float height = airHeight;
    float up = dir.y;
    float sunUp = airSunUp;
    float3 light = 0.0;
    float3 through = 1.0;
    float ground = findGround(height, up);
    const float groundFromEye = ground;
    if (airInside > 0.0)
    {
        const float aroundSun = dot(dir.xz, sunHeading) / max(length(dir.xz), 1e-5);
        light = texture0.SampleLevel(texture0Sampler, toViewPlace(up, aroundSun, ground >= 0.0), 0.0).rgb;
        through = ground >= 0.0 ? 1.0 : getThrough(height, up);
    }
    else
    {
        const float b = (airRadius + height) * up;
        const float inside = b * b - (height - airTop) * (height + 2.0 * airRadius + airTop);
        if (up < 0.0 && inside > 0.0)
        {
            const float near = -b - sqrt(inside);
            up = (b + near) / (airRadius + airTop);
            sunUp = ((airRadius + height) * sunUp + near * towardsSun) / (airRadius + airTop);
            height = airTop;
            ground = ground >= 0.0 ? findGround(height, up) : -1.0;
            followAir(height, up, sunUp, towardsSun, ground >= 0.0 ? ground : findTop(height, up), false, light, through);
        }
    }
    light *= sunlight;
    light += lerp(nightLevel, nightAbove, sqrt(saturate(dir.y))) * (airShare * (ground >= 0.0 ? 0.3 : 1.0));
    float3 end = eye + dir * (FAR * 1000.0);
    if (ground >= 0.0)
    {
        if (airInside > 0.0)
        {
            const float back = -((airRadius + height) * up + ground) / airRadius;
            through = saturate(getThrough(0.0, back) / max(getThrough(height, -up), 1e-6));
        }
        const float groundSun = clamp(((airRadius + height) * sunUp + ground * towardsSun) / airRadius, -1.0, 1.0);
        const float3 arriving = getSunThrough(0.0, groundSun) * (max(groundSun, 0.0) * 0.318309886) + getSpread(0.0, groundSun) * 2.0;
        // The ground curves away under what's flat to the fog
        end = float3(eye.x + dir.x * groundFromEye * 1000.0, eye.y - airHeight * 1000.0, eye.z + dir.z * groundFromEye * 1000.0);
        const float3 lit = sunlight * arriving * groundColor;
        light += lerp(addFog(lit, findMistEnd(eye, end), end), lit, getInFog()) * through;
    }
    else if (discAmount > 0.0)
    {
        const float away = length(dir - sunDirection);
        const float blur = max(pixelSize, airSunSize * 0.1);
        light += sunlight * through * (DISC * 0.318309886 * saturate((airSunSize - away) / blur + 0.5));
        // Eyes that are used to daylight can't see them
        const float shown = stars * saturate(1.0 - dot(light, 0.333) * 12.0);
        if (shown > 0.0)
        {
            light += getStars(dir, pixelSize) * through * shown;
        }
    }
    light = isUnbounded != 0 ? light : fitBrightness(light);
    const float3 fogged = addFog(light, findMistEnd(eye, end), end);
    light = putMistBefore(lerp(light, fogged, ground >= 0.0 ? getInFog() : 1.0), end);
    // Less than a step between two shades, so that slow changes don't show as bands
    const float noise = frac(52.9829189 * frac(dot(pixel.xy, float2(0.06711056, 0.00583715)))) - 0.5;
    return float4(toScreen(light) + noise / 255.0, 1.0);
}
