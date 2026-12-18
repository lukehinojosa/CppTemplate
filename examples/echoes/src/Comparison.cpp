#include "Comparison.h"

#include <algorithm>
#include <cmath>

#include <engine/Graphics.h>
#include <engine/Tools.h>

#include "core/Assert.h"

namespace
{
    struct Round
    {
        const char* pName = "";
        engine::EchoTracing tracing = engine::EchoTracing::PROCESSOR;
        float smoothing = 0.0f;
    };

    constexpr std::array<Round, Comparison::ROUNDS> ORDER = { { { "Processor", engine::EchoTracing::PROCESSOR, 0.0f },
                                                                 { "Ray tracing", engine::EchoTracing::GRAPHICS_CARD, 0.0f },
                                                                 { "Processor, smoothed", engine::EchoTracing::PROCESSOR, 0.4f },
                                                                 { "Ray tracing, smoothed", engine::EchoTracing::GRAPHICS_CARD, 0.4f } } };
    constexpr int SKIPPED = 60; // Pictures at the start, while the last way dies down
    constexpr int COUNTED = 100;

    // Everything that has bounced, in decibels
    double measure(const acoustics::Heard& heard)
    {
        double energy = heard.late[1];
        for (const acoustics::Mirror& mirror : heard.mirrors)
        {
            energy += mirror.id != 0 ? (double)mirror.energy[1] : 0.0;
        }
        CORE_ASSERT(energy >= 0.0);
        return 10.0 * std::log10(std::max(energy, 1e-12));
    }
}

void Comparison::start(engine::SoundField& field)
{
    CORE_ASSERT(!isRunning());
    mUsualTracing = field.getTracing();
    mUsual = field.getSpace().settings;
    field.getSpace().settings.picturesWhenStill = mUsual.picturesPerSecond; // Or it would take minutes
    mLines = {};
    mRound = 0;
    begin(field);
}

void Comparison::begin(engine::SoundField& field)
{
    CORE_ASSERT(isRunning());
    field.setTracing(ORDER[mRound].tracing);
    field.getSpace().settings.smoothing = ORDER[mRound].smoothing;
    mLastPicture = field.getSpace().countPictures();
    mCount = -SKIPPED;
    mSum = 0.0;
    mSquares = 0.0;
    mMilliseconds = 0.0;
}

void Comparison::finish()
{
    const double mean = mSum / COUNTED;
    const double wander = std::sqrt(std::max(mSquares / COUNTED - mean * mean, 0.0));
    CORE_ASSERT(mCount == COUNTED);
    mLines[mRound] = engine::format("%s: %.2f dB, wavers by %.2f dB, %.2f ms", ORDER[mRound].pName, mean, wander, mMilliseconds / COUNTED);
    engine::logInfo("%s", mLines[mRound].c_str());
}

void Comparison::update(engine::SoundField& field, engine::SoundHandle sound)
{
    const acoustics::Space& space = field.getSpace();
    if (!isRunning() || space.countPictures() == mLastPicture)
    {
        return;
    }
    mLastPicture = space.countPictures();
    const acoustics::Heard* pHeard = space.find(sound.id);
    if (pHeard == nullptr)
    {
        return;
    }
    mCount++;
    if (mCount > 0)
    {
        const double heard = measure(*pHeard);
        mSum += heard;
        mSquares += heard * heard;
        mMilliseconds += space.getMilliseconds();
    }
    if (mCount < COUNTED)
    {
        return;
    }
    finish();
    mRound++;
    if (isRunning())
    {
        begin(field);
        return;
    }
    field.setTracing(mUsualTracing);
    field.getSpace().settings = mUsual;
    CORE_ASSERT(!mLines.back().empty());
}
