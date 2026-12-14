#include "synth/Song.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <numbers>
#include <utility>

#include "Filters.h"
#include "synth/Finish.h"
#include "core/Assert.h"

namespace synth
{
    namespace
    {
        constexpr float TAU = 2.0f * std::numbers::pi_v<float>;
        constexpr float RELEASE = 0.04f; // How long a note takes to stop

        [[nodiscard]] bool isDrum(char kind)
        {
            return kind != '\0' && std::strchr("KSsThHC", kind) != nullptr;
        }

        float timeOf(std::size_t sample)
        {
            return (float)((double)sample / RATE);
        }

        // A quick start, a fall to the held level in the coarse steps of an old sound chip, and a short release
        void holdNote(Sound& sound, float seconds, float hold)
        {
            if (!CORE_ASSERT(seconds > 0.0f) || !CORE_ASSERT(hold >= 0.0f && hold <= 1.0f))
            {
                return;
            }
            float level = 1.0f;
            for (std::size_t i = 0; i < sound.samples.size(); i++)
            {
                const float t = timeOf(i);
                const float wanted = std::round((hold + (1.0f - hold) * std::exp(-t / 0.12f)) * 15.0f) / 15.0f;
                level += (wanted - level) * 0.02f;
                sound.samples[i] *= level * std::min(t / 0.004f, 1.0f) * std::clamp((seconds + RELEASE - t) / RELEASE, 0.0f, 1.0f);
            }
        }

        // Adds waves at whole multiples of a pitch, each with its own strength, without any too high to play back cleanly
        template <typename Pitch>
        void addHarmonics(Sound& sound, const std::vector<float>& strengths, Pitch pitchAt, float startPhase = 0.0f)
        {
            if (!CORE_ASSERT(!strengths.empty()) || !CORE_ASSERT(std::isfinite(startPhase)))
            {
                return;
            }

            double phase = startPhase;
            for (std::size_t i = 0; i < sound.samples.size(); i++)
            {
                phase += (double)pitchAt(timeOf(i)) / RATE;
                phase -= std::floor(phase);
                const float angle = TAU * (float)phase;
                const float turn = 2.0f * std::cos(angle);
                float before = 0.0f;
                float now = std::sin(angle);
                float sum = 0.0f;
                for (float strength : strengths)
                {
                    sum += strength * now;
                    const float next = turn * now - before;
                    before = now;
                    now = next;
                }
                sound.samples[i] += sum;
            }
        }

        // A large room: many short echoes that feed back on themselves, duller each time round
        class Hall
        {
        public:
            explicit Hall(std::size_t spread)
            {
                constexpr std::array<std::size_t, 8> COMBS = { 1817, 1931, 2081, 2213, 2309, 2423, 2543, 2659 };
                constexpr std::array<std::size_t, 2> SPREADERS = { 607, 263 };
                for (std::size_t length : COMBS)
                {
                    mCombs.push_back({ std::vector<float>(length + spread), 0, 0.0f });
                }
                for (std::size_t length : SPREADERS)
                {
                    mSpreaders.push_back({ std::vector<float>(length + spread), 0, 0.0f });
                }
            }

            float next(float in)
            {
                CORE_ASSERT(std::isfinite(in));
                in = mFloor.next(in); // The low end stays dry so it doesn't turn to mud
                float out = 0.0f;
                for (Echo& comb : mCombs)
                {
                    const float held = comb.line[comb.at];
                    comb.dull += (held - comb.dull) * 0.6f;
                    comb.line[comb.at] = in + comb.dull * 0.86f;
                    comb.at = (comb.at + 1) % comb.line.size();
                    out += held;
                }
                out *= 0.2f;
                for (Echo& spreader : mSpreaders)
                {
                    const float held = spreader.line[spreader.at];
                    const float passed = held - 0.5f * out;
                    spreader.line[spreader.at] = out + held * 0.5f;
                    spreader.at = (spreader.at + 1) % spreader.line.size();
                    out = passed;
                }
                return out;
            }

        private:
            struct Echo
            {
                std::vector<float> line;
                std::size_t at;
                float dull;
            };

            std::vector<Echo> mCombs;
            std::vector<Echo> mSpreaders;
            filters::Biquad mFloor = filters::highpass(250.0, RATE);
        };

        // Where a bar starts, always a whole number of samples at the finished rate too, so the loop is exact
        std::size_t barStart(float tempo, int bar)
        {
            constexpr std::size_t GRAIN = 3;
            static_assert(RATE / 16000 == GRAIN && SONG_RATE / 16000 == 2);
            return (std::size_t)std::llround(bar * 240.0 / tempo * RATE / GRAIN) * GRAIN;
        }

        // Where parts are added up, before finishing
        class Mixer
        {
        public:
            Mixer(float tempo, int bars, int introBars) : mStep(60.0 / tempo / 4.0)
            {
                mSides[0].resize(barStart(tempo, bars));
                mSides[1].resize(barStart(tempo, bars));
                loopStart = barStart(tempo, introBars);
            }

            // Pan is from -1 at the left to 1 at the right
            void add(float at, const Sound& sound, float level, float pan = 0.0f)
            {
                const std::size_t length = mSides[0].size();
                std::size_t place = (std::size_t)(std::max((double)at, 0.0) * mStep * RATE);
                if (!CORE_ASSERT(loopStart < length) || !CORE_ASSERT(std::isfinite(at)))
                {
                    return;
                }
                place = place < length ? place : loopStart + (place - loopStart) % (length - loopStart);
                const float left = volume * level * std::sqrt((1.0f - pan) / 2.0f);
                const float right = volume * level * std::sqrt((1.0f + pan) / 2.0f);
                for (float sample : sound.samples)
                {
                    place = place < length ? place : loopStart;
                    mSides[0][place] += sample * left;
                    mSides[1][place] += sample * right;
                    place++;
                }
            }

            float seconds(float steps) const { return (float)(steps * mStep); }
            const std::vector<float>& side(std::size_t index) const { return mSides[index]; }

            float volume = 1.0f;
            std::size_t loopStart = 0;

        private:
            double mStep;
            std::array<std::vector<float>, 2> mSides;
        };

        void playTune(Mixer& mixer, float at, const std::vector<Note>& notes, const Chord& chord, const PartStyle& style)
        {
            if (!CORE_ASSERT(at >= 0.0f) || !CORE_ASSERT(!chord.shape.empty()))
            {
                return;
            }

            const std::vector<int> tones = chord.pitches(48, 90);
            for (const Note& note : notes)
            {
                if (note.pitch < 0)
                {
                    continue;
                }
                const float start = at + note.start;
                const float seconds = mixer.seconds(note.length) * 0.92f;
                const float pitch = (float)note.pitch;

                // Two a hair out of tune with each other sound wider than one
                mixer.add(start, pulseNote(pitch + 0.05f, seconds, style.duty), 0.27f * style.lead, -0.35f);
                mixer.add(start, pulseNote(pitch - 0.05f, seconds, style.duty), 0.27f * style.lead, 0.15f);
                if (style.harmony)
                {
                    const auto under = std::find_if(tones.rbegin(), tones.rend(), [&note](int tone) { return note.pitch - tone >= 3 && note.pitch - tone <= 9; });
                    if (under != tones.rend())
                    {
                        mixer.add(start, pulseNote((float)*under, seconds, 0.25f, 0.5f), 0.24f, 0.4f);
                    }
                }
                if (style.brass > 0.0f)
                {
                    mixer.add(start, hornNote(pitch, seconds), 0.24f * style.brass, 0.1f);
                    mixer.add(start, hornNote(pitch - 12.0f, seconds), 0.3f * style.brass, -0.1f);
                }
                if (style.backing == Backing::RIPPLE)
                {
                    mixer.add(start + 3.0f, pulseNote(pitch, seconds, 0.5f, 0.4f), 0.1f, 0.55f);
                }
            }
        }

        void playChord(Mixer& mixer, float at, const Chord& chord, const PartStyle& style)
        {
            if (!CORE_ASSERT(at >= 0.0f) || !CORE_ASSERT(!chord.shape.empty()))
            {
                return;
            }

            const std::vector<int> brass = chord.pitches(50, 68);
            for (const Hit& hit : style.horns)
            {
                for (std::size_t i = 0; i < std::min<std::size_t>(brass.size(), 4); i++)
                {
                    mixer.add(at + hit.start, hornNote((float)brass[i], mixer.seconds(hit.length) * 0.9f), 0.15f, -0.5f + (float)i / 3.0f);
                }
            }
            const std::vector<int> voices = chord.pitches(55, 74);
            for (std::size_t i = 0; style.choir > 0.0f && i < std::min<std::size_t>(voices.size(), 5); i++)
            {
                mixer.add(at, choirNote((float)voices[i], mixer.seconds(15.0f)), 0.17f * style.choir, -0.7f + 0.35f * (float)i);
            }
            if (style.backing == Backing::NONE)
            {
                return;
            }
            const bool isRun = style.backing == Backing::RUN;
            constexpr std::array<std::size_t, 8> RUN = { 0, 1, 2, 3, 2, 1, 3, 2 };
            constexpr std::array<std::size_t, 8> RIPPLE = { 0, 1, 2, 3, 4, 3, 2, 1 };
            const std::vector<int> tones = chord.pitches(isRun ? 60 : 57, 84);
            if (!CORE_ASSERT(!tones.empty()))
            {
                return;
            }
            for (std::size_t i = 0; i < (std::size_t)BAR; i++)
            {
                const int pitch = tones[(isRun ? RUN : RIPPLE)[i % 8] % tones.size()];
                const float pan = isRun ? 0.5f : i % 2 == 1 ? 0.35f : -0.45f;
                mixer.add(at + (float)i, pulseNote((float)pitch, mixer.seconds(0.8f), isRun ? 0.125f : 0.25f, 0.3f, Vibrato::OFF), 0.13f, pan);
            }
        }

        void playBass(Mixer& mixer, float at, const Chord& chord, const PartStyle& style)
        {
            if (!CORE_ASSERT(at >= 0.0f) || !CORE_ASSERT(chord.root >= 0 && chord.root < 12))
            {
                return;
            }
            const int root = chord.root > 7 ? 24 + chord.root : 36 + chord.root;
            for (const Hit& hit : style.bass)
            {
                mixer.add(at + hit.start, bassNote((float)(root + hit.over), mixer.seconds(hit.length)), style.growl.empty() ? 0.3f : 0.14f);
            }
            for (const Hit& hit : style.growl)
            {
                mixer.add(at + hit.start, growlNote((float)(root + hit.over), mixer.seconds(hit.length)), 0.46f);
            }
        }

        void playDrums(Mixer& mixer, int bar, int index, int count, const PartStyle& style)
        {
            if (!CORE_ASSERT(bar >= index) || !CORE_ASSERT(index >= 0 && index < count))
            {
                return;
            }

            const float at = (float)(bar * BAR);
            const auto play = [&mixer, at, bar](char kind, float start, float level)
            {
                const bool isLow = kind == 'K' || kind == 'T';
                const bool isHat = kind == 'h' || kind == 'H';
                const std::uint32_t seed = (std::uint32_t)(bar * BAR + (int)(start * 2.0f) % 7);
                mixer.add(at + start, drum(kind, seed), (isLow ? 0.45f : 0.62f) * level, isHat ? 0.15f : 0.0f);
            };
            const bool isFill = style.fill && index == count - 1 && !style.drums.empty();
            if (!style.drums.empty())
            {
                const std::string& pattern = style.drums[(std::size_t)index % style.drums.size()];
                for (std::size_t i = 0; i < (isFill ? pattern.size() / 2 : pattern.size()); i++)
                {
                    if (pattern[i] != '.')
                    {
                        play(pattern[i], (float)i, 1.0f);
                    }
                }
            }
            if (isFill)
            {
                // A roll that builds into the next part
                play('K', 8.0f, 1.0f);
                for (int i = 0; i < BAR; i++)
                {
                    play('s', 8.0f + (float)i / 2.0f, 0.8f + 1.2f * (float)i / 15.0f);
                }
            }
            if (!style.drums.empty() && (style.cymbalEvery > 0 ? index % style.cymbalEvery == 0 : index == 0))
            {
                play('C', 0.0f, 1.0f);
            }
        }

        // Where nearly all of it is quieter than
        float mostly(std::vector<float> values, double share)
        {
            for (float& value : values)
            {
                value = std::abs(value);
            }
            const auto place = values.begin() + (std::ptrdiff_t)((double)(values.size() - 1) * share);
            std::nth_element(values.begin(), place, values.end());
            return *place;
        }

        // Evens out how loud it is and gives it its tone: clear, or soft like an old sound chip
        void colour(std::vector<float>& x, bool crisp)
        {
            if (!CORE_ASSERT(!x.empty()))
            {
                return;
            }

            filters::run(x, filters::highpass(35.0, RATE));
            const float loud = std::max(mostly(x, 0.995), 1e-9f);
            CORE_ASSERT(std::isfinite(loud));
            for (float& sample : x)
            {
                sample = std::tanh(0.75f * sample / loud);
            }
            if (crisp)
            {
                std::vector<float> highs = x;
                filters::run(highs, filters::highpass(4000.0, RATE, 0.5));
                for (std::size_t i = 0; i < x.size(); i++)
                {
                    x[i] += highs[i];
                }
                filters::steepLowpass(x, 14000.0, RATE);
            }
            else
            {
                const std::vector<float> small = resample(x, RATE, RATE / 3);
                for (std::size_t i = 0; i < x.size(); i++)
                {
                    x[i] = std::round(small[std::min(i / 3, small.size() - 1)] * 255.0f) / 255.0f;
                }
                filters::steepLowpass(x, 6200.0, RATE);
            }
        }

        std::vector<float> finishSide(const std::vector<float>& side, std::size_t loopStart, std::size_t index, const SongSettings& settings)
        {
            if (!CORE_ASSERT(!side.empty()) || !CORE_ASSERT(loopStart < side.size()))
            {
                return {};
            }

            // With what's heard before and after it on either side, so filters and echoes carry over the join
            std::vector<float> x = loopStart == 0 ? side : std::vector<float>(side.size());
            x.insert(x.end(), side.begin(), side.end());
            x.insert(x.end(), side.begin() + (std::ptrdiff_t)loopStart, side.end());

            if (settings.hall > 0.0f)
            {
                Hall hall(index * 37);
                for (float& sample : x)
                {
                    sample += settings.hall * hall.next(sample);
                }
            }
            colour(x, settings.crisp);
            x = resample(x, RATE, SONG_RATE);
            const std::size_t frames = side.size() / 3 * 2;
            if (!CORE_ASSERT(x.size() >= 2 * frames))
            {
                return {};
            }
            std::vector<float> out(x.begin() + (std::ptrdiff_t)frames, x.begin() + (std::ptrdiff_t)(2 * frames));

            // The last moment blends into what came before the loop the first time, so jumping back is smooth
            const std::size_t start = loopStart / 3 * 2;
            const std::size_t blend = std::min<std::size_t>(SONG_RATE / 40, start);
            for (std::size_t i = 0; i < blend; i++)
            {
                const float share = (float)(i + 1) / (float)blend;
                float& sample = out[frames - blend + i];
                sample += (out[start - blend + i] - sample) * share;
            }
            return out;
        }

        // What keeps a part from being played, or empty
        std::string findFault(const PartStyle& style)
        {
            for (const std::string& pattern : style.drums)
            {
                if (pattern.size() != (std::size_t)BAR)
                {
                    return "a drum pattern needs 16 letters";
                }
                for (char kind : pattern)
                {
                    if (kind != '.' && !isDrum(kind))
                    {
                        return std::string("there's no drum called ") + kind;
                    }
                }
            }
            return "";
        }

        // Plays one bar of a part, and returns what's wrong with it, or empty
        std::string playBar(Mixer& mixer, const Part& part, int index, int bar)
        {
            const int count = (int)part.bars.size();
            if (!CORE_ASSERT(index >= 0 && index < count) || !CORE_ASSERT(bar >= index))
            {
                return "there's no such bar";
            }

            const Bar& written = part.bars[(std::size_t)index];
            core::Result<std::vector<Note>> read = readNotes(written.tune);
            if (!read)
            {
                return read.getError();
            }
            std::vector<Note> notes = read.takeValue();
            if (notes.empty() || std::abs(notes.back().start + notes.back().length - (float)BAR) > 0.01f)
            {
                return "the bar \"" + written.tune + "\" doesn't add up to 16";
            }
            for (Note& note : notes)
            {
                note.pitch = note.pitch < 0 ? -1 : note.pitch + part.transpose;
            }
            const core::Result<Chord> named = Chord::parse(written.chord);
            if (!named)
            {
                return named.getError();
            }
            Chord chord = named.getValue();
            chord.transpose(part.transpose);

            const PartStyle& style = part.style;
            mixer.volume = style.volume + (style.endVolume - style.volume) * (float)index / (float)std::max(1, count - 1);
            const float at = (float)(bar * BAR);
            playTune(mixer, at, notes, chord, style);
            playChord(mixer, at, chord, style);
            playBass(mixer, at, chord, style);
            playDrums(mixer, bar, index, count, style);
            return "";
        }
    }

    core::Result<Chord> Chord::parse(const std::string& name)
    {
        const std::size_t letters = name.size() > 1 && (name[1] == '#' || name[1] == 'b') ? 2 : 1;
        const core::Result<int> pitch = pitchOf(name.substr(0, letters) + "4");
        const std::string kind = name.substr(std::min(letters, name.size()));
        const std::pair<const char*, std::vector<int>> KINDS[] = {
            { "", { 0, 4, 7 } },
            { "m", { 0, 3, 7 } },
            { "7", { 0, 4, 7, 10 } },
            { "m7", { 0, 3, 7, 10 } },
            { "maj7", { 0, 4, 7, 11 } },
            { "sus4", { 0, 5, 7 } },
            { "dim", { 0, 3, 6 } },
        };
        for (const std::pair<const char*, std::vector<int>>& known : KINDS)
        {
            if (pitch && kind == known.first)
            {
                Chord chord;
                chord.root = pitch.getValue() % 12;
                chord.shape = known.second;
                CORE_ASSERT(chord.root >= 0);
                CORE_ASSERT(chord.shape.size() >= 3);
                return chord;
            }
        }
        return core::Result<Chord>::failure("\"" + name + "\" isn't a chord such as C, Am or Bb7");
    }

    std::vector<int> Chord::pitches(int low, int high) const
    {
        if (!CORE_ASSERT(low < high) || !CORE_ASSERT(!shape.empty()))
        {
            return {};
        }
        std::vector<int> out;
        for (int pitch = low; pitch < high; pitch++)
        {
            if (std::any_of(shape.begin(), shape.end(), [this, pitch](int step) { return (root + step) % 12 == pitch % 12; }))
            {
                out.push_back(pitch);
            }
        }
        return out;
    }

    Sound pulseNote(float pitch, float seconds, float duty, float hold, Vibrato vibrato)
    {
        if (!CORE_ASSERT(std::isfinite(pitch)) || !CORE_ASSERT(seconds > 0.0f))
        {
            return Sound();
        }

        const float base = frequencyOf(pitch);
        std::vector<float> strengths;
        for (int n = 1; (float)n * base < 13000.0f; n++)
        {
            strengths.push_back(4.0f / ((float)n * TAU) * std::sin((float)n * TAU / 2.0f * duty));
        }
        Sound sound(seconds + RELEASE);
        addHarmonics(sound, strengths, [base, vibrato](float t)
        {
            return vibrato == Vibrato::ON ? base * (1.0f + 0.005f * std::sin(TAU * 5.5f * t) * std::clamp((t - 0.22f) / 0.2f, 0.0f, 1.0f)) : base;
        });
        holdNote(sound, seconds, hold);
        return sound;
    }

    Sound bassNote(float pitch, float seconds)
    {
        if (!CORE_ASSERT(std::isfinite(pitch)) || !CORE_ASSERT(seconds > 0.0f))
        {
            return Sound();
        }

        const float base = frequencyOf(pitch);
        const float length = seconds + RELEASE;

        // The overtones keep it audible on small speakers
        Sound sound = triangle(length, base).gain(0.65f);
        sound.add(sine(length, base * 2.0f), 0.0f, 0.25f).add(sine(length, base * 3.0f), 0.0f, 0.15f);
        for (float& sample : sound.samples)
        {
            sample = std::round(sample * 15.0f) / 15.0f;
        }
        holdNote(sound, seconds, 0.7f);
        return sound;
    }

    Sound growlNote(float pitch, float seconds)
    {
        if (!CORE_ASSERT(std::isfinite(pitch)) || !CORE_ASSERT(seconds > 0.0f))
        {
            return Sound();
        }

        const float length = seconds + 0.03f;
        Sound sound(length);
        for (float tuning : { -0.09f, 0.09f })
        {
            const float base = frequencyOf(pitch + tuning);
            std::vector<float> strengths;
            for (int n = 1; (float)n * base < 8000.0f; n++)
            {
                strengths.push_back(1.0f / (float)n);
            }
            addHarmonics(sound, strengths, [base](float) { return base; });
        }
        sound.sweepLow(fall(2400.0f, 420.0f, 0.09f), 0.6f).drive(2.0f).highpass(130.0f);
        sound.add(sine(length, frequencyOf(pitch)), 0.0f, 0.18f);
        return sound.shape([length](float t) { return std::min(t / 0.004f, 1.0f) * std::clamp((length - t) / 0.03f, 0.0f, 1.0f); });
    }

    Sound hornNote(float pitch, float seconds)
    {
        if (!CORE_ASSERT(std::isfinite(pitch)) || !CORE_ASSERT(seconds > 0.0f))
        {
            return Sound();
        }
        const float length = seconds + 0.06f;
        const auto level = [length](float t)
        {
            return std::min(t / 0.015f, 1.0f) * std::clamp((length - t) / 0.06f, 0.0f, 1.0f) * (0.65f + 0.35f * std::exp(-t / 0.2f));
        };
        const auto bright = [level](float t) { return level(t) * (1.3f + 1.2f * std::exp(-t / 0.09f)); };
        const float base = frequencyOf(pitch);
        return fm(length, base * 1.002f, 1.0f, bright).add(fm(length, base * 0.998f, 1.0f, bright)).shape(level).gain(0.5f);
    }

    Sound choirNote(float pitch, float seconds)
    {
        if (!CORE_ASSERT(std::isfinite(pitch)) || !CORE_ASSERT(seconds > 0.0f))
        {
            return Sound();
        }

        struct Formant
        {
            float centre;
            float width;
            float gain;
        };
        constexpr std::array<Formant, 4> OPEN_VOWEL = { { { 350.0f, 350.0f, 0.7f }, { 750.0f, 220.0f, 1.0f }, { 1150.0f, 220.0f, 0.7f }, { 2700.0f, 350.0f, 0.25f } } };
        constexpr std::array<float, 3> TUNINGS = { -0.12f, 0.0f, 0.11f };

        const float length = seconds + 0.25f;
        Sound sound(length);
        for (std::size_t voice = 0; voice < TUNINGS.size(); voice++)
        {
            const float base = frequencyOf(pitch + TUNINGS[voice]);
            std::vector<float> strengths;
            for (int n = 1; (float)n * base < 3500.0f; n++)
            {
                float vowel = 0.0f;
                for (const Formant& formant : OPEN_VOWEL)
                {
                    const float away = ((float)n * base - formant.centre) / formant.width;
                    vowel += formant.gain * std::exp(-away * away);
                }
                strengths.push_back(vowel / std::sqrt((float)n) / 3.0f);
            }
            const float waver = 4.6f + 0.4f * (float)voice;
            addHarmonics(sound, strengths, [base, waver](float t) { return base * (1.0f + 0.005f * std::cos(TAU * waver * t)); }, 0.16f * (float)voice);
        }
        return sound.shape([length](float t) { return std::min(t / 0.12f, 1.0f) * std::clamp((length - t) / 0.25f, 0.0f, 1.0f); });
    }

    Sound drum(char kind, std::uint32_t seed)
    {
        switch (kind)
        {
        case 'K':
            return sine(0.2f, fall(210.0f, 50.0f, 0.028f)).shape(decay(0.065f, 0.002f)).drive(1.8f);
        case 'T':
        {
            Sound sound = sine(0.8f, fall(130.0f, 62.0f, 0.05f)).shape(decay(0.22f, 0.002f)).gain(1.6f);
            sound.add(sine(0.8f, fall(190.0f, 98.0f, 0.05f)).shape(decay(0.12f, 0.002f)), 0.0f, 0.64f);
            return sound.add(noise(0.8f, seed).band(300.0f, 1500.0f).shape(decay(0.03f, 0.002f)), 0.0f, 0.5f).drive(1.0f);
        }
        case 'S':
        case 's':
        {
            const bool isLoud = kind == 'S';
            Sound sound = noise(0.22f, seed).band(900.0f, 4200.0f).shape(decay(isLoud ? 0.07f : 0.03f, 0.002f)).gain(1.7f);
            sound.add(sine(0.22f, fall(260.0f, 180.0f, 0.02f)).shape(decay(0.04f, 0.002f)), 0.0f, 0.7f);
            return sound.drive(1.0f).gain(isLoud ? 0.85f : 0.3f);
        }
        case 'h':
            return noise(0.06f, seed).band(5500.0f, 12500.0f).shape(decay(0.014f, 0.001f)).gain(0.45f);
        case 'H':
            return noise(0.18f, seed).band(5500.0f, 12500.0f).shape(decay(0.045f, 0.001f)).gain(0.5f);
        case 'C':
            return noise(1.8f, seed).band(1800.0f, 5500.0f).shape(decay(0.45f, 0.002f)).gain(0.55f);
        default:
            CORE_ASSERT(isDrum(kind));
            return Sound();
        }
    }

    std::size_t getLoopStart(const SongSettings& settings)
    {
        return barStart(settings.tempo, settings.introBars) / 3 * 2;
    }

    core::Result<Song> compose(const std::vector<Part>& parts, const SongSettings& settings)
    {
        CORE_ASSERT(settings.hall >= 0.0f);
        int bars = 0;
        for (const Part& part : parts)
        {
            bars += (int)part.bars.size();
        }
        if (bars == 0 || settings.introBars < 0 || settings.introBars >= bars || !(settings.tempo > 0.0f))
        {
            return core::Result<Song>::failure("a song needs a tempo, and at least one bar after its intro");
        }

        Mixer mixer(settings.tempo, bars, settings.introBars);
        int bar = 0;
        for (const Part& part : parts)
        {
            std::string fault = findFault(part.style);
            const int count = (int)part.bars.size();
            for (int index = 0; index < count && fault.empty(); index++, bar++)
            {
                fault = playBar(mixer, part, index, bar);
            }
            if (!fault.empty())
            {
                return core::Result<Song>::failure(fault);
            }
        }
        CORE_ASSERT(bar == bars);

        Song song;
        song.left = finishSide(mixer.side(0), mixer.loopStart, 0, settings);
        song.right = finishSide(mixer.side(1), mixer.loopStart, 1, settings);
        song.loopStart = getLoopStart(settings);
        CORE_ASSERT(song.left.size() == song.right.size());
        CORE_ASSERT(song.loopStart < song.left.size());
        const float gain = std::pow(10.0f, (settings.loudness - averageLoudness({ song.left, song.right }, SONG_RATE)) / 20.0f);
        for (std::vector<float>* pSide : { &song.left, &song.right })
        {
            for (float& sample : *pSide)
            {
                sample *= gain;
            }
        }
        return song;
    }

    SongReport check(const Song& song, float wantedLoudness)
    {
        SongReport report;
        if (song.left.size() < 2 || song.left.size() != song.right.size() || song.loopStart >= song.left.size())
        {
            report.faults = "empty";
            return report;
        }
        CORE_ASSERT(std::isfinite(wantedLoudness));
        report.seconds = (float)song.left.size() / (float)SONG_RATE;
        report.loudness = averageLoudness({ song.left, song.right }, SONG_RATE);
        for (const std::vector<float>* pSide : { &song.left, &song.right })
        {
            std::vector<float> steps;
            steps.reserve(pSide->size());
            for (std::size_t i = 1; i < pSide->size(); i++)
            {
                steps.push_back((*pSide)[i] - (*pSide)[i - 1]);
                report.peak = std::max(report.peak, std::abs((*pSide)[i]));
            }
            report.usualStep = std::max(report.usualStep, mostly(std::move(steps), 0.999));
            report.seam = std::max(report.seam, std::abs((*pSide)[song.loopStart] - pSide->back()));
        }
        CORE_ASSERT(std::isfinite(report.loudness));
        if (std::abs(report.loudness - wantedLoudness) > 1.0f)
        {
            report.faults += "loudness ";
        }
        if (report.peak > PEAK_LIMIT)
        {
            report.faults += "peak ";
        }
        if (report.seam > report.usualStep)
        {
            report.faults += "seam ";
        }
        return report;
    }
}
