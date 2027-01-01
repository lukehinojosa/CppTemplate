#include "WaterSounds.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>
#include <engine/Audio.h>
#include <engine/Conversions.h>
#include <engine/FrameCosts.h>

#include "objects/Body.h"
#include "objects/Character.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector3;

    namespace
    {
        constexpr std::array<float, 4> WIDE = { 0.1f, 0.25f, 0.55f, 1.1f }; // Metres
        constexpr float MADE_AT = 5.0f; // Metres a second
        constexpr float SOFTEST = 0.4f; // Any slower goes in without a sound
    }

    void WaterSounds::prepare(const Water& water)
    {
        if (water.loudness <= 0.0f || water.getWorld().getServices().pAudio == nullptr)
        {
            return;
        }
        for (std::size_t i = 0; i < mSplashes.size() && mSplashes[i] == nullptr; i++)
        {
            mSplashes[i] = std::make_shared<engine::SoundField::Samples>(engine::makeSplashSound(MADE_AT, WIDE[i / EACH], (std::uint32_t)i + 1u));
        }
        for (std::size_t i = 0; i < mSteps.size() && mSteps[i] == nullptr; i++)
        {
            mSteps[i] = std::make_shared<engine::SoundField::Samples>(engine::makeWadingSound(i < EACH ? 0.15f : 0.8f, (std::uint32_t)i + 1u));
        }
        CORE_ASSERT(mSplashes.back() != nullptr && mSteps.back() != nullptr);
    }

    void WaterSounds::stop()
    {
        mSurf.stop();
        mDeep.stop();
        mpHeardIn != nullptr ? mpHeardIn->setUnder(false) : void();
        mpHeardIn = nullptr;
        mIsSurfing = false;
        CORE_ASSERT(!mIsSurfing);
    }

    void WaterSounds::update(const Water& water, float seconds, const engine::FallingNoise& falling)
    {
        engine::AudioManager* pAudio = water.getWorld().getServices().pAudio;
        CORE_ASSERT(seconds >= 0.0f);
        if (pAudio == nullptr || water.loudness <= 0.0f)
        {
            mIsSurfing ? stop() : void();
            return;
        }
        if (!mIsSurfing)
        {
            prepare(water);
            mSurf.start(pAudio->getField());
            mIsSurfing = true;
        }
        const engine::CostPart part("Its sound", engine::CostPart::Of::PROCESSOR);
        mSurf.update(water.getFlowing(), { .ears = pAudio->getField().getEars(), .middle = water.findMiddle(), .seconds = seconds, .loudness = water.loudness, .wind = water.getWind(), .falling = falling });
        CORE_ASSERT(mIsSurfing);
    }

    void WaterSounds::hear(const Water& water)
    {
        engine::AudioManager* pAudio = water.getWorld().getServices().pAudio;
        if (pAudio == nullptr)
        {
            return;
        }
        const engine::CostPart part("Under water", engine::CostPart::Of::PROCESSOR);
        engine::SoundField& field = pAudio->getField();
        const bool isUnder = Water::findOver(water.getWorld(), field.getEars()) != nullptr;
        if (isUnder || mpHeardIn != nullptr)
        {
            mDeep.isStarted() ? void() : mDeep.start(field);
            mpHeardIn = &field;
            field.setUnder(isUnder);
            mDeep.update(water.loudness);
        }
        CORE_ASSERT(!isUnder || mDeep.isStarted());
    }

    std::size_t WaterSounds::pick()
    {
        mTurn = mTurn * 1664525u + 1013904223u;
        CORE_ASSERT(EACH > 1);
        return (std::size_t)(mTurn >> 16u) % EACH;
    }

    float WaterSounds::vary()
    {
        mTurn = mTurn * 1664525u + 1013904223u;
        const float share = (float)(mTurn >> 8u) / 16777216.0f;
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        return 0.92f + 0.16f * share;
    }

    void WaterSounds::play(const Water& water, const Made& pSound, const engine::PlacedSound& sound)
    {
        engine::AudioManager* pAudio = water.getWorld().getServices().pAudio;
        CORE_ASSERT(sound.volume >= 0.0f && sound.pitch > 0.0f);
        if (pAudio != nullptr && pSound != nullptr && sound.volume > 0.0f)
        {
            pAudio->getField().start(pSound, sound);
        }
    }

    void WaterSounds::splash(const Water& water, Vector3 place, float across, float speed)
    {
        CORE_ASSERT(across >= 0.0f && speed >= 0.0f);
        if (speed < SOFTEST || water.loudness <= 0.0f || water.getWorld().getServices().pAudio == nullptr)
        {
            return;
        }
        prepare(water);
        const float wide = std::clamp(across, WIDE.front() * 0.5f, WIDE.back() * 2.0f);
        std::size_t size = 0;
        while (size + 1 < SIZES && wide > std::sqrt(WIDE[size] * WIDE[size + 1])) // Bounded: goes on by one each time
        {
            size++;
        }
        const float volume = std::min(std::pow(speed / MADE_AT, 1.3f), 1.3f) * water.loudness;
        play(water, mSplashes[size * EACH + pick()], { .position = place, .volume = volume, .pitch = vary() * std::pow(WIDE[size] / wide, 0.35f), .fullWithin = 1.5f + wide, .silentPast = 120.0f });
    }

    void WaterSounds::enter(const Water& water, const GameObject& object, float speed)
    {
        const Body* pBody = object.get<Body>();
        const Character* pCharacter = object.get<Character>();
        const cyclone::Collider* pCollider = pBody != nullptr ? pBody->getCollider() : nullptr;
        const Vector3 place = pCollider != nullptr ? engine::toEngine(pCollider->getAxis(3)) : object.getWorldPosition();
        const Vector3 spread = pCollider != nullptr ? engine::toEngine(cyclone::ShapeQueries::findSpread(*pCollider)) : Vector3{};
        const float wide = pCharacter != nullptr ? pCharacter->radius * 1.5f : spread.x + spread.z;
        engine::WaterAround around;
        CORE_ASSERT(wide >= 0.0f);
        if (water.lookAround(place, wide * 0.5f, around)) // Or it's another water that it went into
        {
            splash(water, { place.x, around.level, place.z }, wide, speed);
        }
    }

    void WaterSounds::step(const Water& water, const GameObject& object)
    {
        constexpr float WETS = 0.01f; // Metres
        constexpr float KNEES = 0.45f;
        const Character* pCharacter = object.get<Character>();
        const float under = pCharacter != nullptr ? pCharacter->getWaterOverFeet() : 0.0f;
        const Vector3 place = object.getWorldPosition();
        CORE_ASSERT(under >= 0.0f);
        if (under < WETS || water.loudness <= 0.0f || water.getWorld().getServices().pAudio == nullptr || water.getDepth(place) <= 0.0f)
        {
            return;
        }
        prepare(water);
        const float deep = std::min(under / KNEES, 1.0f);
        play(water, mSteps[(deep > 0.4f ? EACH : 0) + pick()], { .position = place + Vector3{ 0.0f, under, 0.0f }, .volume = (0.35f + 0.4f * deep) * water.loudness, .pitch = vary(), .fullWithin = 1.5f });
    }
}
