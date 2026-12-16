#define SIX_REACH 1.03 // The same number as in SixFaces.h

// Which of the six pictures around a place shows a direction, and where in it
float3 findInSix(float3 from, out int face)
{
    const float3 size = abs(from);
    if (size.x >= size.y && size.x >= size.z)
    {
        face = from.x > 0.0 ? 0 : 1;
        return float3(from.x > 0.0 ? from.z : -from.z, from.y, size.x);
    }
    if (size.y >= size.z)
    {
        face = from.y > 0.0 ? 2 : 3;
        return float3(from.y > 0.0 ? from.x : -from.x, from.z, size.y);
    }
    face = from.z > 0.0 ? 4 : 5;
    return float3(from.z > 0.0 ? -from.x : from.x, from.y, size.z);
}
