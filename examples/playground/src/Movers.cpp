#include <algorithm>
#include <cmath>
#include <string>

#include <core/Assert.h>
#include <engine/Headset.h>
#include <engine/SoundBank.h>
#include <objects/GameObject.h>
#include <objects/Sound.h>
#include <objects/World.h>

#include "Near.h"

// What the playground moves about. Each has a Body that's carried, so it takes along whoever stands on it.
using engine::Vector3;

Vector3 findNearSide(const objects::World& world, Vector3 place)
{
    constexpr float BESIDE = 0.25f;
    const objects::Services& services = world.getServices();
    if (services.pHeadset == nullptr || services.pCamera == nullptr)
    {
        return place;
    }
    const Vector3 ears = services.pHeadset->isShown() ? services.pHeadset->getHead().position : services.pCamera->position;
    const Vector3 way = ears - place;
    CORE_ASSERT(std::isfinite(way.x + way.y + way.z));
    return length(way) > BESIDE ? place + normalize(way) * BESIDE : place;
}

namespace
{
    constexpr float ease(float t) { return t * t * (3.0f - 2.0f * t); }

    // Turns its object, and so everything inside it
    class Spinner : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Spinner";

        void visit(objects::Properties& values) override
        {
            values("speed", mSpeed, { .help = "How far it turns each second, about x, y and z", .unit = "degrees" });
        }

        void onFixedUpdate(float dt) override
        {
            CORE_ASSERT(dt > 0.0f);
            getObject().setAngles(getObject().getAngles() + mSpeed * dt);
        }

    private:
        Vector3 mSpeed = { 0.0f, 40.0f, 0.0f };
    };

    // There, a wait, back again and another wait. A Sound beside it is only heard while it moves.
    class Mover : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Mover";

        void visit(objects::Properties& values) override
        {
            values("travel", mTravel, { .help = "How far it goes from where it starts", .unit = "m" });
            values("seconds", mSeconds, { .help = "That each way takes", .unit = "s", .least = 0.1, .most = 600.0 });
            values("wait", mWait, { .help = "At each end", .unit = "s", .least = 0.0, .most = 600.0 });
        }

        void onStart() override { mStart = getObject().getPosition(); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(mStart, mTime); }

        void onFixedUpdate(float dt) override
        {
            const float leg = mSeconds + mWait;
            CORE_ASSERT(leg > 0.0f);
            mTime = std::fmod(mTime + dt, leg * 2.0f);
            const float there = std::min(std::fmod(mTime, leg) / mSeconds, 1.0f);
            const float share = ease(mTime < leg ? there : 1.0f - there);
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            getObject().setPosition(mStart + mTravel * share);
            if (objects::Sound* pSound = getObject().get<objects::Sound>())
            {
                pSound->volume = there < 1.0f ? 1.0f : 0.0f;
            }
        }

    private:
        Vector3 mTravel = { 0.0f, 3.0f, 0.0f };
        float mSeconds = 3.0f;
        float mWait = 1.0f;
        Vector3 mStart{};
        float mTime = 0.0f;
    };

    // Slides open for as long as something is in a DoorArea of its
    class Door : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Door";

        void visit(objects::Properties& values) override
        {
            values("travel", mTravel, { .help = "How far it slides", .unit = "m" });
            values("seconds", mSeconds, { .help = "It takes to", .unit = "s", .least = 0.05, .most = 60.0 });
        }

        void onStart() override { mShut = getObject().getPosition(); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(mShut, mOpen, mIsWanted); }

        void onFixedUpdate(float dt) override
        {
            CORE_ASSERT(dt > 0.0f);
            mOpen = std::clamp(mOpen + (mIsWanted ? dt : -dt) / mSeconds, 0.0f, 1.0f);
            CORE_ASSERT(mOpen >= 0.0f && mOpen <= 1.0f); // Which it isn't if its seconds are nought
            getObject().setPosition(mShut + mTravel * ease(mOpen));
        }

        void open(bool isWanted)
        {
            engine::SoundBank* pSounds = getWorld().getServices().pSounds;
            if (isWanted != mIsWanted && pSounds != nullptr)
            {
                pSounds->playAt("door", findNearSide(getWorld(), getObject().getWorldPosition() + Vector3{ 0.0f, 1.2f, 0.0f }));
            }
            mIsWanted = isWanted;
        }

    private:
        Vector3 mTravel = { 0.0f, 0.0f, -1.35f };
        float mSeconds = 0.6f;
        Vector3 mShut{};
        float mOpen = 0.0f; // From 0 to 1
        bool mIsWanted = false;
    };

    // Opens a Door while anything is in it. It goes beside a Body that's a trigger.
    class DoorArea : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "DoorArea";

        void visit(objects::Properties& values) override { values("door", mDoor, { .help = "What it opens" }); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(mInside); }

        void onTouch(objects::GameObject& other, objects::Touch touch) override
        {
            CORE_ASSERT(touch == objects::Touch::ENTERED || touch == objects::Touch::LEFT);
            Door* pDoor = mDoor.get(getWorld());
            if (pDoor == nullptr || &pDoor->getObject() == &other)
            {
                return;
            }
            mInside += touch == objects::Touch::ENTERED ? 1 : -1;
            CORE_ASSERT(mInside >= 0);
            pDoor->open(mInside > 0);
        }

    private:
        objects::Reference<Door> mDoor;
        int mInside = 0;
    };

    const objects::AddComponent<Spinner> SPINNER;
    const objects::AddComponent<Mover> MOVER;
    const objects::AddComponent<Door> DOOR;
    const objects::AddComponent<DoorArea> DOOR_AREA;
}
