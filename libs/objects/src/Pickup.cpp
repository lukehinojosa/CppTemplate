#include "objects/Pickup.h"

#include <cmath>

#include <core/Assert.h>

#include "objects/Body.h"
#include "objects/Counts.h"
#include "objects/Health.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    void Pickup::visit(Properties& values)
    {
        const bool isCounted = !counts.empty();
        CORE_ASSERT(worth >= 0);
        values("counts", counts, { .help = "A name for what they have more of then, such as coins or key. Doors and people can want some.", .suggest = [this]() { return hasObject() ? suggestCounts(getWorld()) : std::vector<std::string>(); } });
        values("worth", worth, { .help = "How many of those it is", .least = 0, .most = 100000, .isUsed = isCounted });
        values("heals", heals, { .help = "How much Health it gives back. It stays there for someone who needs none.", .least = 0.0, .most = 100000.0 });
        values("reach", reach, { .help = "How near they have to come", .unit = "m", .least = 0.0, .most = 1000.0 });
        values("bobs", bobs, { .help = "How far it goes up and down where it waits", .unit = "m", .least = 0.0, .most = 1000.0 });
        values("comesBack", comesBack, { .help = "How long after it's taken it's there again, or 0 for never", .unit = "s", .least = 0.0, .most = 3600.0 });
        values("shown", isShown, { .help = "Has how many they have in the corner of the screen, unless the game shows that somewhere itself", .isUsed = isCounted });
    }

    void Pickup::connect(Events& events)
    {
        events.tells<PickedUp>("When someone takes it");
        events.can("take", [this]() { take(); }, "As if someone had picked it up");
        CORE_ASSERT(reach >= 0.0f);
    }

    void Pickup::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mReach, mPlayer, mHider, mStart, mTime, mIsTaken);
        CORE_ASSERT(std::isfinite(mTime));
    }

    void Pickup::onStart()
    {
        mStart = getObject().getPosition();
        mReach.measure(getObject());
        makeCount(getWorld(), counts);
        isShown ? showCount(getWorld(), counts) : void();
        CORE_ASSERT(!mIsTaken);
    }

    void Pickup::onFixedUpdate(float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (mIsTaken)
        {
            wait(dt);
            return;
        }
        bob(dt);
        GameObject* pPlayer = mPlayer.find(getWorld(), dt);
        if (pPlayer == nullptr || mReach.findGap(getObject().getPlace(), *pPlayer) > reach)
        {
            return;
        }
        const Health* pHealth = pPlayer->get<Health>();
        const bool isOnlyHealing = counts.empty() && heals > 0.0f;
        if (!isOnlyHealing || (pHealth != nullptr && !pHealth->isFull()))
        {
            take();
        }
    }

    void Pickup::bob(float dt)
    {
        constexpr float QUICK = 2.6f;
        const Body* pBody = getObject().get<Body>();
        const bool isLoose = pBody != nullptr && pBody->kind == Body::Kind::MOVES;
        if (bobs <= 0.0f || isLoose)
        {
            return;
        }
        mTime += dt;
        CORE_ASSERT(std::isfinite(mTime));
        const float place = std::sin(mTime * QUICK + mStart.x + mStart.z) * bobs; // Those side by side aren't in step
        getObject().setPosition(mStart + engine::Vector3{ 0.0f, place, 0.0f });
        CORE_ASSERT(std::abs(place) <= bobs);
    }

    void Pickup::take()
    {
        if (mIsTaken)
        {
            return;
        }
        mIsTaken = true;
        mTime = 0.0f;
        addToCount(getWorld(), counts, (double)worth);
        const GameObject* pPlayer = mPlayer.find(getWorld(), 0.0f);
        Health* pHealth = pPlayer != nullptr ? pPlayer->get<Health>() : nullptr;
        heals > 0.0f && pHealth != nullptr ? pHealth->heal(heals) : void();
        mHider.takeOut(getObject(), *this);
        tell(PickedUp{ .what = counts, .worth = worth });
        CORE_ASSERT(isTaken());
    }

    void Pickup::wait(float dt)
    {
        constexpr float LINGERS = 4.0f; // Seconds, for its sound to end
        CORE_ASSERT(mIsTaken);
        mTime += dt;
        if (comesBack > 0.0f && mTime >= comesBack)
        {
            mIsTaken = false;
            mTime = 0.0f;
            mHider.putBack(getWorld());
        }
        else if (comesBack <= 0.0f && mTime >= LINGERS)
        {
            getWorld().remove(getObject());
        }
        CORE_ASSERT(mTime >= 0.0f);
    }
}
