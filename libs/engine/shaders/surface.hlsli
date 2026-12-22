#define PI 3.14159265

// A spot on something, ready to have light fall on it
struct Surface
{
    float3 position;
    float3 normal;
    float3 toEye;
    float3 diffuse;
    float3 mirror; // How much of each colour it reflects when seen straight on
    float roughness;
    float facingEye;
};

// Light here is such that 1 falling straight on shows a surface in its own colour
float3 shine(Surface surface, float3 toLightSource, float3 light, float widening)
{
    const float facing = saturate(dot(surface.normal, toLightSource));
    const float3 halfway = normalize(toLightSource + surface.toEye);
    const float facingHalf = saturate(dot(surface.normal, halfway));
    const float eyeHalf = saturate(dot(surface.toEye, halfway));
    const float alpha = surface.roughness * surface.roughness;
    const float a2 = alpha * alpha;
    const float spread = (facingHalf * a2 - facingHalf) * facingHalf + 1.0;
    // Larger lights spread their highlight out, so it has to be dimmer
    const float dimming = alpha / saturate(alpha + widening);
    const float highlight = a2 / (spread * spread) * dimming * dimming;
    const float hidden = 0.5 / max(facing * sqrt(surface.facingEye * surface.facingEye * (1.0 - a2) + a2) +
                                   surface.facingEye * sqrt(facing * facing * (1.0 - a2) + a2), 1e-4);
    const float edge = pow(1.0 - eyeHalf, 5.0);
    const float3 reflected = surface.mirror + (saturate(50.0 * surface.mirror.g) - surface.mirror) * edge;
    return light * facing * (surface.diffuse + min(highlight * hidden, 64.0) * reflected);
}

// Light from behind something thin, such as a leaf or a blade of grass, that comes through to this side
float3 shineThrough(Surface surface, float3 toLightSource, float3 light, float through)
{
    return light * surface.diffuse * (through * saturate(-dot(surface.normal, toLightSource)));
}

// How much of what's all around a surface sends on, after Lazarov
float3 reflectAround(float3 mirror, float roughness, float facingEye)
{
    const float4 c0 = float4(-1.0, -0.0275, -0.572, 0.022);
    const float4 c1 = float4(1.0, 0.0425, 1.04, -0.04);
    const float4 r = roughness * c0 + c1;
    const float a004 = min(r.x * r.x, exp2(-9.28 * facingEye)) * r.x + r.y;
    const float2 scale = float2(-1.04, 1.04) * a004 + r.zw;
    return mirror * scale.x + scale.y * saturate(50.0 * mirror.g);
}
