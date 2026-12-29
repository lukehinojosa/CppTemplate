// A corner of what's drawn of the water, as water.vert.hlsl takes it
struct WaterCorner
{
    float3 place;
    float depth;
    float3 normal;
    uint look; // How little foam there is, and how fast it is
};

WaterCorner makeCorner(float3 place, float depth, float2 slope, float foam, float speed)
{
    WaterCorner corner;
    corner.place = place;
    corner.depth = depth;
    corner.normal = normalize(float3(-slope.x, 1.0, -slope.y));
    const uint3 parts = uint3(saturate(float3(1.0 - foam, 1.0 - speed * 0.1, 1.0)) * 255.0 + 0.5);
    corner.look = parts.x | (parts.y << 8u) | (parts.z << 16u) | 0xff000000u;
    return corner;
}
