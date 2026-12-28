// Light thrown onto things by everything around them, kept in small patches on all that's solid, as LightPatches.h says.
// This is what the lists of them hold. Needs octahedron.hlsli before it.

#include "patch_counts.hlsli"

#define MOST_PATCHES 65536 // The same numbers as in LightPatches.h
#define PATCH_SIZES 6
#define FURTHEST_PATCH 300.0
#define MOST_TRIES 8 // Before a full part of the table is given up on
#define MOST_WANTED 4096
#define NO_PATCH 0xffffffff
#define FRAMES_IF_LIT 5.0 // How much of what one had counts where a lamp has just changed
#define FRAMES_IF_MOVED 24.0 // How much counts around things that move, which can go on forever, so it mustn't be grainy

struct Patch
{
    float3 home; // Where it was found, which decides its place in the table
    uint facing;
    float3 from; // Where its rays start, which moves about on it
    uint turned; // How it faces there on average
    float3 own; // The light on it, as much as white would send on
    float frames;
    float4 shape; // How bright it is from all around, then along x, y and z
    float3 smoothOwn; // The same two shared with its neighbours
    uint nearSeen; // Which of its eight neighbours are in plain sight, whether that was ever checked, and which ways are clear
    float4 smoothShape;
    uint4 slopes; // How its light changes from one side to the other, see packSlopes()
};

#define WAS_CHECKED 0x100
#define FIRST_CLEAR 9 // The bit that ways start at
#define ALL_CLEAR (0xffu << FIRST_CLEAR)
#define PATCH_LIVES 1
#define PATCH_IS_BEHIND 2 // Its side, see getPatchKey()
#define NO_PICK 0xffffffff
#define PICK_BITS 17 // For which spot on the screen it is

// What's going on with one
struct PatchMark
{
    uint state;
    uint seen; // The last frame it was on the screen
    uint asked; // The last frame that rays from one on the screen wanted it
    uint pick; // Where on the screen its rays start this frame, and how that was picked
};

// Somewhere that a ray found none
struct WantedPatch
{
    float3 position;
    uint facing;
};

uint packWay(float3 way)
{
    const uint2 parts = (uint2)(saturate(toSquare(way)) * 65535.0 + 0.5);
    return parts.x | (parts.y << 16);
}

float3 unpackWay(uint packed)
{
    return fromSquare(float2(packed & 0xffff, packed >> 16) / 65535.0);
}

// Both are how much more light there is one patch further, along the two sides that findSides() gives
uint4 packSlopes(float3 across, float3 along)
{
    const uint3 parts = f32tof16(clamp(across, -1000.0, 1000.0)) | (f32tof16(clamp(along, -1000.0, 1000.0)) << 16);
    return uint4(parts, 0);
}

float3 unpackSlopes(uint4 slopes, float2 away)
{
    return f16tof32(slopes.xyz & 0xffff) * away.x + f16tof32(slopes.xyz >> 16) * away.y;
}
