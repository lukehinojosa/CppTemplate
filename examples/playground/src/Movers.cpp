#include <cmath>

#include <core/Assert.h>
#include <engine/Headset.h>
#include <engine/SoundBank.h>
#include <objects/Door.h>
#include <objects/GameObject.h>
#include <objects/World.h>

#include "Near.h"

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
    // Opens a Door while anything is in it, also what was thrown. It goes beside a Body that's a trigger.
    class DoorArea : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "DoorArea";

        void visit(objects::Properties& values) override { values("door", mDoor, { .help = "What it opens" }); }
        void onKeep(core::Snapshot& snapshot) override { snapshot(mInside); }

        void onTouch(objects::GameObject& other, objects::Touch touch) override
        {
            CORE_ASSERT(touch == objects::Touch::ENTERED || touch == objects::Touch::LEFT);
            objects::Door* pDoor = mDoor.get(getWorld());
            if (pDoor == nullptr || &pDoor->getObject() == &other)
            {
                return;
            }
            mInside += touch == objects::Touch::ENTERED ? 1 : -1;
            CORE_ASSERT(mInside >= 0);
            const bool isWanted = mInside > 0;
            engine::SoundBank* pSounds = getWorld().getServices().pSounds;
            if (isWanted != pDoor->isOpen() && pSounds != nullptr)
            {
                pSounds->playAt("door", findNearSide(getWorld(), pDoor->getObject().getWorldPosition() + Vector3{ 0.0f, 1.2f, 0.0f }));
            }
            isWanted ? pDoor->open() : pDoor->close();
        }

    private:
        objects::Reference<objects::Door> mDoor;
        int mInside = 0;
    };

    const objects::AddComponent<DoorArea> DOOR_AREA;
}
