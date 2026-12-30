#include "synth/Piece.h"

#include <algorithm>
#include <cmath>
#include <numeric>

#include "core/Assert.h"
#include "synth/Colour.h"
#include "synth/Foley.h"

namespace synth
{
    // The chords, tunes and rhythms are made up here from the piece's name. What plays them, how often and when is up to its
    // layers.
    namespace
    {
        constexpr std::size_t MOMENTS = 240; // Looks at how often each layer starts, over the whole piece
        constexpr float UNHEARD = -56.0f;
        constexpr float SILENT = -59.5f;

        struct Degree
        {
            int up; // Steps above the key
            const char* pKind;
        };

        const std::vector<std::vector<Degree>> MINOR = {
            { { 0, "m" }, { 8, "maj7" }, { 3, "" }, { 10, "" } },
            { { 0, "m" }, { 5, "m7" }, { 8, "" }, { 7, "m" } },
            { { 0, "m7" }, { 8, "maj7" } },
            { { 0, "m" }, { 10, "" }, { 8, "maj7" }, { 10, "sus4" } },
            { { 0, "m" }, { 5, "m" } },
            { { 0, "m" }, { 3, "maj7" }, { 5, "m7" }, { 8, "" } },
            { { 0, "m" }, { 7, "m7" }, { 8, "maj7" }, { 5, "m" } },
            { { 8, "maj7" }, { 10, "" }, { 0, "m" }, { 0, "m7" } },
            { { 0, "m" }, { 1, "maj7" } },
        };
        const std::vector<std::vector<Degree>> MAJOR = {
            { { 0, "" }, { 9, "m7" }, { 5, "maj7" }, { 7, "sus4" } },
            { { 0, "maj7" }, { 5, "maj7" } },
            { { 0, "" }, { 4, "m" }, { 5, "maj7" }, { 5, "" } },
            { { 5, "maj7" }, { 0, "" }, { 2, "m7" }, { 9, "m" } },
            { { 0, "" }, { 2, "" }, { 5, "maj7" }, { 0, "" } },
            { { 9, "m7" }, { 5, "maj7" }, { 0, "" }, { 7, "" } },
            { { 0, "" }, { 10, "" }, { 5, "" }, { 0, "sus4" } },
        };

        std::uint32_t seedOf(const std::string& name)
        {
            CORE_ASSERT(!name.empty());
            std::uint32_t seed = 2166136261u;
            for (const char letter : name)
            {
                seed = (seed ^ (std::uint32_t)letter) * 16777619u;
            }
            return seed % 1000003u;
        }

        int pick(std::uint32_t seed, int place, int count)
        {
            CORE_ASSERT(count > 0);
            const int chosen = std::min((int)(chance(seed, place) * (float)count), count - 1);
            CORE_ASSERT(chosen >= 0);
            return chosen;
        }

        // The keys of a chord that a layer can reach, from low to high
        std::vector<int> reach(const std::vector<int>& chord, float low, float high)
        {
            CORE_ASSERT(!chord.empty());
            CORE_ASSERT(low <= high);
            // Always far enough to have some choice
            const float middle = (low + high) * 0.5f;
            const float half = std::max((high - low) * 0.5f, 4.0f) + 1.0f;
            std::vector<int> keys;
            for (int key = (int)std::ceil(middle - half); key <= (int)(middle + half); key++)
            {
                if (std::find(chord.begin(), chord.end(), key % 12) != chord.end())
                {
                    keys.push_back(key);
                }
            }
            CORE_ASSERT(!keys.empty());
            return keys;
        }

        // How loud each of some even parts of a sound is, in decibels
        std::vector<float> levelsOf(const Stereo& sound, std::size_t count, float seconds)
        {
            CORE_ASSERT(count > 0);
            CORE_ASSERT(sound.left.samples.size() == sound.right.samples.size());
            std::vector<float> levels;
            const std::size_t samples = sound.left.samples.size();
            for (std::size_t m = 0; m < count; m++)
            {
                const std::size_t from = std::min((std::size_t)((float)m / (float)count * seconds * (float)RATE), samples);
                const std::size_t to = std::min((std::size_t)((float)(m + 1) / (float)count * seconds * (float)RATE), samples);
                double sum = 0.0;
                for (std::size_t i = from; i < to; i++)
                {
                    const float both = 0.5f * (sound.left.samples[i] + sound.right.samples[i]);
                    sum += (double)both * both;
                }
                levels.push_back(10.0f * std::log10((float)(sum / (double)std::max<std::size_t>(to - from, 1)) + 1e-12f));
            }
            return levels;
        }

        // Turns it up or down by so many decibels at the middle of each part, and smoothly between them
        void turnAlong(Stereo& sound, const std::vector<float>& change, float each)
        {
            CORE_ASSERT(!change.empty());
            CORE_ASSERT(each > 0.0f);
            sound.shape([change, each](float t)
            {
                const float place = std::clamp(t / each - 0.5f, 0.0f, (float)(change.size() - 1));
                const std::size_t before = (std::size_t)place;
                const std::size_t after = std::min(before + 1, change.size() - 1);
                return std::pow(10.0f, std::lerp(change[before], change[after], place - (float)before) / 20.0f);
            });
        }

        struct Start
        {
            float at;
            float force;
            int slot; // Its place in the pattern that comes round again and again
            int round; // Which time round this is
        };

        class Composer
        {
        public:
            explicit Composer(const Piece& piece) : mPiece(piece), mSeed(seedOf(piece.name))
            {
                CORE_ASSERT(piece.seconds > 1.0f);
                CORE_ASSERT(!piece.layers.empty());
                mEnding = piece.isLoop ? 0.0f : std::clamp(piece.seconds * 0.03f, 0.6f, 4.0f);
                // Whole pairs of bars, so a pattern has come round when a loop starts again
                const int bars = 2 * std::max((int)std::lround(piece.seconds / (usualBar() * 2.0f)), 1);
                mBar = piece.seconds / (float)bars;
                writeChords();
            }

            Stereo play()
            {
                Stereo whole(length());
                Stereo far(length());
                Stereo drums(length());
                for (std::size_t i = 0; i < mPiece.layers.size(); i++)
                {
                    const Layer& layer = mPiece.layers[i];
                    const std::uint32_t seed = mSeed * 31u + (std::uint32_t)i * 7919u;
                    Stereo part(length());
                    switch (layer.playing)
                    {
                    case Playing::STRUCK:
                        playStruck(layer, i, part, seed);
                        break;
                    case Playing::HELD:
                        playHeld(layer, part, seed);
                        break;
                    case Playing::HIT:
                        playHits(layer, i, part, seed);
                        break;
                    case Playing::AIR:
                        part = playAir(layer, length(), seed);
                        break;
                    }
                    part.fit(length());
                    pulse(part, layer);
                    balance(part, layer);
                    if (layer.playing == Playing::AIR)
                    {
                        part.gain(std::pow(10.0f, -hazeIn(layer) / 20.0f));
                        joinEnds(part);
                    }
                    const bool isFar = layer.playing == Playing::HELD || (layer.playing == Playing::STRUCK && layer.share < -14.0f);
                    (layer.playing == Playing::HIT ? drums : isFar ? far : whole).add(part);
                }
                for (std::size_t i = 0; i < mPiece.sweeps.size(); i++)
                {
                    whole.add(playSweep(mPiece.sweeps[i], 0.5f, mSeed + (std::uint32_t)i * 191u), mPiece.sweeps[i].at);
                }
                whole.fit(length());
                CORE_ASSERT(whole.seconds() > 1.0f);
                return finishRoom(whole, far, drums);
            }

        private:
            // Seconds in a bar. The steadiest of the loud layers knows best.
            [[nodiscard]] float usualBar() const
            {
                float gap = 60.0f / mPiece.tempo;
                float best = 0.55f;
                CORE_ASSERT(gap > 0.0f);
                for (const Layer& layer : mPiece.layers)
                {
                    const bool isRhythm = layer.playing == Playing::HIT || layer.playing == Playing::STRUCK;
                    if (isRhythm && layer.steady > best && layer.share > -14.0f && layer.gap > 0.08f)
                    {
                        best = layer.steady + 0.1f;
                        gap = layer.gap;
                    }
                }
                // Bounded: it doubles or halves towards the usual length
                while (gap < 1.4f)
                {
                    gap *= 2.0f;
                }
                CORE_ASSERT(gap >= 1.4f);
                return gap;
            }

            // A loop goes on a little, for its end to be folded over its start
            [[nodiscard]] float length() const { return mPiece.seconds + (mPiece.isLoop ? LOOP_OVERLAP : 0.0f); }

            [[nodiscard]] std::size_t momentAt(float t) const
            {
                CORE_ASSERT(t >= 0.0f);
                const float place = t / mPiece.seconds * (float)MOMENTS;
                return std::min((std::size_t)place, MOMENTS - 1);
            }

            [[nodiscard]] std::size_t lookAt(float t, std::size_t count) const
            {
                CORE_ASSERT(t >= 0.0f);
                CORE_ASSERT(count > 0);
                return std::min((std::size_t)(t / mPiece.seconds * (float)count), count - 1);
            }

            [[nodiscard]] bool isHeard(const Layer& layer, float from, float to) const
            {
                CORE_ASSERT(from <= to);
                const std::size_t last = lookAt(to, layer.level.size());
                for (std::size_t i = lookAt(from, layer.level.size()); i <= last; i++)
                {
                    if (layer.level[i] > UNHEARD)
                    {
                        return true;
                    }
                }
                return false;
            }

            // The keys of a layer at some moment, no more kinds than it uses. A place has no key to keep to.
            [[nodiscard]] std::vector<int> keysFor(const Layer& layer, const std::vector<int>& chord, std::uint32_t seed) const
            {
                CORE_ASSERT(!chord.empty());
                constexpr std::array<int, 12> ALL = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
                std::vector<int> keys = reach(mPiece.isPlace ? std::vector<int>(ALL.begin(), ALL.end()) : chord, layer.low, layer.high);
                const std::size_t most = (std::size_t)std::max(layer.pattern.kinds, 2);
                // Bounded: one fewer each time
                while (keys.size() > most)
                {
                    keys.erase(keys.begin() + 1 + pick(seed, 40 + (int)keys.size(), (int)keys.size() - 1));
                }
                CORE_ASSERT(!keys.empty());
                return keys;
            }

            // The piece has two rounds of chords, and turns to the second now and then
            void writeChords()
            {
                const std::vector<std::vector<Degree>>& all = mPiece.isMinor ? MINOR : MAJOR;
                const int first = pick(mSeed, 10, (int)all.size());
                const int second = (first + 1 + pick(mSeed, 11, (int)all.size() - 1)) % (int)all.size();
                const float beat = mBar / 4.0f;
                mTurn = std::max(std::round(mPiece.turn / (beat * 2.0f)), 1.0f) * beat * 2.0f;
                CORE_ASSERT(mTurn > 0.0f);
                const int count = (int)std::ceil(length() / mTurn) + 1;
                for (int i = 0; i < count; i++)
                {
                    const std::vector<Degree>& round = all[(std::size_t)(i / 8 % 4 == 2 ? second : first)];
                    // One that uses few notes hardly moves
                    const std::size_t most = mPiece.kinds <= 4 ? 1 : mPiece.kinds <= 6 ? std::min<std::size_t>(2, round.size()) : round.size();
                    const Degree& degree = round[(std::size_t)i % most];
                    const std::string kind = degree.pKind;
                    const bool isMinor = kind.starts_with('m') && !kind.starts_with("maj");
                    const int root = (mPiece.root + degree.up) % 12;
                    std::vector<int> chord = { root, (root + (kind == "sus4" ? 5 : isMinor ? 3 : 4)) % 12, (root + 7) % 12 };
                    if (kind.ends_with('7'))
                    {
                        chord.push_back((root + (kind == "maj7" ? 11 : 10)) % 12);
                    }
                    mChords.push_back(chord);
                }
            }

            [[nodiscard]] const std::vector<int>& chordAt(float t) const
            {
                CORE_ASSERT(t >= 0.0f);
                CORE_ASSERT(!mChords.empty());
                return mChords[std::min((std::size_t)(t / mTurn), mChords.size() - 1)];
            }

            // How many parts of a bar a layer keeps time with
            [[nodiscard]] int slotsOf(const Layer& layer) const
            {
                constexpr std::array<int, 10> USUAL = { 1, 2, 3, 4, 6, 8, 12, 16, 24, 32 };
                const float most = *std::max_element(layer.rate.begin(), layer.rate.end());
                const float gap = layer.steady > 0.55f ? layer.gap : std::min(layer.gap, 0.9f / std::max(most, 0.05f));
                const float wanted = mBar / std::max(gap, 0.05f);
                const auto away = [wanted](int slots) { return std::abs(std::log(wanted / (float)slots)); };
                const int found = *std::min_element(USUAL.begin(), USUAL.end(), [&away](int a, int b) { return away(a) < away(b); });
                CORE_ASSERT(found >= 1);
                return found;
            }

            // A drum that plays along with another keeps the other's pattern
            [[nodiscard]] std::size_t leaderOf(std::size_t place) const
            {
                CORE_ASSERT(place < mPiece.layers.size());
                for (int i = 0; i < 4; i++)
                {
                    const int along = mPiece.layers[place].along;
                    if (along < 0 || along >= (int)mPiece.layers.size())
                    {
                        break;
                    }
                    place = (std::size_t)along;
                }
                CORE_ASSERT(place < mPiece.layers.size());
                return place;
            }

            // Which places of a pattern are filled first
            [[nodiscard]] std::vector<int> ranksOf(int slots, int count, std::uint32_t seed) const
            {
                CORE_ASSERT(slots >= 1);
                CORE_ASSERT(count >= slots);
                std::vector<std::pair<float, int>> order;
                for (int slot = 0; slot < count; slot++)
                {
                    const int inBar = slot % slots;
                    const float strong = inBar == 0 ? 0.6f : inBar * 2 % slots == 0 ? 0.4f : inBar * 4 % slots == 0 ? 0.3f : 0.0f;
                    order.push_back({ -(strong + 0.75f * chance(seed, slot)), slot });
                }
                std::sort(order.begin(), order.end());
                std::vector<int> ranks((std::size_t)count);
                for (std::size_t i = 0; i < order.size(); i++)
                {
                    ranks[(std::size_t)order[i].second] = (int)i;
                }
                return ranks;
            }

            // How many places a pattern has before it comes round
            [[nodiscard]] static int countOf(const Layer& layer, int slots, float spacing)
            {
                CORE_ASSERT(slots >= 1);
                CORE_ASSERT(spacing > 0.0f);
                const bool isKnown = layer.playing == Playing::STRUCK && layer.pattern.alike > 0.12f && layer.pattern.round > spacing * 3.0f;
                const int found = isKnown ? (int)std::lround(layer.pattern.round / spacing) : slots * (slots < 4 ? 4 : 2);
                return std::clamp(std::max(found, slots), 4, 96);
            }

            // Every time a layer starts something
            [[nodiscard]] std::vector<Start> writeStarts(const Layer& layer, std::size_t place) const
            {
                CORE_ASSERT(!layer.rate.empty());
                const std::size_t leader = leaderOf(place);
                const std::uint32_t seed = mSeed + (std::uint32_t)leader * 977u + 3u;
                const Layer& timed = mPiece.layers[leader];
                const float usual = *std::max_element(layer.rate.begin(), layer.rate.end());
                std::vector<Start> starts;
                if (usual < 0.8f && layer.steady < 0.4f)
                {
                    writeLoose(layer, seed, starts);
                    return starts;
                }
                const int slots = slotsOf(timed);
                const float spacing = mBar / (float)slots;
                const int count = countOf(timed, slots, spacing);
                const std::vector<int> ranks = ranksOf(slots, count, seed);
                const int most = (int)(mPiece.seconds / spacing + 0.01f);
                const float stray = std::min(spacing * 0.08f, 0.02f) * (1.0f - layer.steady);
                CORE_ASSERT(spacing > 0.0f);
                for (int i = 0; i < most; i++)
                {
                    const float at = (float)i * spacing;
                    const std::size_t moment = momentAt(at);
                    const int slot = i % count;
                    const float share = std::clamp(layer.rate[moment] * spacing, 0.0f, 1.0f);
                    // One that keeps time seldom leaves a beat out
                    const float filled = layer.steady > 0.5f && share > 0.55f ? 1.0f : share;
                    if (!isHeard(layer, at, at) || (float)ranks[(std::size_t)slot] >= std::round(filled * (float)count))
                    {
                        continue;
                    }
                    const float uneven = layer.accent * (0.9f * chance(seed + 5, slot) + 0.5f * chance(seed + 6, i));
                    const float lift = i % slots == 0 ? 1.0f : 0.85f;
                    starts.push_back({ at + stray * chance(seed + 7, i), lift * std::pow(10.0f, -uneven / 20.0f), slot, i / count });
                }
                return starts;
            }

            // With no beat to keep to
            void writeLoose(const Layer& layer, std::uint32_t seed, std::vector<Start>& starts) const
            {
                float at = 0.3f * chance(seed, 1);
                int place = 0;
                // Bounded: every step is at least a twentieth of a second
                while (at < mPiece.seconds)
                {
                    const std::size_t moment = momentAt(at);
                    const float rate = std::max(layer.rate[moment], 0.05f);
                    CORE_ASSERT(rate > 0.0f);
                    if (isHeard(layer, at, at) && layer.rate[moment] > 0.0f)
                    {
                        starts.push_back({ at, 0.7f + 0.3f * chance(seed, 900 + place), place % 16, place / 16 });
                    }
                    at += std::clamp((0.55f + 0.9f * chance(seed, 300 + place)) / rate, 0.05f, 6.0f);
                    place++;
                }
                CORE_ASSERT(place > 0);
            }

            // Which of its keys a line plays at each place of its pattern: how far it leaps and how often it turns is up to the layer
            [[nodiscard]] std::vector<int> writeLine(const Layer& layer, int places, int most, std::uint32_t seed) const
            {
                CORE_ASSERT(places >= 1);
                CORE_ASSERT(most >= 1);
                const LineShape& pattern = layer.pattern;
                const float apart = std::max((layer.high - layer.low) / (float)std::max(most - 1, 1), 1.0f);
                const float usual = std::max(pattern.leap / apart, 1.0f);
                std::vector<int> line;
                int at = pick(seed, 700, most);
                int way = chance(seed, 701) < 0.5f ? 1 : -1;
                for (int i = 0; i < places; i++)
                {
                    line.push_back(at);
                    if (chance(seed, 710 + i * 3) < pattern.stays || most == 1)
                    {
                        continue;
                    }
                    way = chance(seed, 711 + i * 3) < pattern.turns ? -way : way;
                    const int leap = std::max((int)std::lround(usual * (0.4f + 1.2f * chance(seed, 712 + i * 3))), 1);
                    if (at + way * leap < 0 || at + way * leap >= most)
                    {
                        way = -way;
                    }
                    at = std::clamp(at + way * leap, 0, most - 1);
                }
                CORE_ASSERT((int)line.size() == places);
                return line;
            }

            // How many keys away a note slides in from, or 0 for one that starts where it stays
            [[nodiscard]] static float slideFor(const Layer& layer, int key, int before, std::uint32_t seed)
            {
                CORE_ASSERT(layer.slide.often >= 0.0f);
                CORE_ASSERT(layer.slide.keys >= 0.0f);
                if (chance(seed, 81) >= layer.slide.often)
                {
                    return 0.0f;
                }
                const float usual = layer.slide.keys * (0.6f + 0.9f * chance(seed, 82));
                const float way = before > 0 && before != key ? (before < key ? -1.0f : 1.0f) : chance(seed, 83) < 0.65f ? -1.0f : 1.0f;
                const float gap = before > 0 && before != key ? (float)std::abs(before - key) : usual;
                return way * (gap <= 5.0f ? gap : usual);
            }

            void playStruck(const Layer& layer, std::size_t place, Stereo& part, std::uint32_t seed) const
            {
                constexpr int PLACES = 96;
                // Only one with a knock starts at once, as anything else would click
                const float rise = std::max((layer.rise - 0.02f) * 0.7f, layer.knock > -14.0f ? 0.004f : 0.018f);
                const float held = std::max(layer.length * 1.1f, layer.fade);
                const std::vector<int> line = writeLine(layer, PLACES, 24, seed);
                const std::vector<int> other = writeLine(layer, PLACES, 24, seed + 77);
                CORE_ASSERT(held > 0.0f);
                int before = 0;
                for (const Start& start : writeStarts(layer, place))
                {
                    const std::uint32_t own = seed + (std::uint32_t)(start.at * 1000.0f);
                    const std::vector<int> keys = keysFor(layer, chordAt(start.at), seed);
                    const int count = (int)keys.size();
                    // Every fourth time round it goes another way at the end
                    const bool isTurned = start.round % 4 == 3 && start.slot % 8 >= 5;
                    const int step = foldIn((isTurned ? other : line)[(std::size_t)(start.slot % PLACES)], count);
                    const int more = std::min((int)(layer.together - 1.0f + chance(own, 1)), count - 1);
                    for (int i = 0; i <= more; i++)
                    {
                        const bool isDrone = i == 0 && layer.home > 0 && chance(own, 60) < 0.7f;
                        const int key = isDrone ? layer.home : keys[(std::size_t)((step + i * 2) % count)];
                        const float stray = mPiece.isPlace ? chance(own, 90 + i) - 0.5f : 0.0f;
                        const float from = i == 0 ? slideFor(layer, key, before, own) : 0.0f;
                        const LayerNote tone = { (float)key + stray, held, rise, 0.08f + layer.fade * 0.3f, std::min(start.force, 1.0f), from };
                        Stereo placed = playTone(layer, tone, seed, own + (std::uint32_t)i);
                        const float pan = std::min(layer.width, 1.0f) * 0.5f * (chance(own, 2 + i) - 0.5f);
                        placed.left.gain(1.0f - std::max(pan, 0.0f));
                        placed.right.gain(1.0f + std::min(pan, 0.0f));
                        part.add(placed, start.at + 0.008f * (float)i, start.force);
                        before = i == 0 ? key : before;
                    }
                }
                CORE_ASSERT(part.seconds() > 0.0f);
            }

            // Brings a step back within however many keys there are, turning round at the ends
            [[nodiscard]] static int foldIn(int step, int count)
            {
                CORE_ASSERT(step >= 0);
                CORE_ASSERT(count >= 1);
                const int turn = std::max(2 * count - 2, 1);
                const int place = step % turn;
                return place < count ? place : turn - place;
            }

            // Each voice goes from note to note in its own time, so they never all change at once
            void playHeld(const Layer& layer, Stereo& part, std::uint32_t seed) const
            {
                const int voices = std::clamp((int)std::lround(layer.voices), 1, 6);
                const float usual = std::clamp(layer.length, 0.8f, 90.0f);
                CORE_ASSERT(usual > 0.0f);
                std::vector<std::pair<int, float>> ringing((std::size_t)voices, { 0, 0.0f }); // Each voice's key, and until when
                for (int voice = 0; voice < voices; voice++)
                {
                    const std::uint32_t own = seed + (std::uint32_t)voice * 613u;
                    float at = voice == 0 ? 0.0f : std::min(usual, 12.0f) * chance(own, 1) * 0.6f;
                    int place = 0;
                    // Bounded: every step is at least half a second
                    while (at < mPiece.seconds)
                    {
                        if (!isHeard(layer, at, at))
                        {
                            at += 0.5f; // Until the moment it comes in
                            continue;
                        }
                        const float held = std::clamp(usual * (0.7f + 0.6f * chance(own, 10 + place)), 0.5f, mPiece.seconds);
                        const int before = ringing[(std::size_t)voice].first;
                        const int key = freeKey(layer, at, held, ringing, voice, own + (std::uint32_t)place * 7u);
                        ringing[(std::size_t)voice] = { key, at + held };
                        const float rise = std::clamp(layer.rise * 1.2f, 0.03f, held * 0.45f);
                        const float release = std::clamp(held * 0.3f, 0.15f, 4.0f);
                        const float stray = mPiece.isPlace ? chance(own, 400 + place) - 0.5f : 0.0f;
                        const float from = slideFor(layer, key, before, own + (std::uint32_t)place);
                        part.add(playTone(layer, { (float)key + stray, held, rise, release, 0.75f + 0.25f * chance(own, 300 + place), from }, seed, own + (std::uint32_t)place * 7u), at);
                        at += held;
                        place++;
                    }
                }
            }

            // A key for one voice that no other is on, if there is one
            [[nodiscard]] int freeKey(const Layer& layer, float at, float held, const std::vector<std::pair<int, float>>& ringing, int voice, std::uint32_t seed) const
            {
                CORE_ASSERT(voice >= 0 && voice < (int)ringing.size());
                CORE_ASSERT(held > 0.0f);
                // What outlasts its chord stays on notes that suit them all
                const std::vector<int> home = { mPiece.root % 12, (mPiece.root + 7) % 12, (mPiece.root + (mPiece.isMinor ? 3 : 4)) % 12, (mPiece.root + 2) % 12 };
                const std::vector<int> keys = keysFor(layer, held > mTurn * 1.6f ? home : chordAt(at + 0.1f), seed);
                const bool isDrone = voice == 0 && layer.home > 0;
                if (isDrone)
                {
                    return layer.home;
                }
                const int count = (int)keys.size();
                const int first = (voice * 2 + pick(seed, 200, 3)) % count;
                for (int i = 0; i < count; i++)
                {
                    const int key = keys[(std::size_t)((first + i) % count)];
                    const bool isTaken = std::any_of(ringing.begin(), ringing.end(), [key, at](const std::pair<int, float>& other) { return other.first == key && other.second > at + 0.1f; });
                    if (!isTaken)
                    {
                        return key;
                    }
                }
                return keys[(std::size_t)first];
            }

            void playHits(const Layer& layer, std::size_t place, Stereo& part, std::uint32_t seed) const
            {
                constexpr int KINDS = 12;
                std::vector<Stereo> hits;
            hits.reserve(KINDS);
                for (int i = 0; i < KINDS; i++)
                {
                    hits.push_back(playHit(layer, seed + (std::uint32_t)i * 53u));
                }
                CORE_ASSERT(hits.size() == KINDS);
                for (const Start& start : writeStarts(layer, place))
                {
                    part.add(hits[(std::size_t)pick(seed, 100 + start.slot + start.round * 3, KINDS)], start.at, start.force);
                }
                CORE_ASSERT(part.seconds() > 0.0f);
            }

            // How much quieter to play a hiss, in decibels, as where notes stand out clearly most of it was only their edges
            [[nodiscard]] float hazeIn(const Layer& layer) const
            {
                CORE_ASSERT(layer.low > 0.0f);
                CORE_ASSERT(layer.high > layer.low);
                const float middle = std::sqrt(layer.low * std::min(layer.high, 9000.0f));
                const float place = std::log(middle / 60.0f) / std::log(9000.0f / 60.0f) * (float)mPiece.clear.size();
                const std::size_t band = (std::size_t)std::clamp(place, 0.0f, (float)(mPiece.clear.size() - 1));
                return mPiece.isPlace ? 0.0f : std::clamp((mPiece.clear[band] - 9.0f) * 0.4f, 0.0f, 6.0f);
            }

            // What never stops fades out over its own start in a loop, or it would be twice as loud there
            void joinEnds(Stereo& part) const
            {
                CORE_ASSERT(mPiece.seconds > 0.0f);
                if (mPiece.isLoop)
                {
                    const float over = mPiece.seconds;
                    part.shape([over](float t) { return std::sqrt(std::clamp(std::min(t / LOOP_OVERLAP, (over + LOOP_OVERLAP - t) / LOOP_OVERLAP), 0.0f, 1.0f)); });
                }
                CORE_ASSERT(part.seconds() > 0.0f);
            }

            // Makes room for the drum on every beat
            void pulse(Stereo& part, const Layer& layer) const
            {
                if (layer.pulse.empty())
                {
                    return;
                }
                const float beat = mBar / std::max(std::round(mBar / layer.beat), 1.0f);
                CORE_ASSERT(beat > 0.0f);
                const std::vector<float>& line = layer.pulse;
                part.shape([beat, &line](float t)
                {
                    const float place = std::fmod(t, beat) / beat * (float)line.size() - 0.5f;
                    const float below = std::floor(place);
                    const std::size_t before = (std::size_t)((int)below + (int)line.size()) % line.size();
                    const std::size_t after = (before + 1) % line.size();
                    return std::pow(10.0f, std::lerp(line[before], line[after], place - below) / 20.0f);
                });
                CORE_ASSERT(part.seconds() > 0.0f);
            }

            // Turns a layer up and down so it comes and goes as it should
            void balance(Stereo& part, const Layer& layer) const
            {
                const std::size_t count = layer.level.size();
                CORE_ASSERT(count > 0);
                const std::vector<float> now = levelsOf(part, count, mPiece.seconds);
                std::vector<float> change(count, -90.0f);
                std::vector<float> found;
                // Over a few looks, or the quiet between two notes would be turned up
                const std::ptrdiff_t around = layer.playing == Playing::HELD || layer.playing == Playing::AIR ? 1 : 2;
                for (std::size_t m = 0; m < count; m++)
                {
                    double sum = 0.0;
                    double wanted = 0.0;
                    for (std::ptrdiff_t i = (std::ptrdiff_t)m - around; i <= (std::ptrdiff_t)m + around; i++)
                    {
                        const std::size_t place = (std::size_t)std::clamp<std::ptrdiff_t>(i, 0, (std::ptrdiff_t)count - 1);
                        const bool isIn = layer.level[place] > SILENT;
                        sum += isIn ? std::pow(10.0, now[place] / 10.0) : 0.0;
                        wanted += isIn ? std::pow(10.0, layer.level[place] / 10.0) : 0.0;
                    }
                    if (layer.level[m] > SILENT && sum > 1e-10)
                    {
                        change[m] = (float)(10.0 * std::log10(wanted / sum));
                        found.push_back(change[m]);
                    }
                }
                if (found.empty())
                {
                    part.gain(0.0f);
                    return;
                }
                std::nth_element(found.begin(), found.begin() + (std::ptrdiff_t)(found.size() / 2), found.end());
                const float usual = found[found.size() / 2];
                CORE_ASSERT(std::isfinite(usual));
                for (float& decibels : change)
                {
                    // A stray note in a quiet moment isn't made as loud as many
                    decibels = std::clamp(decibels, usual - 60.0f, usual + 9.0f);
                }
                turnAlong(part, change, mPiece.seconds / (float)count);
            }

            // Puts them all in one place, larger the longer its notes last. The drums stay close, or they'd wash over the rest.
            [[nodiscard]] Stereo finishRoom(const Stereo& near, const Stereo& far, const Stereo& drums) const
            {
                const auto isLong = [](float so, const Layer& layer)
                {
                    return so + (layer.playing == Playing::HELD ? 1.0f : layer.playing == Playing::STRUCK ? std::min(layer.fade, 1.0f) : 0.0f);
                };
                const float slow = std::accumulate(mPiece.layers.begin(), mPiece.layers.end(), 0.0f, isLong) / (float)mPiece.layers.size();
                CORE_ASSERT(slow >= 0.0f);
                Stereo whole = inRoom(near, { 0.6f + 2.0f * slow, 0.45f + 0.4f * slow, 6000.0f, 0.06f + 0.1f * slow });
                whole.add(inRoom(far, { 1.4f + 2.4f * slow, 0.6f + 0.35f * slow, 4500.0f, 0.12f + 0.22f * slow }));
                whole.add(inRoom(drums, { 0.35f, 0.3f, 7000.0f, 0.05f }));
                whole.fit(length());
                if (mEnding > 0.0f)
                {
                    const float over = mPiece.seconds;
                    const float ending = mEnding;
                    whole.shape([over, ending](float t) { return std::clamp((over - t) / ending, 0.0f, 1.0f); });
                }
                CORE_ASSERT(whole.seconds() > 1.0f);
                return whole;
            }

            const Piece& mPiece;
            std::uint32_t mSeed;
            float mEnding = 0.0f;
            float mBar = 2.0f; // Seconds
            float mTurn = 4.0f; // Seconds each chord lasts
            std::vector<std::vector<int>> mChords; // The notes of each, from 0 for C to 11
        };

        // Turns each moment up or down so the piece swells and settles as it should
        void follow(Stereo& sound, const Piece& piece)
        {
            const std::size_t count = piece.looks.size();
            if (!CORE_ASSERT(count > 0) || !CORE_ASSERT(sound.left.samples.size() > count))
            {
                return;
            }
            const std::vector<float> now = levelsOf(sound, count, sound.seconds());
            std::vector<float> change(count);
            for (std::size_t m = 0; m < count; m++)
            {
                change[m] = piece.looks[m] - now[m];
            }
            std::vector<float> smooth(count);
            for (std::size_t m = 0; m < count; m++)
            {
                // Between beats it's left alone
                smooth[m] = 0.25f * change[m == 0 ? 0 : m - 1] + 0.5f * change[m] + 0.25f * change[std::min(m + 1, count - 1)];
            }
            std::vector<float> sorted = smooth;
            std::sort(sorted.begin(), sorted.end());
            const float most = sorted[count * 9 / 10];
            CORE_ASSERT(std::isfinite(most));
            for (float& decibels : smooth)
            {
                decibels = std::clamp(decibels - most, -50.0f, 3.0f);
            }
            turnAlong(sound, smooth, sound.seconds() / (float)count);
        }

        std::vector<Colour> coloursOf(const Piece& piece)
        {
            std::vector<Colour> colours;
            for (const std::array<float, 20>& moment : piece.colours)
            {
                Colour colour = {};
                for (std::size_t i = 0; i < colour.size(); i++)
                {
                    // Each of the piece's is two of these, sloping towards its neighbour
                    const std::size_t own = i / 2;
                    const std::size_t next = i % 2 == 0 ? (own == 0 ? 0 : own - 1) : std::min(own + 1, moment.size() - 1);
                    colour[i] = std::lerp(moment[own], moment[next], 0.25f) - 3.0f;
                }
                colours.push_back(colour);
            }
            CORE_ASSERT(colours.size() == piece.colours.size());
            return colours;
        }

        // What rings on after the end is heard at the start again, then the start is added on for finishWide to fold away
        void wrap(Sound& sound, float seconds)
        {
            const std::size_t length = (std::size_t)(seconds * (float)RATE);
            const std::size_t fold = (std::size_t)(LOOP_OVERLAP * (float)RATE);
            if (!CORE_ASSERT(length > fold * 2))
            {
                return;
            }
            sound.samples.resize(length + fold);
            constexpr std::size_t SOFT = RATE / 200; // So the first beat doesn't click after the quiet before it
            for (std::size_t i = 0; i < SOFT; i++)
            {
                sound.samples[i] *= (float)i / (float)SOFT;
            }
            for (std::size_t i = 0; i < fold; i++)
            {
                sound.samples[i] += sound.samples[length + i];
            }
            for (std::size_t i = 0; i < fold; i++)
            {
                const float t = (float)i / (float)fold;
                sound.samples[i] /= std::sqrt(t) + std::sqrt(1.0f - t);
                sound.samples[length + i] = sound.samples[i];
            }
        }

        // What's wrong with how a layer's notes slide or its drops ring, or nothing
        std::string findSmallFault(const Layer& layer)
        {
            const Drip& drip = layer.drip;
            if (!(layer.slide.seconds > 0.0f) || !(layer.slide.often >= 0.0f) || !(layer.slide.keys >= 0.0f))
            {
                return "a slide has to take more than 0 seconds, and can't be less than never or no keys away";
            }
            if (drip.low > 0.0f && (!(drip.high >= drip.low) || !(drip.fade > 0.0f) || !(drip.tailFade > 0.0f)))
            {
                return "a drip's low and high have to be in that order, and its fades above 0";
            }
            CORE_ASSERT(std::isfinite(layer.slide.seconds));
            CORE_ASSERT(std::isfinite(drip.low));
            return {};
        }

        // What's wrong with one layer, or nothing
        std::string findFault(const Layer& layer)
        {
            const bool hasNotes = layer.playing == Playing::STRUCK || layer.playing == Playing::HELD;
            const auto isBad = [](float value) { return !std::isfinite(value) || value < 0.0f; };
            if (layer.low <= 0.0f || layer.high < layer.low || (hasNotes && layer.high > 127.0f))
            {
                return hasNotes ? "a layer's low and high have to be piano keys, in that order" : "a layer's low and high have to be in hertz, in that order";
            }
            if (!hasNotes && (layer.low < 40.0f || layer.low > 14000.0f || layer.high <= layer.low))
            {
                return "a drum or air has to be between 40 and 14000 hertz";
            }
            if (!hasNotes && layer.colour.size() > countColours(layer))
            {
                return "a layer has more colours than fit above its low";
            }
            if (layer.gap <= 0.0f || layer.fade <= 0.0f || layer.length <= 0.0f || layer.beat <= 0.0f || layer.pitch <= 0.0f)
            {
                return "a layer's gap, fade, length, beat and pitch have to be above 0";
            }
            if (std::any_of(layer.rate.begin(), layer.rate.end(), isBad))
            {
                return "a layer can't start less than never";
            }
            CORE_ASSERT(std::isfinite(layer.share));
            CORE_ASSERT(layer.voices >= 0.0f);
            return findSmallFault(layer);
        }

        std::string findFault(const Sweep& sweep)
        {
            CORE_ASSERT(std::isfinite(sweep.level));
            CORE_ASSERT(std::isfinite(sweep.at));
            const bool isGood = sweep.at >= 0.0f && sweep.seconds > 0.0f && sweep.from > 0.0f && sweep.to > 0.0f;
            return isGood ? std::string() : "a sweep can't start before 0, and its seconds and pitches have to be above 0";
        }

        std::string findFault(const Piece& piece)
        {
            if (piece.name.empty() || piece.layers.empty())
            {
                return "it needs a name and a layer";
            }
            if (piece.seconds <= 1.0f || (piece.isLoop && piece.seconds <= LOOP_OVERLAP * 2.0f))
            {
                return "it's too short, as a loop has to be over 6 seconds and anything else over 1";
            }
            if (piece.tempo <= 0.0f || piece.turn <= 0.0f || piece.root < 0)
            {
                return "its tempo and turn have to be above 0, and its root not below";
            }
            for (const Layer& layer : piece.layers)
            {
                const std::string fault = findFault(layer);
                if (!fault.empty())
                {
                    return fault;
                }
            }
            for (const Sweep& sweep : piece.sweeps)
            {
                const std::string fault = findFault(sweep);
                if (!fault.empty())
                {
                    return fault;
                }
            }
            CORE_ASSERT(piece.seconds > 1.0f);
            CORE_ASSERT(!piece.layers.empty());
            return {};
        }

        // Fills in what was left out of its layers
        Piece complete(Piece piece)
        {
            CORE_ASSERT(!piece.layers.empty());
            for (Layer& layer : piece.layers)
            {
                if (layer.level.empty())
                {
                    layer.level = { layer.share };
                }
                const std::vector<float> known = layer.rate.empty() ? std::vector<float>{ 1.0f / layer.gap } : layer.rate;
                layer.rate.resize(MOMENTS);
                for (std::size_t i = 0; i < MOMENTS; i++)
                {
                    layer.rate[i] = known[i * known.size() / MOMENTS];
                }
                CORE_ASSERT(!layer.level.empty());
            }
            return piece;
        }
    }

    core::Result<Stereo> composePiece(const Piece& piece)
    {
        const std::string fault = findFault(piece);
        if (!fault.empty())
        {
            return core::Result<Stereo>::failure(piece.name + ": " + fault);
        }
        const Piece whole = complete(piece);
        Stereo sound = Composer(whole).play();
        CORE_ASSERT(sound.seconds() >= piece.seconds - 0.1f);
        // Evening out drops would only make the air behind them come and go
        const bool isDripping = std::ranges::any_of(piece.layers, [](const Layer& layer) { return layer.drip.low > 0.0f; });
        if (piece.stir != Stir{})
        {
            stirLike(sound, piece.stir, isDripping ? 1.1f : 1.8f);
        }
        if (!piece.colours.empty())
        {
            colourLike(sound, coloursOf(piece), isDripping ? 2.0f : 9.0f);
        }
        if (piece.isLoop)
        {
            wrap(sound.left, piece.seconds);
            wrap(sound.right, piece.seconds);
            return sound;
        }
        if (!piece.looks.empty())
        {
            follow(sound, piece);
        }
        CORE_ASSERT(sound.seconds() > 1.0f);
        return sound;
    }
}
