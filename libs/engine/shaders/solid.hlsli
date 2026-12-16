// Which way each surface really faces, and how far away it is, for what's worked out from the screen afterwards. Needs
// eye_values.hlsli and texel.
float4 getSolid(float4 clipPosition)
{
    const float depth = depthScale / (depthEnd - clipPosition.z);
    const float2 place = clipPosition.xy * texel;
    const float3 seen = (rayCorner + rayAcross * place.x + rayAlong * place.y) * depth;
    const float3 normal = cross(ddx(seen), ddy(seen));
    const float3 facing = normal * rsqrt(max(dot(normal, normal), 1e-30));
    return float4(dot(facing, seen) > 0.0 ? -facing : facing, depth);
}
