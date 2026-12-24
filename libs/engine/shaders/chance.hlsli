// Numbers that look picked by chance, the same every time for the same start

uint mixBits(uint value)
{
    const uint state = value * 747796405u + 2891336453u;
    const uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

uint startChance(uint2 pixel, uint number)
{
    return mixBits(pixel.x + mixBits(pixel.y + mixBits(number)));
}

// From 0 to just under 1
float getChance(inout uint state)
{
    state = mixBits(state);
    return (state >> 8u) / 16777216.0;
}

float2 getChances(inout uint state)
{
    const float first = getChance(state);
    return float2(first, getChance(state));
}

// These fill in evenly over many frames, starting somewhere else for each pixel
float2 getSpread(uint2 pixel, uint number, float frame)
{
    uint state = startChance(pixel, number);
    return frac(getChances(state) + float2(0.7548776662, 0.5698402910) * frame);
}

void findSides(float3 normal, out float3 across, out float3 along)
{
    const float turn = normal.z >= 0.0 ? 1.0 : -1.0;
    const float a = -1.0 / (turn + normal.z);
    const float b = normal.x * normal.y * a;
    across = float3(1.0 + turn * normal.x * normal.x * a, turn * b, -turn * normal.x);
    along = float3(b, turn + normal.y * normal.y * a, -normal.y);
}

float2 pickInDisc(float2 chances)
{
    const float angle = chances.x * 6.28318531;
    return float2(cos(angle), sin(angle)) * sqrt(chances.y);
}

// The way a ray leaves a rough mirror, or the smooth one's for no roughness. Both directions point away from it.
float3 pickMirrored(float3 normal, float3 toEye, float roughness, float2 chances)
{
    float3 across;
    float3 along;
    findSides(normal, across, along);
    const float alpha = roughness * roughness;
    const float3 local = float3(dot(toEye, across), dot(toEye, along), max(dot(toEye, normal), 1e-3));
    // Only facets that can be seen from the eye are worth picking
    const float3 stretched = normalize(float3(alpha * local.xy, local.z));
    const float3 sideA = normalize(float3(-stretched.y, stretched.x, 0.0) + float3(1e-5, 0.0, 0.0));
    const float3 sideB = cross(stretched, sideA);
    float2 flat = pickInDisc(chances);
    const float seen = 0.5 * (1.0 + stretched.z);
    flat.y = lerp(sqrt(max(1.0 - flat.x * flat.x, 0.0)), flat.y, seen);
    const float3 facet = sideA * flat.x + sideB * flat.y + stretched * sqrt(max(1.0 - dot(flat, flat), 0.0));
    const float3 turned = normalize(float3(alpha * facet.xy, max(facet.z, 1e-4)));
    return reflect(-toEye, across * turned.x + along * turned.y + normal * turned.z);
}

// More often towards where the surface faces, as that's where most light comes from
float3 pickAround(float3 normal, float2 chances)
{
    float3 across;
    float3 along;
    findSides(normal, across, along);
    const float2 flat = pickInDisc(chances);
    return normalize(across * flat.x + along * flat.y + normal * sqrt(max(1.0 - chances.y, 0.0)));
}
