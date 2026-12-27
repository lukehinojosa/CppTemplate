#include "synth/Change.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <numeric>

#include "Filters.h"
#include "core/Assert.h"

namespace synth
{
    namespace
    {
        constexpr std::array LOUDER = { ChangeSetting{ "amount", "How much", "6 is twice as loud, and -6 is half", "%+.1f dB", -30.0f, 30.0f, 6.0f } };
        constexpr std::array FADE_IN = { ChangeSetting{ "from", "Starts at", "How loud it starts, where 0 is silence", "%.2f", 0.0f, 1.0f, 0.0f } };
        constexpr std::array FADE_OUT = { ChangeSetting{ "to", "Ends at", "How loud it ends, where 0 is silence", "%.2f", 0.0f, 1.0f, 0.0f } };
        constexpr std::array PITCH = { ChangeSetting{ "steps", "Piano keys", "Higher or deeper, by so many keys of a piano", "%+.1f", -24.0f, 24.0f, 4.0f } };
        constexpr std::array SPEED = { ChangeSetting{ "times", "How fast", "2 is twice as fast, and half as long", "%.2f times", 0.25f, 4.0f, 1.25f }, ChangeSetting{ "shifts", "Pitch goes with it", "As when a tape is played faster", nullptr, 0.0f, 1.0f, 0.0f } };
        constexpr std::array ECHO = { ChangeSetting{ "late", "How late", "Before it's heard again", "%.2f s", 0.03f, 1.0f, 0.18f }, ChangeSetting{ "loud", "How loud", "Each one, next to the one before", "%.2f times", 0.05f, 0.95f, 0.5f }, ChangeSetting{ "many", "How many", "Until it's gone", "%.0f", 1.0f, 12.0f, 4.0f } };
        constexpr std::array ROOM = { ChangeSetting{ "size", "How large", "From a cupboard to a cathedral", "%.2f", 0.0f, 1.0f, 0.5f }, ChangeSetting{ "wet", "How much", "Of the room is heard", "%.2f", 0.0f, 1.0f, 0.35f } };
        constexpr std::array TONE = { ChangeSetting{ "deep", "Deep", "More or less of what a drum has", "%+.1f dB", -24.0f, 24.0f, 6.0f }, ChangeSetting{ "bright", "Bright", "More or less of what a cymbal has", "%+.1f dB", -24.0f, 24.0f, 0.0f } };
        constexpr std::array MUFFLE = { ChangeSetting{ "amount", "How much", "From a thin curtain to deep under water", "%.2f", 0.0f, 1.0f, 0.6f } };
        constexpr std::array ROUGH = { ChangeSetting{ "amount", "How much", "From warm to torn apart", "%.2f", 0.0f, 1.0f, 0.4f } };
        constexpr std::array EVEN = { ChangeSetting{ "amount", "How much", "How close the quiet parts come to the loud ones", "%.2f", 0.0f, 1.0f, 0.5f } };
        constexpr std::array NOISE = { ChangeSetting{ "amount", "How much", "Too much makes what's left sound watery", "%.2f", 0.0f, 1.0f, 0.7f } };
        constexpr std::array LOOP = { ChangeSetting{ "over", "Blends over", "How much of its end goes into its start", "%.2f s", 0.01f, 5.0f, 0.3f } };
        constexpr std::array RADIO = { ChangeSetting{ "amount", "How old", "Or a phone, or a voice over a loudspeaker", "%.2f", 0.0f, 1.0f, 0.7f } };

        constexpr std::array ALL = {
            Change{ ChangeKind::LOUDER, "louder", "Louder", "Or quieter", ChangeLength::SAME, LOUDER },
            Change{ ChangeKind::FADE_IN, "fade-in", "Fade In", "Gets louder from its start to its end", ChangeLength::SAME, FADE_IN },
            Change{ ChangeKind::FADE_OUT, "fade-out", "Fade Out", "Gets quieter from its start to its end", ChangeLength::SAME, FADE_OUT },
            Change{ ChangeKind::PITCH, "pitch", "Pitch", "Higher or deeper, and just as long. For a giant or a mouse.", ChangeLength::SAME, PITCH },
            Change{ ChangeKind::SPEED, "speed", "Speed", "Faster or slower", ChangeLength::OWN, SPEED },
            Change{ ChangeKind::ECHO, "echo", "Echo", "Heard again and again, as between mountains", ChangeLength::RINGS, ECHO },
            Change{ ChangeKind::ROOM, "room", "Room", "As if it were inside something large. Games add the rooms of a level themselves, so leave it out for those.", ChangeLength::RINGS, ROOM },
            Change{ ChangeKind::TONE, "tone", "Deep and Bright", "More or less of the low and the high in it", ChangeLength::SAME, TONE },
            Change{ ChangeKind::MUFFLE, "muffle", "Muffle", "As from behind a door, or under water", ChangeLength::SAME, MUFFLE },
            Change{ ChangeKind::ROUGH, "rough", "Rougher", "For engines, monsters and hits", ChangeLength::SAME, ROUGH },
            Change{ ChangeKind::EVEN, "even", "Even Out", "Brings up what's quiet, so that all of it can be heard. Good for voices.", ChangeLength::SAME, EVEN },
            Change{ ChangeKind::NOISE, "noise", "Remove Noise", "Takes out hiss and hum. Choose a part that has a moment with nothing else in it.", ChangeLength::SAME, NOISE },
            Change{ ChangeKind::BACKWARDS, "backwards", "Backwards", "From its end to its start", ChangeLength::SAME, {} },
            Change{ ChangeKind::LOOP, "loop", "Make It Loop", "Blends its end into its start, so that it can go round and round without a click", ChangeLength::OWN, LOOP },
            Change{ ChangeKind::RADIO, "radio", "Old Radio", "Thin and a little broken", ChangeLength::SAME, RADIO },
        };

        float toTimes(float decibels)
        {
            return std::pow(10.0f, decibels / 20.0f);
        }

        void scale(Sides& sides, float times)
        {
            CORE_ASSERT(std::isfinite(times));
            for (std::vector<float>& side : sides)
            {
                std::transform(side.begin(), side.end(), side.begin(), [times](float sample) { return sample * times; });
            }
        }

        double findPower(const Sides& sides)
        {
            double sum = 0.0;
            std::size_t count = 0;
            for (const std::vector<float>& side : sides)
            {
                sum = std::accumulate(side.begin(), side.end(), sum, [](double total, float sample) { return total + (double)sample * sample; });
                count += side.size();
            }
            CORE_ASSERT(std::isfinite(sum) && sum >= 0.0);
            return count > 0 ? sum / (double)count : 0.0;
        }

        // From one loudness to another, gently at both ends
        void fade(Sides& sides, float from, float to)
        {
            CORE_ASSERT(from >= 0.0f && to >= 0.0f);
            CORE_ASSERT(!sides.empty());
            for (std::vector<float>& side : sides)
            {
                const float last = std::max((float)side.size() - 1.0f, 1.0f);
                for (std::size_t i = 0; i < side.size(); i++)
                {
                    const float x = (float)i / last;
                    side[i] *= from + (to - from) * x * x * (3.0f - 2.0f * x);
                }
            }
        }

        void echo(Sides& sides, int rate, float late, float loud, int many)
        {
            const std::size_t gap = std::max<std::size_t>((std::size_t)(late * (float)rate), 1);
            CORE_ASSERT(many > 0 && loud < 1.0f);
            CORE_ASSERT(rate > 0 && late > 0.0f);
            for (std::vector<float>& side : sides)
            {
                const std::vector<float> dry = side;
                side.resize(dry.size() + gap * (std::size_t)many, 0.0f);
                float level = loud;
                for (std::size_t each = 1; each <= (std::size_t)many; each++)
                {
                    for (std::size_t i = 0; i < dry.size(); i++)
                    {
                        side[i + gap * each] += dry[i] * level;
                    }
                    level *= loud;
                }
            }
        }

        // One of the paths that sound goes round a room by, losing some of its brightness each time
        void goRound(const std::vector<float>& in, std::vector<float>& out, std::size_t length, float kept)
        {
            constexpr float DULLING = 0.25f;
            std::vector<float> path(length, 0.0f);
            float dull = 0.0f;
            std::size_t place = 0;
            CORE_ASSERT(length > 0 && kept < 1.0f);
            CORE_ASSERT(out.size() >= in.size());
            for (std::size_t i = 0; i < out.size(); i++)
            {
                const float heard = path[place];
                dull = heard + (dull - heard) * DULLING;
                path[place] = (i < in.size() ? in[i] : 0.0f) + dull * kept;
                out[i] += heard;
                place = place + 1 < length ? place + 1 : 0;
            }
        }

        // Makes single echoes into many
        void scatter(std::vector<float>& samples, std::size_t length)
        {
            std::vector<float> path(length, 0.0f);
            std::size_t place = 0;
            CORE_ASSERT(length > 0);
            for (float& sample : samples)
            {
                const float heard = path[place];
                path[place] = sample + heard * 0.5f;
                sample = heard - sample;
                place = place + 1 < length ? place + 1 : 0;
            }
        }

        void addRoom(Sides& sides, int rate, float size, float wet)
        {
            constexpr std::array<int, 8> ROUND = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
            constexpr std::array<int, 4> SCATTER = { 556, 441, 341, 225 };
            constexpr float LEVEL = 0.12f;
            const float larger = 0.5f + size * 1.1f;
            const float seconds = 0.35f + size * size * 4.5f; // Until it can't be heard
            const std::size_t tail = (std::size_t)(seconds * (float)rate);
            for (std::size_t s = 0; s < sides.size(); s++)
            {
                std::vector<float>& side = sides[s];
                std::vector<float> heard(side.size() + tail, 0.0f);
                for (const int each : ROUND)
                {
                    const float length = (float)each / 44100.0f * larger + (float)s * 0.0005f; // A little different for each ear
                    goRound(side, heard, std::max<std::size_t>((std::size_t)(length * (float)rate), 1), std::pow(0.001f, length / seconds));
                }
                for (const int each : SCATTER)
                {
                    scatter(heard, std::max<std::size_t>((std::size_t)((float)each / 44100.0f * (float)rate), 1));
                }
                side.resize(heard.size(), 0.0f);
                for (std::size_t i = 0; i < side.size(); i++)
                {
                    const std::size_t left = side.size() - i;
                    side[i] += heard[i] * wet * LEVEL * (left < tail ? (float)left / (float)tail : 1.0f);
                }
            }
            CORE_ASSERT(!sides.empty() && std::isfinite(findPeak(sides)));
        }

        void shiftTone(Sides& sides, int rate, float deep, float bright)
        {
            constexpr double LOW = 220.0;
            constexpr double HIGH = 3500.0;
            const float low = (float)(1.0 - std::exp(-2.0 * std::numbers::pi * LOW / rate));
            const float high = (float)(1.0 - std::exp(-2.0 * std::numbers::pi * HIGH / rate));
            CORE_ASSERT(low > 0.0f && high > low);
            CORE_ASSERT(high < 1.0f);
            for (std::vector<float>& side : sides)
            {
                float under = 0.0f;
                float below = 0.0f;
                for (float& sample : side)
                {
                    under += (sample - under) * low;
                    below += (sample - below) * high;
                    sample += under * (toTimes(deep) - 1.0f) + (sample - below) * (toTimes(bright) - 1.0f);
                }
            }
        }

        // As loud as before, though its shape is another
        void roughen(Sides& sides, float amount)
        {
            const float peak = findPeak(sides);
            const float push = 1.0f + amount * amount * 40.0f;
            const double before = findPower(sides);
            if (peak <= 0.0f || !CORE_ASSERT(push >= 1.0f))
            {
                return;
            }
            for (std::vector<float>& side : sides)
            {
                std::transform(side.begin(), side.end(), side.begin(), [peak, push](float sample) { return peak * std::tanh(sample / peak * push); });
            }
            scale(sides, (float)std::sqrt(before / std::max(findPower(sides), 1e-12)));
        }

        void evenOut(Sides& sides, int rate, float amount)
        {
            const float peak = findPeak(sides);
            const float rises = 1.0f - std::exp(-1.0f / (0.004f * (float)rate));
            const float falls = 1.0f - std::exp(-1.0f / (0.12f * (float)rate));
            float level = peak;
            if (peak <= 0.0f || !CORE_ASSERT(!sides.empty()))
            {
                return;
            }
            for (std::size_t i = 0; i < sides.front().size(); i++)
            {
                float now = 0.0f;
                std::for_each(sides.begin(), sides.end(), [&now, i](const std::vector<float>& side) { now = std::max(now, std::abs(side[i])); });
                level += (now - level) * (now > level ? rises : falls);
                const float quiet = std::max(level / peak, 0.01f); // What's quieter still is left as noise
                const float times = std::pow(quiet, -amount * 0.8f);
                std::for_each(sides.begin(), sides.end(), [times, i](std::vector<float>& side) { side[i] *= times; });
            }
            scale(sides, peak / std::max(findPeak(sides), 1e-6f));
            CORE_ASSERT(std::isfinite(findPeak(sides)));
        }

        // What goes round is all but the blend at its end, which is heard under its start instead
        void blendEnds(Sides& sides, int rate, float over)
        {
            CORE_ASSERT(!sides.empty() && over > 0.0f);
            CORE_ASSERT(rate > 0);
            for (std::vector<float>& side : sides)
            {
                const std::size_t blend = std::min((std::size_t)(over * (float)rate), side.size() / 2);
                const std::size_t kept = side.size() - blend;
                for (std::size_t i = 0; i < blend; i++)
                {
                    const float x = (float)i / (float)blend * std::numbers::pi_v<float> * 0.5f;
                    side[i] = side[i] * std::sin(x) + side[kept + i] * std::cos(x);
                }
                side.resize(kept);
            }
        }

        void makeRadio(Sides& sides, int rate, float amount)
        {
            const Sides dry = sides;
            CORE_ASSERT(rate > 0);
            for (std::vector<float>& side : sides)
            {
                filters::steepHighpass(side, 150.0 + 350.0 * amount, rate);
                filters::steepLowpass(side, 6500.0 - 4000.0 * amount, rate);
            }
            roughen(sides, 0.2f + 0.4f * amount);
            const double before = findPower(dry);
            scale(sides, (float)std::sqrt(before / std::max(findPower(sides), 1e-12)));
            for (std::size_t s = 0; s < sides.size(); s++)
            {
                std::transform(sides[s].begin(), sides[s].end(), dry[s].begin(), sides[s].begin(), [amount](float old, float clean) { return clean + (old - clean) * std::min(amount * 3.0f, 1.0f); });
            }
            CORE_ASSERT(sides.size() == dry.size());
        }

        Sides shiftPitch(const Sides& sides, int rate, float steps)
        {
            const double times = std::pow(2.0, (double)steps / 12.0);
            const std::size_t count = sides.front().size();
            Sides out = stretch(sides, rate, times);
            for (std::vector<float>& side : out)
            {
                side = respeed(side, times);
                side.resize(count, 0.0f);
            }
            CORE_ASSERT(out.size() == sides.size());
            CORE_ASSERT(times > 0.0);
            return out;
        }

        Sides shiftSpeed(const Sides& sides, int rate, float times, bool shiftsPitch)
        {
            CORE_ASSERT(times > 0.0f);
            if (!shiftsPitch)
            {
                return stretch(sides, rate, 1.0 / (double)times);
            }
            Sides out = sides;
            std::for_each(out.begin(), out.end(), [times](std::vector<float>& side) { side = respeed(side, times); });
            CORE_ASSERT(out.size() == sides.size());
            return out;
        }
    }

    std::span<const Change> listChanges()
    {
        return ALL;
    }

    const Change* findChange(std::string_view name)
    {
        const auto it = std::find_if(ALL.begin(), ALL.end(), [name](const Change& change) { return change.name == name; });
        return it != ALL.end() ? &*it : nullptr;
    }

    std::vector<float> listUsual(const Change& change)
    {
        std::vector<float> values;
        values.reserve(change.settings.size());
        std::for_each(change.settings.begin(), change.settings.end(), [&values](const ChangeSetting& setting) { values.push_back(setting.usual); });
        return values;
    }

    float findPeak(const Sides& sides)
    {
        float peak = 0.0f;
        for (const std::vector<float>& side : sides)
        {
            peak = std::accumulate(side.begin(), side.end(), peak, [](float most, float sample) { return std::max(most, std::abs(sample)); });
        }
        return peak;
    }

    Sides applyChange(const Sides& sides, int rate, const Change& change, std::span<const float> values)
    {
        if (sides.empty() || sides.front().empty() || !CORE_ASSERT(rate > 0))
        {
            return sides;
        }
        std::array<float, 4> given{};
        CORE_ASSERT(change.settings.size() <= given.size());
        for (std::size_t i = 0; i < std::min(change.settings.size(), given.size()); i++)
        {
            const ChangeSetting& setting = change.settings[i];
            given[i] = i < values.size() && std::isfinite(values[i]) ? std::clamp(values[i], setting.low, setting.high) : setting.usual;
        }
        Sides out = sides;
        switch (change.kind)
        {
        case ChangeKind::LOUDER: scale(out, toTimes(given[0])); break;
        case ChangeKind::FADE_IN: fade(out, given[0], 1.0f); break;
        case ChangeKind::FADE_OUT: fade(out, 1.0f, given[0]); break;
        case ChangeKind::PITCH: out = shiftPitch(sides, rate, given[0]); break;
        case ChangeKind::SPEED: out = shiftSpeed(sides, rate, given[0], given[1] > 0.5f); break;
        case ChangeKind::ECHO: echo(out, rate, given[0], given[1], (int)std::lround(given[2])); break;
        case ChangeKind::ROOM: addRoom(out, rate, given[0], given[1]); break;
        case ChangeKind::TONE: shiftTone(out, rate, given[0], given[1]); break;
        case ChangeKind::MUFFLE: std::for_each(out.begin(), out.end(), [rate, &given](std::vector<float>& side) { filters::steepLowpass(side, 12000.0 * std::pow(2.0, -6.0 * given[0]), rate); }); break;
        case ChangeKind::ROUGH: roughen(out, given[0]); break;
        case ChangeKind::EVEN: evenOut(out, rate, given[0]); break;
        case ChangeKind::NOISE: out = removeNoise(sides, given[0]); break;
        case ChangeKind::BACKWARDS: std::for_each(out.begin(), out.end(), [](std::vector<float>& side) { std::reverse(side.begin(), side.end()); }); break;
        case ChangeKind::LOOP: blendEnds(out, rate, given[0]); break;
        case ChangeKind::RADIO: makeRadio(out, rate, given[0]); break;
        }
        CORE_ASSERT(change.length != ChangeLength::SAME || out.front().size() == sides.front().size());
        return out;
    }
}
