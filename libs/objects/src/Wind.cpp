#include "objects/Wind.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Atmosphere.h>
#include <engine/Audio.h>
#include <engine/WindNoise.h>

#include "objects/GameObject.h"
#include "objects/Property.h"
#include "objects/World.h"

namespace objects
{
    struct Wind::Heard
    {
        engine::WindNoise noise;
        engine::Atmosphere air = engine::makeEarthAir();
    };

    Wind::Wind() = default;
    Wind::~Wind() = default;

    void Wind::visit(Properties& values)
    {
        values("speed", speed, { .help = "It blows the way its object faces. 2 stirs leaves, 6 moves branches, 12 whole trees and 20 is a gale.", .unit = "m/s", .least = 0.0, .most = 80.0 });
        values("gusts", gusts, { .help = "How much it comes and goes, where 0 is steady", .least = 0.0, .most = 1.0 });
        values("loudness", loudness, { .help = "How loud it is in the ears of whoever stands in it, where 1 is as it really is and 0 is silent. Walls and roofs keep it off.", .least = 0.0, .most = 4.0 });
    }

    void Wind::follow()
    {
        mWind.direction = getObject().getForward();
        mWind.speed = speed;
        mWind.gusts = gusts;
        CORE_ASSERT(std::isfinite(mWind.direction.x + mWind.direction.y + mWind.direction.z));
    }

    void Wind::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        follow();
        mWind.update(dt);
        hear(dt);
    }

    void Wind::onStop()
    {
        mpHeard != nullptr ? mpHeard->noise.stop() : void();
        mpHeard.reset();
        mIsSilent = false;
        CORE_ASSERT(mpHeard == nullptr);
    }

    void Wind::hear(float dt)
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        // Things go by the first one, so that's also the only one that's heard
        if (pAudio == nullptr || loudness <= 0.0f || getWorld().findComponent<Wind>() != this)
        {
            mpHeard != nullptr ? onStop() : void();
            return;
        }
        if (mpHeard == nullptr && !mIsSilent)
        {
            mpHeard = std::make_unique<Heard>();
            mIsSilent = !mpHeard->noise.start(*pAudio);
            mIsSilent ? mpHeard.reset() : void();
        }
        if (mpHeard == nullptr)
        {
            return;
        }
        const engine::SoundField& field = pAudio->getField();
        const engine::Vector3 ears = field.getEars();
        CORE_ASSERT(std::isfinite(ears.x + ears.y + ears.z));
        mpHeard->noise.settings.volume = loudness;
        mpHeard->noise.update(dt, mWind, { .position = ears, .forward = field.getForward(), .up = field.getUp() }, mpHeard->air.getAir(std::max(ears.y - mWind.floor, 0.0f)));
    }
}
