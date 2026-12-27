#include "music/Sounds.h"

#include <array>
#include <cmath>
#include <map>
#include <mutex>
#include <utility>

#include <core/Assert.h>
#include <synth/Sound.h>

namespace music
{
    namespace
    {
        using synth::Sound;

        constexpr int HATS = 1; // Those that stop each other
        static_assert(synth::RATE == RATE);

        struct KitStyle
        {
            float deep = 1.0f; // How low they are, with 1 as a usual kit
            float longer = 1.0f;
            float dirt = 1.0f;
            bool isMachine = false;
        };

        Sound makeKick(const KitStyle& style)
        {
            const float length = (style.isMachine ? 0.85f : 0.4f) * style.longer;
            const float fades = (style.isMachine ? 0.24f : 0.095f) * style.longer;
            CORE_ASSERT(length > 0.0f);
            Sound kick = synth::sine(length, synth::fall(190.0f / style.deep, 47.0f / style.deep, style.isMachine ? 0.035f : 0.026f)).shape(synth::decay(fades, 0.001f));
            kick.add(synth::noise(0.02f, 3).band(1800.0f, 6500.0f).shape(synth::decay(0.004f, 0.0005f)), 0.0f, style.isMachine ? 0.25f : 0.7f);
            CORE_ASSERT(!kick.samples.empty());
            return kick.drive(1.7f * style.dirt);
        }

        Sound makeSnare(const KitStyle& style)
        {
            const float rattle = (style.isMachine ? 0.085f : 0.07f) * style.longer;
            CORE_ASSERT(rattle > 0.0f);
            Sound snare = synth::noise(0.35f * style.longer, 11).band(style.isMachine ? 1500.0f : 900.0f, 8500.0f).shape(synth::decay(rattle, 0.001f)).gain(1.5f);
            snare.add(synth::sine(0.3f * style.longer, synth::fall(290.0f / style.deep, 185.0f / style.deep, 0.018f)).shape(synth::decay(0.055f * style.longer, 0.001f)), 0.0f, 0.9f);
            snare.add(synth::sine(0.2f, synth::fall(480.0f / style.deep, 330.0f / style.deep, 0.012f)).shape(synth::decay(0.025f, 0.001f)), 0.0f, 0.4f);
            CORE_ASSERT(!snare.samples.empty());
            return snare.drive(1.1f * style.dirt);
        }

        // Several hands that aren't quite together
        Sound makeClap(const KitStyle& style)
        {
            constexpr std::array<float, 4> HANDS = { 0.0f, 0.011f, 0.021f, 0.03f };
            Sound clap = synth::noise(0.35f, 21).band(900.0f, 3600.0f).shape(synth::decay(0.001f, 0.0005f));
            CORE_ASSERT(!clap.samples.empty());
            for (std::size_t i = 0; i < HANDS.size(); i++)
            {
                const bool isLast = i + 1 == HANDS.size();
                clap.add(synth::noise(0.3f, 22 + (std::uint32_t)i).band(900.0f, 3600.0f).shape(synth::decay(isLast ? 0.07f * style.longer : 0.006f, 0.0005f)), HANDS[i], isLast ? 1.4f : 1.2f);
            }
            CORE_ASSERT(style.dirt > 0.0f);
            return clap.drive(1.2f);
        }

        // Metal rings at many heights that don't fit together, which is what tells a cymbal from hiss
        Sound makeMetal(float seconds, float fades, float low, float high, float ring, std::uint32_t seed)
        {
            constexpr std::array<float, 6> RINGS = { 2.0f, 3.0f, 4.16f, 5.43f, 6.79f, 8.21f };
            CORE_ASSERT(seconds > 0.0f && fades > 0.0f);
            CORE_ASSERT(low < high);
            Sound metal = synth::noise(seconds, seed).band(low, high).shape(synth::decay(fades, 0.0008f));
            for (const float each : RINGS)
            {
                metal.add(synth::pulse(seconds, 317.0f * each, 0.5f).band(low, high).shape(synth::decay(fades * 0.8f, 0.0008f)), 0.0f, ring);
            }
            return metal;
        }

        Sound makeTom(const KitStyle& style, float high)
        {
            CORE_ASSERT(high > 20.0f);
            CORE_ASSERT(style.deep > 0.0f);
            Sound tom = synth::sine(0.8f * style.longer, synth::fall(high * 1.5f / style.deep, high / style.deep, 0.045f)).shape(synth::decay(0.17f * style.longer, 0.001f)).gain(1.2f);
            tom.add(synth::noise(0.1f, 31).band(400.0f, 2600.0f).shape(synth::decay(0.014f, 0.0005f)), 0.0f, 0.5f);
            return tom.drive(1.1f * style.dirt);
        }

        Sound makeHandDrum(float high)
        {
            CORE_ASSERT(high > 20.0f);
            Sound drum = synth::sine(0.4f, synth::fall(high * 1.12f, high, 0.02f)).shape(synth::decay(0.09f, 0.001f));
            drum.add(synth::sine(0.2f, high * 1.52f).shape(synth::decay(0.03f, 0.001f)), 0.0f, 0.4f);
            CORE_ASSERT(!drum.samples.empty());
            return drum.add(synth::noise(0.05f, 41).band(1200.0f, 5000.0f).shape(synth::decay(0.006f, 0.0005f)), 0.0f, 0.5f);
        }

        Sound makeCowbell()
        {
            Sound bell = synth::pulse(0.4f, 562.0f, 0.5f).band(500.0f, 5000.0f).shape(synth::decay(0.09f, 0.001f));
            bell.add(synth::pulse(0.4f, 845.0f, 0.5f).band(500.0f, 5000.0f).shape(synth::decay(0.09f, 0.001f)), 0.0f, 0.9f);
            CORE_ASSERT(!bell.samples.empty());
            CORE_ASSERT(bell.samples.size() < (std::size_t)RATE);
            return bell;
        }

        // As loud as wanted at its loudest, with an end that doesn't click
        Recording finish(Sound sound, int key, float peak, int choke = 0)
        {
            constexpr std::size_t FADE = 240;
            CORE_ASSERT(peak > 0.0f && peak <= 1.5f);
            float most = 0.0001f;
            for (const float sample : sound.samples)
            {
                most = std::max(most, std::abs(sample));
            }
            const std::size_t count = sound.samples.size();
            CORE_ASSERT(count > FADE);
            for (std::size_t i = 0; i < count; i++)
            {
                sound.samples[i] *= peak / most * std::min((float)(count - i) / (float)FADE, 1.0f);
            }
            return { .samples = std::move(sound.samples), .home = key, .gain = 1.0f, .choke = choke };
        }

        std::vector<Recording> buildKit(const KitStyle& style)
        {
            const float airy = style.isMachine ? 0.35f : 0.12f; // Machines ring more than they hiss
            std::vector<Recording> kit;
            kit.push_back(finish(makeKick(style), 36, 1.0f));
            kit.push_back(finish(makeSnare(style), 38, 0.85f));
            kit.push_back(finish(makeMetal(0.12f, 0.018f, 6500.0f, 14000.0f, airy, 51), 42, 0.4f, HATS));
            kit.push_back(finish(makeMetal(0.7f, 0.13f * style.longer, 6000.0f, 14000.0f, airy, 52), 46, 0.42f, HATS));
            kit.push_back(finish(makeClap(style), 39, 0.75f));
            kit.push_back(finish(synth::noise(0.1f, 61).band(1400.0f, 4200.0f).shape(synth::decay(0.008f, 0.0005f)).add(synth::sine(0.1f, 1650.0f).shape(synth::decay(0.012f, 0.0005f)), 0.0f, 0.8f), 37, 0.55f));
            kit.push_back(finish(makeTom(style, 82.0f), 41, 0.9f));
            kit.push_back(finish(makeTom(style, 118.0f), 45, 0.85f));
            kit.push_back(finish(makeTom(style, 165.0f), 48, 0.8f));
            kit.push_back(finish(makeMetal(2.6f, 0.55f * style.longer, 2600.0f, 13000.0f, airy * 0.6f, 53), 49, 0.55f));
            kit.push_back(finish(makeMetal(1.6f, 0.32f, 4200.0f, 12000.0f, airy * 2.2f, 54), 51, 0.34f));
            kit.push_back(finish(makeMetal(0.3f, 0.05f, 7000.0f, 13500.0f, 0.3f, 55), 54, 0.4f));
            kit.push_back(finish(makeCowbell(), 56, 0.45f));
            kit.push_back(finish(synth::noise(0.14f, 71).band(5000.0f, 11000.0f).shape(synth::swell(0.09f, 0.4f)), 70, 0.3f));
            kit.push_back(finish(makeHandDrum(330.0f), 60, 0.65f));
            kit.push_back(finish(makeHandDrum(215.0f), 61, 0.7f));
            CORE_ASSERT(kit.size() == listDrums().size());
            CORE_ASSERT(style.longer > 0.0f);
            return kit;
        }
    }

    std::shared_ptr<const std::vector<Recording>> getKit(const std::string& name)
    {
        static std::map<std::string, std::shared_ptr<const std::vector<Recording>>> kits;
        static std::mutex lock; // Songs can be read while loading, on another thread
        const SoundKind* pKind = findSound(name);
        if (pKind == nullptr || !pKind->isDrums)
        {
            return nullptr;
        }
        const std::lock_guard<std::mutex> guard(lock);
        std::shared_ptr<const std::vector<Recording>>& kit = kits[pKind->pName];
        if (kit == nullptr)
        {
            const std::string which = pKind->pName;
            const KitStyle machine{ .deep = 1.05f, .longer = 1.15f, .dirt = 0.9f, .isMachine = true };
            const KitStyle big{ .deep = 1.55f, .longer = 2.1f, .dirt = 1.25f, .isMachine = false };
            kit = std::make_shared<const std::vector<Recording>>(buildKit(which == "drum machine" ? machine : which == "big drums" ? big : KitStyle{}));
        }
        CORE_ASSERT(kit != nullptr);
        CORE_ASSERT(!kit->empty());
        return kit;
    }
}
