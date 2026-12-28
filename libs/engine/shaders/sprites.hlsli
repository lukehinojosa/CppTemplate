// A picture that faces the eye, as sprites.vert.hlsl draws it
struct Sprite
{
    float3 place;
    float high; // Half of it
    float3 right; // To its edge
    uint color; // Dimmed by how solid it is already, which is the last quarter
    float4 part; // Of the whole picture
};

uint packColor(float4 color)
{
    const uint4 parts = uint4(saturate(color) * 255.0 + 0.5);
    return parts.r | (parts.g << 8u) | (parts.b << 16u) | (parts.a << 24u);
}

// The same fade as Effects::fadeColor(). Needs fog.hlsli before it.
float4 fadeIntoFog(float4 color, float3 from, float3 to)
{
    if (fogThickness <= 0.0)
    {
        return color;
    }
    const float clearness = getClearness(from, to);
    const float whole = color.a > 0.0 ? color.a : 1.0;
    float3 light = pow(max(color.rgb / whole, 0.0), 2.2) * clearness;
    if (color.a > 0.0)
    {
        light += getFogColor(to - from) * (1.0 - clearness);
    }
    return float4(pow(saturate(light), 1.0 / 2.2) * whole, color.a);
}

// Its right side when it stands level, and the way it faces
struct Facing
{
    float3 forward;
    float3 right;
};

Facing face(float3 eye, float3 place, float3 flatForward, float3 flatRight, bool isFlat)
{
    Facing facing;
    facing.forward = isFlat ? flatForward : normalize(eye - place);
    const float3 level = isFlat || abs(facing.forward.y) > 0.99 ? flatRight : float3(facing.forward.z, 0, -facing.forward.x);
    facing.right = cross(normalize(cross(facing.forward, level)), facing.forward);
    return facing;
}
