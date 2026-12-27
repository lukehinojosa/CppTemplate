#include "StarterSounds.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <functional>
#include <numbers>
#include <utility>

#include <core/Assert.h>
#include <synth/Finish.h>
#include <synth/Sound.h>

#include "Text.h"

namespace editor
{
    using synth::Sound;

    namespace
    {
        constexpr std::array ALL = {
            StarterSound{ "jump", "Jump", "Moving", "Up and away", -21.0f, false },
            StarterSound{ "land", "Land", "Moving", "Two feet on the ground", -19.0f, false },
            StarterSound{ "step", "Footstep", "Moving", "One of them. Make a few that differ with Another Like It.", -25.0f, false },
            StarterSound{ "dash", "Dash", "Moving", "Rushes past", -22.0f, false },
            StarterSound{ "splash", "Splash", "Moving", "Into the water", -20.0f, false },
            StarterSound{ "swing", "Swing", "Fighting", "A sword or a stick through the air", -23.0f, false },
            StarterSound{ "hit", "Hit", "Fighting", "Something heavy gets there", -17.0f, false },
            StarterSound{ "laser", "Laser", "Fighting", "Pew", -21.0f, false },
            StarterSound{ "explosion", "Explosion", "Fighting", "And what falls down afterwards", -15.0f, false },
            StarterSound{ "hurt", "Hurt", "Fighting", "Someone lost some health", -20.0f, false },
            StarterSound{ "block", "Block", "Fighting", "Metal on metal", -19.0f, false },
            StarterSound{ "coin", "Coin", "Finding", "Two bright notes", -22.0f, false },
            StarterSound{ "pickup", "Pick Up", "Finding", "Into the bag", -23.0f, false },
            StarterSound{ "power-up", "Power Up", "Finding", "Stronger than before", -20.0f, false },
            StarterSound{ "keys", "Keys", "Finding", "A bunch of them", -25.0f, false },
            StarterSound{ "won", "Level Won", "Finding", "A few bars of brass", -19.0f, false },
            StarterSound{ "click", "Click", "Menus", "A small button", -27.0f, false },
            StarterSound{ "choose", "Choose", "Menus", "Yes", -24.0f, false },
            StarterSound{ "back", "Go Back", "Menus", "Never mind", -25.0f, false },
            StarterSound{ "wrong", "Wrong", "Menus", "That can't be done", -22.0f, false },
            StarterSound{ "message", "Message", "Menus", "Something to read", -23.0f, false },
            StarterSound{ "wind", "Wind", "Places", "Blows on and on", -27.0f, true },
            StarterSound{ "rain", "Rain", "Places", "On leaves and puddles", -27.0f, true },
            StarterSound{ "fire", "Fire", "Places", "Crackles", -25.0f, true },
            StarterSound{ "machine", "Machine", "Places", "Hums and thumps", -24.0f, true },
            StarterSound{ "door", "Door", "Places", "Falls shut", -19.0f, false },
            StarterSound{ "alarm", "Alarm", "Places", "Everybody out", -21.0f, true },
        };

        // Gives every number of a recipe as it's wanted this time
        class Maker
        {
        public:
            explicit Maker(const SoundWay& way) : mWay(way), mSeed(way.seed * 7919 + 17) {}

            float hz(float usual)
            {
                return usual * std::pow(2.0f, mWay.steps / 12.0f) * vary(0.16f);
            }
            float seconds(float usual)
            {
                return std::clamp(usual * mWay.length * vary(0.2f), 0.01f, 20.0f);
            }
            std::uint32_t next()
            {
                (void)synth::nextNoise(mSeed);
                return mSeed;
            }
            // From 0 to 1, and always the same for the same one
            float any() { return std::clamp(synth::nextNoise(mSeed) * 0.5f + 0.5f, 0.0f, 1.0f); }

        private:
            // The usual one is just as it was made
            float vary(float most) { return mWay.seed == 0 ? 1.0f : 1.0f + synth::nextNoise(mSeed) * most; }

            SoundWay mWay;
            std::uint32_t mSeed;
        };

        using Recipe = std::function<Sound(Maker& make)>;

        // Many small ones, each somewhere in it
        Sound scatter(Maker& make, float seconds, int count, float loudness, const std::function<Sound(Maker& make)>& one)
        {
            Sound all(seconds);
            CORE_ASSERT(seconds > 0.0f && count < 10000);
            for (int i = 0; i < count; i++)
            {
                const float at = make.any() * seconds * 0.97f;
                const float level = make.any();
                all.add(one(make), at, loudness * level * level);
            }
            return all.fit(seconds);
        }

        Sound makeNotes(Maker& make, std::initializer_list<const char*> names, float gap, float length, float ratio)
        {
            Sound all;
            float at = 0.0f;
            const float shift = make.hz(1.0f);
            CORE_ASSERT(names.size() > 0);
            for (const char* pName : names)
            {
                all.add(synth::bell(synth::noteFrequency(pName) * shift, length, ratio).shape([length](float t) { return std::clamp((length - t) / (length * 0.4f), 0.0f, 1.0f); }), at);
                at += gap;
            }
            return all;
        }

        Sound makeJump(Maker& make)
        {
            const float seconds = make.seconds(0.24f);
            const float from = make.hz(250.0f);
            Sound sound = synth::pulse(seconds, synth::glide(seconds, from, from * 2.6f), 0.35f).lowpass(3800.0f);
            return sound.add(synth::sine(seconds, synth::glide(seconds, from, from * 2.6f)), 0.0f, 0.8f).shape(synth::decay(seconds * 0.45f));
        }

        Sound makeLand(Maker& make)
        {
            const float seconds = make.seconds(0.3f);
            const float low = make.hz(70.0f);
            Sound sound = synth::impact(seconds, low * 3.1f, low, seconds * 0.23f, 0.03f, 350.0f, 2000.0f, make.next());
            return sound.add(synth::noise(seconds, make.next()).lowpass(700.0f).shape(synth::decay(seconds * 0.2f)), 0.0f, 0.35f);
        }

        Sound makeStep(Maker& make)
        {
            const float seconds = make.seconds(0.17f);
            const float low = make.hz(85.0f);
            Sound sound = synth::impact(seconds, low * 2.0f, low, seconds * 0.2f, 0.018f, 500.0f, 3000.0f, make.next());
            return sound.add(synth::noise(seconds, make.next()).band(900.0f, 5000.0f).shape(synth::decay(seconds * 0.22f, 0.01f)), 0.02f, 0.3f);
        }

        Sound makeDash(Maker& make)
        {
            return synth::whoosh(make.seconds(0.34f), make.hz(450.0f), make.hz(2300.0f), 0.35f, make.next());
        }

        Sound makeSplash(Maker& make)
        {
            const float seconds = make.seconds(0.8f);
            Sound sound = synth::noise(seconds, make.next()).sweep(synth::fall(make.hz(2600.0f), make.hz(700.0f), seconds * 0.2f)).shape(synth::decay(seconds * 0.24f, 0.012f));
            const Recipe drop = [](Maker& each) { return synth::sine(0.09f, synth::glide(0.09f, each.hz(500.0f + 700.0f * each.any()), each.hz(1500.0f))).shape(synth::decay(0.03f)); };
            return sound.add(scatter(make, seconds * 0.8f, 16, 0.35f, drop), seconds * 0.12f);
        }

        Sound makeSwing(Maker& make)
        {
            return synth::whoosh(make.seconds(0.24f), make.hz(700.0f), make.hz(1900.0f), 0.55f, make.next());
        }

        Sound makeHit(Maker& make)
        {
            const float seconds = make.seconds(0.28f);
            const float low = make.hz(58.0f);
            Sound sound = synth::impact(seconds, low * 5.5f, low, seconds * 0.24f, 0.045f, 600.0f, 4200.0f, make.next());
            return sound.drive(1.8f);
        }

        Sound makeLaser(Maker& make)
        {
            const float seconds = make.seconds(0.3f);
            const float low = make.hz(170.0f);
            const synth::Curve pitch = synth::fall(low * 11.0f, low, seconds * 0.27f);
            Sound sound = synth::pulse(seconds, pitch, 0.25f).lowpass(6500.0f);
            return sound.add(synth::sine(seconds, pitch), 0.0f, 0.6f).shape(synth::decay(seconds * 0.4f));
        }

        Sound makeExplosion(Maker& make)
        {
            const float seconds = make.seconds(2.0f);
            const float low = make.hz(42.0f);
            Sound sound = synth::noise(seconds, make.next()).sweepLow(synth::fall(make.hz(5200.0f), make.hz(260.0f), seconds * 0.2f), 0.1f).gain(2.4f).shape(synth::decay(seconds * 0.2f, 0.004f));
            sound.add(synth::sine(seconds * 0.6f, synth::fall(low * 3.0f, low, 0.12f)).shape(synth::decay(seconds * 0.16f)), 0.0f, 0.5f).drive(2.2f);
            const Recipe stone = [](Maker& each) { return synth::noise(0.07f, each.next()).band(300.0f, 1500.0f + 2000.0f * each.any()).shape(synth::decay(0.018f)); };
            return sound.add(scatter(make, seconds * 0.6f, 22, 0.3f, stone).shape([seconds](float t) { return 1.0f - t / (seconds * 0.6f); }), seconds * 0.25f);
        }

        Sound makeHurt(Maker& make)
        {
            const float seconds = make.seconds(0.28f);
            const float from = make.hz(430.0f);
            const synth::Curve pitch = [seconds, from](float t) { return from * (1.0f - 0.55f * t / seconds) * (1.0f + 0.05f * std::sin(t * 190.0f)); };
            Sound sound = synth::pulse(seconds, pitch, 0.4f).lowpass(2600.0f).shape(synth::decay(seconds * 0.4f, 0.006f));
            return sound.add(synth::noise(0.06f, make.next()).band(700.0f, 3000.0f).shape(synth::decay(0.02f)), 0.0f, 0.5f);
        }

        Sound makeBlock(Maker& make)
        {
            const float seconds = make.seconds(0.7f);
            const float ring = make.hz(1150.0f);
            Sound sound = synth::fm(seconds, ring, 1.414f, [](float t) { return 3.0f * std::exp(-t * 14.0f); }).shape(synth::decay(seconds * 0.2f, 0.001f));
            sound.add(synth::sine(seconds, ring * 2.76f).shape(synth::decay(seconds * 0.1f, 0.001f)), 0.0f, 0.35f);
            return sound.add(synth::noise(0.05f, make.next()).highpass(1800.0f).shape(synth::decay(0.012f, 0.001f)), 0.0f, 0.8f);
        }

        Sound makePickup(Maker& make)
        {
            const float seconds = make.seconds(0.12f);
            const float from = make.hz(520.0f);
            Sound sound = synth::triangle(seconds, synth::glide(seconds, from, from * 1.5f)).shape(synth::decay(seconds * 0.5f));
            return sound.add(synth::triangle(seconds * 1.4f, synth::glide(seconds, from * 1.5f, from * 2.2f)).shape(synth::decay(seconds * 0.5f)), seconds * 0.55f);
        }

        Sound makeKeys(Maker& make)
        {
            const Recipe one = [](Maker& each) { return synth::fm(0.16f, each.hz(3000.0f + 2600.0f * each.any()), 1.73f, 1.4f).shape(synth::decay(0.03f, 0.001f)); };
            return scatter(make, make.seconds(0.6f), 14, 1.0f, one);
        }

        Sound makeClick(Maker& make)
        {
            const float high = make.hz(1500.0f);
            Sound sound = synth::sine(make.seconds(0.05f), synth::fall(high, high * 0.5f, 0.01f)).shape(synth::decay(0.012f, 0.001f));
            return sound.add(synth::noise(0.02f, make.next()).band(1500.0f, 5000.0f).shape(synth::decay(0.004f, 0.0005f)), 0.0f, 0.4f);
        }

        Sound makeWrong(Maker& make)
        {
            const float seconds = make.seconds(0.13f);
            const float low = make.hz(150.0f);
            const Sound one = synth::pulse(seconds, low, 0.5f).lowpass(1500.0f).shape([seconds](float t) { return std::min({ t / 0.005f, (seconds - t) / 0.02f, 1.0f }); });
            Sound sound = one;
            return sound.add(one, seconds * 1.35f);
        }

        Sound makeDoor(Maker& make)
        {
            const float low = make.hz(62.0f);
            const float seconds = make.seconds(0.6f);
            Sound sound = synth::impact(0.06f, 900.0f, 500.0f, 0.01f, 0.01f, 1500.0f, 4500.0f, make.next()).gain(0.35f);
            sound.add(synth::impact(seconds, low * 3.4f, low, seconds * 0.16f, 0.05f, 250.0f, 1700.0f, make.next()), 0.07f);
            return sound.add(synth::noise(seconds, make.next()).lowpass(420.0f).shape(synth::decay(seconds * 0.2f, 0.01f)), 0.08f, 0.5f);
        }

        // Somewhere between -1 and 1, never the same for long
        float wander(float t, float speed)
        {
            return 0.5f * std::sin(t * speed) + 0.3f * std::sin(t * speed * 2.37f + 1.0f) + 0.2f * std::sin(t * speed * 4.1f + 2.0f);
        }

        Sound makeWind(Maker& make)
        {
            const float seconds = make.seconds(6.0f);
            const float middle = make.hz(420.0f);
            const float phase = make.any() * 6.0f;
            Sound sound = synth::noise(seconds, make.next()).sweep([middle, phase](float t) { return middle * (1.0f + 0.5f * wander(t + phase, 1.4f)); });
            return sound.shape([phase](float t) { return 0.7f + 0.3f * wander(t + phase + 0.4f, 1.4f); });
        }

        Sound makeRain(Maker& make)
        {
            const float seconds = make.seconds(4.0f);
            Sound sound = synth::noise(seconds, make.next()).band(make.hz(900.0f), 9000.0f).gain(0.16f);
            const Recipe drop = [](Maker& each) { return synth::sine(0.03f, each.hz(1400.0f + 3000.0f * each.any())).shape(synth::decay(0.006f, 0.001f)); };
            return sound.add(scatter(make, seconds, (int)(seconds * 70.0f), 0.55f, drop));
        }

        Sound makeFire(Maker& make)
        {
            const float seconds = make.seconds(4.0f);
            Sound sound = synth::noise(seconds, make.next()).band(make.hz(70.0f), make.hz(480.0f)).shape([](float t) { return 0.35f + 0.1f * wander(t, 5.0f); });
            const Recipe crack = [](Maker& each) { return synth::noise(0.03f, each.next()).band(900.0f, 3000.0f + 5000.0f * each.any()).shape(synth::decay(0.003f + 0.006f * each.any(), 0.0005f)); };
            return sound.add(scatter(make, seconds, (int)(seconds * 16.0f), 1.0f, crack));
        }

        // Ends where it started, so it needs no blending
        Sound makeMachine(Maker& make)
        {
            constexpr int THUMPS = 4;
            const float gap = make.seconds(0.4f);
            const float seconds = gap * (float)THUMPS;
            const float hum = std::round(make.hz(55.0f) * seconds) / seconds;
            Sound sound = synth::pulse(seconds, hum, 0.3f).lowpass(340.0f).gain(0.5f);
            sound.add(synth::sine(seconds, hum * 2.0f), 0.0f, 0.25f);
            const Sound thump = synth::impact(gap * 0.8f, hum * 3.0f, hum, 0.05f, 0.03f, 300.0f, 1800.0f, make.next());
            for (int i = 0; i < THUMPS; i++)
            {
                sound.add(thump, gap * ((float)i + 0.1f), i % 2 == 0 ? 0.8f : 0.5f);
            }
            CORE_ASSERT(seconds > 0.0f);
            return sound.fit(seconds);
        }

        Sound makeAlarm(Maker& make)
        {
            const float half = make.seconds(0.4f);
            const float high = make.hz(880.0f);
            Sound sound = synth::pulse(half, high, 0.4f).lowpass(4200.0f).shape([half](float t) { return std::min({ t / 0.01f, (half - t) / 0.01f, 1.0f }); });
            return sound.add(synth::pulse(half, high * 0.75f, 0.4f).lowpass(4200.0f).shape([half](float t) { return std::min({ t / 0.01f, (half - t) / 0.01f, 1.0f }); }), half);
        }

        Recipe findRecipe(std::string_view name)
        {
            static const std::vector<std::pair<std::string_view, Recipe>> RECIPES = {
                { "jump", makeJump }, { "land", makeLand }, { "step", makeStep }, { "dash", makeDash }, { "splash", makeSplash },
                { "swing", makeSwing }, { "hit", makeHit }, { "laser", makeLaser }, { "explosion", makeExplosion }, { "hurt", makeHurt }, { "block", makeBlock },
                { "coin", [](Maker& make) { return makeNotes(make, { "B5", "E6" }, make.seconds(0.07f), make.seconds(0.4f), 2.0f); } },
                { "pickup", makePickup },
                { "power-up", [](Maker& make) { return makeNotes(make, { "C5", "E5", "G5", "C6", "E6", "G6" }, make.seconds(0.07f), make.seconds(0.4f), 1.0f); } },
                { "keys", makeKeys },
                { "won", [](Maker& make) { return synth::jingle(make.seconds(0.11f), "G4:1 C5:1 E5:1 G5:2 E5:1 G5:4", "C3:3 G2:3 C3:4", 0.5f); } },
                { "click", makeClick },
                { "choose", [](Maker& make) { return makeNotes(make, { "E5", "B5" }, make.seconds(0.05f), make.seconds(0.24f), 1.5f); } },
                { "back", [](Maker& make) { return makeNotes(make, { "B4", "E4" }, make.seconds(0.06f), make.seconds(0.24f), 1.5f); } },
                { "wrong", makeWrong },
                { "message", [](Maker& make) { return makeNotes(make, { "G5", "C6", "G5" }, make.seconds(0.11f), make.seconds(0.6f), 2.0f); } },
                { "wind", makeWind }, { "rain", makeRain }, { "fire", makeFire }, { "machine", makeMachine }, { "door", makeDoor }, { "alarm", makeAlarm },
            };
            const auto it = std::find_if(RECIPES.begin(), RECIPES.end(), [name](const std::pair<std::string_view, Recipe>& each) { return each.first == name; });
            CORE_ASSERT(RECIPES.size() == ALL.size());
            return CORE_ASSERT(it != RECIPES.end()) ? it->second : RECIPES.front().second;
        }

        // Ends once it can't be heard any more, and never with a click
        void endSoftly(std::vector<float>& samples)
        {
            constexpr float UNHEARD = 0.002f; // Of its loudest
            constexpr float LOUD = 0.05f;
            constexpr std::size_t SOFT = 480;
            const float peak = synth::findPeak({ samples });
            const float least = peak * UNHEARD;
            const auto last = std::find_if(samples.rbegin(), samples.rend(), [least](float sample) { return std::abs(sample) > least; });
            samples.resize(std::min(samples.size(), (std::size_t)(samples.rend() - last) + SOFT));
            const std::size_t end = samples.size() - std::min(samples.size(), 3 * SOFT);
            const bool isCutShort = std::any_of(samples.begin() + (std::ptrdiff_t)end, samples.end(), [peak](float sample) { return std::abs(sample) > peak * LOUD; });
            CORE_ASSERT(std::isfinite(peak));
            const std::size_t soft = std::min(samples.size(), isCutShort ? std::max(SOFT, samples.size() / 5) : SOFT);
            for (std::size_t i = 0; i < soft; i++)
            {
                samples[samples.size() - 1 - i] *= (float)i / (float)soft;
            }
            CORE_ASSERT(!samples.empty());
        }

        // Each sample held for a while, as old machines did
        void hold(std::vector<float>& samples, float amount)
        {
            const std::size_t length = 1 + (std::size_t)std::lround(amount * 11.0f);
            CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
            for (std::size_t i = 0; i < samples.size(); i++)
            {
                samples[i] = samples[i - i % length];
            }
        }
    }

    std::span<const StarterSound> listStarterSounds()
    {
        return ALL;
    }

    const StarterSound* findStarterSound(std::string_view name)
    {
        const auto it = std::find_if(ALL.begin(), ALL.end(), [name](const StarterSound& starter) { return starter.name == name || starter.pLabel == name; });
        return it != ALL.end() ? &*it : nullptr;
    }

    synth::Sides makeStarter(const StarterSound& starter, const SoundWay& way)
    {
        constexpr float BLEND = 0.6f; // Seconds
        Maker maker({ std::clamp(way.steps, -36.0f, 36.0f), std::clamp(way.length, 0.1f, 5.0f), std::clamp(way.bright, -1.0f, 1.0f), std::clamp(way.crunchy, 0.0f, 1.0f), way.seed });
        Sound sound = findRecipe(starter.name)(maker);
        if (!CORE_ASSERT(!sound.samples.empty()))
        {
            return { std::vector<float>(1, 0.0f) };
        }
        way.crunchy > 0.0f ? hold(sound.samples, std::clamp(way.crunchy, 0.0f, 1.0f)) : void();
        synth::Sides sides = { std::move(sound.samples) };
        const auto use = [&sides](const char* pName, std::initializer_list<float> values) { sides = synth::applyChange(sides, synth::RATE, *synth::findChange(pName), std::span<const float>(values.begin(), values.size())); };
        way.crunchy > 0.0f ? use("rough", { way.crunchy * 0.5f }) : void();
        way.bright != 0.0f ? use("tone", { way.bright * -5.0f, way.bright * 14.0f }) : void();
        if (!starter.isLasting)
        {
            sound.samples = std::move(sides.front());
            endSoftly(sound.samples);
            return { synth::finish(std::move(sound), synth::Style::CLEAN, starter.loudness, synth::RATE) };
        }
        const bool isEven = starter.name == "machine" || starter.name == "alarm";
        isEven ? void() : use("loop", { std::min(BLEND, (float)sides.front().size() / (float)synth::RATE * 0.25f) });
        const float level = std::pow(10.0f, (starter.loudness - synth::loudness(sides.front(), synth::RATE)) / 20.0f);
        std::for_each(sides.front().begin(), sides.front().end(), [level](float& sample) { sample *= level; });
        synth::limit(sides.front());
        CORE_ASSERT(!sides.front().empty());
        return sides;
    }
}
