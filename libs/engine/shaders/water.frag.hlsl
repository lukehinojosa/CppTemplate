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
    float valuePad2;
    float3 skyLevel;
    float valuePad3;
#include "fog_values.hlsli"
};
#include "colors.hlsli"
#include "fog.hlsli"

struct Input
{
    float4 place : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float4 look : TEXCOORD2;
};

static const float MIRRORS = 0.02; // How much it reflects straight down
static const float SUN_SHARP = 600.0;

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

    const float shows = (1.0 - mirrored) * through; // Of what's under it
    // None at all where it thins out, so that no edge can be seen
    const float edge = saturate(input.place.w / 0.004);
    float3 light = (own * (1.0 - mirrored) * (1.0 - through) + sky * mirrored) / max(1.0 - shows, 0.001);
    light = addAir((light + glint) * exposure, viewPos, input.place.xyz);
    light = addFog(isUnbounded != 0 ? light : fitBrightness(light), viewPos, input.place.xyz);
    return float4(toScreen(light), (1.0 - shows) * edge);
}
