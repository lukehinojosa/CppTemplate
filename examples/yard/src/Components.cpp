#include <cmath>
#include <deque>
#include <string>

#include <core/Assert.h>
#include <engine/Math.h>
#include <objects/Body.h>
#include <objects/GameObject.h>
#include <objects/Light.h>
#include <objects/Shape.h>
#include <objects/World.h>

namespace
{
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
        engine::Vector3 mSpeed = { 0.0f, 45.0f, 0.0f };
    };

    // Drops one more of a prefab every so often, and whenever it's told to. The oldest go once there are too many.
    class Dropper : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Dropper";

        void visit(objects::Properties& values) override
        {
            values("thing", mThing, { .help = "What to drop", .files = ".prefab" });
            values("seconds", mSeconds, { .help = "Between one and the next", .unit = "s", .least = 0.1, .most = 60.0 });
            values("most", mMost, { .help = "How many there can be", .least = 1, .most = 200 });
            values("spread", mSpread, { .help = "How far from here they can start", .unit = "m", .least = 0.0, .most = 20.0 });
        }

        void onKeep(core::Snapshot& snapshot) override { snapshot(mWaited, mDropped, mAll); }

        void connect(objects::Events& events) override
        {
            events.can("drop", [this]() { drop(); }, "One more right away");
        }

        void onUpdate(float dt) override
        {
            mWaited += dt;
            if (mWaited >= mSeconds)
            {
                drop();
            }
        }

    private:
        void drop()
        {
            CORE_ASSERT(mSpread >= 0.0f);
            mWaited = 0.0f;
            objects::GameObject* pDropped = !mThing.empty() ? getWorld().addPrefab(mThing) : nullptr;
            if (pDropped == nullptr)
            {
                return;
            }
            CORE_ASSERT(mMost > 0);
            const float turn = (float)mDropped++ * 2.4f; // Never the same way twice
            const engine::Vector3 aside = { std::cos(turn) * mSpread, 0.0f, std::sin(turn) * mSpread };
            pDropped->setWorldPlace(getObject().getWorldPosition() + aside, engine::fromEuler(turn, turn * 0.7f, 0.0f));
            mAll.emplace_back(*pDropped);
            if ((int)mAll.size() > mMost)
            {
                if (objects::GameObject* pOldest = mAll.front().get(getWorld()))
                {
                    getWorld().remove(*pOldest);
                }
                mAll.pop_front();
            }
            CORE_ASSERT((int)mAll.size() <= mMost);
        }

        std::string mThing;
        float mSeconds = 1.5f;
        int mMost = 30;
        float mSpread = 0.5f;
        float mWaited = 0.0f;
        int mDropped = 0;
        std::deque<objects::Reference<objects::GameObject>> mAll;
    };

    // Turns a light on while anything is in its trigger
    class Pad : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Pad";

        void visit(objects::Properties& values) override
        {
            values("light", mLight, { .help = "What it turns on" });
            values("lit", mLit, { .help = "What colour the pad itself glows while it's on" });
        }

        void onStart() override { show(); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(mTouching); }

        void onTouch(objects::GameObject& /*other*/, objects::Touch touch) override
        {
            mTouching += touch == objects::Touch::ENTERED ? 1 : -1;
            show();
        }

    private:
        void show()
        {
            CORE_ASSERT(mTouching >= 0);
            if (objects::Light* pLight = mLight.get(getWorld()))
            {
                pLight->setOn(mTouching > 0);
            }
            if (objects::Shape* pShape = getObject().get<objects::Shape>())
            {
                pShape->glow = mTouching > 0 ? mLit : engine::BLACK;
            }
        }

        objects::Reference<objects::Light> mLight;
        engine::Color mLit = { 255, 170, 70, 255 };
        int mTouching = 0;
    };

    const objects::AddComponent<Spinner> SPINNER;
    const objects::AddComponent<Dropper> DROPPER;
    const objects::AddComponent<Pad> PAD;
}
