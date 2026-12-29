// Water from above: what's under it fades into its own colour the deeper it is, and the sky and the sun lie on top
cbuffer Uniforms : register(b0, space3)
{
    float3 viewPos;
    float exposure;
    float3 sunDirection;
    int isUnbounded;
    float3 sunColor;
    float clearness; // Metres until about a third is left of what's under it
    float3 waterColor;
    int isOnlyNearness; // Nothing is seen of it yet
    float3 skyAbove;
    float waterTurn; // How often what drifts along has started over
    float3 skyLevel;
    float eyeUnder; // Whether everything is seen from inside the water
#include "fog_values.hlsli"
#include "whitecap_values.hlsli"
};
#include "colors.hlsli"
#include "fog.hlsli"
#include "water_foam.hlsli"
#include "water_foam_look.hlsli"
#include "whitecaps.hlsli"

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);

struct Input
{
    float4 place : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float4 look : TEXCOORD2; // How little foam there is, then which way it flows
    float4 drift : TEXCOORD3;
};

static const float MIRRORS = 0.02; // How much it reflects straight down
static const float SUN_SHARP = 600.0;

// From below, as far as that goes without a picture of what's above: a bright window straight up, and a mirror around it
float4 findBelow(float3 toEye, float3 normal, float3 own)
{
    const float facing = saturate(-dot(normal, toEye));
    const float past = 1.7769 * (1.0 - facing * facing);
    const float window = smoothstep(1.02, 0.8, past);
    const float up = sqrt(saturate(1.0 - past));
    const float3 bent = normalize(float3(-toEye.x * 1.333, max(up, 0.02), -toEye.z * 1.333));
    const float3 sky = lerp(skyLevel, skyAbove, sqrt(saturate(bent.y))) * 1.4 + sunColor * min(pow(saturate(dot(bent, sunDirection)), 60.0) * 12.0, 8.0);
    return float4(lerp(own * 1.8, sky, window), 1.0 - 0.4 * window);
}

float4 main(Input input) : SV_Target0
{
    // Where it's dry the sheet goes on under the ground, and over things that stand in the water
    clip(input.place.w - 0.0001);
    if (isOnlyNearness != 0)
    {
        return 0.0;
    }
    const float3 toEye = normalize(viewPos - input.place.xyz);
    const float3 normal = normalize(input.normal);
    const float facing = saturate(dot(normal, toEye));
    const float mirrored = MIRRORS + (1.0 - MIRRORS) * pow(1.0 - facing, 5.0);
    const float3 reflected = reflect(-toEye, normal);
    const float3 sky = lerp(skyLevel, skyAbove, sqrt(saturate(reflected.y)));
    const float3 glint = sunColor * pow(saturate(dot(reflected, sunDirection)), SUN_SHARP) * 2.0;

    // The way down is longer when it's seen from the side, though it bends towards straight down
    const float down = sqrt(1.0 - (1.0 - facing * facing) / 1.77);
    const float through = exp(-max(input.place.w, 0.0) / (clearness * down));
    const float3 own = waterColor * (skyAbove * 0.7 + sunColor * saturate(sunDirection.y) * 0.35);

    // Without gusts, whose loops browsers fail to compile here
    const float2 caps = findCaps(texture0, texture0Sampler, input.place.xz, windBlow.xy, input.place.w);
    const float amount = max(1.0 - input.look.x > 0.012 ? (1.0 - input.look.x) * 1.15 : 0.0, caps.x);
    Foam foam = (Foam)0;
    if (amount > 0.0 || caps.y > 0.0)
    {
        foam = findFoam(texture0, texture0Sampler, input.place.xz, input.drift, waterTurn, amount);
        foam.cover = lerp(foam.cover, 1.0, caps.y);
    }
    const float3 foamLight = (skyAbove * 0.8 + sunColor * saturate(sunDirection.y * 0.8 + 0.2)) * lerp(0.42, 0.72, foam.thick);
    const float shows = (1.0 - mirrored) * through * (1.0 - foam.cover); // Of what's under it
    // None at all where it thins out, so that no edge can be seen
    const float edge = saturate(input.place.w / 0.004);
    float3 light = (own * (1.0 - mirrored) * (1.0 - through) + sky * mirrored) / max(1.0 - shows, 0.001);
    light = lerp(light + glint, foamLight / max(1.0 - shows, 0.001), foam.cover);
    float solid = 1.0 - shows;
    const float4 below = findBelow(toEye, normal, own);
    const bool isBelow = eyeUnder > 0.5 || (dot(normal, toEye) < 0.0 && viewPos.y < input.place.y && distance(viewPos, input.place.xyz) < 4.0);
    light = isBelow ? lerp(below.rgb, foamLight * 0.6, foam.cover * 0.85) : light;
    solid = isBelow ? lerp(below.a, 1.0, foam.cover) : solid;
    light = addAir(light * exposure, viewPos, input.place.xyz);
    light = addFog(isUnbounded != 0 ? light : fitBrightness(light), viewPos, input.place.xyz);
    return float4(toScreen(light), solid * edge);
}
