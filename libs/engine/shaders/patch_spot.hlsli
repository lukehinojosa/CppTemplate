// Picks spots on the screen by chance, one in each small square of it. Needs patch_sight_values.hlsli, eye_values.hlsli and
// ray_screen.hlsli before it.

struct Spot
{
    bool isSolid;
    float3 position;
    float3 normal;
};

// The same every time it's asked in one frame
Spot getSpot(uint square)
{
    const uint across = (uint)sightSquares.x;
    const uint2 corner = uint2(square % across, square / across) * (uint)sightStep;
    uint chance = startChance(corner, (uint)patchFrame);
    const uint2 pixel = min(corner + (uint2)(getChances(chance) * sightStep), (uint2)sightSize - 1);
    const float2 place = (pixel + 0.5) / sightSize;
    const float4 solid = readSolid(place);
    Spot spot;
    spot.isSolid = solid.w > 0.0 && solid.w < FURTHEST_PATCH;
    spot.position = getPlace(place);
    spot.normal = spot.isSolid ? normalize(solid.xyz) : float3(0.0, 1.0, 0.0);
    return spot;
}
