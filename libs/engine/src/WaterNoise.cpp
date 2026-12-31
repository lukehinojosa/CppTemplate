#include "engine/WaterNoise.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <span>
#include <utility>

#include <core/Assert.h>

#include "engine/WaterSurface.h"
#include "engine/Whitecaps.h"

namespace engine
{
    namespace
    {
        constexpr int RATE = 32000;
        constexpr std::size_t PIECE = 32; // Samples that change little from one to the next
        constexpr float TURN = 6.2831853f;
        constexpr float REACH = 24.0f; // Metres around the ears that are looked at
        constexpr float APART = 0.25f; // Metres between the places
        constexpr int ROUNDS = 8; // Frames that it takes to look at all of them
        constexpr float NEAREST = 2.0f; // Metres, as nobody has their ear in it
        constexpr float LOUD = 0.03f; // One square metre of water that breaks, a metre away
        constexpr float LOUDEST = 0.3f;
        constexpr float FIZZES = 0.04f; // Foam that only lies there, next to what breaks at a metre a second
        constexpr float BREAKS = 0.25f;
        constexpr float FASTEST = 3.5f; // Metres a second
        constexpr Octaves BREAKING = { 0.02f, 0.08f, 0.16f, 0.22f, 0.2f, 0.15f, 0.09f, 0.05f, 0.025f, 0.005f };
        constexpr Octaves FIZZING = { 0.0f, 0.0f, 0.0f, 0.01f, 0.03f, 0.1f, 0.22f, 0.32f, 0.24f, 0.08f };
        constexpr Octaves DEEP = { 2.2e-4f, 2.8e-4f, 1.6e-4f, 6e-5f, 1.5e-5f, 2e-6f, 0.0f, 0.0f, 0.0f, 0.0f };
        constexpr Octaves FAR_OUT = { 0.02f, 0.06f, 0.14f, 0.23f, 0.24f, 0.17f, 0.09f, 0.04f, 0.01f, 0.0f }; // Not as low as wind, or it would sound like it

        // How much stones break up water that runs over them, as if so much of it were foam
        float findBabble(float speed, float depth)
        {
            CORE_ASSERT(speed >= 0.0f);
            return 0.12f * std::clamp((speed / std::sqrt(9.81f * std::max(depth, 0.02f)) - 0.2f) / 0.8f, 0.0f, 1.0f);
        }

        class Chances
        {
        public:
            explicit Chances(std::uint32_t seed) : mState(seed * 747796405u + 2891336453u) {}

            float next() // From 0 to 1
            {
                mState = mState * 1664525u + 1013904223u;
                return (float)(mState >> 8u) / 16777216.0f;
            }
            float between(float least, float most) { return least + (most - least) * next(); }

        private:
            std::uint32_t mState;
        };

        // Noise that begins and fades, with nothing above one pitch that falls to another
        struct Burst
        {
            float at = 0.0f; // Seconds
            float rises = 0.002f;
            float fades = 0.05f;
            float highFrom = 6000.0f; // Hertz
            float highTo = 1000.0f;
            float low = 60.0f;
            float loudness = 1.0f;
        };

        void addBurst(std::span<float> samples, const Burst& burst, Chances& chances)
        {
            const std::size_t first = (std::size_t)(burst.at * (float)RATE);
            float dull = 0.0f;
            float duller = 0.0f;
            float slow = 0.0f;
            CORE_ASSERT(burst.fades > 0.0f && burst.rises > 0.0f);
            float before = 0.0f;
            for (std::size_t i = first; i < samples.size(); i += PIECE)
            {
                const float time = (float)(i + PIECE - first) / (float)RATE;
                const float left = std::exp(-time / burst.fades);
                const float after = (1.0f - std::exp(-time / burst.rises)) * left * burst.loudness;
                const float follows = 1.0f - std::exp(-TURN * (burst.highTo + (burst.highFrom - burst.highTo) * left) / (float)RATE);
                if (left < 0.0005f)
                {
                    break;
                }
                for (std::size_t j = i; j < std::min(i + PIECE, samples.size()); j++)
                {
                    dull += (chances.between(-1.0f, 1.0f) - dull) * follows;
                    duller += (dull - duller) * follows;
                    slow += (duller - slow) * (TURN * burst.low / (float)RATE);
                    samples[j] += (duller - slow) * (before + (after - before) * (float)(j - i) / (float)PIECE);
                }
                before = after;
            }
        }

        // One bubble rings as high as it's small, and fades sooner the smaller it is
        void addBubble(std::span<float> samples, float at, float radius, float rises, float loudness)
        {
            constexpr float SILENT = 0.001f;
            const float hertz = 3.26f / radius;
            const float fades = 0.13f / radius + 0.0072f / (radius * std::sqrt(radius));
            const std::size_t first = (std::size_t)(at * (float)RATE);
            const std::size_t count = std::min((std::size_t)(-std::log(SILENT) / fades * (float)RATE), samples.size() - std::min(first, samples.size()));
            CORE_ASSERT(radius > 0.0f && hertz < (float)RATE * 0.5f);
            const float decays = std::exp(-fades / (float)RATE);
            // Turned on a little each time, and now and then by somewhat more as it comes closer to the surface
            const float starts = (float)RATE / hertz * 1.5f; // Samples, or it would click
            float across = loudness;
            float up = 0.0f;
            for (std::size_t i = 0; i < count; i += PIECE)
            {
                const float turns = TURN * std::min(hertz * (1.0f + rises * fades * (float)i / (float)RATE), (float)RATE * 0.45f) / (float)RATE;
                const float cosine = std::cos(turns) * decays;
                const float sine = std::sin(turns) * decays;
                for (std::size_t j = i; j < std::min(i + PIECE, count); j++)
                {
                    const float next = across * cosine - up * sine;
                    up = across * sine + up * cosine;
                    across = next;
                    samples[first + j] += up * std::min((float)j / starts, 1.0f);
                }
            }
        }

        struct Bubbles
        {
            int count = 0;
            float from = 0.0f; // Seconds
            float over = 0.3f; // Most of them come within that
            float smallest = 0.0012f; // Metres
            float largest = 0.01f;
            float loudness = 0.1f;
        };

        void addBubbles(std::span<float> samples, const Bubbles& bubbles, Chances& chances)
        {
            CORE_ASSERT(bubbles.largest > bubbles.smallest && bubbles.smallest > 0.0f);
            for (int i = 0; i < bubbles.count; i++)
            {
                const float at = bubbles.from - std::log(1.0f - 0.98f * chances.next()) * bubbles.over * 0.5f;
                const float share = chances.next();
                const float radius = bubbles.smallest * std::pow(bubbles.largest / bubbles.smallest, share * share); // Mostly small ones
                const float late = std::exp(-1.2f * (at - bubbles.from) / bubbles.over);
                const float loudness = bubbles.loudness * std::sqrt(radius / bubbles.largest) * chances.between(0.2f, 1.0f) * late;
                addBubble(samples, at, radius, chances.next() < 0.4f ? chances.between(0.03f, 0.12f) : 0.0f, loudness);
            }
        }

        // To so loud at its loudest, and down to nothing at the end
        void finishSound(SoundField::Samples& sound, float peak)
        {
            constexpr std::size_t FADES = RATE / 20;
            std::vector<float>& values = sound.values;
            float most = 1e-6f;
            CORE_ASSERT(values.size() > FADES);
            for (const float value : values)
            {
                most = std::max(most, std::abs(value));
            }
            for (std::size_t i = 0; i < values.size(); i++)
            {
                values[i] *= peak / most * std::min((float)(values.size() - 1 - i) / (float)FADES, 1.0f);
            }
        }
    }

    SoundField::Samples makeSplashSound(float speed, float across, std::uint32_t seed)
    {
        const float hard = std::clamp(speed / 6.0f, 0.05f, 1.0f);
        const float big = std::clamp(across, 0.05f, 1.5f);
        const float lasts = 0.4f + 0.9f * hard * std::sqrt(big);
        SoundField::Samples sound{ .values = std::vector<float>((std::size_t)(lasts * 1.4f * (float)RATE)), .sampleRate = RATE };
        Chances chances(seed);
        // It hits, water closes over it with a thump, and what was thrown up rains down again
        addBurst(sound.values, { .fades = 0.02f + 0.05f * big, .highFrom = 7000.0f - 3000.0f * std::min(big, 1.0f), .highTo = 700.0f, .loudness = 0.9f }, chances);
        addBurst(sound.values, { .at = 0.03f + 0.07f * big, .rises = 0.02f + 0.03f * big, .fades = 0.05f + 0.12f * big * hard, .highFrom = 900.0f - 400.0f * std::min(big, 1.0f), .highTo = 250.0f, .loudness = 1.6f * hard * (1.0f + 3.0f * std::min(big, 1.0f)) }, chances);
        addBurst(sound.values, { .at = 0.05f, .rises = 0.08f, .fades = 0.3f * lasts, .highFrom = 5500.0f, .highTo = 2500.0f, .low = 700.0f, .loudness = 0.6f * hard }, chances);
        const int count = 20 + (int)(260.0f * hard * std::min(big, 1.0f));
        addBubbles(sound.values, { .count = count, .from = 0.03f, .over = lasts * 0.7f, .largest = 0.004f + 0.014f * std::min(big, 1.0f), .loudness = 0.16f / (0.6f + 2.0f * big) }, chances);
        finishSound(sound, 0.25f + 0.55f * hard * std::sqrt(std::min(big, 1.0f)));
        CORE_ASSERT(!sound.values.empty());
        return sound;
    }

    SoundField::Samples makeWadingSound(float deep, std::uint32_t seed)
    {
        const float under = std::clamp(deep, 0.0f, 1.0f);
        SoundField::Samples sound{ .values = std::vector<float>((std::size_t)((0.35f + 0.55f * under) * (float)RATE)), .sampleRate = RATE };
        Chances chances(seed + 7919u);
        // A slap where it's shallow, and a leg that's pulled through where it isn't
        addBurst(sound.values, { .rises = 0.001f + 0.02f * under, .fades = 0.03f + 0.03f * under, .highFrom = 6500.0f - 3500.0f * under, .highTo = 900.0f, .low = 150.0f, .loudness = 1.0f - 0.5f * under }, chances);
        addBurst(sound.values, { .at = 0.03f, .rises = 0.05f + 0.08f * under, .fades = 0.06f + 0.14f * under, .highFrom = 3500.0f, .highTo = 900.0f, .low = 250.0f, .loudness = 0.25f + 0.5f * under }, chances);
        addBubbles(sound.values, { .count = 14 + (int)(50.0f * under), .from = 0.02f, .over = 0.15f + 0.3f * under, .largest = 0.004f + 0.007f * under, .loudness = 0.18f - 0.11f * under }, chances);
        finishSound(sound, 0.35f + 0.2f * under);
        CORE_ASSERT(!sound.values.empty());
        return sound;
    }

    float findSeaLoudness(float waveHeight, float swell, float wind)
    {
        constexpr float SEA = 0.22f; // Of waves of a metre, next to those that break here
        constexpr float BETWEEN = 0.25f; // How much of that there is between two waves
        constexpr float WHITENED = 1.3f; // If all of it were white
        constexpr float HIGHEST = 2.5f; // Times the usual waves
        CORE_ASSERT(waveHeight >= 0.0f && wind >= 0.0f);
        const float rises = waveHeight > 0.0f ? std::clamp(swell / waveHeight, 0.0f, HIGHEST) : 0.0f;
        const float waves = SEA * std::sqrt(waveHeight) * (BETWEEN + (1.0f - BETWEEN) * rises);
        return std::sqrt(waves * waves + WHITENED * WHITENED * Whitecaps::findCover(wind));
    }

    void DeepNoise::start(SoundField& field)
    {
        stop();
        mpField = &field;
        mpMaker = std::make_shared<NoiseMaker>(411u);
        mpMaker->set({ .octaves = DEEP, .unevenness = 0.5f });
        mpLive = std::make_shared<LiveSamples>([pMaker = mpMaker](float* pOut, unsigned int frames) { pMaker->fill(pOut, frames, RATE); }, RATE);
        CORE_ASSERT(isStarted());
    }

    void DeepNoise::stop()
    {
        mpField != nullptr ? mpField->stop(mHandle) : void();
        mpField = nullptr;
        mHandle = {};
        mpLive.reset();
        mpMaker.reset();
        CORE_ASSERT(!isStarted());
    }

    void DeepNoise::update(float loudness)
    {
        CORE_ASSERT(loudness >= 0.0f);
        if (mpField == nullptr)
        {
            return;
        }
        const float volume = loudness * mpField->getUnder() / std::max(mpField->getThrough(), 0.01f); // It's in the ears, so nothing is in its way
        if (volume <= 0.0f)
        {
            mpField->stop(mHandle);
            return;
        }
        if (!mpField->isPlaying(mHandle))
        {
            if (mpLive.use_count() == 1)
            {
                mHandle = mpField->start(mpLive, { .position = mpField->getEars(), .volume = volume, .fullWithin = 1.0f, .silentPast = 1000.0f, .group = SoundGroup::SURROUNDINGS });
            }
            return;
        }
        mpField->move(mHandle, mpField->getEars());
        mpField->setVolume(mHandle, volume);
        CORE_ASSERT(std::isfinite(volume));
    }

    void WaterNoise::start(SoundField& field)
    {
        stop();
        mpField = &field;
        for (std::size_t i = 0; i < mWays.size(); i++)
        {
            Way& way = mWays[i];
            way = {};
            way.pMaker = std::make_shared<NoiseMaker>((std::uint32_t)(300 + i));
            way.pUntold = std::make_shared<std::atomic<unsigned int>>(0u);
            const auto fill = [pMaker = way.pMaker, pUntold = way.pUntold](float* pOut, unsigned int frames)
            {
                if (pUntold->fetch_add(frames, std::memory_order_relaxed) > (unsigned int)RATE)
                {
                    pMaker->set({}); // Whoever it's for is gone, or was turned off
                }
                pMaker->fill(pOut, frames, RATE);
            };
            way.pLive = std::make_shared<LiveSamples>(fill, RATE);
        }
        CORE_ASSERT(mpField != nullptr);
    }

    void WaterNoise::stop()
    {
        for (Way& way : mWays)
        {
            mpField != nullptr ? mpField->stop(way.handle) : void();
            way = {};
        }
        mpField = nullptr;
        mRow = 0;
        mGain = 0.0f;
        mSwell = 0.0f;
        CORE_ASSERT(mpField == nullptr);
    }

    void WaterNoise::add(Vector3 from, float foam, float speed, float area)
    {
        const float quick = std::min(speed, FASTEST);
        const float reaches = area / (dot(from, from) + NEAREST * NEAREST);
        const float breaks = foam * BREAKS * quick * quick * reaches;
        const float fizzes = foam * FIZZES * reaches;
        CORE_ASSERT(foam >= 0.0f && speed >= 0.0f && area >= 0.0f);
        // Shared by the two ways it's between, so that nothing jumps from one to the other
        const float along = (std::atan2(from.z, from.x) / TURN + 0.5f) * (float)WAYS;
        const float into = along - std::floor(along);
        for (std::size_t i = 0; i < 2; i++)
        {
            Way& way = mWays[((std::size_t)along + i) % WAYS];
            const float share = i == 0 ? 1.0f - into : into;
            way.sum += from * ((breaks + fizzes) * share);
            way.breaks += breaks * share;
            way.fizzes += fizzes * share;
        }
    }

    void WaterNoise::addFalling(const FallingNoise& falling, Vector3 ears)
    {
        constexpr float SPREADS = 0.2f; // Square metres that break, for each cubic metre and metre a second
        CORE_ASSERT(falling.speed >= 0.0f && falling.amount >= 0.0f);
        if (falling.amount > 0.0f)
        {
            add(falling.at - ears, 1.0f, falling.speed, SPREADS * falling.amount * falling.speed);
        }
    }

    void WaterNoise::finish(const Listening& listening, float sea, Vector3 toSea)
    {
        constexpr float FOLLOWS = 0.25f; // Seconds
        constexpr float FAR = 60.0f; // Metres
        const float follow = 1.0f - std::exp(-std::max(listening.seconds, 0.016f) * (float)ROUNDS / FOLLOWS);
        CORE_ASSERT(sea >= 0.0f && follow > 0.0f);
        for (std::size_t i = 0; i < WAYS; i++)
        {
            Way& way = mWays[i];
            const float all = way.breaks + way.fizzes;
            const Vector3 from = all > 0.0f ? way.sum / all : way.at;
            way.at = way.breaking + way.fizzing > 1e-6f ? way.at + (from - way.at) * follow : from;
            way.breaking += (std::exchange(way.breaks, 0.0f) - way.breaking) * follow;
            way.fizzing += (std::exchange(way.fizzes, 0.0f) - way.fizzing) * follow;
            way.sum = {};
        }
        Way& out = mWays.back();
        out.at = toSea * FAR;
        out.breaking += (sea * sea - out.breaking) * follow;
    }

    float WaterNoise::getLoudnessFrom(std::size_t way) const
    {
        CORE_ASSERT(way < mWays.size());
        return std::min(std::sqrt((mWays[way].breaking + mWays[way].fizzing) * LOUD), LOUDEST);
    }

    float WaterNoise::getLoudness() const
    {
        float sum = 0.0f;
        for (std::size_t i = 0; i < mWays.size(); i++)
        {
            sum += getLoudnessFrom(i) * getLoudnessFrom(i);
        }
        CORE_ASSERT(sum >= 0.0f);
        return std::sqrt(sum);
    }

    bool WaterNoise::look(const WaterSurface& surface, const Listening& listening)
    {
        const float cell = surface.getCell();
        const int every = std::max((int)std::lround(APART / cell), 1);
        const float half = 0.5f * (float)(surface.getAcross() - 1);
        const float apart = (float)every * cell;
        const int side = (int)std::ceil(2.0f * REACH / apart);
        const bool isStony = surface.getSettings().roughness > WaterSettings{}.roughness;
        CORE_ASSERT(cell > 0.0f && surface.isStarted());
        mLookedFrom = mRow == 0 ? listening.ears : mLookedFrom;
        const Vector3 from = mLookedFrom - listening.middle;
        const int last = std::min(mRow + side / ROUNDS + 1, side);
        for (; mRow < last; mRow++)
        {
            const float z = from.z - REACH + ((float)mRow + 0.5f) * apart;
            const int row = (int)std::lround(z / cell + half);
            for (int i = 0; i < side && row >= 0 && row < surface.getAcross(); i++)
            {
                const float x = from.x - REACH + ((float)i + 0.5f) * apart;
                const int column = (int)std::lround(x / cell + half);
                if (column < 0 || column >= surface.getAcross())
                {
                    continue;
                }
                const WaterSurface::Spot spot = surface.read(column, row);
                const float foam = std::max(spot.foam, isStony ? findBabble(length(spot.flow), spot.depth) : 0.0f);
                if (foam > 0.01f && spot.depth > 0.001f)
                {
                    add({ x - from.x, -from.y, z - from.z }, foam, length(spot.flow), apart * apart);
                }
            }
        }
        mRow = mRow >= side ? 0 : mRow;
        return mRow == 0;
    }

    void WaterNoise::playWay(Way& way, const NoiseShape& shape, Vector3 from, const Listening& listening)
    {
        way.pMaker->set(shape);
        way.pUntold->store(0u, std::memory_order_relaxed);
        const float away = std::max(length(from), 1.0f); // The field makes it quieter past a metre, and this is as loud as it is here
        const float volume = away * mGain * listening.loudness;
        CORE_ASSERT(std::isfinite(volume));
        if (!mpField->isPlaying(way.handle))
        {
            if (way.pLive.use_count() == 1 && volume > 0.0f)
            {
                way.handle = mpField->start(way.pLive, { .position = listening.ears + from, .volume = volume, .fullWithin = 1.0f, .silentPast = 100000.0f, .group = SoundGroup::SURROUNDINGS });
            }
            return;
        }
        mpField->move(way.handle, listening.ears + from);
        mpField->setVolume(way.handle, volume);
    }

    void WaterNoise::update(const WaterSurface& surface, const Listening& listening)
    {
        constexpr float RISES = 0.3f; // Seconds
        constexpr float FALLS = 1.6f;
        if (mpField == nullptr || !surface.isStarted())
        {
            return;
        }
        const WaterSettings& settings = surface.getSettings();
        const float swell = std::max(surface.findSwell(settings.way * (-0.5f * settings.size)), 0.0f);
        mSwell += (swell - mSwell) * (1.0f - std::exp(-listening.seconds / (swell > mSwell ? RISES : FALLS)));
        if (listening.seconds > 0.0f && look(surface, listening))
        {
            addFalling(listening.falling, listening.ears);
            const Vector3 off = listening.ears - listening.middle;
            const float outside = std::max({ std::abs(off.x) - settings.size * 0.5f, std::abs(off.z) - settings.size * 0.5f, 0.0f });
            const float sea = settings.isSea ? findSeaLoudness(settings.waveHeight, mSwell, listening.wind) / (1.0f + outside / 30.0f) : 0.0f;
            finish(listening, sea, { -settings.way.x, 0.0f, -settings.way.y });
        }
        play(listening);
        CORE_ASSERT(mGain >= 0.0f);
    }

    void WaterNoise::play(const Listening& listening)
    {
        constexpr float FADES = 0.15f; // Seconds
        if (mpField == nullptr)
        {
            return;
        }
        mGain += ((listening.seconds > 0.0f ? 1.0f : 0.0f) - mGain) * (1.0f - std::exp(-std::max(listening.seconds, 0.016f) / FADES));
        const auto share = [](Octaves octaves, float by)
        {
            std::transform(octaves.begin(), octaves.end(), octaves.begin(), [by](float each) { return each * by; });
            return octaves;
        };
        for (std::size_t i = 0; i < mWays.size(); i++)
        {
            Way& way = mWays[i];
            const float all = way.breaking + way.fizzing;
            const float loudness = getLoudnessFrom(i);
            const float each = all > 0.0f ? loudness * loudness / all : 0.0f;
            NoiseShape shape;
            shape.octaves = share(i < WAYS ? BREAKING : FAR_OUT, way.breaking * each);
            const Octaves fizz = share(FIZZING, way.fizzing * each);
            std::transform(fizz.begin(), fizz.end(), shape.octaves.begin(), shape.octaves.begin(), [](float one, float other) { return one + other; });
            shape.unevenness = i < WAYS ? 0.35f : 0.2f; // The sea already comes and goes with its waves
            playWay(way, shape, way.at, listening);
        }
        CORE_ASSERT(mGain >= 0.0f);
    }
}
