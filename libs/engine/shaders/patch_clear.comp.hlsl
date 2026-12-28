// Empties the table that patches are found in, and starts the lists of them again
#include "patch_counts.hlsli"

RWStructuredBuffer<uint2> patchTable : register(u0, space1);
RWStructuredBuffer<uint> counts : register(u1, space1);

[numthreads(64, 1, 1)]
void main(uint3 id : SV_DispatchThreadID)
{
    if (id.x < PATCH_PLACES)
    {
        patchTable[id.x] = 0;
    }
    if (id.x == 0)
    {
        counts[LIVE_BEFORE] = counts[LIVE_COUNT];
        counts[WANTED_BEFORE] = counts[WANTED_COUNT];
        counts[FREE_COUNT] = 0;
        counts[TAKEN_COUNT] = 0;
        counts[LIVE_COUNT] = 0;
        counts[WANTED_COUNT] = 0;
        counts[NEW_COUNT] = 0;
    }
}
