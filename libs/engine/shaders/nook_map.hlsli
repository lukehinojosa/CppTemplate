// The map is smaller than the picture, so this blends only those of its pixels that lie as far away as the spot
float getNooks(float2 pixel, float depth)
{
    if (nookPlace.z <= 0.0)
    {
        return 1.0;
    }
    const float2 place = (pixel - nookPlace.xy) * nookPlace.zw - 0.5;
    const float2 corner = floor(place);
    const float2 part = place - corner;
    float total = 0.0;
    float weights = 0.0;
    for (int i = 0; i < 4; i++)
    {
        const float2 offset = float2(i % 2, i / 2);
        const float2 seen = nookMap.SampleLevel(nookMapSampler, (corner + offset + 0.5) * nookTexel, 0.0).rg;
        const float2 near = lerp(1.0 - part, part, offset);
        const float weight = (near.x * near.y + 0.01) / (0.02 + abs(seen.y - depth) / max(depth, 0.1));
        total += seen.x * weight;
        weights += weight;
    }
    return total / weights;
}
