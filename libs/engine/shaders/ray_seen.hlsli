// What another picture holds for a spot, from those of the four around it that show the same surface. They're found in the
// picture of where its surfaces are. Trust is how much of the spot was there to be seen.
float4 readSeen(Texture2D found, SamplerState foundSampler, Texture2D solids, SamplerState solidsSampler, float2 place, float depth, float3 normal,
                float2 size, float reach, out float trust)
{
    const float2 spot = place * size - 0.5;
    const float2 corner = floor(spot);
    const float2 part = spot - corner;
    float4 total = 0.0;
    trust = 0.0;
    for (int i = 0; i < 4; i++)
    {
        const float2 offset = float2(i % 2, i / 2);
        const float2 near = (corner + offset + 0.5) / size;
        const float2 share = lerp(1.0 - part, part, offset);
        const float4 seen = solids.SampleLevel(solidsSampler, near, 0.0);
        const bool isInside = all(near > 0.0) && all(near < 1.0);
        const float weight = isInside && abs(seen.w - depth) < reach && dot(seen.xyz, normal) > 0.7 ? share.x * share.y : 0.0;
        total += found.SampleLevel(foundSampler, near, 0.0) * weight;
        trust += weight;
    }
    return total / max(trust, 1e-4);
}
