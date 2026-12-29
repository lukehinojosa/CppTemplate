// How much of the sun's light gets to water, or to drops of it with no depth given
float findSunLit(float3 position, float3 normal, float3 sunDir, float2 pixel, float depth)
{
    float lit = 1.0;
#ifdef READS_PAGES
    if (pageLast >= 0)
    {
        lit -= sunShadowFromPages(position, normal, sunDir, pixel);
    }
    else
#endif
    {
        lit -= sunShadow(mul(float4(position, 1.0), lightViewProj), normal, sunDir, pixel);
    }
    if (softShadows != 0 && depth > 0.0)
    {
        lit = smoothInQuad(lit, pixel, depth);
    }
    return lit * getCloudShade(position);
}
