#include "lit.hlsli"

#define MAX_POINT_LIGHTS 8
#define MOST_SQUEEZED 8.0 // More would bring the steps back
#define MOST_SLOPE 8.0
#define MOST_SPREAD 10.0 // Texels; more puts dark specks on ground seen from the side

Texture2D texture0 : register(t0, space2);
SamplerState texture0Sampler : register(s0, space2);
Texture2D shadowMap : register(t1, space2);
SamplerComparisonState shadowMapSampler : register(s1, space2); // Compares for us, and blends the four nearest results

cbuffer Uniforms : register(b0, space3)
{
    float4 colDiffuse;
    float3 viewPos;
    float specularStrength;
    float3 sunDirection;
    float shininess;
    float3 sunColor;
    int pointLightCount;
    float3 ambientLight;
    int shadowsEnabled;
    float shadowTexel;
    float shadowSharpness;
    float shadowTexelDepth; // How much of the map's depth is as long as a texel is wide
    float3 pointLightPosition[MAX_POINT_LIGHTS];
    float3 pointLightColor[MAX_POINT_LIGHTS];
    float pointLightRange[MAX_POINT_LIGHTS];
};

// Never any deeper than the spot itself, as ground that curves would shade itself
float isLit(float3 place, float3 offset)
{
    return shadowMap.SampleCmp(shadowMapSampler, place.xy + offset.xy, place.z + min(offset.z, 0.0));
}

float sunShadow(float4 seenFromSun, float3 normal, float3 lightDir)
{
    const float3 place = seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5;
    const float3 across = ddx(place); // Every pixel has to ask for these, so before any of them leave
    const float3 down = ddy(place);
    if (shadowsEnabled == 0)
    {
        return 0.0;
    }
    const float facing = dot(normal, lightDir);
    if (facing <= 0.0)
    {
        return 1.0;
    }
    if (place.z > 1.0 || any(place.xy < 0.0) || any(place.xy > 1.0))
    {
        return 0.0;
    }

    // Enough for the texels read around the spot, or it would shade itself; any more and shadows come away from feet
    const float slope = min(sqrt(1.0 - min(facing * facing, 1.0)) / facing, MOST_SLOPE);
    const float bias = shadowTexelDepth * (1.0 + 2.5 * slope);
    const float depth = place.z - bias;
    const float reach = shadowTexel * 0.75;
    const float3 near = float3(place.xy, depth);
    const float2 perPixel = abs(across.xy) + abs(down.xy);
    const float widest = max(max(perPixel.x, perPixel.y), 1e-7);
    // Spread over the whole pixel as well as the map's texels, so far edges don't turn into steps
    const float spread = min(1.0, MOST_SPREAD * shadowTexel / widest);
    const float3 most = 0.56 * spread * across;
    const float3 least = 0.19 * spread * across;
    const float3 mostDown = 0.56 * spread * down;
    const float3 leastDown = 0.19 * spread * down;
    float lit = isLit(near, least + mostDown + float3(-reach, -reach, 0.0));
    lit += isLit(near, most - leastDown + float3(reach, -reach, 0.0));
    lit += isLit(near, leastDown - most + float3(-reach, reach, 0.0));
    lit += isLit(near, float3(reach, reach, 0.0) - least - mostDown);
    lit *= 0.25;

    // Squeezes the soft edge to about a pixel and a half, which hides the steps between the map's texels
    const float softEdge = 2.5 * shadowTexel;
    const float wanted = clamp(1.5 * widest, softEdge / MOST_SQUEEZED, softEdge);
    const float squeeze = lerp(1.0, softEdge / wanted, shadowSharpness);
    return 1.0 - saturate((lit - 0.5) * squeeze + 0.5);
}

float3 blinnPhong(float3 normal, float3 lightDir, float3 viewDir, float3 color)
{
    const float diffuse = max(dot(normal, lightDir), 0.0);
    const float3 halfway = normalize(lightDir + viewDir);
    const float specular = pow(max(dot(normal, halfway), 0.0), shininess) * specularStrength;
    return color * (diffuse + specular);
}

float4 main(LitVertex input) : SV_Target0
{
    const float4 base = texture0.Sample(texture0Sampler, input.texturePlace) * colDiffuse * input.color;
    const float3 normal = normalize(input.normal);
    const float3 viewDir = normalize(viewPos - input.position);

    const float3 sunDir = normalize(sunDirection);
    float3 light = ambientLight;
    if (any(sunColor > 0.0)) // Not at night
    {
        light += (1.0 - sunShadow(input.seenFromSun, normal, sunDir)) * blinnPhong(normal, sunDir, viewDir, sunColor);
    }

    for (int i = 0; i < MAX_POINT_LIGHTS && i < pointLightCount; i++)
    {
        const float3 toLight = pointLightPosition[i] - input.position;
        const float distance = length(toLight);
        if (distance < pointLightRange[i])
        {
            // Smooth falloff that reaches zero at the light's range
            const float falloff = saturate(1.0 - distance / pointLightRange[i]);
            light += falloff * falloff * blinnPhong(normal, toLight / distance, viewDir, pointLightColor[i]);
        }
    }
    return float4(base.rgb * light, base.a);
}
