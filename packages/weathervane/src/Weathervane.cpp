#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <objects/GameObject.h>
#include <objects/Wind.h>
#include <objects/World.h>

namespace
{
    // Turns its object to face where the wind comes from, as a real one does
    class Weathervane : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Weathervane";
        static constexpr const char* HELP = "Turns to face where the wind comes from";

        void visit(objects::Properties& values) override
        {
            values("swing", mSwing, { .help = "How far it goes past before it settles", .least = 0.0, .most = 1.0 });
        }

        void onKeep(core::Snapshot& snapshot) override
        {
            snapshot(mSpeed);
        }

        void onUpdate(float dt) override
        {
            constexpr float LONGEST = 0.05f; // Seconds, as it would fly past the wind in a longer step
            const objects::Wind* pWind = getWorld().findComponent<objects::Wind>();
            const engine::Vector3 air = pWind != nullptr ? pWind->get().getAt(getObject().getWorldPosition()) : engine::Vector3();
            const float strength = std::sqrt(air.x * air.x + air.z * air.z);
            CORE_ASSERT(std::isfinite(strength));
            if (strength < 0.05f)
            {
                return;
            }
            const float step = std::min(dt, LONGEST);
            const engine::Vector3 ahead = getObject().getForward();
            const float wanted = std::atan2(air.x, air.z);
            const float now = std::atan2(-ahead.x, -ahead.z);
            const float off = std::remainder(wanted - now, 6.2831853f);
            const float pull = std::min(strength, 12.0f) * 3.0f;
            const float drag = 2.0f * std::sqrt(pull) * (1.0f - mSwing * 0.85f);
            mSpeed += (std::sin(off * 0.5f) * 2.0f * pull - mSpeed * drag) * step;
            const engine::Quaternion turned = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mSpeed * step);
            getObject().setWorldPlace(getObject().getWorldPosition(), turned * getObject().getWorldTurn());
            CORE_ASSERT(std::isfinite(mSpeed));
        }

    private:
        float mSwing = 0.4f;
        float mSpeed = 0.0f; // Radians a second
    };

    const objects::AddComponent<Weathervane> WEATHERVANE;
}
