#include "synth/Colour.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>

#include "core/Assert.h"

namespace synth
{
    namespace
    {
        using Bins = std::vector<std::complex<float>>;

        constexpr std::size_t SIZE = 4096;
        constexpr std::size_t HOP = SIZE / 4;
        constexpr float LOWEST = 40.0f;
        constexpr float HIGHEST = 16000.0f;
        constexpr float LEAST = -50.0f; // Decibels a slice may be lowered

        const Bins& turns()
        {
            static const Bins all = []
            {
                Bins made(SIZE / 2);
                for (std::size_t i = 0; i < made.size(); i++)
                {
                    made[i] = std::polar(1.0f, -2.0f * std::numbers::pi_v<float> * (float)i / (float)SIZE);
                }
                return made;
            }();
            return all;
        }

        // Splits a stretch of sound into its pitches
        void split(Bins& bins)
        {
            CORE_ASSERT(bins.size() == SIZE);
            for (std::size_t i = 1, j = 0; i < SIZE; i++)
            {
                std::size_t bit = SIZE >> 1;
                for (; (j & bit) != 0; bit >>= 1)
                {
                    j ^= bit;
                }
                j ^= bit;
                if (i < j)
                {
                    std::swap(bins[i], bins[j]);
                }
            }
            const Bins& turn = turns();
            CORE_ASSERT(turn.size() == SIZE / 2);
            for (std::size_t length = 2; length <= SIZE; length *= 2)
            {
                for (std::size_t from = 0; from < SIZE; from += length)
                {
                    for (std::size_t i = 0; i < length / 2; i++)
                    {
                        const std::complex<float> even = bins[from + i];
                        const std::complex<float> odd = bins[from + i + length / 2] * turn[i * (SIZE / length)];
                        bins[from + i] = even + odd;
                        bins[from + i + length / 2] = even - odd;
                    }
                }
            }
        }

        void join(Bins& bins)
        {
            CORE_ASSERT(bins.size() == SIZE);
            for (std::complex<float>& bin : bins)
            {
                bin = std::conj(bin);
            }
            split(bins);
            for (std::complex<float>& bin : bins)
            {
                bin = std::conj(bin) / (float)SIZE;
            }
        }

        // Which slice a bin is in, with how far through it
        float placeOf(std::size_t bin)
        {
            const float pitch = std::max((float)bin * (float)RATE / (float)SIZE, 1.0f);
            const float place = std::log(pitch / LOWEST) / std::log(HIGHEST / LOWEST) * (float)COLOUR_SLICES;
            CORE_ASSERT(std::isfinite(place));
            return place;
        }

        const std::vector<float>& places()
        {
            static const std::vector<float> all = []
            {
                std::vector<float> made(SIZE / 2 + 1);
                for (std::size_t i = 0; i < made.size(); i++)
                {
                    made[i] = placeOf(i);
                }
                return made;
            }();
            return all;
        }

        float windowAt(std::size_t i)
        {
            const float turn = std::sin(std::numbers::pi_v<float> * ((float)i + 0.5f) / (float)SIZE);
            return turn * turn;
        }

        // The left goes in one half of each number and the right in the other, so one pass does both
        Bins cut(const Stereo& sound, std::size_t at)
        {
            Bins bins(SIZE);
            for (std::size_t i = 0; i < SIZE; i++)
            {
                const std::size_t place = at + i;
                const bool isInside = place >= SIZE && place - SIZE < sound.left.samples.size();
                if (isInside)
                {
                    bins[i] = std::complex<float>(sound.left.samples[place - SIZE], sound.right.samples[place - SIZE]) * windowAt(i);
                }
            }
            split(bins);
            CORE_ASSERT(bins.size() == SIZE);
            return bins;
        }

        void addPower(const Bins& bins, Colour& power)
        {
            CORE_ASSERT(bins.size() == SIZE);
            const std::vector<float>& all = places();
            CORE_ASSERT(all.size() == SIZE / 2 + 1);
            for (std::size_t i = 1; i <= SIZE / 2; i++)
            {
                // The deepest slices are narrower than a bin, so each bin is shared between its neighbours
                const float centre = all[i] - 0.5f;
                const int low = (int)std::floor(centre);
                const float amount = std::norm(bins[i]) + std::norm(bins[(SIZE - i) % SIZE]);
                for (const int slice : { low, low + 1 })
                {
                    if (slice >= 0 && slice < (int)COLOUR_SLICES)
                    {
                        power[(std::size_t)slice] += amount * (slice == low ? 1.0f - (centre - (float)low) : centre - (float)low);
                    }
                }
            }
        }

        Colour toShares(const Colour& power)
        {
            float sum = 1e-12f;
            for (const float amount : power)
            {
                sum += amount;
            }
            CORE_ASSERT(std::isfinite(sum));
            Colour shares = {};
            for (std::size_t i = 0; i < shares.size(); i++)
            {
                shares[i] = 10.0f * std::log10(power[i] / sum + 1e-8f);
            }
            return shares;
        }

        float between(const Colour& colour, float place)
        {
            const float held = std::clamp(place - 0.5f, 0.0f, (float)COLOUR_SLICES - 1.001f);
            const std::size_t low = (std::size_t)held;
            CORE_ASSERT(low + 1 < COLOUR_SLICES);
            return std::lerp(colour[low], colour[low + 1], held - (float)low);
        }

        std::size_t countCuts(std::size_t length)
        {
            CORE_ASSERT(length > 0);
            return (length + SIZE + HOP - 1) / HOP;
        }

        // What to add to each slice at each moment
        std::vector<Colour> findChanges(const Stereo& sound, std::size_t cuts, const std::vector<Colour>& wanted, float most)
        {
            CORE_ASSERT(cuts > 0);
            std::vector<Colour> changes(wanted.size());
            for (std::size_t m = 0; m < wanted.size(); m++)
            {
                Colour power = {};
                const std::size_t from = m * cuts / wanted.size();
                const std::size_t to = std::max((m + 1) * cuts / wanted.size(), from + 1);
                // Long moments are looked at now and then, as they don't change much
                const std::size_t skip = std::max<std::size_t>((to - from) / 120, 1);
                for (std::size_t c = from; c < std::min(to, cuts); c += skip)
                {
                    addPower(cut(sound, c * HOP), power);
                }
                const Colour now = toShares(power);
                for (std::size_t i = 0; i < COLOUR_SLICES; i++)
                {
                    changes[m][i] = std::clamp(wanted[m][i] - now[i], LEAST, most);
                }
            }
            CORE_ASSERT(changes.size() == wanted.size());
            return changes;
        }

        Colour changeAt(const std::vector<Colour>& changes, float place)
        {
            CORE_ASSERT(!changes.empty());
            const float held = std::clamp(place * (float)changes.size() - 0.5f, 0.0f, (float)(changes.size() - 1));
            const std::size_t before = (std::size_t)held;
            const std::size_t after = std::min(before + 1, changes.size() - 1);
            Colour change = {};
            for (std::size_t i = 0; i < COLOUR_SLICES; i++)
            {
                change[i] = std::lerp(changes[before][i], changes[after][i], held - (float)before);
            }
            return change;
        }

        void leanOn(Bins& bins, const Colour& change)
        {
            CORE_ASSERT(bins.size() == SIZE);
            const std::vector<float>& all = places();
            for (std::size_t i = 0; i <= SIZE / 2; i++)
            {
                const float level = std::pow(10.0f, between(change, all[i]) / 20.0f);
                bins[i] *= level;
                if (i > 0 && i < SIZE / 2)
                {
                    bins[SIZE - i] *= level;
                }
            }
            CORE_ASSERT(std::isfinite(bins[0].real()));
        }
    }

    Stereo& colourLike(Stereo& sound, const std::vector<Colour>& wanted, float most)
    {
        if (!CORE_ASSERT(!wanted.empty()) || !CORE_ASSERT(sound.seconds() > 0.0f))
        {
            return sound;
        }
        const std::size_t length = std::max(sound.left.samples.size(), sound.right.samples.size());
        sound.left.samples.resize(length);
        sound.right.samples.resize(length);
        const std::size_t cuts = countCuts(length);
        const std::vector<Colour> changes = findChanges(sound, cuts, wanted, most);
        Stereo made(sound.seconds());
        made.left.samples.assign(length, 0.0f);
        made.right.samples.assign(length, 0.0f);
        for (std::size_t c = 0; c < cuts; c++)
        {
            Bins bins = cut(sound, c * HOP);
            leanOn(bins, changeAt(changes, (float)c / (float)cuts));
            join(bins);
            for (std::size_t i = 0; i < SIZE; i++)
            {
                const std::size_t place = c * HOP + i;
                if (place >= SIZE && place - SIZE < length)
                {
                    // Four overlapping windows add up to two
                    made.left.samples[place - SIZE] += bins[i].real() * 0.5f;
                    made.right.samples[place - SIZE] += bins[i].imag() * 0.5f;
                }
            }
        }
        sound = made;
        return sound;
    }
}
