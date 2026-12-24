// Which page of the sun's shadow map what's drawn needs, for ShadowPages. Needs eye_values.hlsli and page_values.hlsli.
#define PAGE_CELLS 64

float4 markPage(float4 clipPosition)
{
    if (pageLast < 0)
    {
        return 0.0; // Only lamps have shadows, which lamp_marks.frag.hlsl sees to
    }
    const float depth = depthScale / (depthEnd - clipPosition.z);
    const float2 across = clipPosition.xy * texel;
    const float3 seen = eye - pageEye + (rayCorner + rayAcross * across.x + rayAlong * across.y) * depth;
    // Now and then a coarser one, for the soft edges that read from those
    const uint2 pixel = (uint2)clipPosition.xy;
    const int coarser = (pixel.x & 3u) == 0u && (pixel.y & 3u) == 0u ? 2 : (pixel.x & 3u) == 2u && (pixel.y & 3u) == 2u ? 1 : 0;
    const float level = clamp(floor(log2(max(length(seen), 1e-3) * pageFineness) + 0.5) + coarser, 0.0, pageLast);
    const float4 spot = float4(seen, 1.0);
    const int row = (int)level * 3;
    const float2 page = floor(float2(dot(spot, pageRows[row]), dot(spot, pageRows[row + 1])));
    const float2 cell = page - floor(page / PAGE_CELLS) * PAGE_CELLS;
    return float4(cell, level, 255.0) / 255.0;
}
