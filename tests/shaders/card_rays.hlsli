// What card_checks.cpp sends along each ray, and what comes back, for one that computes and one that draws
#define NEVER_FOLLOWED -2.0
#define MET_NOTHING -1.0

#ifdef HAS_RAYS
#include "colors.hlsli"
#include "rays.hlsli"

// How far down the first solid is, with its colour's red added so that that's checked too
float findDrop(float3 from)
{
    const Met met = findMet(from, float3(0.0, -1.0, 0.0), 0.0);
    return met.isSolid ? met.distance + met.color.r * 100.0 : MET_NOTHING;
}
#else
float findDrop(float3 from)
{
    return NEVER_FOLLOWED;
}
#endif
