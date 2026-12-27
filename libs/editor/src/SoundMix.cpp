#include "editor/SoundMix.h"

#include <algorithm>
#include <cmath>
#include <span>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    SoundMix::Samples::Samples(synth::Sides sides) : mSides(std::move(sides))
    {
        if (!CORE_ASSERT(!mSides.empty()))
        {
            mSides.emplace_back();
        }
        const std::size_t count = countFrames();
        std::for_each(mSides.begin(), mSides.end(), [count](std::vector<float>& side) { side.resize(count, 0.0f); });
        mGroups.resize(count / GROUP);
        for (std::size_t i = 0; i < mGroups.size(); i++)
        {
            for (const std::vector<float>& side : mSides)
            {
                const std::ranges::minmax_result<float> found = std::ranges::minmax(std::span<const float>(side).subspan(i * GROUP, GROUP));
                mGroups[i] = { std::min(mGroups[i].low, found.min), std::max(mGroups[i].high, found.max) };
            }
        }
        CORE_ASSERT(mGroups.size() * GROUP <= count);
    }

    SoundMix::Samples::Reach SoundMix::Samples::findReach(std::size_t from, std::size_t to) const
    {
        Reach reach{ 1.0e9f, -1.0e9f };
        to = std::min(to, countFrames());
        const std::size_t first = (from + GROUP - 1) / GROUP;
        const std::size_t last = to / GROUP;
        const auto look = [this, &reach](std::size_t start, std::size_t end)
        {
            for (const std::vector<float>& side : mSides)
            {
                std::for_each(side.begin() + (std::ptrdiff_t)start, side.begin() + (std::ptrdiff_t)end, [&reach](float sample) { reach = { std::min(reach.low, sample), std::max(reach.high, sample) }; });
            }
        };
        if (from >= to)
        {
            return {};
        }
        if (first >= last)
        {
            look(from, to);
            return reach;
        }
        CORE_ASSERT(last <= mGroups.size());
        look(from, first * GROUP);
        std::for_each(mGroups.begin() + (std::ptrdiff_t)first, mGroups.begin() + (std::ptrdiff_t)last, [&reach](const Reach& group) { reach = { std::min(reach.low, group.low), std::max(reach.high, group.high) }; });
        look(last * GROUP, to);
        CORE_ASSERT(reach.low <= reach.high);
        return reach;
    }

    float SoundMix::Clip::getLevel(std::size_t place) const
    {
        const std::size_t left = count > place ? count - place : 0;
        const float in = place < fadeIn ? (float)place / (float)fadeIn : 1.0f;
        const float out = left < fadeOut ? (float)left / (float)fadeOut : 1.0f;
        return in * out;
    }

    int SoundMix::Track::countSides() const
    {
        const bool isWide = std::any_of(clips.begin(), clips.end(), [](const Clip& clip) { return clip.pSamples->getSides().size() > 1; });
        return isWide ? 2 : 1;
    }

    std::size_t SoundMix::countFrames() const
    {
        std::size_t end = 0;
        std::for_each(tracks.begin(), tracks.end(), [&end](const Track& track) { end = std::max(end, track.getEnd()); });
        return end;
    }

    int SoundMix::countSides() const
    {
        return std::any_of(tracks.begin(), tracks.end(), [](const Track& track) { return track.countSides() > 1 || (track.side != 0.0f && !track.clips.empty()); }) ? 2 : 1;
    }

    synth::Sides SoundMix::render(Hearing hearing) const
    {
        const bool isAnyAlone = hearing == Hearing::ALONE && std::any_of(tracks.begin(), tracks.end(), [](const Track& track) { return track.isAlone; });
        synth::Sides out((std::size_t)countSides(), std::vector<float>(countFrames(), 0.0f));
        for (const Track& track : tracks)
        {
            if (isAnyAlone ? !track.isAlone : track.isMuted)
            {
                continue;
            }
            for (const Clip& clip : track.clips)
            {
                const synth::Sides& sides = clip.pSamples->getSides();
                for (std::size_t s = 0; s < out.size(); s++)
                {
                    const std::vector<float>& side = sides[std::min(s, sides.size() - 1)];
                    const float level = gain * track.gain * std::clamp(s == 0 ? 1.0f - track.side : 1.0f + track.side, 0.0f, 1.0f);
                    for (std::size_t i = 0; i < clip.count; i++)
                    {
                        out[s][clip.at + i] += side[clip.from + i] * clip.getLevel(i) * level;
                    }
                }
            }
        }
        const float peak = synth::findPeak(out);
        constexpr float KNEE = 0.8f;
        constexpr float OVER = 1.0001f; // Files go a hair further down than up
        for (std::size_t s = 0; peak > OVER && s < out.size(); s++)
        {
            std::transform(out[s].begin(), out[s].end(), out[s].begin(), [](float sample)
            {
                const float over = (std::abs(sample) - KNEE) / (1.0f - KNEE);
                return over > 0.0f ? std::copysign(KNEE + (1.0f - KNEE) * std::tanh(over), sample) : sample;
            });
        }
        CORE_ASSERT(std::isfinite(peak));
        CORE_ASSERT(!out.empty());
        return out;
    }

    synth::Sides SoundMix::take(const Track& track, std::size_t from, std::size_t to)
    {
        synth::Sides out((std::size_t)track.countSides(), std::vector<float>(to > from ? to - from : 0, 0.0f));
        CORE_ASSERT(from <= to);
        for (const Clip& clip : track.clips)
        {
            const synth::Sides& sides = clip.pSamples->getSides();
            for (std::size_t s = 0; s < out.size(); s++)
            {
                const std::vector<float>& side = sides[std::min(s, sides.size() - 1)];
                for (std::size_t at = std::max(clip.at, from); at < std::min(clip.getEnd(), to); at++)
                {
                    out[s][at - from] = side[clip.from + at - clip.at] * clip.getLevel(at - clip.at);
                }
            }
        }
        CORE_ASSERT(!out.empty());
        return out;
    }

    void SoundMix::split(Track& track, std::size_t at)
    {
        const auto it = std::find_if(track.clips.begin(), track.clips.end(), [at](const Clip& clip) { return clip.at < at && at < clip.getEnd(); });
        if (it == track.clips.end())
        {
            return;
        }
        Clip first = *it;
        const std::size_t place = at - first.at;
        if (place < first.fadeIn || first.getEnd() - at < first.fadeOut) // A fade can't be shared, so it becomes part of the sound
        {
            first.pSamples = std::make_shared<Samples>(take(track, first.at, first.getEnd()));
            first.from = 0;
            first.fadeIn = 0;
            first.fadeOut = 0;
        }
        Clip second = first;
        first.count = place;
        first.fadeOut = 0;
        second.at = at;
        second.from += place;
        second.count -= place;
        second.fadeIn = 0;
        CORE_ASSERT(first.count > 0 && second.count > 0);
        *it = std::move(first);
        track.clips.insert(it + 1, std::move(second));
        CORE_ASSERT(!isFree(track, at, at + 1));
    }

    void SoundMix::clear(Track& track, std::size_t from, std::size_t to)
    {
        CORE_ASSERT(from <= to);
        split(track, from);
        split(track, to);
        std::erase_if(track.clips, [from, to](const Clip& clip) { return clip.at >= from && clip.getEnd() <= to; });
        CORE_ASSERT(isFree(track, from, to));
    }

    void SoundMix::shift(Track& track, std::size_t from, std::ptrdiff_t by)
    {
        for (Clip& clip : track.clips)
        {
            if (clip.at >= from)
            {
                CORE_ASSERT((std::ptrdiff_t)clip.at + by >= 0);
                clip.at = (std::size_t)std::max<std::ptrdiff_t>((std::ptrdiff_t)clip.at + by, 0);
            }
        }
        CORE_ASSERT(std::is_sorted(track.clips.begin(), track.clips.end(), [](const Clip& a, const Clip& b) { return a.at < b.at; }));
    }

    void SoundMix::put(Track& track, std::size_t at, synth::Sides sides)
    {
        if (sides.empty() || sides.front().empty())
        {
            return;
        }
        Clip clip;
        clip.pSamples = std::make_shared<Samples>(std::move(sides));
        clip.count = clip.pSamples->countFrames();
        clip.at = at;
        CORE_ASSERT(isFree(track, clip.at, clip.getEnd()));
        const auto it = std::find_if(track.clips.begin(), track.clips.end(), [at](const Clip& other) { return other.at > at; });
        track.clips.insert(it, std::move(clip));
        CORE_ASSERT(!track.clips.empty());
    }

    bool SoundMix::isFree(const Track& track, std::size_t from, std::size_t to)
    {
        return std::none_of(track.clips.begin(), track.clips.end(), [from, to](const Clip& clip) { return clip.at < to && from < clip.getEnd(); });
    }

    bool SoundMix::isPlain() const
    {
        const Track* pOnly = tracks.size() == 1 ? &tracks.front() : nullptr;
        return pOnly != nullptr && pOnly->side == 0.0f && !pOnly->isMuted && std::all_of(pOnly->clips.begin(), pOnly->clips.end(), [](const Clip& clip) { return clip.fadeIn == 0 && clip.fadeOut == 0; });
    }
}
