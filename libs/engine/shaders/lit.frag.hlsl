#include "lit.hlsli"

#define MAX_POINT_LIGHTS 8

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
    float3 pointLightPosition[MAX_POINT_LIGHTS];
    float3 pointLightColor[MAX_POINT_LIGHTS];
    float pointLightRange[MAX_POINT_LIGHTS];
};

float sunShadow(float4 seenFromSun, float3 normal, float3 lightDir)
{
    if (shadowsEnabled == 0)
    {
        return 0.0;
    }
    const float facing = dot(normal, lightDir);
    if (facing <= 0.0)
    {
        return 1.0;
    }
    const float3 place = seenFromSun.xyz / seenFromSun.w * 0.5 + 0.5;
    if (place.z > 1.0 || any(place.xy < 0.0) || any(place.xy > 1.0))
    {
        return 0.0;
    }

    // Steeper light angles need more bias to avoid acne
    const float bias = max(0.004 * (1.0 - facing), 0.0008);
    const float depth = place.z - bias;
    const float reach = shadowTexel * 0.75;
    float lit = shadowMap.SampleCmp(shadowMapSampler, place.xy + float2(-reach, -reach), depth);
    lit += shadowMap.SampleCmp(shadowMapSampler, place.xy + float2(reach, -reach), depth);
    lit += shadowMap.SampleCmp(shadowMapSampler, place.xy + float2(-reach, reach), depth);
    lit += shadowMap.SampleCmp(shadowMapSampler, place.xy + float2(reach, reach), depth);
    return 1.0 - lit * 0.25;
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
    light += (1.0 - sunShadow(input.seenFromSun, normal, sunDir)) * blinnPhong(normal, sunDir, viewDir, sunColor);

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
