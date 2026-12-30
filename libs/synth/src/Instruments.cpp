#include "synth/Instruments.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"
#include "synth/Foley.h"

namespace synth
{
    namespace
    {
        constexpr float TAU = 2.0f * std::numbers::pi_v<float>;
        constexpr std::size_t BLOCK = 64; // Samples between looks at how a note is changing
        constexpr std::size_t LANES = 8;
        constexpr float HIGHEST = 15500.0f;
        constexpr float FAINTEST = -52.0f;
        constexpr int MOST_PARTIALS = 24;
        constexpr std::size_t SLICES = 40;

        float toLevel(float decibels)
        {
            return std::pow(10.0f, decibels / 20.0f);
        }

        // What every part of a note does together at one moment
        struct Moment
        {
            float level = 0.0f;
            float shine = 0.0f; // Decibels each overtone gains over the one below
            float bend = 1.0f; // Times its pitch
        };

        struct Partial
        {
            float pitch;
            float level;
            float fade; // How much sooner it dies than the note does, in times over a second
            float lag; // Seconds it takes to come up after the note does
            int place; // How many overtones are below it
        };

        // Adds one sine that moves between its values from block to block
        void addPartial(std::vector<float>& samples, const std::vector<Moment>& moments, const Partial& partial, float phase)
        {
            CORE_ASSERT(moments.size() * BLOCK >= samples.size());
            CORE_ASSERT(partial.pitch > 0.0f);
            const auto levelAt = [&moments, &partial](std::size_t block)
            {
                const Moment& moment = moments[std::min(block, moments.size() - 1)];
                const float t = (float)(block * BLOCK) / (float)RATE;
                const float up = partial.lag > 0.01f ? 1.0f - 0.85f * std::exp(-t / partial.lag) : 1.0f;
                return partial.level * moment.level * up * std::exp(-t * partial.fade) * toLevel(moment.shine * (float)partial.place);
            };
            float from = levelAt(0);
            for (std::size_t block = 0; (block + 1) * BLOCK <= samples.size(); block++)
            {
                const float to = levelAt(block + 1);
                const float step = TAU * partial.pitch * moments[block].bend / (float)RATE;
                if (from > 1e-5f || to > 1e-5f)
                {
                    std::array<float, LANES> across{};
                    std::array<float, LANES> up{};
                    for (std::size_t lane = 0; lane < LANES; lane++)
                    {
                        across[lane] = std::cos(phase + step * (float)lane);
                        up[lane] = std::sin(phase + step * (float)lane);
                    }
                    const float turnAcross = std::cos(step * (float)LANES);
                    const float turnUp = std::sin(step * (float)LANES);
                    const float slope = (to - from) / (float)BLOCK;
                    float* pOut = samples.data() + block * BLOCK;
                    for (std::size_t i = 0; i < BLOCK; i += LANES)
                    {
                        for (std::size_t lane = 0; lane < LANES; lane++)
                        {
                            pOut[i + lane] += up[lane] * (from + slope * (float)(i + lane));
                            const float next = across[lane] * turnAcross - up[lane] * turnUp;
                            up[lane] = up[lane] * turnAcross + across[lane] * turnUp;
                            across[lane] = next;
                        }
                    }
                }
                phase = std::fmod(phase + step * (float)BLOCK, TAU);
                from = to;
            }
        }

        // How loud an overtone is beside its note, in decibels
        float richAt(const Layer& layer, int times)
        {
            CORE_ASSERT(times >= 2);
            std::size_t after = 0;
            // Bounded: after goes up each time
            while (after < OVERTONES.size() && OVERTONES[after] < times)
            {
                after++;
            }
            if (after == OVERTONES.size())
            {
                return layer.rich.back() - 3.0f * (float)(times - OVERTONES.back());
            }
            if (OVERTONES[after] == times || after == 0)
            {
                return layer.rich[after];
            }
            const float part = (float)(times - OVERTONES[after - 1]) / (float)(OVERTONES[after] - OVERTONES[after - 1]);
            return std::lerp(layer.rich[after - 1], layer.rich[after], part);
        }

        // Every instrument has a body that rings at some pitches more than others, whichever note is played on it
        float bodyAt(float pitch, std::uint32_t kind)
        {
            CORE_ASSERT(pitch > 0.0f);
            const float place = std::log2(pitch);
            return 2.6f * std::sin(place * 4.7f + TAU * chance(kind, 1)) + 2.0f * std::sin(place * 10.3f + TAU * chance(kind, 2));
        }

        std::vector<Partial> partialsOf(const Layer& layer, const LayerNote& tone, std::uint32_t kind)
        {
            const float pitch = frequencyOf(tone.key);
            const bool isStruck = layer.playing == Playing::STRUCK;
            CORE_ASSERT(pitch > 0.0f);
            std::vector<Partial> partials = { { pitch, 1.0f, 0.0f, 0.0f, 0 } };
            const float lag = std::clamp(layer.bloom, 0.0f, 0.6f) * std::min(tone.held, 12.0f) * 0.5f;
            for (int i = 2; i <= MOST_PARTIALS && pitch * (float)i < HIGHEST; i++)
            {
                const float height = std::log2((float)i);
                // One far louder than its note belongs to something else that was playing
                const float usual = std::min(richAt(layer, i), 2.0f - 5.0f * height);
                const float decibels = usual + bodyAt(pitch * (float)i, kind) - (1.0f - tone.force) * 7.0f * height;
                if (decibels > FAINTEST)
                {
                    const float share = std::min((float)(i - 1) / 3.0f, 1.0f);
                    const float lasts = std::lerp(1.0f, std::clamp(layer.dull, 0.25f, 1.6f), share);
                    const float fade = isStruck ? (1.0f / lasts - 1.0f + 0.03f * (float)(i - 1)) / layer.fade : 0.0f;
                    partials.push_back({ pitch * (float)i, toLevel(decibels), fade, lag * share, i - 1 });
                }
            }
            if (isStruck && layer.rich[0] < -22.0f && pitch > 300.0f && pitch * 2.76f < HIGHEST)
            {
                // A clear one is struck metal or glass, which has a little of this
                partials.push_back({ pitch * 2.76f, 0.05f, 2.0f / layer.fade, 0.0f, 1 });
            }
            CORE_ASSERT(!partials.empty());
            return partials;
        }

        std::vector<Moment> momentsOf(const Layer& layer, const LayerNote& tone, float seconds, std::uint32_t seed)
        {
            CORE_ASSERT(seconds > 0.0f);
            CORE_ASSERT(tone.rise > 0.0f);
            const bool isStruck = layer.playing == Playing::STRUCK;
            // Most of the movement is between the voices of a note, so this is only what they do together
            const float drifts = isStruck ? 0.0f : std::min(layer.shimmer.drift, 6.0f) * 0.7f;
            const Curve drift = wander(seed + 1, layer.shimmer.driftRate * 2.0f, -1.0f, 1.0f);
            const Curve stray = wander(seed + 3, 1.1f, -1.0f, 1.0f);
            const float wobble = std::min(layer.wobble, 0.16f);
            const float lingers = std::max(layer.length * 0.5f, layer.fade);
            std::vector<Moment> moments((std::size_t)(seconds * (float)RATE) / BLOCK + 2);
            for (std::size_t i = 0; i < moments.size(); i++)
            {
                const float t = (float)(i * BLOCK) / (float)RATE;
                const float up = std::min(t / tone.rise, 1.0f);
                const float down = std::clamp((tone.held + tone.release - t) / tone.release, 0.0f, 1.0f);
                const float slow = drift(t) * drifts;
                const float since = std::max(t - tone.rise, 0.0f);
                // It dies quickly at first, then rings on
                const float dying = isStruck ? 0.86f * std::exp(-since / layer.fade) + 0.14f * std::exp(-since / lingers) : 1.0f;
                const float shake = 0.6f * std::sin(TAU * 5.1f * t + (float)(seed % 7)) * std::min(t / 0.7f, 1.0f) + stray(t);
                const float slid = std::min(t / (layer.slide.seconds * 1.6f), 1.0f);
                const float away = tone.from * (1.0f - slid * slid * (3.0f - 2.0f * slid));
                moments[i].level = up * up * (3.0f - 2.0f * up) * down * down * dying * toLevel(slow);
                moments[i].shine = 0.35f * slow;
                moments[i].bend = std::exp2((wobble * shake + away) / 12.0f);
            }
            return moments;
        }

        // Two or three voices a little apart, which swell and thin out against each other as a real instrument's sound does
        void addVoices(std::vector<float>& samples, const std::vector<Moment>& moments, const Partial& partial, const Layer& layer, std::uint32_t seed)
        {
            const float softer = layer.playing == Playing::STRUCK ? 0.7f : 1.0f;
            const float slow = std::clamp(layer.shimmer.drift / 7.0f, 0.12f, 0.85f) * softer;
            const float quick = std::clamp(layer.shimmer.tremble / 11.0f, 0.0f, 0.5f) * softer;
            const float whole = 1.0f / std::sqrt(1.0f + slow * slow + quick * quick);
            const auto apart = [seed](int place) { return (chance(seed, place) < 0.5f ? -1.0f : 1.0f) * (0.6f + 0.8f * chance(seed, place + 1)); };
            CORE_ASSERT(whole > 0.0f);
            CORE_ASSERT(partial.level >= 0.0f);
            const auto add = [&samples, &moments, &partial, whole, seed](float share, float offset, int place)
            {
                Partial voice = partial;
                voice.pitch = std::max(partial.pitch + offset, 10.0f);
                voice.level = partial.level * share * whole;
                addPartial(samples, moments, voice, TAU * (1.0f + chance(seed, place)));
            };
            add(1.0f, 0.0f, 1);
            add(slow, layer.shimmer.driftRate * apart(2), 4);
            if (quick * partial.level > 0.004f)
            {
                add(quick, layer.shimmer.trembleRate * 0.7f * apart(5), 7);
            }
        }

        // The knock at the front of a note
        void addKnock(Stereo& note, const Layer& layer, float pitch, float force, std::uint32_t seed)
        {
            CORE_ASSERT(pitch > 0.0f);
            const float level = toLevel(std::min(layer.knock + 5.0f, 0.0f)) * force;
            if (level < 0.01f)
            {
                return;
            }
            const float low = std::clamp(pitch * 2.0f, 200.0f, 5000.0f);
            Sound knock = noise(layer.knockTime * 6.0f + 0.02f, seed).band(low, std::min(low * 6.0f, 14000.0f)).shape(decay(layer.knockTime, 0.001f));
            toFull(knock);
            note.add(knock, 0.0f, level, std::clamp(layer.width * (chance(seed, 4) - 0.5f), -0.5f, 0.5f));
        }

        std::size_t firstSlice(float low)
        {
            CORE_ASSERT(low >= 40.0f);
            std::size_t place = 0;
            // Bounded: place goes up each time
            while (place < SLICES && 40.0f * std::pow(400.0f, ((float)place + 0.5f) / (float)SLICES) < low)
            {
                place++;
            }
            CORE_ASSERT(place < SLICES);
            return place;
        }

        float pitchOfSlice(std::size_t slice)
        {
            CORE_ASSERT(slice <= SLICES);
            return 40.0f * std::pow(400.0f, (float)slice / (float)SLICES);
        }

        // Its own, or as much of each when it has none
        std::vector<float> coloursOf(const Layer& layer)
        {
            CORE_ASSERT(layer.low >= 40.0f);
            if (!layer.colour.empty())
            {
                return layer.colour;
            }
            std::size_t count = 1;
            // Bounded: count goes up each time
            while (firstSlice(layer.low) + count < SLICES && pitchOfSlice(firstSlice(layer.low) + count) < layer.high)
            {
                count++;
            }
            return std::vector<float>(count, 0.0f);
        }

        // Noise with a layer's colours, each slice dying in its own time. Fade is 0 for one that goes on.
        Sound colouredNoise(const Layer& layer, float seconds, float fade, std::uint32_t seed)
        {
            CORE_ASSERT(seconds > 0.0f);
            const std::vector<float> colours = coloursOf(layer);
            CORE_ASSERT(!colours.empty());
            Sound sound(seconds);
            const std::size_t first = firstSlice(layer.low);
            for (std::size_t i = 0; i < colours.size(); i += 2)
            {
                const float share = toLevel(colours[i]) + (i + 1 < colours.size() ? toLevel(colours[i + 1]) : 0.0f);
                if (share < 0.01f)
                {
                    continue;
                }
                const float low = pitchOfSlice(first + i);
                const float high = std::min(low * 1.35f, 16000.0f);
                Sound slice = noise(seconds, seed + (std::uint32_t)i * 17u).band(low, high);
                if (fade > 0.0f)
                {
                    // The crisper it is the sooner it's gone, unless it's known
                    const float known = i < layer.fades.size() ? layer.fades[i] : 0.0f;
                    const float own = known > 0.0f ? std::max(known, 0.006f) : fade * std::clamp(std::pow(layer.pitch / low, 0.35f), 0.5f, 2.0f);
                    slice.shape(decay(own, 0.0015f));
                }
                // The same power whatever its breadth
                sound.add(slice, 0.0f, share * std::sqrt(4000.0f / (high - low)));
            }
            return sound;
        }

        float energyOf(const Sound& sound)
        {
            float energy = 0.0f;
            for (const float sample : sound.samples)
            {
                CORE_ASSERT(std::isfinite(sample));
                energy += sample * sample;
            }
            CORE_ASSERT(energy >= 0.0f);
            return energy;
        }

        // A drop landing in water: a short splash, and a clear ring at a pitch of its own
        Stereo playDrip(const Layer& layer, std::uint32_t seed)
        {
            CORE_ASSERT(layer.drip.low > 0.0f);
            CORE_ASSERT(layer.drip.high >= layer.drip.low);
            const Drip& drip = layer.drip;
            const float fade = drip.fade * (0.6f + 0.8f * chance(seed, 1));
            const float seconds = std::min(std::max(fade, drip.tailFade) * 5.0f + 0.05f, 6.0f);
            Sound splash = colouredNoise(layer, seconds, 0.012f, seed);
            toFull(splash);
            Stereo drop(splash);
            // Near a clear ring most of what lingers is the ring
            const float soft = drip.often > 0.0f ? drip.tail * 0.3f : drip.tail;
            const float clear = drip.share + drip.tail - soft;
            const float left = std::max(1.0f - drip.share - drip.tail, 0.02f); // There's always some splash
            Sound tail = colouredNoise(layer, seconds, 0.0f, seed + 60).shape(decay(drip.tailFade, 0.004f));
            drop.add(tail, 0.0f, std::sqrt(energyOf(splash) / std::max(energyOf(tail), 1e-9f) * soft / left));
            if (chance(seed, 2) < drip.often)
            {
                const float pitch = drip.low * std::pow(drip.high / drip.low, chance(seed, 3));
                Sound ring = sine(seconds, fall(pitch * 0.94f, pitch, 0.01f)).shape(decay(fade, 0.002f));
                ring.add(sine(seconds, pitch * (1.5f + chance(seed, 4))).shape(decay(fade * 0.35f, 0.002f)), 0.0f, 0.18f);
                const float level = std::sqrt(energyOf(splash) / std::max(energyOf(ring), 1e-9f) * clear / left);
                drop.add(ring, 0.0f, level, std::clamp(layer.width * (chance(seed, 5) - 0.5f) * 2.0f, -0.6f, 0.6f));
            }
            return drop;
        }
    }

    std::size_t countColours(const Layer& layer)
    {
        const std::size_t first = firstSlice(layer.low);
        CORE_ASSERT(first < SLICES);
        return SLICES - first;
    }

    Stereo playTone(const Layer& layer, const LayerNote& tone, std::uint32_t kind, std::uint32_t seed)
    {
        CORE_ASSERT(tone.held > 0.0f);
        CORE_ASSERT(tone.release > 0.0f);
        const bool isStruck = layer.playing == Playing::STRUCK;
        const float whole = tone.held + tone.release;
        const float seconds = isStruck ? std::min(std::max(layer.fade, layer.length * 0.5f) * 4.5f + tone.rise, whole) : whole;
        const std::vector<Partial> partials = partialsOf(layer, tone, kind);
        const std::vector<Moment> moments = momentsOf(layer, tone, seconds, seed);
        const float width = std::min(layer.width, 1.0f);
        Stereo middle(seconds);
        Stereo sides(width > 0.08f ? seconds : 0.0f);
        int place = 0;
        for (const Partial& partial : partials)
        {
            const std::uint32_t own = seed + (std::uint32_t)place * 131u;
            addVoices(middle.left.samples, moments, partial, layer, own + 11);
            if (width > 0.08f)
            {
                addVoices(sides.left.samples, moments, partial, layer, own + 57);
            }
            place++;
        }
        Stereo note(middle.left);
        if (width > 0.08f)
        {
            note.left.add(sides.left, 0.0f, width);
            note.right.add(sides.left, 0.0f, -width);
            note.gain(1.0f / std::sqrt(1.0f + width * width));
        }
        addKnock(note, layer, frequencyOf(tone.key), tone.force, seed + 5);
        return note;
    }

    Stereo playHit(const Layer& layer, std::uint32_t seed)
    {
        if (layer.drip.low > 0.0f)
        {
            return playDrip(layer, seed);
        }
        CORE_ASSERT(layer.playing == Playing::HIT);
        CORE_ASSERT(layer.pitch > 0.0f);
        const float fade = std::clamp(layer.fade, 0.012f, 3.0f);
        const float seconds = std::min(fade * 6.0f + 0.05f, 8.0f);
        const bool isKick = layer.low < 100.0f;
        // A drum's skin gives one falling note. What sounds with a deeper drum can be the start of that fall.
        const bool isFall = !isKick && layer.along >= 0 && layer.low < 500.0f && layer.drop > 0.008f;
        // What's crisp is hiss, unless it plainly rings
        const bool isHiss = (layer.low >= 3000.0f || layer.isScattered) && layer.tone < 0.4f;
        const float body = isKick || isHiss ? 0.0f : std::clamp((layer.tight - 0.5f) / 0.35f, isFall ? 0.6f : 0.0f, 1.0f);
        Stereo hit(seconds);
        const float width = std::min(layer.width, 0.8f);
        Sound middle = colouredNoise(layer, seconds, fade, seed);
        hit.add(toFull(middle), 0.0f, isKick ? 0.35f : 1.0f - 0.75f * body);
        if (width > 0.05f)
        {
            Sound apart = colouredNoise(layer, seconds, fade, seed + 400);
            toFull(apart);
            hit.left.add(apart, 0.0f, width * 0.7f * (1.0f - 0.75f * body));
            hit.right.add(apart, 0.0f, -width * 0.7f * (1.0f - 0.75f * body));
        }
        const float strayed = std::exp2((chance(seed, 1) - 0.5f) * (layer.isScattered ? 1.8f : 0.04f));
        if (isKick)
        {
            const float pitch = std::clamp(layer.pitch * 0.7f, 42.0f, 75.0f) * strayed;
            hit.add(sine(seconds, fall(pitch * 2.6f, pitch, 0.022f)).shape(decay(std::max(fade, 0.05f), 0.002f)));
        }
        if (body > 0.0f)
        {
            const float pitch = layer.pitch * strayed;
            const Curve path = isFall ? fall(pitch * 2.2f, pitch * 0.75f, std::max(fade * 0.8f, 0.015f)) : fall(pitch * (layer.isScattered ? 0.8f : 1.25f), pitch, 0.012f);
            hit.add(sine(seconds, path).shape(decay(fade * 1.2f, 0.0015f)), 0.0f, body);
        }
        if (!isKick && layer.tone > 0.1f)
        {
            constexpr std::array<float, 3> RINGS = { 1.0f, 1.58f, 2.41f };
            for (std::size_t i = 0; i < RINGS.size(); i++)
            {
                const Sound ring = sine(seconds, layer.pitch * strayed * RINGS[i]).shape(decay(fade * (1.4f - 0.35f * (float)i), 0.0015f));
                hit.add(ring, 0.0f, layer.tone * (0.9f - 0.25f * (float)i));
            }
        }
        return hit;
    }

    Stereo playSweep(const Sweep& sweep, float width, std::uint32_t seed)
    {
        CORE_ASSERT(sweep.seconds > 0.0f);
        CORE_ASSERT(sweep.from > 0.0f && sweep.to > 0.0f);
        const Curve path = glide(sweep.seconds, sweep.from, sweep.to);
        const Curve above = glide(sweep.seconds, std::min(sweep.from * 1.7f, 14000.0f), std::min(sweep.to * 1.7f, 14000.0f));
        // It has come and gone within its time, and rings a little at its middle
        const float fullest = 0.3f + 0.4f * chance(seed, 1);
        Sound middle = noise(sweep.seconds, seed + 3).sweep(path);
        middle.add(noise(sweep.seconds, seed + 5).sweep(above), 0.0f, 0.5f);
        const Sound apart = noise(sweep.seconds, seed + 7).sweep(path);
        Stereo air(middle);
        air.left.add(apart, 0.0f, std::min(width, 1.0f));
        air.right.add(apart, 0.0f, -std::min(width, 1.0f));
        air.shape(swell(sweep.seconds, fullest));
        double sum = 1e-12;
        for (const float sample : middle.samples)
        {
            sum += (double)sample * sample;
        }
        air.gain(toLevel(sweep.level - 8.0f) / (float)std::sqrt(sum / (double)std::max<std::size_t>(middle.samples.size(), 1)));
        return air;
    }

    Stereo playAir(const Layer& layer, float seconds, std::uint32_t seed)
    {
        CORE_ASSERT(layer.playing == Playing::AIR);
        CORE_ASSERT(seconds > 0.0f);
        const Movement& moves = layer.moves;
        const float drifts = std::min(moves.drift, 9.0f) * 1.6f;
        const float trembles = std::min(moves.tremble, 9.0f) * 1.6f;
        const Curve gust = wander(seed + 3, layer.gustRate * 2.0f, -1.0f, 1.0f);
        const float width = std::min(layer.width, 0.9f);
        const std::size_t first = firstSlice(layer.low);
        const std::vector<float> colours = coloursOf(layer);
        const float middle = (float)colours.size() * 0.5f;
        Stereo air(seconds);
        for (std::size_t i = 0; i < colours.size(); i++)
        {
            const float share = toLevel(colours[i]);
            if (share < 0.01f)
            {
                continue;
            }
            const std::uint32_t own = seed + 100 + (std::uint32_t)i * 41u;
            const float low = pitchOfSlice(first + i);
            const float high = std::min(low * 1.162f, 16000.0f);
            const float level = share * std::sqrt(4000.0f / (high - low));
            const Sound both = noise(seconds, own).band(low, high);
            const Sound apart = noise(seconds, own + 7).band(low, high);
            const Curve alone = wander(own + 13, moves.driftRate * 2.6f, -1.0f, 1.0f);
            const Curve tremble = wander(own + 17, moves.trembleRate * 2.0f, -1.0f, 1.0f);
            const float height = ((float)i + 0.5f - middle) * 0.216f; // Octaves from the middle
            float now = 1.0f;
            for (std::size_t n = 0; n < both.samples.size(); n++)
            {
                if (n % BLOCK == 0)
                {
                    // Looked at now and then, as it changes slowly beside the samples
                    const float t = (float)n / (float)RATE;
                    const float blown = std::clamp(gust(t) * layer.gust * 14.0f * height, -18.0f, 9.0f);
                    now = level * toLevel(alone(t) * drifts * 0.7f + tremble(t) * trembles + blown);
                }
                air.left.samples[n] += now * (both.samples[n] + width * apart.samples[n]);
                air.right.samples[n] += now * (both.samples[n] - width * apart.samples[n]);
            }
        }
        return air;
    }
}
