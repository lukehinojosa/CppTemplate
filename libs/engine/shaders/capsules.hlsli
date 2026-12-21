// Rounded sticks that stand in for characters. Needs their values in the block before it.

// How much of the light from all around a surface facing that way one capsule hides, from the share of the sky it covers
float getCapsuleCover(float3 position, float3 normal, int index)
{
    const float4 from = capsuleFrom[index];
    const float radius = from.w;
    const float3 a = from.xyz - position;
    const float3 b = capsuleTo[index].xyz - position;
    const float3 ab = b - a;
    const float lengthSquared = max(dot(ab, ab), 1e-8);
    const float along = -dot(a, ab) / lengthSquared;
    const float3 nearest = a + ab * saturate(along);
    const float nearestDistance = max(length(nearest), radius);
    const float lineDistance = max(length(a + ab * along), radius);
    const float3 way = ab * rsqrt(lengthSquared);
    const float aDistance = max(length(a), radius);
    const float bDistance = max(length(b), radius);
    // The ends as one ball, and the sides as a band across the sky
    const float ends = radius * radius / (nearestDistance * nearestDistance);
    const float sides = 0.6366198 * radius / lineDistance * abs(dot(b, way) / bDistance - dot(a, way) / aDistance);
    const float facing = saturate((dot(normal, a) / aDistance + dot(normal, b) / bDistance + 2.0 * dot(normal, nearest) / nearestDistance) * 0.25);
    // Fades out before where it hides only a hundredth, so the cut-off never shows
    const float reach = capsuleTo[index].w - 0.5 * lengthSquared * rsqrt(lengthSquared);
    const float fade = saturate(2.0 - 2.0 * nearestDistance * nearestDistance / max(reach * reach, 1e-6));
    return facing * fade * (ends + sides);
}

// How much of the light from all around reaches a surface facing that way past every capsule
float getCapsuleOpenness(float3 position, float3 normal)
{
    float covered = 0.0;
    for (int body = 0; body < MOST_BODIES && body < capsuleCount; body++)
    {
        const float3 toBody = capsuleBodies[body].xyz - position;
        if (dot(toBody, toBody) > capsuleBodies[body].w * capsuleBodies[body].w)
        {
            continue;
        }
        const int first = (int)capsuleParts[body].x;
        const int count = (int)capsuleParts[body].y;
        for (int i = first; i < first + count && i < MOST_CAPSULES; i++)
        {
            const float3 toMiddle = 0.5 * (capsuleFrom[i].xyz + capsuleTo[i].xyz) - position;
            if (dot(toMiddle, toMiddle) < capsuleTo[i].w * capsuleTo[i].w)
            {
                covered += getCapsuleCover(position, normal, i);
            }
        }
    }
    return exp(-covered);
}

// How much of a light, as wide as that angle, one capsule leaves, from how much of its width the capsule hides
float getCapsuleShade(float3 position, float3 toLight, float angle, float reach, int index)
{
    const float4 from = capsuleFrom[index];
    const float radius = from.w;
    const float3 a = from.xyz - position;
    const float3 ab = capsuleTo[index].xyz - from.xyz;
    const float lengthSquared = max(dot(ab, ab), 1e-8);
    const float across = dot(toLight, ab);
    const float lightAlong = dot(toLight, a);
    const float stickAlong = dot(ab, a);
    const float apart = lengthSquared - across * across;
    // On the limb itself, which lights it as the mesh's own shadows would
    const float3 fromStick = a + ab * saturate(-stickAlong / lengthSquared);
    if (dot(fromStick, fromStick) < 2.25 * radius * radius)
    {
        return 1.0;
    }
    // The nearest points of the ray to the light and of the stick
    float onRay = apart > 1e-8 ? clamp((lightAlong * lengthSquared - across * stickAlong) / apart, 0.0, reach) : 0.0;
    const float onStick = saturate((across * onRay - stickAlong) / lengthSquared);
    onRay = clamp(dot(toLight, a + ab * onStick), 0.0, reach);
    const float distance = max(onRay, radius);
    const float gap = length(a + ab * onStick - toLight * onRay) / distance;
    const float hidden = radius / distance;
    const float covered = min(gap + hidden, angle) - max(gap - hidden, -angle);
    return 1.0 - saturate(covered / (2.0 * angle));
}

// How much of a light, as wide as that angle, gets past every capsule on its way there
float getCapsuleLight(float3 position, float3 toLight, float wide, float reach)
{
    const float angle = max(wide, 0.002);
    float lit = 1.0;
    for (int body = 0; body < MOST_BODIES && body < capsuleCount; body++)
    {
        const float3 toBody = capsuleBodies[body].xyz - position;
        const float3 aside = toBody - toLight * clamp(dot(toBody, toLight), 0.0, reach);
        if (dot(aside, aside) > capsuleParts[body].z * capsuleParts[body].z)
        {
            continue;
        }
        const int first = (int)capsuleParts[body].x;
        const int count = (int)capsuleParts[body].y;
        for (int i = first; i < first + count && i < MOST_CAPSULES; i++)
        {
            lit *= getCapsuleShade(position, toLight, angle, reach, i);
        }
    }
    return lit;
}
