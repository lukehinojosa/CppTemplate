// A headset's eyes see most of the same spots, and how much light arrives at one is the same for both. So the second eye
// takes what the first found, and only follows rays for the rest. Needs sharedMap, otherMap, solidOtherMap,
// toOther, and isRaw for when an upscaler cleans up after this.

float4 readOther(float3 position, float3 normal, out float trust)
{
    const float4 moved = mul(float4(position, 1.0), toOther);
    float2 size;
    solidOtherMap.GetDimensions(size.x, size.y);
    const float2 place = moved.xy / max(moved.w, 1e-4) * 0.5 + 0.5;
    if (isRaw > 0.0)
    {
        return readNearest(otherMap, otherMapSampler, solidOtherMap, solidOtherMapSampler, place, moved.w, normal, size, 0.01 * moved.w + 0.005, trust);
    }
    const float4 found = readSeen(otherMap, otherMapSampler, solidOtherMap, solidOtherMapSampler, place, moved.w, normal, size, 0.01 * moved.w + 0.005, trust);
    trust = moved.w > 0.0 ? trust : 0.0;
    return found;
}

bool isShared(float2 place)
{
    return isSharing > 0.0 && sharedMap.SampleLevel(sharedMapSampler, place, 0.0).r > 0.5;
}
