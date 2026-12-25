#include <cmath>

#include <core/Assert.h>
#include <engine/Effects.h>
#include <engine/SoundBank.h>
#include <objects/Body.h>
#include <objects/GameObject.h>
#include <objects/Light.h>
#include <objects/World.h>

#include "Coins.h"
#include "Near.h"
#include "Player.h"

// Small things to find, bump into and be thrown by
using engine::Vector3;

namespace
{
    // Spins until the player takes it. It goes beside a Body that's a trigger.
    class Coin : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Coin";

        void visit(objects::Properties& values) override
        {
            values("worth", mWorth, { .help = "How many it counts as", .least = 1.0, .most = 1000.0 });
            values("turns", mTurns, { .help = "Each second", .least = 0.0, .most = 10.0 });
            values("bob", mBob, { .help = "How far it goes up and down", .unit = "m", .least = 0.0, .most = 10.0 });
        }

        void onStart() override
        {
            mStart = getObject().getPosition();
            tell(CoinPlaced{ .worth = mWorth });
        }

        void connect(objects::Events& events) override
        {
            events.tells<CoinPlaced>("As it starts");
            events.tells<CoinTaken>("When the player touches it");
        }

        void onKeep(core::Snapshot& snapshot) override { snapshot(mStart, mTime, mIsTaken); }

        void onFixedUpdate(float dt) override
        {
            CORE_ASSERT(dt > 0.0f);
            mTime += dt;
            CORE_ASSERT(mTime >= 0.0f);
            const float up = std::sin(mTime * 2.0f + mStart.x) * mBob;
            getObject().setPosition(mStart + Vector3{ 0.0f, up, 0.0f });
            getObject().setAngles({ 0.0f, std::fmod(mTime * mTurns * 360.0f, 360.0f), 0.0f });
        }

        void onTouch(objects::GameObject& other, objects::Touch touch) override
        {
            const objects::Services& services = getWorld().getServices();
            if (mIsTaken || touch != objects::Touch::ENTERED || other.get<Player>() == nullptr)
            {
                return;
            }
            CORE_ASSERT(mTime >= 0.0f);
            mIsTaken = true;
            if (services.pEffects != nullptr && services.pSounds != nullptr)
            {
                services.pEffects->play("pickup", getObject().getWorldPosition());
                services.pSounds->playAt("coin", getObject().getWorldPosition());
            }
            tell(CoinTaken{ .worth = mWorth });
            getWorld().remove(getObject());
        }

    private:
        int mWorth = 1;
        float mTurns = 0.4f;
        float mBob = 0.06f;
        Vector3 mStart{};
        float mTime = 0.0f;
        bool mIsTaken = false;
    };

    // Throws whatever comes onto it into the air. It goes beside a Body that's a trigger.
    class JumpPad : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "JumpPad";

        void visit(objects::Properties& values) override { values("up", mUp, { .help = "How fast it throws them", .unit = "m/s", .least = 0.0, .most = 100.0 }); }

        void onTouch(objects::GameObject& other, objects::Touch touch) override
        {
            const objects::Services& services = getWorld().getServices();
            if (touch != objects::Touch::ENTERED)
            {
                return;
            }
            CORE_ASSERT(mUp >= 0.0f);
            if (objects::Character* pCharacter = other.get<objects::Character>())
            {
                pCharacter->launch({ 0.0f, mUp, 0.0f });
            }
            else if (objects::Body* pBody = other.get<objects::Body>())
            {
                pBody->setVelocity(pBody->getVelocity() + Vector3{ 0.0f, mUp, 0.0f });
            }
            if (services.pEffects != nullptr && services.pSounds != nullptr)
            {
                services.pSounds->playAt("spring", getObject().getWorldPosition());
                services.pEffects->play("ring", getObject().getWorldPosition());
            }
        }

    private:
        float mUp = 13.0f;
    };

    // Has the light beside it waver as a fire does, each in its own time
    class Flicker : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Flicker";

        void visit(objects::Properties& values) override { values("amount", mAmount, { .help = "How much it wavers", .least = 0.0, .most = 1.0 }); }

        void onStart() override
        {
            const objects::Light* pLight = getObject().get<objects::Light>();
            const Vector3 place = getObject().getWorldPosition();
            mUsual = pLight != nullptr ? pLight->intensity : 0.0f;
            mTime = std::abs(std::fmod(place.x * 5.0f + place.z * 3.0f, 60.0f));
        }

        void onKeep(core::Snapshot& snapshot) override { snapshot(mUsual, mTime); }

        void onUpdate(float dt) override
        {
            mTime += dt;
            if (objects::Light* pLight = getObject().get<objects::Light>())
            {
                const float t = mTime * 9.0f;
                const float waver = 0.6f * std::sin(t) + 0.4f * std::sin(t * 2.7f);
                pLight->intensity = mUsual * (1.0f - mAmount * (0.5f - 0.5f * waver));
                CORE_ASSERT(pLight->intensity >= 0.0f);
            }
        }

    private:
        float mAmount = 0.27f;
        float mUsual = 0.0f;
        float mTime = 0.0f;
    };

    // Sounds as if it's hit something whenever it has, with sparks when that was hard. It goes beside a Body.
    class Knocks : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Knocks";

        void visit(objects::Properties& values) override
        {
            values("least", mLeast, { .help = "Anything slower makes no sound", .unit = "m/s", .least = 0.5, .most = 100.0 });
            values("sparks", mSparks, { .help = "Anything faster throws sparks", .unit = "m/s", .least = 0.5, .most = 1000.0 });
        }

        void onKnock(const objects::Knock& knock) override
        {
            const objects::Services& services = getWorld().getServices();
            if (knock.speed < mLeast || services.pSounds == nullptr || services.pEffects == nullptr)
            {
                return;
            }
            CORE_ASSERT(std::isfinite(knock.point.x + knock.point.y + knock.point.z));
            // Only the first of a pile that comes down at once is heard, and only that has sparks
            const engine::SoundHandle heard = services.pSounds->playAt("knock", findNearSide(getWorld(), knock.point));
            if (heard.id != 0 && knock.speed > mSparks)
            {
                services.pEffects->play("sparks", knock.point, knock.normal, 0.7f);
            }
        }

    private:
        float mLeast = 2.0f;
        float mSparks = 6.0f;
    };

    const objects::AddComponent<Coin> COIN;
    const objects::AddComponent<JumpPad> JUMP_PAD;
    const objects::AddComponent<Flicker> FLICKER;
    const objects::AddComponent<Knocks> KNOCKS;
}
