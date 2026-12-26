#include "objects/Movers.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <core/Snapshot.h>

#include "objects/People.h"
#include "objects/Sound.h"
#include "objects/World.h"

namespace objects
{
    void Spinner::visit(Properties& values)
    {
        values("speed", speed, { .help = "How far it turns each second, about x, y and z", .unit = "degrees" });
    }

    void Spinner::onStart()
    {
        letMove(getObject());
    }

    void Spinner::onFixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        getObject().setAngles(getObject().getAngles() + speed * dt);
    }

    void Mover::visit(Properties& values)
    {
        values("travel", travel, { .help = "How far it goes from where it starts", .unit = "m" });
        values("seconds", seconds, { .help = "That each way takes", .unit = "s", .least = 0.1, .most = 600.0 });
        values("wait", wait, { .help = "At each end", .unit = "s", .least = 0.0, .most = 600.0 });
        values("goes", isGoing, { .help = "Off, it waits until something has it go" });
    }

    void Mover::connect(Events& events)
    {
        events.can("go", [this]() { isGoing = true; }, "On from where it is");
        events.can("stop", [this]() { isGoing = false; }, "Where it is");
    }

    void Mover::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mStart, mTime);
        CORE_ASSERT(std::isfinite(mTime));
    }

    void Mover::onStart()
    {
        mStart = getObject().getPosition();
        letMove(getObject());
        CORE_ASSERT(std::isfinite(mStart.x + mStart.y + mStart.z));
    }

    void Mover::onFixedUpdate(float dt)
    {
        const float leg = seconds + wait;
        if (!CORE_ASSERT(seconds > 0.0f))
        {
            return;
        }
        mTime = isGoing ? std::fmod(mTime + dt, leg * 2.0f) : mTime;
        const float there = std::min(std::fmod(mTime, leg) / seconds, 1.0f);
        const float part = mTime < leg ? there : 1.0f - there;
        const float share = part * part * (3.0f - 2.0f * part);
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        getObject().setPosition(mStart + travel * share);
        Sound* pSound = getObject().get<Sound>();
        if (pSound != nullptr && pSound->loops)
        {
            pSound->volume = isGoing && there < 1.0f ? 1.0f : 0.0f;
        }
    }
}
