#include "creatures/Crowd.h"

#include <algorithm>
#include <cmath>
#include <functional>

#include <engine/Parallel.h>

#include "core/Assert.h"
#include "creatures/Reflexes.h"

namespace creatures
{
    namespace
    {
        constexpr float A_TURN = 1.0f / 31.0f; // Seconds that those far away wait for
        constexpr float LONGEST = 0.15f; // Seconds gone through at once, so that a slow frame doesn't make the next one slower
        constexpr float SLOWED = 0.8f; // How much of its speed it loses when every leg is hurt
        constexpr int FEWEST = 4; // For each core, or handing them out takes longer than updating them

        void updateOne(Member& member, engine::Vector3 eye, const FindGround& findGround, float dt, const CrowdSettings& settings)
        {
            if (!CORE_ASSERT(member.pCreature != nullptr))
            {
                return;
            }
            if (member.pReflexes != nullptr && member.pReflexes->isDown())
            {
                return;
            }
            Creature& creature = *member.pCreature;
            const Frame& place = member.pMover != nullptr ? member.pMover->getPlace() : member.motion.place;
            const float far = distance(place.position, eye) / creature.getHipHeight();
            creature.setCare(far < settings.fullWithin ? Care::FULL : far < settings.someWithin ? Care::SOME : Care::LITTLE);
            member.waited = std::min(member.waited + dt, LONGEST);
            const float wait = far < settings.everyFrameWithin ? 0.0f : A_TURN * std::min(std::floor(far / settings.everyFrameWithin), 3.0f);
            if (member.waited < wait)
            {
                return;
            }
            if (member.pMover != nullptr)
            {
                const bool isRising = member.pReflexes != nullptr && member.pReflexes->getFooting() == Footing::RISING;
                member.pMover->update(isRising ? engine::Vector3{} : member.wanted * (1.0f - SLOWED * creature.getLameness()), member.up, findGround, member.waited);
            }
            creature.update(member.pMover != nullptr ? member.pMover->getMotion() : member.motion, findGround, member.waited);
            member.waited = 0.0f;
            CORE_ASSERT(wait >= 0.0f);
        }
    }

    void updateCrowd(std::span<Member> members, engine::Vector3 eye, const FindGround& findGround, float dt, const CrowdSettings& settings)
    {
        if (!CORE_ASSERT(findGround != nullptr) || !CORE_ASSERT(dt >= 0.0f))
        {
            return;
        }
        const auto update = [members, eye, dt, &findGround, &settings](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                updateOne(members[(std::size_t)i], eye, findGround, dt, settings);
            }
        };
        engine::parallelFor((int)members.size(), std::cref(update), FEWEST);
    }
}
