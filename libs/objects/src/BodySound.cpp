#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/Conversions.h>

#include "objects/Body.h"
#include "objects/World.h"

// What sounds meet of a Body
namespace objects
{
    using engine::toEngine;

    namespace
    {
        acoustics::Place findPlace(const cyclone::Collider& collider)
        {
            return engine::toSoundPlace(toEngine(collider.transform));
        }
    }

    void Body::addEcho()
    {
        CORE_ASSERT(!mHasEcho);
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio == nullptr || echo == Echo::NONE || isTrigger)
        {
            return;
        }
        CORE_ASSERT(mpCollider != nullptr);
        mpCollider->updateInternals();
        acoustics::Solid solid;
        solid.pShape = acoustics::makeBoxShape({ mHalf.x * 2.0f, mHalf.y * 2.0f, mHalf.z * 2.0f }); // Whatever its form, as nobody hears the difference
        solid.material = (acoustics::Material)((int)echo - 1);
        solid.place = findPlace(*mpCollider);
        mEchoNumber = pAudio->getField().getSpace().getScene().add(solid);
        mHasEcho = true;
    }

    void Body::moveEcho()
    {
        if (mHasEcho)
        {
            CORE_ASSERT(getWorld().getServices().pAudio != nullptr);
            getWorld().getServices().pAudio->getField().getSpace().getScene().move(mEchoNumber, findPlace(*mpCollider));
        }
    }

    void Body::removeEcho()
    {
        if (!mHasEcho)
        {
            return;
        }
        CORE_ASSERT(getWorld().getServices().pAudio != nullptr);
        acoustics::Space& space = getWorld().getServices().pAudio->getField().getSpace();
        space.getScene().remove(mEchoNumber);
        if (!space.isInUse())
        {
            space.clear();
        }
        mHasEcho = false;
    }
}
