#include "music/Harmony.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iterator>

#include <core/Assert.h>

namespace music
{
    namespace
    {
        constexpr std::array<const char*, 12> ROOTS = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };

        const std::vector<ScaleKind>& getKinds()
        {
            static const std::vector<ScaleKind> KINDS = {
                { "major", "Major", "Bright and happy", { 0, 2, 4, 5, 7, 9, 11 } },
                { "minor", "Minor", "Sad or serious", { 0, 2, 3, 5, 7, 8, 10 } },
                { "major five", "Major, five notes", "Open and simple. Nothing in it can sound wrong.", { 0, 2, 4, 7, 9 } },
                { "minor five", "Minor, five notes", "Rock, blues and folk. Nothing in it can sound wrong.", { 0, 3, 5, 7, 10 } },
                { "blues", "Blues", "Rough and soulful", { 0, 3, 5, 6, 7, 10 } },
                { "dark minor", "Dark minor", "Castles, vampires and drama", { 0, 2, 3, 5, 7, 8, 11 } },
                { "dorian", "Dorian", "Old tales, sea shanties and jazz", { 0, 2, 3, 5, 7, 9, 10 } },
                { "lydian", "Lydian", "Flying, wonder and space", { 0, 2, 4, 6, 7, 9, 11 } },
                { "mixolydian", "Mixolydian", "Folk dances and adventure", { 0, 2, 4, 5, 7, 9, 10 } },
                { "phrygian", "Phrygian", "Danger and deserts", { 0, 1, 3, 5, 7, 8, 10 } },
                { "desert", "Desert", "Bazaars and snakes", { 0, 1, 4, 5, 7, 8, 10 } },
                { "whole", "Whole steps", "Dreams, and things gone strange", { 0, 2, 4, 6, 8, 10 } },
            };
            return KINDS;
        }

        const ScaleKind* findKind(const std::string& name)
        {
            const std::vector<ScaleKind>& kinds = getKinds();
            const auto it = std::find_if(kinds.begin(), kinds.end(), [&name](const ScaleKind& kind) { return kind.pName == name; });
            return it != kinds.end() ? &*it : nullptr;
        }

        struct ChordName
        {
            const char* pName;
            std::vector<int> steps;
        };
    }

    std::span<const ScaleKind> listScales()
    {
        return getKinds();
    }

    std::string getScaleName(const Scale& scale)
    {
        CORE_ASSERT(scale.root >= 0 && scale.root < 12);
        return scale.kind.empty() ? std::string() : std::string(ROOTS[(std::size_t)scale.root % 12]) + " " + scale.kind;
    }

    std::optional<Scale> readScale(const std::string& name)
    {
        const std::size_t space = name.find(' ');
        if (name.empty() || name == "all")
        {
            return Scale{ 0, "" };
        }
        std::string root = name.substr(0, space);
        root.size() == 2 && root[1] == 'b' ? root = getKeyName(std::max(findKey(root + "4"), 0)) : root;
        root.size() > 1 && root.back() >= '0' && root.back() <= '9' ? root.pop_back() : void();
        const auto it = std::find(ROOTS.begin(), ROOTS.end(), root);
        const std::string kind = space < name.size() ? name.substr(space + 1) : "major";
        if (it == ROOTS.end() || findKind(kind) == nullptr)
        {
            return {};
        }
        return Scale{ (int)(it - ROOTS.begin()), kind };
    }

    bool doesFit(const Scale& scale, int key)
    {
        const ScaleKind* pKind = findKind(scale.kind);
        const int step = ((key - scale.root) % 12 + 12) % 12;
        return pKind == nullptr || std::find(pKind->steps.begin(), pKind->steps.end(), step) != pKind->steps.end();
    }

    int findFitting(const Scale& scale, int key)
    {
        for (int away = 0; away < 12; away++)
        {
            if (doesFit(scale, key + away))
            {
                return key + away;
            }
            if (doesFit(scale, key - away))
            {
                return key - away;
            }
        }
        CORE_ASSERT(false);
        return key;
    }

    int climb(const Scale& scale, int key, int notes)
    {
        const int way = notes < 0 ? -1 : 1;
        int at = findFitting(scale, key);
        for (int left = std::abs(notes); left > 0; left--)
        {
            at = way > 0 ? at + 1 : at - 1;
            for (int i = 0; i < 12 && !doesFit(scale, at); i++)
            {
                at += way;
            }
        }
        CORE_ASSERT(doesFit(scale, at));
        return at;
    }

    std::vector<int> buildChord(const Scale& scale, int key, ChordKind kind)
    {
        const ScaleKind* pKind = findKind(scale.kind);
        const bool isWhole = pKind != nullptr && pKind->steps.size() == 7; // Others skip notes, so every second one is no chord
        const int root = findFitting(scale, key);
        CORE_ASSERT(root >= 0);
        const Scale usual = isWhole ? scale : Scale{ (root % 12 + 12) % 12, doesFit(scale, root + 3) && !doesFit(scale, root + 4) ? "minor" : "major" };
        std::vector<int> keys = { root };
        if (kind == ChordKind::TWO)
        {
            keys.push_back(root + 7);
            keys.push_back(root + 12);
            return keys;
        }
        keys.push_back(climb(usual, root, 2));
        keys.push_back(climb(usual, root, 4));
        kind == ChordKind::FOUR ? keys.push_back(climb(usual, root, 6)) : void();
        CORE_ASSERT(std::is_sorted(keys.begin(), keys.end()));
        return keys;
    }

    std::string nameChord(const std::vector<int>& keys)
    {
        static const std::vector<ChordName> NAMES = {
            { "", { 0, 4, 7 } }, { "m", { 0, 3, 7 } }, { "7", { 0, 4, 7, 10 } }, { "maj7", { 0, 4, 7, 11 } }, { "m7", { 0, 3, 7, 10 } }, { "dim", { 0, 3, 6 } },
            { "aug", { 0, 4, 8 } }, { "sus4", { 0, 5, 7 } }, { "sus2", { 0, 2, 7 } }, { "5", { 0, 7 } }, { "m7b5", { 0, 3, 6, 10 } }, { "6", { 0, 4, 7, 9 } }, { "m(maj7)", { 0, 3, 7, 11 } },
        };
        std::vector<int> sorted = keys;
        std::sort(sorted.begin(), sorted.end());
        for (const int root : sorted) // The lowest first, as that's what it's usually called by
        {
            std::vector<int> steps;
            std::transform(sorted.begin(), sorted.end(), std::back_inserter(steps), [root](int key) { return ((key - root) % 12 + 12) % 12; });
            std::sort(steps.begin(), steps.end());
            steps.erase(std::unique(steps.begin(), steps.end()), steps.end());
            const auto it = std::find_if(NAMES.begin(), NAMES.end(), [&steps](const ChordName& each) { return each.steps == steps; });
            if (it != NAMES.end())
            {
                CORE_ASSERT(root >= 0);
                return std::string(ROOTS[(std::size_t)root % 12]) + it->pName;
            }
        }
        return {};
    }

    Scale guessScale(std::span<const Note> notes)
    {
        std::array<float, 12> heard{};
        for (const Note& note : notes)
        {
            heard[(std::size_t)note.key % 12] += (float)note.length;
        }
        Scale best;
        float most = -1.0f;
        for (int root = 0; root < 12; root++)
        {
            for (const char* pKind : { "major", "minor" })
            {
                const Scale scale{ root, pKind };
                float fits = heard[(std::size_t)root] * 0.6f + heard[(std::size_t)(root + 7) % 12] * 0.3f; // Home is heard the most
                fits += heard[(std::size_t)(root + (pKind[1] == 'a' ? 4 : 3)) % 12] * 0.2f;
                for (int step = 0; step < 12; step++)
                {
                    fits += doesFit(scale, step) ? heard[(std::size_t)step] : 0.0f;
                }
                best = fits > most ? scale : best;
                most = std::max(most, fits);
            }
        }
        CORE_ASSERT(!best.kind.empty());
        return best;
    }
}
