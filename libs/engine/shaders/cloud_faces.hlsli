// The picture of every way that's drawn with cards, as six faces of a cube: three beside each other, and three over those.
// The same as in CloudDome.cpp.
#define FACES_ACROSS 3.0
#define FACES_DOWN 2.0
#define FACE_EDGE 1.0078125 // A little past each edge, so that the next pixel over is there too

// Each axis's first side, then its other
float2 toFacePlace(float3 dir)
{
    const float3 size = abs(dir);
    const bool isX = size.x >= size.y && size.x >= size.z;
    const bool isY = !isX && size.y >= size.z;
    const float4 found = isX ? float4(dir.yz, dir.x, 0.0) : isY ? float4(dir.zx, dir.y, 1.0) : float4(dir.xy, dir.z, 2.0);
    const float2 place = found.xy / max(abs(found.z), 1e-5) * (0.5 / FACE_EDGE) + 0.5;
    return (place + float2(found.w, found.z < 0.0 ? 1.0 : 0.0)) / float2(FACES_ACROSS, FACES_DOWN);
}

float3 fromFacePlace(float2 place)
{
    const float2 at = place * float2(FACES_ACROSS, FACES_DOWN);
    const float2 face = min(floor(at), float2(FACES_ACROSS, FACES_DOWN) - 1.0);
    const float2 side = ((at - face) * 2.0 - 1.0) * FACE_EDGE;
    const float ahead = face.y > 0.5 ? -1.0 : 1.0;
    return normalize(face.x < 0.5 ? float3(ahead, side) : face.x < 1.5 ? float3(side.y, ahead, side.x) : float3(side, ahead));
}
