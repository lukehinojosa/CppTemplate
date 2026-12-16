#include "picture.hlsli"
#include "colors.hlsli"
#include "octahedron.hlsli"
#include "six.hlsli"

#define SAMPLES 256
#define GOLDEN_ANGLE 2.39996323

Texture2D texture0 : register(t0, space2); // Six pictures around a place, three across and two up
SamplerState texture0Sampler : register(s0, space2);

cbuffer Uniforms : register(b0, space3)
{
    float2 texel;
    float across; // How many pixels of the square being drawn
    float roughness;
};

float3 look(float3 direction)
{
    int face;
    const float3 seen = findInSix(direction, face);
    const float2 inside = seen.xy / (seen.z * SIX_REACH) * 0.5 + 0.5;
    const float2 size = float2(1.0 / 3.0, 0.5);
    const float2 corner = float2(face % 3, face / 3) * size;
    const float2 place = clamp(corner + inside * size, corner + texel, corner + size - texel);
    return min(toLightUnbounded(texture0.SampleLevel(texture0Sampler, place, 0.0).rgb), 40.0);
}

// What something this rough would reflect from each direction
float4 main(PictureVertex input) : SV_Target0
{
    const float3 normal = fromSquare((input.place * across - 1.0) / (across - 2.0));
    if (roughness <= 0.0)
    {
        return float4(look(normal), 1.0);
    }
    const float3 side = normalize(cross(abs(normal.y) < 0.9 ? float3(0.0, 1.0, 0.0) : float3(1.0, 0.0, 0.0), normal));
    const float3 other = cross(normal, side);
    const float alpha = roughness * roughness;
    float4 total = 0.0;
    for (int i = 0; i < SAMPLES; i++)
    {
        const float part = (i + 0.5) / SAMPLES;
        const float up = sqrt((1.0 - part) / (1.0 + (alpha * alpha - 1.0) * part));
        const float outwards = sqrt(max(1.0 - up * up, 0.0));
        const float angle = i * GOLDEN_ANGLE;
        const float3 halfway = side * (cos(angle) * outwards) + other * (sin(angle) * outwards) + normal * up;
        const float3 direction = halfway * (2.0 * up) - normal;
        const float facing = dot(direction, normal);
        if (facing > 0.0)
        {
            total += float4(look(direction), 1.0) * facing;
        }
    }
    return float4(total.rgb / max(total.w, 1e-4), 1.0);
}
