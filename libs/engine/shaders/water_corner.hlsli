// A corner of what's drawn of the water, as water.vert.hlsl takes it
struct WaterCorner
{
    float3 place;
    float depth;
    float3 normal;
    uint look; // How little foam there is, then which way it flows, and how much of it is seen
    float4 drift; // How far its water has come, since two moments
};

static const float MOST_FLOW = 4.0; // Metres a second

WaterCorner makeCorner(float3 place, float depth, float2 slope, float foam, float2 flow, float4 drift, float seen)
{
    WaterCorner corner;
    corner.place = place;
    corner.depth = depth;
    corner.normal = normalize(float3(-slope.x, 1.0, -slope.y));
    const uint4 parts = uint4(saturate(float4(1.0 - foam, flow / MOST_FLOW * 0.5 + 0.5, seen)) * 255.0 + 0.5);
    corner.look = parts.x | (parts.y << 8u) | (parts.z << 16u) | (parts.w << 24u);
    corner.drift = drift;
    return corner;
}
