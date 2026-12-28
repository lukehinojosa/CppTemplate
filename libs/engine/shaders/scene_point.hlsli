// One of the points that a ComputeShader in a scene shows
struct Point
{
    float3 place; // Metres from the middle of its object, and turned and stretched along with that
    float size; // Metres across
    float3 velocity; // This and the next are only for you
    float kept;
    float4 color; // The last part is how solid it is
};
