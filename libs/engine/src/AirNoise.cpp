#include "engine/AirNoise.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float TURN = 2.0f * std::numbers::pi_v<float>;
        constexpr float SWIRLS = 0.198f; // That come off something round while the air goes its own thickness, times that
        constexpr float SIDEWAYS = 0.3f; // How hard they push it to and fro, next to how hard the wind does
        constexpr float TOGETHER = 5.0f; // How many times its thickness along it swirls keep in step
        constexpr float FIRST_SWIRLS = 47.0f; // Reynolds number below which air goes round smoothly
        constexpr Octaves HEARD = { 0.0001f, 0.0024f, 0.024f, 0.14f, 0.48f, 1.0f, 1.32f, 1.26f, 0.78f, 0.22f }; // Of the energy

        float smooth(float from, float to, float value)
        {
            const float part = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
            return part * part * (3.0f - 2.0f * part);
        }

        // Faster than sound these sums don't hold, so they stop growing there
        float limitSpeed(const MovingAir& air)
        {
            CORE_ASSERT(air.soundSpeed > 0.0f);
            return std::min(air.speed, air.soundSpeed);
        }

        Octaves spreadAround(float hertz, float spread, float total)
        {
            Octaves octaves{};
            if (hertz <= 0.0f || total <= 0.0f)
            {
                return octaves;
            }
            CORE_ASSERT(spread > 0.0f);
            const float wide = std::max(spread, 0.45f);
            for (std::size_t i = 0; i < OCTAVES; i++)
            {
                const float off = std::log2(getOctaveHertz(i) / hertz) / wide;
                octaves[i] = total * std::exp(-0.5f * off * off) / (wide * 2.5066f);
            }
            return octaves;
        }

        // Swirls of every size, with the largest the strongest. Past a pitch set by the size of what made them they fade.
        Octaves fillWithSwirls(float pascals, float size, const MovingAir& air)
        {
            Octaves octaves{};
            CORE_ASSERT(size > 0.0f && pascals >= 0.0f);
            const float turning = 0.3f * air.speed / size;
            for (std::size_t i = 0; i < OCTAVES && turning > 0.0f; i++)
            {
                const float ratio = getOctaveHertz(i) / turning;
                octaves[i] = pascals * pascals * 0.35f * ratio * std::pow(1.0f + ratio * ratio, -7.0f / 6.0f);
            }
            return octaves;
        }
    }

    MovingAir makeMovingAir(float speed, const AirState& air)
    {
        CORE_ASSERT(speed >= 0.0f && std::isfinite(speed));
        const float kelvin = std::max(air.kelvin, 1.0f);
        const float density = std::max(air.density, 1e-9f);
        const float sticks = 1.458e-6f * std::pow(kelvin, 1.5f) / (kelvin + 110.4f);
        CORE_ASSERT(sticks > 0.0f);
        return { speed, density, std::max(air.soundSpeed, 1.0f), sticks / density };
    }

    float getOctaveHertz(std::size_t octave)
    {
        CORE_ASSERT(octave < OCTAVES);
        return LOWEST_OCTAVE * (float)(1u << octave);
    }

    AirTone hearWire(float thickness, float length, const MovingAir& air)
    {
        if (!CORE_ASSERT(thickness > 0.0f) || !CORE_ASSERT(length >= 0.0f) || air.speed <= 0.0f)
        {
            return {};
        }
        const float speed = limitSpeed(air);
        const float flow = speed * thickness / air.stickiness;
        if (flow <= FIRST_SWIRLS)
        {
            return {};
        }
        const float swirls = SWIRLS * (1.0f - 19.7f / flow);
        const float push = SIDEWAYS * smooth(FIRST_SWIRLS, 300.0f, flow);
        const float along = std::sqrt(length * std::min(TOGETHER * thickness, std::max(length, 0.001f)));
        // As it hums most across the wind, and it's heard from anywhere
        const float aside = 0.577f;
        const float pascals = aside * air.density * swirls * speed * speed * speed * push * along / (4.0f * air.soundSpeed);
        CORE_ASSERT(std::isfinite(pascals));
        return { swirls * speed / thickness, pascals, 0.07f };
    }

    Octaves hearStrands(const Strands& strands, const MovingAir& air)
    {
        if (strands.length <= 0.0f)
        {
            return {};
        }
        const AirTone each = hearWire(strands.thickness, strands.length, air);
        CORE_ASSERT(each.pascals >= 0.0f);
        return spreadAround(each.hertz, strands.spread, each.pascals * each.pascals);
    }

    Octaves hearLeaves(const Leaves& leaves, const MovingAir& air)
    {
        constexpr float TURNED = 2.5e-8f; // The share of the wind's power that becomes sound
        constexpr float RUSTLE = 3200.0f; // Hertz, for leaves as large as these
        constexpr float USUAL = 0.06f;
        CORE_ASSERT(leaves.area >= 0.0f);
        if (!CORE_ASSERT(leaves.size > 0.0f))
        {
            return {};
        }
        const float speed = limitSpeed(air);
        const float touching = smooth(0.8f, 5.0f, speed); // They hang apart in light air
        const float power = TURNED * air.getPush() * speed * leaves.area * touching;
        const float squared = power * air.density * air.soundSpeed / (2.0f * TURN);
        return spreadAround(RUSTLE * std::sqrt(USUAL / leaves.size), 1.1f, squared);
    }

    AirTone hearGap(const Gap& gap, const MovingAir& air)
    {
        constexpr float ACROSS = 1.2f; // How much more it's pushed from outside, and pulled from inside, than the wind alone
        constexpr float WAVES = 0.43f; // In the jet, between the edge it leaves and the one it meets
        constexpr float UNEVEN = 0.03f; // Of the push that comes and goes with the swirls in the jet
        if (gap.width <= 0.0f || air.speed <= 0.0f || !CORE_ASSERT(gap.depth > 0.0f && gap.length > 0.0f))
        {
            return {};
        }
        const float jet = std::min(limitSpeed(air) * std::sqrt(ACROSS), air.soundSpeed);
        const float own = WAVES * jet / std::max(gap.depth, gap.width * 0.5f);
        float hertz = own;
        float ringing = 0.35f;
        if (gap.pipe > 0.0f)
        {
            // It's drawn to the nearest note of the space behind, and howls once it's close to one
            const float lowest = air.soundSpeed / (2.0f * gap.pipe);
            const float nearest = std::max(std::round(own / lowest), 1.0f) * lowest;
            const float off = std::abs(std::log2(own / nearest));
            const float drawn = std::exp(-off * off * 12.0f);
            hertz = own * std::pow(nearest / own, drawn);
            ringing = 0.06f + 1.2f * drawn;
        }
        const float push = 0.5f * air.density * jet * jet * gap.width * gap.length * UNEVEN;
        const float pascals = ringing * smooth(1.5f, 6.0f, jet) * hertz * push / (2.0f * air.soundSpeed);
        CORE_ASSERT(std::isfinite(pascals) && hertz > 0.0f);
        return { hertz, pascals, 0.06f };
    }

    Octaves hearEar(float facing, float ahead, const MovingAir& air)
    {
        constexpr float EAR = 0.05f; // Metres
        CORE_ASSERT(facing >= -1.01f && facing <= 1.01f);
        CORE_ASSERT(ahead >= -1.01f && ahead <= 1.01f);
        const float into = std::max(facing, 0.0f);
        const float away = std::max(-facing, 0.0f);
        // An ear turned to the wind roars most, the head shelters the other, and the back of the head both. Set so that 11
        // metres a second in the face is about as loud as cyclists measure.
        const float sides = 0.03f * into + 0.0075f * away + 0.018f * std::max(1.0f - facing * facing, 0.0f);
        const float uneven = sides * (1.0f + 0.4f * ahead);
        return fillWithSwirls(air.getPush() * uneven, EAR, air);
    }

    Octaves hearWalls(const MovingAir& air)
    {
        constexpr float WALL = 1.2f;
        constexpr float LET_THROUGH = 0.003f; // As loud as wind on a thin wooden wall from inside
        CORE_ASSERT(air.density > 0.0f);
        return fillWithSwirls(air.getPush() * LET_THROUGH, WALL, air);
    }

    float addUp(const Octaves& octaves)
    {
        float total = 0.0f;
        for (const float each : octaves)
        {
            CORE_ASSERT(each >= 0.0f);
            total += each;
        }
        return total;
    }

    float addUpHeard(const Octaves& octaves)
    {
        float total = 0.0f;
        for (std::size_t i = 0; i < OCTAVES; i++)
        {
            CORE_ASSERT(octaves[i] >= 0.0f);
            total += octaves[i] * HEARD[i];
        }
        return total;
    }

    float toDecibels(float squared)
    {
        constexpr float FAINTEST = 4e-10f; // What people can just hear
        CORE_ASSERT(squared >= 0.0f);
        return 10.0f * std::log10(std::max(squared, 1e-14f) / FAINTEST);
    }
}
