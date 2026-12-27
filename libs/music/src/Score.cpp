#include "music/Score.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "Patch.h"

namespace music
{
    namespace
    {
        const Patch RECORDED{ .kind = Patch::Kind::RECORDING, .gain = 0.9f, .attack = 0.0008f, .release = 0.12f };

        Score::Track prepareTrack(const Instrument& instrument, bool isHeard, const SoundLoader& loadSound)
        {
            Score::Track track;
            const SoundKind* pKind = findSound(instrument.sound);
            track.isDrums = pKind != nullptr && pKind->isDrums;
            track.pPatch = findPatch(instrument.sound);
            if (track.pPatch == nullptr)
            {
                track.recordings = track.isDrums ? getKit(instrument.sound) : loadSound != nullptr ? loadSound(instrument.sound) : nullptr;
                track.pPatch = &RECORDED;
            }
            if (track.recordings != nullptr && !track.isDrums && !track.recordings->empty() && track.recordings->front().home != instrument.home)
            {
                std::vector<Recording> moved = *track.recordings;
                moved.front().home = instrument.home;
                track.recordings = std::make_shared<const std::vector<Recording>>(std::move(moved));
            }
            const float volume = isHeard ? instrument.volume : 0.0f;
            const float side = std::clamp(instrument.side, -1.0f, 1.0f);
            track.left = volume * std::sqrt((1.0f - side) * 0.5f);
            track.right = volume * std::sqrt((1.0f + side) * 0.5f);
            track.room = instrument.room;
            track.bright = instrument.bright;
            track.soft = instrument.soft;
            track.ring = instrument.ring;
            track.from = instrument.from;
            CORE_ASSERT(track.pPatch != nullptr);
            CORE_ASSERT(volume >= 0.0f);
            return track;
        }

        // Again and again for as long as it's played
        void addBlock(const Song& song, const Block& block, std::vector<Score::Event>& events)
        {
            if (!CORE_ASSERT(block.pattern >= 0 && block.pattern < (int)song.patterns.size()) || !CORE_ASSERT(block.bars > 0))
            {
                return;
            }
            const Pattern& pattern = song.patterns[(std::size_t)block.pattern];
            const int bar = song.meter.getBar();
            const int start = block.bar * bar;
            const int end = block.getEnd() * bar;
            for (int from = start; from < end; from += std::max(pattern.bars, 1) * bar)
            {
                for (const Note& note : pattern.notes)
                {
                    if (note.start >= pattern.bars * bar || from + note.start >= end)
                    {
                        continue;
                    }
                    const int tick = std::clamp(from + findPlayed(song, pattern, note), start, end - 1);
                    const int stop = std::min(tick + note.length, end);
                    events.push_back({ tick, std::max(stop - tick, 1), note.key, note.loud, note.instrument });
                }
            }
        }
    }

    int findPlayed(const Song& song, const Pattern& pattern, const Note& note)
    {
        CORE_ASSERT(pattern.tight >= 0.0f && pattern.tight <= 1.0f);
        CORE_ASSERT(note.start >= 0);
        const float written = (float)song.swing.move(note.start);
        const float played = (float)(note.start + note.late);
        // One that wasn't played in is always on the beat
        return note.late == 0 ? (int)written : (int)std::lround(played + (written - played) * pattern.tight);
    }

    std::shared_ptr<const Score> prepare(const Song& song, const SoundLoader& loadSound)
    {
        std::shared_ptr<Score> score = std::make_shared<Score>();
        score->meter = song.meter;
        score->bars = std::max(song.countBars(), 1);
        score->ticksPerSample = 1.0 / (song.getSecondsPerTick() * RATE);
        score->volume = song.volume;
        score->parts = song.parts;
        std::sort(score->parts.begin(), score->parts.end(), [](const Part& a, const Part& b) { return a.bar < b.bar; });
        for (const Instrument& instrument : song.instruments)
        {
            score->tracks.push_back(prepareTrack(instrument, !instrument.isOff, loadSound));
        }
        for (const Block& block : song.blocks)
        {
            addBlock(song, block, score->events);
        }
        std::stable_sort(score->events.begin(), score->events.end(), [](const Score::Event& a, const Score::Event& b) { return a.tick < b.tick; });
        CORE_ASSERT(score->ticksPerSample > 0.0);
        CORE_ASSERT(score->tracks.size() == song.instruments.size());
        return score;
    }

    std::shared_ptr<const Score> preparePattern(const Song& song, int pattern, const SoundLoader& loadSound)
    {
        Song only = song;
        only.blocks.clear();
        only.parts.clear();
        if (CORE_ASSERT(pattern >= 0 && pattern < (int)song.patterns.size()))
        {
            only.blocks.push_back({ .pattern = pattern, .bars = song.patterns[(std::size_t)pattern].bars });
        }
        CORE_ASSERT(only.parts.empty());
        return prepare(only, loadSound);
    }
}
