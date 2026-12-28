// Finds the patches that are on the screen, makes those that are missing, and picks where on each its rays start
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"
#include "colors.hlsli"

#ifdef HAS_RAYS
Texture2D depthMap : register(t0, space0);
SamplerState depthMapSampler : register(s0, space0);
Texture2D solidMap : register(t1, space0);
SamplerState solidMapSampler : register(s1, space0);
globallycoherent RWStructuredBuffer<uint2> patchTable : register(u0, space1);
globallycoherent RWStructuredBuffer<Patch> patches : register(u1, space1);
RWStructuredBuffer<PatchMark> marks : register(u2, space1);
RWStructuredBuffer<uint2> numbers : register(u3, space1);
RWStructuredBuffer<uint> counts : register(u4, space1);

cbuffer Settings : register(b0, space2)
{
#include "eye_values.hlsli"
#include "patch_sight_values.hlsli"
#include "patch_pass_values.hlsli"
};
#include "rays.hlsli"
#include "ray_screen.hlsli"
#include "patch_key.hlsli"
#include "patches.hlsli"
#include "patch_make.hlsli"
#include "patch_spot.hlsli"
#endif

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
#ifdef HAS_RAYS
    if (id.x >= (uint)(sightSquares.x * sightSquares.y))
    {
        return;
    }
    const Spot spot = getSpot(id.x);
    const uint number = spot.isSolid ? claimPatch(spot.position, spot.normal) : NO_PATCH;
    if (number != NO_PATCH)
    {
        // By chance rather than by who comes last, or the light would lean towards one side
        uint chance = startChance(uint2(id.x, 71), (uint)patchFrame);
        const uint worth = mixBits(chance) >> PICK_BITS;
        marks[number].seen = (uint)patchFrame;
        InterlockedMin(marks[number].pick, (worth << PICK_BITS) | id.x);
    }
#endif
}
