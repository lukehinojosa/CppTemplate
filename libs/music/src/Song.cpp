#include "music/Song.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>

#include <core/Assert.h>
#include <core/Numbers.h>
#include <synth/Sound.h>

namespace music
{
    namespace
    {
        template <typename Named>
        int findNamed(const std::vector<Named>& all, const std::string& name)
        {
            const auto it = std::find_if(all.begin(), all.end(), [&name](const Named& each) { return each.name == name; });
            const int number = core::readWhole(name).value_or(0);
            CORE_ASSERT(all.size() < 100000);
            return it != all.end() ? (int)(it - all.begin()) : number >= 1 && number <= (int)all.size() ? number - 1 : -1;
        }
    }

    int Swing::move(int tick) const
    {
        constexpr float FURTHEST = 1.0f / 3.0f;
        CORE_ASSERT(step > 0);
        CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
        if (tick % (BEAT / 3) == 0 && step == BEAT / 2)
        {
            return tick; // Threes are already where swing would put them
        }
        const int pair = step * 2;
        const int within = ((tick % pair) + pair) % pair;
        const float by = amount * FURTHEST * (float)step;
        // What's between them is stretched along, so that nothing changes places
        const float moved = within <= step ? (float)within * ((float)step + by) / (float)step : (float)step + by + (float)(within - step) * ((float)step - by) / (float)step;
        return tick - within + (int)std::lround(moved);
    }

    int Song::findInstrument(const std::string& name) const
    {
        return findNamed(instruments, name);
    }

    int Song::findPattern(const std::string& name) const
    {
        return findNamed(patterns, name);
    }

    int Song::findPart(const std::string& name) const
    {
        return findNamed(parts, name);
    }

    int Song::countBars() const
    {
        int bars = 0;
        for (const Block& block : blocks)
        {
            bars = std::max(bars, block.getEnd());
        }
        for (const Part& part : parts)
        {
            bars = std::max(bars, part.getEnd());
        }
        CORE_ASSERT(bars >= 0);
        return bars;
    }

    void Song::sortNotes(int pattern)
    {
        if (!CORE_ASSERT(pattern >= 0 && pattern < (int)patterns.size()))
        {
            return;
        }
        std::vector<Note>& notes = patterns[(std::size_t)pattern].notes;
        std::stable_sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) { return a.instrument != b.instrument ? a.instrument < b.instrument : a.start != b.start ? a.start < b.start : a.key < b.key; });
        CORE_ASSERT(notes.empty() || notes.front().instrument >= 0);
    }

    void Song::removeInstrument(int instrument)
    {
        if (!CORE_ASSERT(instrument >= 0 && instrument < (int)instruments.size()))
        {
            return;
        }
        instruments.erase(instruments.begin() + instrument);
        for (Pattern& pattern : patterns)
        {
            std::erase_if(pattern.notes, [instrument](const Note& note) { return note.instrument == instrument; });
            for (Note& note : pattern.notes)
            {
                note.instrument -= note.instrument > instrument ? 1 : 0;
                CORE_ASSERT(note.instrument >= 0);
            }
        }
    }

    void Song::removePattern(int pattern)
    {
        if (!CORE_ASSERT(pattern >= 0 && pattern < (int)patterns.size()))
        {
            return;
        }
        patterns.erase(patterns.begin() + pattern);
        std::erase_if(blocks, [pattern](const Block& block) { return block.pattern == pattern; });
        for (Block& block : blocks)
        {
            block.pattern -= block.pattern > pattern ? 1 : 0;
            CORE_ASSERT(block.pattern >= 0);
        }
    }

    std::string getKeyName(int key)
    {
        constexpr std::array<const char*, 12> NAMES = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
        CORE_ASSERT(key >= 0 && key < 128);
        return NAMES[(std::size_t)(((key % 12) + 12) % 12)] + std::to_string(key / 12 - 1);
    }

    int findKey(const std::string& name)
    {
        const std::optional<int> number = core::readWhole(name);
        const core::Result<int> pitch = number.has_value() ? core::Result<int>(*number) : synth::pitchOf(name);
        const int key = pitch.isOk() ? pitch.getValue() : -1;
        return key >= 0 && key < 128 ? key : -1;
    }
}
