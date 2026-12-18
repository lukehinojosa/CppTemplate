#include "Poses.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

#include "core/Assert.h"

using engine::BonePlace;
using engine::Vector3;

namespace
{
    constexpr float PI = std::numbers::pi_v<float>;
    constexpr float MOST_COIL = 1.9f * PI; // All the way round, nearly
    constexpr float MOST_EACH = 0.75f; // Radians at one joint of the spine
    constexpr float HIP_SWING = 1.0f;

    void turnBone(BonePlace& place, Vector3 axis, float angle)
    {
        CORE_ASSERT(std::isfinite(angle));
        place.turn = engine::normalize(place.turn * engine::fromAxisAngle(axis, angle));
        CORE_ASSERT(std::isfinite(place.turn.w));
    }

    void start(const creatures::Creature& creature, std::span<BonePlace> local)
    {
        const std::span<const BonePlace> now = creature.getPlaces();
        CORE_ASSERT(local.size() == now.size());
        CORE_ASSERT(!now.empty());
        creature.getSkeleton().countFromParents(now, local);
    }

    void finish(const creatures::Creature& creature, std::span<const BonePlace> local, std::span<BonePlace> places)
    {
        CORE_ASSERT(local.size() == places.size());
        CORE_ASSERT(!places.empty());
        std::copy(local.begin(), local.end(), places.begin());
        creature.getSkeleton().placeInModel(places);
    }
}

void coil(const creatures::Creature& creature, float sideways, float arching, std::span<BonePlace> local, std::span<BonePlace> places)
{
    const std::size_t lengths = creature.getDesign().spine.size() - 1;
    const float each = std::min(MOST_COIL / (float)lengths, MOST_EACH);
    CORE_ASSERT(lengths >= 1 && lengths <= local.size());
    CORE_ASSERT(std::abs(sideways) <= 1.0f && std::abs(arching) <= 1.0f);
    start(creature, local);
    for (std::size_t bone = 0; bone < lengths; bone++)
    {
        turnBone(local[bone], { 0.0f, 1.0f, 0.0f }, sideways * each);
        turnBone(local[bone], { 1.0f, 0.0f, 0.0f }, arching * each * 0.6f);
    }
    finish(creature, local, places);
}

void bendLimbs(const creatures::Creature& creature, const std::vector<creatures::LimbDesign>& limbs, float amount, std::span<BonePlace> local, std::span<BonePlace> places)
{
    CORE_ASSERT((int)limbs.size() == creature.getLimbCount());
    CORE_ASSERT(std::abs(amount) <= 1.0f);
    start(creature, local);
    for (int limb = 0; limb < creature.getLimbCount(); limb++)
    {
        const creatures::LimbDesign& design = limbs[(std::size_t)limb];
        const std::size_t first = (std::size_t)creature.getFirstBone(limb);
        const float most = engine::toRadians(design.mostBend);
        for (std::size_t i = 0; i < design.countBones() && first + i < local.size(); i++)
        {
            turnBone(local[first + i], { 1.0f, 0.0f, 0.0f }, amount * (i == 0 ? HIP_SWING : most));
        }
    }
    finish(creature, local, places);
}
