// Where every way from the eye is in the picture of kept clouds. More of it is near the horizon, where clouds look small.
#include "octahedron.hlsli"

#define TOWARDS_LEVEL 0.6

float2 toKeptPlace(float3 dir)
{
    const float up = sign(dir.y) * pow(abs(dir.y), TOWARDS_LEVEL);
    const float out_ = sqrt(max(1.0 - up * up, 0.0)) / max(length(dir.xz), 1e-5);
    return toSquare(float3(dir.x * out_, up, dir.z * out_));
}

float3 fromKeptPlace(float2 place)
{
    const float3 dir = fromSquare(place);
    const float up = sign(dir.y) * pow(abs(dir.y), 1.0 / TOWARDS_LEVEL);
    const float out_ = sqrt(max(1.0 - up * up, 0.0)) / max(length(dir.xz), 1e-5);
    return float3(dir.x * out_, up, dir.z * out_);
}
