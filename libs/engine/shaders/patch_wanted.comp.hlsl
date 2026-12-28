// Makes patches where rays found none in the last frame, which are mostly out of sight
#include "chance.hlsli"
#include "octahedron.hlsli"
#include "patch.hlsli"
#include "colors.hlsli"

#ifdef HAS_RAYS
StructuredBuffer<WantedPatch> wanted : register(t0, space0);
globallycoherent RWStructuredBuffer<uint2> patchTable : register(u0, space1);
globallycoherent RWStructuredBuffer<Patch> patches : register(u1, space1);
RWStructuredBuffer<PatchMark> marks : register(u2, space1);
RWStructuredBuffer<uint2> numbers : register(u3, space1);
RWStructuredBuffer<uint> counts : register(u4, space1);

cbuffer Settings : register(b0, space2)
{
#include "patch_pass_values.hlsli"
};
#include "rays.hlsli"
#include "patch_key.hlsli"
#include "patches.hlsli"
#include "patch_make.hlsli"
#endif

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
#ifdef HAS_RAYS
    if (id.x < min(counts[WANTED_BEFORE], MOST_WANTED))
    {
        const uint number = claimPatch(wanted[id.x].position, unpackWay(wanted[id.x].facing));
        if (number != NO_PATCH)
        {
            marks[number].asked = (uint)patchFrame;
        }
    }
#endif
}
