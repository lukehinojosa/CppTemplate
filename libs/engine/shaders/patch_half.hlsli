// Pictures of half the size each way, where each spot stands for one of four pixels. Needs patch_screen_values.hlsli and
// ray_screen.hlsli before it.

uint2 getHalfSize()
{
    return ((uint2)sightSize + 1) / 2;
}

// The middle of the pixel that a spot stands for, as a part of the picture. They take turns, so thin things aren't missed.
float2 getHalfPlace(int2 spot)
{
    const int2 pixel = spot * 2 + int2((spot.x + spot.y) & 1, spot.y & 1);
    return (min(pixel, (int2)sightSize - 1) + 0.5) / sightSize;
}

// How much a spot belongs to the surface at a place, from 0 to 1
float compareSurface(float3 place, float4 solid, float2 near)
{
    const float4 nearSolid = readSolid(near);
    if (nearSolid.w <= 0.0)
    {
        return 0.0;
    }
    const float offPlane = abs(dot(getPlaceAt(near, nearSolid.w) - place, solid.xyz)) / (0.002 * solid.w + 0.002);
    return exp(-offPlane) * pow(saturate(dot(nearSolid.xyz, solid.xyz)), 16.0); // Narrow slanted edges take the light beside them with less
}
