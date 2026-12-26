#include "objects/Checkpoint.h"

#include <cmath>

#include <core/Assert.h>

#include "objects/Character.h"
#include "objects/Shape.h"
#include "objects/UsualEvents.h"
#include "objects/Walker.h"
#include "objects/World.h"

namespace objects
{
    void Checkpoint::visit(Properties& values)
    {
        values("reach", reach, { .help = "How near they have to come", .unit = "m", .least = 0.0, .most = 1000.0 });
        values("lit", lit, { .help = "What its shapes glow with while it's the one they'd go back to" });
        CORE_ASSERT(reach >= 0.0f);
    }

    void Checkpoint::connect(Events& events)
    {
        const auto onOther = [this](const Remembered& /*told*/, const GameObject* pFrom)
        {
            if (pFrom != &getObject())
            {
                set(false);
            }
        };
        events.tells<Remembered>("When someone comes by it, unless it was the last one already");
        events.on<Remembered>(onOther, "Another takes over from it");
        CORE_ASSERT(events.getAll().size() < 100);
    }

    void Checkpoint::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mReach, mPlayer, mIsLast);
        CORE_ASSERT(hasObject());
    }

    void Checkpoint::onStart()
    {
        mReach.measure(getObject());
        CORE_ASSERT(!mIsLast);
    }

    const Checkpoint* Checkpoint::findLast(const World& world)
    {
        for (const GameObject* pObject : world.list())
        {
            const Checkpoint* pCheckpoint = pObject->get<Checkpoint>();
            if (pCheckpoint != nullptr && pCheckpoint->isLast())
            {
                return pCheckpoint;
            }
        }
        CORE_ASSERT(world.isPlaying());
        return nullptr;
    }

    engine::Vector3 Checkpoint::findPlace(const GameObject& person) const
    {
        const engine::Box box = mReach.findBox(getObject().getPlace());
        const Character* pCharacter = person.get<Character>();
        const SeenFrom seenFrom = pCharacter != nullptr ? pCharacter->seenFrom : SeenFrom::ANYWHERE;
        const engine::Vector3 middle = (box.lowest + box.highest) * 0.5f;
        CORE_ASSERT(std::isfinite(middle.x + middle.y + middle.z));
        return { middle.x, seenFrom == SeenFrom::ABOVE ? middle.y : box.lowest.y, seenFrom == SeenFrom::ANYWHERE ? middle.z : person.getWorldPosition().z };
    }

    void Checkpoint::set(bool isLast)
    {
        mIsLast = isLast;
        for (const GameObject* pObject : World::list(getObject()))
        {
            if (Shape* pShape = pObject->get<Shape>())
            {
                pShape->glow = isLast ? lit : engine::BLACK;
            }
        }
        CORE_ASSERT(mIsLast == isLast);
    }

    void Checkpoint::onFixedUpdate(float dt)
    {
        GameObject* pPlayer = mIsLast ? nullptr : mPlayer.find(getWorld(), dt);
        CORE_ASSERT(dt > 0.0f);
        if (pPlayer == nullptr || mReach.findGap(getObject().getPlace(), *pPlayer) > reach)
        {
            return;
        }
        set(true);
        if (Walker* pWalker = pPlayer->get<Walker>())
        {
            pWalker->returnTo(findPlace(*pPlayer));
        }
        tell(Remembered{});
        CORE_ASSERT(isLast());
    }
}
