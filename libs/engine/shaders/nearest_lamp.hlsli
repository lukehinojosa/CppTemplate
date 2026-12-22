// A lamp as if all its light came from the point of it that's nearest. Needs light_values.hlsli in the block of values before it.

struct Nearest
{
    float3 towards;
    float3 light; // What gets here, before it falls on anything
};

Nearest findNearest(float3 toMiddle, int index)
{
    const float range = lightPlace[index].w;
    const float4 side = lightSide[index];
    float3 toLamp = toMiddle;
    const float4 color = lightColor[index];
    const float4 aim = lightAim[index];
    const int kind = (int)color.w & 3;
    if (kind >= LIGHT_PANEL)
    {
        toLamp += side.xyz * clamp(-dot(toLamp, side.xyz) / max(dot(side.xyz, side.xyz), 1e-6), -1.0, 1.0);
    }
    const float distanceSquared = dot(toLamp, toLamp);
    Nearest nearest;
    nearest.towards = toLamp * rsqrt(max(distanceSquared, 1e-6));
    // Fading out by how far its middle is, so it's gone by where the lamp is no longer looked at
    const float part = dot(toMiddle, toMiddle) / (range * range);
    const float window = saturate(1.0 - part * part);
    float amount = window * window / max(distanceSquared, max(aim.w * aim.w, 0.01));
    if (kind == LIGHT_SPOT)
    {
        const float cone = saturate((dot(-nearest.towards, aim.xyz) - side.x) * side.y);
        amount *= cone * cone;
    }
    else if (kind == LIGHT_PANEL)
    {
        amount *= saturate(-dot(nearest.towards, aim.xyz));
    }
    nearest.light = min(color.rgb * amount, 1000.0);
    return nearest;
}
