// Whether the sun gets to a place in the air or in water, rather than to a surface. Needs shadowMap and its values, and
// pages.hlsli where there are pages.

// Looks its shadow up in one place with no way out before it, as Windows browsers crash on anything else
float getSunLit(float3 place)
{
#if defined(HAS_PAGES)
    if (shadowsEnabled != 0 && pageLast >= 0)
    {
        // Air has no page of its own, so this starts from where there's always one
        return isPageLit(place - pageEye, min(max(getPageLevel(place - pageEye), 7), pageLast), 0.0);
    }
#endif
    const float4 seen = mul(float4(place, 1.0), lightViewProj);
    const float3 first = seen.xyz / seen.w * 0.5 + 0.5;
    const bool isShaded = shadowsEnabled != 0 && first.z <= 1.0;
    float3 found = -1.0; // In the finest one that has it
    for (int i = MOST_CASCADES - 1; i >= 0; i--)
    {
        const float2 at = (first.xy - 0.5) * shadowAreas[i].x + 0.5 + shadowAreas[i].yz;
        const float2 over = abs(at - 0.5);
        if (isShaded && i < shadowCount && max(over.x, over.y) < 0.5 - 2.0 * shadowTexel)
        {
            found = float3((float2(i % 2, i / 2) + at) * shadowSpace, first.z);
        }
    }
    const float lit = shadowMap.SampleCmpLevelZero(shadowMapSampler, max(found.xy, 0.0), found.z);
    return found.x < 0.0 ? 1.0 : lit;
}
