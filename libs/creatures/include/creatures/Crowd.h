#pragma once

#include <span>

#include <engine/Math.h>

#include "Creature.h"
#include "Mover.h"

namespace creatures
{
    class Reflexes;

    // One creature among many. With a mover it's told where to go, and without one it's told where it is.
    struct Member
    {
        Creature* pCreature = nullptr;
        Mover* pMover = nullptr;
        Reflexes* pReflexes = nullptr; // For one that can be knocked about
        engine::Vector3 wanted{}; // Which way and how fast, for the mover
        engine::Vector3 up = { 0.0f, 1.0f, 0.0f };
        Motion motion; // Without one
        float waited = 0.0f; // Seconds since its last turn, for updateCrowd() to keep
    };

    // How far away they can be before less trouble is gone to, in times as high as their hips
    struct CrowdSettings
    {
        float fullWithin = 22.0f;
        float someWithin = 55.0f;
        float everyFrameWithin = 90.0f; // Past this they take turns, and further than that they wait longer
    };

    // Updates them all, spread over the CPU's cores, going to more trouble for those near the eye. The ground is looked for
    // from several threads at once, so finding it mustn't change anything.
    void updateCrowd(std::span<Member> members, engine::Vector3 eye, const FindGround& findGround, float dt, const CrowdSettings& settings = {});
}
