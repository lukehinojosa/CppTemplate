// What raised_steps.frag.hlsl, which makes the picture of how far to step, and raised.hlsli, which steps, both go by
#define FURTHEST_JUMP 24 // Pixels
#define JUMP_HEIGHTS float3(0.9, 0.75, 0.6) // Most of what is seen is higher than these

// Where in pictures of 4 by 4 repeats a place on the face is read from, counted in repeats. Ones that meet share the blades
// across their edge, as the one picked has corners of the right kinds, of which there are two. After so many repeats it
// all comes round again. The numbers say where in the 4 by 4 each is, the same as in FlatGrass.cpp.
float2 toRepeat(float2 place, float comesRound)
{
    if (comesRound <= 1.0)
    {
        return place;
    }
    const float2 cell = floor(place);
    const float4 corners = float4(cell, cell + 1.0);
    const uint4 corner = (uint4)(corners - comesRound * floor(corners / comesRound));
    uint4 mixed = corner.xzxz * 0x9e3779b1u + corner.yyww * 0x85ebca77u;
    mixed = (mixed ^ (mixed >> 15u)) * 0x2c1b3c6du;
    const uint picked = 2u * ((mixed.x >> 31u) + ((mixed.y >> 31u) << 1u) + ((mixed.z >> 31u) << 2u) + ((mixed.w >> 31u) << 3u));
    return (float2((0x313b46e6u >> picked) & 3u, (0x0f72275au >> picked) & 3u) + place - cell) * 0.25;
}
