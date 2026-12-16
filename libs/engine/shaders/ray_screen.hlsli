// Where each spot on the screen is in the world, and what's there. Needs depthMap, solidMap and eye_values.hlsli.

// What's there faces this way, and is this many metres away. Nothing solid is none.
float4 readSolid(float2 place)
{
    return solidMap.SampleLevel(solidMapSampler, place, 0.0);
}

float3 getPlaceAt(float2 place, float depth)
{
    return eye + (rayCorner + rayAcross * place.x + rayAlong * place.y) * depth;
}

// More exact than the metres above
float3 getPlace(float2 place)
{
    return getPlaceAt(place, depthScale / (depthEnd - depthMap.SampleLevel(depthMapSampler, place, 0.0).r));
}
