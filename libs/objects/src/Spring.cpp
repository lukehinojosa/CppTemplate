#include "objects/Spring.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "WaterRiver.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector3;

    void Spring::visit(Properties& values)
    {
        values("flow", flow, { .help = "How much comes out, or goes down it: 0.0002 is a tap, 0.05 fills a bath in a few seconds, and 1 is a stream", .unit = "m3/s", .least = 0.0, .most = 200.0 });
        values("drains", drains, { .help = "Water goes down it instead of coming out" });
        values("isRunning", isRunning, { .help = "Off, it's shut. The actions open and close change it while playing." });
        values("radius", radius, { .help = "How far around it that happens", .unit = "m", .least = 0.05, .most = 20.0 });
        CORE_ASSERT(values.holds("flow"));
    }

    void Spring::connect(Events& events)
    {
        CORE_ASSERT(radius > 0.0f);
        events.can("open", [this]() { isRunning = true; }, "Lets water through");
        events.can("close", [this]() { isRunning = false; }, "Shuts it");
        events.can("turn", [this]() { isRunning = !isRunning; }, "Opens it when it's shut, and shuts it when it's open");
    }

    void Spring::onKeep(core::Snapshot& snapshot)
    {
        CORE_ASSERT(hasObject());
        snapshot(isRunning);
    }

    const Water* Spring::findWater() const
    {
        const Vector3 place = getObject().getWorldPosition();
        const Water* pBest = nullptr;
        bool isWet = false;
        CORE_ASSERT(std::isfinite(place.x + place.z));
        for (const std::unique_ptr<GameObject>& pObject : getWorld().getObjects())
        {
            const Water* pWater = pObject->get<Water>();
            if (pWater == nullptr || !pWater->isInUse())
            {
                continue;
            }
            const Vector3 from = place - pWater->findMiddle();
            float level = 0.0f;
            const bool isRiver = pWater->getRiver().isRunning();
            const bool isOver = isRiver ? pWater->findStill(place, level) : std::max(std::abs(from.x), std::abs(from.z)) < pWater->findSize() * 0.5f;
            const bool isWetHere = isOver && pWater->getDepth(place) > 0.0f;
            // One that's there before one that only could be, and then the smallest
            if (isOver && (pBest == nullptr || (isWetHere && !isWet) || (isWetHere == isWet && pWater->findSize() < pBest->findSize())))
            {
                pBest = pWater;
                isWet = isWetHere;
            }
        }
        return pBest;
    }

    bool Spring::findBox(engine::Box& box)
    {
        const Vector3 scale = getObject().getWorldScale();
        const auto divide = [](float size, float by) { return std::abs(by) > 0.0001f ? size / std::abs(by) : size; };
        box.highest = { divide(radius, scale.x), divide(0.05f, scale.y), divide(radius, scale.z) };
        box.lowest = { -box.highest.x, -box.highest.y, -box.highest.z };
        CORE_ASSERT(box.highest.x > 0.0f);
        return true;
    }
}
