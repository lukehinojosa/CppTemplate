#include "objects/Door.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Conversions.h>

#include "objects/Body.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector3;

    void Door::visit(Properties& values)
    {
        const bool isAlone = starts != Starts::TOLD;
        CORE_ASSERT((int)way >= 0 && way <= Way::SWINGS);
        values("opens", starts, { .help = "When someone is near, when they use it, or only when it's told to", .choices = { STARTS.begin(), STARTS.end() } });
        values("way", way, { .help = "How it opens", .choices = { "slides", "swings" } });
        values("travel", travel, { .help = "How far it slides", .unit = "m", .isUsed = way == Way::SLIDES });
        values("angle", angle, { .help = "How far it swings about its left side", .unit = "degrees", .least = -180.0, .most = 180.0, .isUsed = way == Way::SWINGS });
        values("seconds", seconds, { .help = "It takes to", .unit = "s", .least = 0.05, .most = 1000.0 });
        need.visit(values, "needs", "What someone has to have for it to open, such as key. It's a name that a Pickup counts.", *this);
        values("reach", reach, { .help = "How near they have to be", .unit = "m", .least = 0.0, .most = 1000.0, .isUsed = isAlone });
        values("closes", closes, { .help = "Once nobody is near", .isUsed = isAlone });
        values("word", word, { .help = "Shown beside the key to press", .isUsed = starts == Starts::USED });
    }

    void Door::connect(Events& events)
    {
        Usable::connect(events);
        events.tells<Opened>("When it starts to");
        events.tells<Closed>("When it starts to");
        events.can("open", [this]() { open(); }, "Whatever it needs");
        events.can("close", [this]() { close(); });
        CORE_ASSERT(events.getAll().size() < 100);
    }

    void Door::onKeep(core::Snapshot& snapshot)
    {
        Usable::onKeep(snapshot);
        snapshot(mShut, mTurn, mHinge, mAxis, mOpen, mIsWanted);
        CORE_ASSERT(mOpen >= 0.0f && mOpen <= 1.0f);
    }

    void Door::onStart()
    {
        Usable::onStart();
        mShut = getObject().getPosition();
        mTurn = getObject().getTurn();
        const engine::Box& box = getReach().getBox();
        mHinge = { box.lowest.x, (box.lowest.y + box.highest.y) * 0.5f, (box.lowest.z + box.highest.z) * 0.5f };
        const Body* pBody = getObject().get<Body>();
        mAxis = pBody != nullptr && pBody->seenFrom == SeenFrom::ABOVE ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
        letMove(getObject());
        CORE_ASSERT(std::isfinite(mShut.x + mShut.y + mShut.z));
    }

    engine::Matrix Door::findPlace() const
    {
        const GameObject* pParent = getObject().getParent();
        const engine::Matrix own = engine::makeScale(getObject().getScale()) * engine::makeRotation(mTurn) * engine::makeTranslation(mShut);
        CORE_ASSERT(std::isfinite(mShut.x));
        return pParent != nullptr ? own * pParent->getPlace() : own;
    }

    void Door::begin()
    {
        CORE_ASSERT(canBeUsed());
        if (mIsWanted)
        {
            close();
        }
        else if (pay())
        {
            open();
        }
    }

    void Door::open()
    {
        if (!mIsWanted)
        {
            mIsWanted = true;
            tell(Opened{});
        }
        CORE_ASSERT(isOpen());
    }

    void Door::close()
    {
        if (mIsWanted)
        {
            mIsWanted = false;
            tell(Closed{});
        }
        CORE_ASSERT(!isOpen());
    }

    void Door::onFixedUpdate(float dt)
    {
        Usable::onFixedUpdate(dt);
        CORE_ASSERT(dt > 0.0f);
        if (starts == Starts::NEARBY && isNear() && !mIsWanted && pay())
        {
            open();
        }
        else if (starts != Starts::TOLD && closes && !isNear() && mIsWanted)
        {
            close();
        }
        mOpen = std::clamp(mOpen + (mIsWanted ? dt : -dt) / std::max(seconds, 0.01f), 0.0f, 1.0f);
        place();
        CORE_ASSERT(mOpen >= 0.0f && mOpen <= 1.0f);
    }

    void Door::place() const
    {
        GameObject& object = getObject();
        const float share = mOpen * mOpen * (3.0f - 2.0f * mOpen);
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        if (way == Way::SLIDES)
        {
            object.setPosition(mShut + travel * share);
            return;
        }
        const Vector3 scale = object.getScale();
        const Vector3 hinge = { mHinge.x * scale.x, mHinge.y * scale.y, mHinge.z * scale.z };
        const engine::Quaternion turned = mTurn * engine::fromAxisAngle(mAxis, engine::toRadians(angle * share));
        object.setTurn(turned);
        object.setPosition(mShut + rotate(hinge, mTurn) - rotate(hinge, turned));
        CORE_ASSERT(std::isfinite(object.getPosition().x));
    }
}
