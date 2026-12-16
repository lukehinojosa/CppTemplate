// Folds every direction onto one square, as if an eight-sided die were cut open and laid flat
float2 toSquare(float3 direction)
{
    const float3 side = direction / (abs(direction.x) + abs(direction.y) + abs(direction.z));
    const float2 ways = float2(side.x < 0.0 ? -1.0 : 1.0, side.z < 0.0 ? -1.0 : 1.0);
    const float2 flat = side.y >= 0.0 ? side.xz : (1.0 - abs(side.zx)) * ways;
    return flat * 0.5 + 0.5;
}

// The other way. A little outside the square is what's across its edge, so that pictures blend there.
float3 fromSquare(float2 place)
{
    float2 flat = place * 2.0 - 1.0;
    if (abs(flat.x) > 1.0)
    {
        flat = float2((flat.x < 0.0 ? -2.0 : 2.0) - flat.x, -flat.y);
    }
    if (abs(flat.y) > 1.0)
    {
        flat = float2(-flat.x, (flat.y < 0.0 ? -2.0 : 2.0) - flat.y);
    }
    float3 direction = float3(flat.x, 1.0 - abs(flat.x) - abs(flat.y), flat.y);
    if (direction.y < 0.0)
    {
        direction.xz = (1.0 - abs(flat.yx)) * float2(flat.x < 0.0 ? -1.0 : 1.0, flat.y < 0.0 ? -1.0 : 1.0);
    }
    return normalize(direction);
}
