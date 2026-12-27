#include "editor/SoundDraft.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>
#include <set>

#include <core/Assert.h>
#include <core/Numbers.h>
#include <synth/Finish.h>

namespace editor
{
    using Done = SoundDraft::Done;
    using Chosen = SoundDraft::Chosen;

    namespace
    {
        constexpr const char* NO_PART = "drag over a part of the sound first, to choose it";

        // Whatever rings on is heard over what follows, and what's longer or shorter moves that along
        std::size_t applyTo(SoundMix& mix, int track, const Chosen& part, const synth::Change& change, std::span<const float> values)
        {
            SoundMix::Track& each = mix.tracks[(std::size_t)track];
            synth::Sides sides = synth::applyChange(SoundMix::take(each, part.from, part.to), mix.rate, change, values);
            const std::size_t before = part.to - part.from;
            const std::size_t after = sides.front().size();
            CORE_ASSERT(after > 0);
            if (change.length == synth::ChangeLength::RINGS)
            {
                const synth::Sides under = SoundMix::take(each, part.to, part.from + after);
                sides.resize(std::max(sides.size(), under.size()), sides.front());
                for (std::size_t s = 0; s < sides.size(); s++)
                {
                    const std::vector<float>& other = under[std::min(s, under.size() - 1)];
                    std::transform(other.begin(), other.end(), sides[s].begin() + (std::ptrdiff_t)before, sides[s].begin() + (std::ptrdiff_t)before, [](float one, float two) { return one + two; });
                }
                SoundMix::clear(each, part.from, part.from + after);
                SoundMix::put(each, part.from, std::move(sides));
                return before;
            }
            SoundMix::clear(each, part.from, part.to);
            SoundMix::shift(each, part.to, (std::ptrdiff_t)after - (std::ptrdiff_t)before);
            SoundMix::put(each, part.from, std::move(sides));
            CORE_ASSERT(change.length == synth::ChangeLength::OWN || after == before);
            return after;
        }
    }

    void SoundDraft::choose(Chosen chosen)
    {
        const int last = std::max((int)mMix.tracks.size() - 1, 0);
        chosen = { std::clamp(std::min(chosen.first, chosen.last), 0, last), std::clamp(std::max(chosen.first, chosen.last), 0, last), std::min(chosen.from, chosen.to), std::max(chosen.from, chosen.to) };
        const bool isOther = chosen.first != mChosen.first || chosen.last != mChosen.last || chosen.from != mChosen.from || chosen.to != mChosen.to;
        mChosen = chosen;
        isOther ? endTrial() : void();
        CORE_ASSERT(mChosen.first <= mChosen.last);
    }

    core::Result<int> SoundDraft::find(const std::string& name) const
    {
        const auto it = std::find_if(mMix.tracks.begin(), mMix.tracks.end(), [&name](const SoundMix::Track& track) { return track.name == name; });
        const std::optional<int> number = core::readWhole(name);
        if (it != mMix.tracks.end())
        {
            return (int)(it - mMix.tracks.begin());
        }
        CORE_ASSERT(mMix.tracks.size() < 100000);
        return number.has_value() && *number >= 1 && *number <= (int)mMix.tracks.size() ? core::Result<int>(*number - 1) : core::Result<int>::failure("it has no track called " + name);
    }

    Chosen SoundDraft::findPart() const
    {
        Chosen part = mChosen;
        CORE_ASSERT(part.from <= part.to);
        if (part.isPart())
        {
            return part;
        }
        part.from = std::numeric_limits<std::size_t>::max();
        part.to = 0;
        for (int i = part.first; i <= part.last && i < (int)mMix.tracks.size(); i++)
        {
            const SoundMix::Track& track = mMix.tracks[(std::size_t)i];
            part.from = track.clips.empty() ? part.from : std::min(part.from, track.getStart());
            part.to = std::max(part.to, track.getEnd());
        }
        part.from = std::min(part.from, part.to);
        CORE_ASSERT(part.from <= part.to);
        return part;
    }

    void SoundDraft::change(SoundMix mix, const std::string& what, unsigned int gesture)
    {
        CORE_ASSERT(!what.empty());
        const bool isSame = gesture != 0 && gesture == mGesture && !mPast.empty();
        if (!isSame)
        {
            mPast.push_back({ std::move(mMix), what, mChosen, mStep });
            forget();
        }
        mGesture = gesture;
        gesture < TRIALS ? endTrial() : void();
        mMix = std::move(mix);
        mFuture.clear();
        mVersion++;
        mLast++;
        mStep = mLast;
        CORE_ASSERT(!mPast.empty());
    }

    // The oldest steps, once they take too much of the computer's memory
    void SoundDraft::forget()
    {
        std::set<const SoundMix::Samples*> seen;
        std::size_t kept = 0;
        std::size_t first = mPast.size();
        CORE_ASSERT(!mPast.empty());
        for (; first > 0 && kept <= MOST_KEPT && mPast.size() - first < MOST_STEPS; first--)
        {
            for (const SoundMix::Track& track : mPast[first - 1].mix.tracks)
            {
                std::for_each(track.clips.begin(), track.clips.end(), [&seen, &kept](const SoundMix::Clip& clip) { kept += seen.insert(clip.pSamples.get()).second ? clip.pSamples->countFrames() * clip.pSamples->getSides().size() : 0; });
            }
        }
        mPast.erase(mPast.begin(), mPast.begin() + (std::ptrdiff_t)first);
        CORE_ASSERT(mPast.size() <= MOST_STEPS);
    }

    void SoundDraft::put(Step& step)
    {
        std::swap(mMix, step.mix);
        std::swap(mChosen, step.chosen);
        std::swap(mStep, step.number);
        endTrial();
        mVersion++;
        mGesture = 0;
        CORE_ASSERT(mStep <= mLast);
    }

    bool SoundDraft::undo()
    {
        if (mPast.empty())
        {
            return false;
        }
        CORE_ASSERT(mPast.size() + mFuture.size() < 100000);
        Step step = std::move(mPast.back());
        mPast.pop_back();
        put(step);
        mFuture.push_back(std::move(step));
        CORE_ASSERT(!mFuture.empty());
        return true;
    }

    bool SoundDraft::redo()
    {
        if (mFuture.empty())
        {
            return false;
        }
        CORE_ASSERT(mPast.size() + mFuture.size() < 100000);
        Step step = std::move(mFuture.back());
        mFuture.pop_back();
        put(step);
        mPast.push_back(std::move(step));
        CORE_ASSERT(!mPast.empty());
        return true;
    }

    std::vector<synth::Sides> SoundDraft::copy() const
    {
        std::vector<synth::Sides> pieces;
        const Chosen part = findPart();
        CORE_ASSERT(part.first >= 0);
        for (int i = part.first; part.isPart() && i <= part.last && i < (int)mMix.tracks.size(); i++)
        {
            pieces.push_back(SoundMix::take(mMix.tracks[(std::size_t)i], part.from, part.to));
        }
        CORE_ASSERT(pieces.size() <= mMix.tracks.size());
        return pieces;
    }

    Done SoundDraft::remove()
    {
        const Chosen part = mChosen;
        if (!part.isPart() || mMix.tracks.empty())
        {
            return Done::failure(NO_PART);
        }
        CORE_ASSERT(part.first >= 0 && part.last < (int)mMix.tracks.size());
        SoundMix next = mMix;
        for (int i = part.first; i <= part.last; i++)
        {
            SoundMix::Track& track = next.tracks[(std::size_t)i];
            SoundMix::clear(track, part.from, part.to);
            SoundMix::shift(track, part.to, -(std::ptrdiff_t)(part.to - part.from));
        }
        change(std::move(next), "Delete");
        mChosen.to = mChosen.from;
        CORE_ASSERT(!mChosen.isPart());
        return true;
    }

    Done SoundDraft::silence()
    {
        if (!mChosen.isPart() || mMix.tracks.empty())
        {
            return Done::failure(NO_PART);
        }
        CORE_ASSERT(mChosen.first >= 0 && mChosen.last < (int)mMix.tracks.size());
        SoundMix next = mMix;
        for (int i = mChosen.first; i <= mChosen.last; i++)
        {
            SoundMix::clear(next.tracks[(std::size_t)i], mChosen.from, mChosen.to);
        }
        change(std::move(next), "Silence");
        CORE_ASSERT(mChosen.isPart());
        return true;
    }

    // Of all the tracks, as they'd otherwise no longer fit each other
    Done SoundDraft::keepOnly()
    {
        const Chosen part = mChosen;
        if (!part.isPart() || part.from >= mMix.countFrames())
        {
            return Done::failure(NO_PART);
        }
        SoundMix next = mMix;
        for (SoundMix::Track& track : next.tracks)
        {
            SoundMix::clear(track, 0, part.from);
            SoundMix::clear(track, part.to, std::max(track.getEnd(), part.to));
            SoundMix::shift(track, part.from, -(std::ptrdiff_t)part.from);
        }
        change(std::move(next), "Keep Only This");
        mChosen.from = 0;
        mChosen.to = 0;
        CORE_ASSERT(!mChosen.isPart());
        CORE_ASSERT(mMix.countFrames() <= part.to - part.from);
        return true;
    }

    Done SoundDraft::split()
    {
        SoundMix next = mMix;
        std::size_t before = 0;
        std::size_t after = 0;
        for (int i = mChosen.first; i <= mChosen.last && i < (int)next.tracks.size(); i++)
        {
            SoundMix::Track& track = next.tracks[(std::size_t)i];
            before += track.clips.size();
            SoundMix::split(track, mChosen.from);
            SoundMix::split(track, mChosen.to);
            after += track.clips.size();
        }
        if (after == before)
        {
            return Done::failure("click inside a sound first, where it's to be split");
        }
        CORE_ASSERT(after > before);
        CORE_ASSERT(next.countFrames() == mMix.countFrames());
        change(std::move(next), "Split");
        return true;
    }

    Done SoundDraft::paste(const std::vector<synth::Sides>& pieces, int rate)
    {
        if (pieces.empty() || pieces.front().empty() || !CORE_ASSERT(rate > 0))
        {
            return Done::failure("nothing has been copied yet");
        }
        SoundMix next = mMix;
        const std::size_t at = mChosen.from;
        std::size_t longest = 0;
        for (std::size_t i = 0; i < pieces.size(); i++)
        {
            const std::size_t place = (std::size_t)mChosen.first + i;
            place >= next.tracks.size() ? next.tracks.push_back({ .name = "Track " + std::to_string(place + 1) }) : void();
            SoundMix::Track& track = next.tracks[place];
            synth::Sides sides = pieces[i];
            std::for_each(sides.begin(), sides.end(), [rate, &next](std::vector<float>& side) { side = synth::resample(side, rate, next.rate); });
            const std::size_t count = sides.front().size();
            if (mChosen.isPart())
            {
                SoundMix::clear(track, at, mChosen.to);
                SoundMix::shift(track, mChosen.to, -(std::ptrdiff_t)(mChosen.to - at));
            }
            if (!SoundMix::isFree(track, at, at + count))
            {
                SoundMix::split(track, at);
                SoundMix::shift(track, at, (std::ptrdiff_t)count);
            }
            SoundMix::put(track, at, std::move(sides));
            longest = std::max(longest, count);
        }
        change(std::move(next), "Paste");
        choose({ mChosen.first, mChosen.first + (int)pieces.size() - 1, at, at + longest });
        CORE_ASSERT(mChosen.isPart());
        return true;
    }

    Done SoundDraft::apply(const synth::Change& change, std::span<const float> values)
    {
        if (!mTrial.has_value() || mTrial->pChange != &change)
        {
            const Chosen part = findPart();
            if (!part.isPart())
            {
                return Done::failure("there's nothing on that track to change");
            }
            mTrials++;
            mTrial = Trial{ .pChange = &change, .values = {}, .before = mMix, .part = part, .chosen = mChosen, .gesture = mTrials };
        }
        Trial& trial = *mTrial;
        trial.values.assign(values.begin(), values.end());
        SoundMix next = trial.before;
        std::size_t longest = 0;
        for (int i = trial.part.first; i <= trial.part.last && i < (int)next.tracks.size(); i++)
        {
            longest = std::max(longest, applyTo(next, i, trial.part, change, values));
        }
        this->change(std::move(next), change.pLabel, trial.gesture);
        mChosen.to = trial.chosen.isPart() ? trial.chosen.from + longest : mChosen.to;
        CORE_ASSERT(mTrial.has_value());
        return true;
    }

    float SoundDraft::measure(const SoundMix& mix)
    {
        constexpr std::size_t MOST_SECONDS = 20; // A long one is measured around its loudest moment
        synth::Sides sides = mix.render(SoundMix::Hearing::ALL);
        std::vector<float> all = std::move(sides.front());
        std::for_each(sides.begin() + 1, sides.end(), [&all](const std::vector<float>& side) { std::transform(all.begin(), all.end(), side.begin(), all.begin(), [](float one, float two) { return (one + two) * 0.5f; }); });
        const std::size_t most = MOST_SECONDS * (std::size_t)mix.rate;
        if (all.size() > most)
        {
            const auto loudest = std::max_element(all.begin(), all.end(), [](float one, float two) { return std::abs(one) < std::abs(two); });
            const std::size_t middle = (std::size_t)(loudest - all.begin());
            const std::size_t from = std::min(middle > most / 2 ? middle - most / 2 : 0, all.size() - most);
            all = std::vector<float>(all.begin() + (std::ptrdiff_t)from, all.begin() + (std::ptrdiff_t)(from + most));
        }
        CORE_ASSERT(mix.rate > 0);
        CORE_ASSERT(all.size() <= most);
        return synth::loudness(all, mix.rate);
    }

    Done SoundDraft::matchLoudness()
    {
        constexpr float SILENT = -80.0f;
        SoundMix next = mMix;
        const float loudness = measure(next);
        if (loudness < SILENT)
        {
            return Done::failure("there's nothing to hear in it yet");
        }
        next.gain *= std::pow(10.0f, (USUAL_LOUDNESS - loudness) / 20.0f);
        CORE_ASSERT(std::isfinite(next.gain));
        CORE_ASSERT(next.gain > 0.0f);
        change(std::move(next), "As Loud as Others");
        return true;
    }

    void SoundDraft::addTrack(const std::string& name, synth::Sides sides, int rate, std::size_t at)
    {
        CORE_ASSERT(rate > 0);
        SoundMix next = mMix;
        const bool isEmpty = next.tracks.empty() || (next.tracks.size() == 1 && next.tracks.front().clips.empty() && !sides.empty());
        isEmpty ? next.tracks.clear() : void(); // Its first sound goes in the place of nothing
        next.rate = isEmpty ? rate : next.rate;
        std::string free = name.empty() ? "Track" : name;
        for (int i = 2; std::any_of(next.tracks.begin(), next.tracks.end(), [&free](const SoundMix::Track& track) { return track.name == free; }); i++)
        {
            free = (name.empty() ? "Track" : name) + " " + std::to_string(i);
        }
        std::for_each(sides.begin(), sides.end(), [rate, &next](std::vector<float>& side) { side = synth::resample(side, rate, next.rate); });
        next.tracks.push_back({ .name = free });
        SoundMix::put(next.tracks.back(), at, std::move(sides));
        change(std::move(next), "Add " + free);
        choose({ (int)mMix.tracks.size() - 1, (int)mMix.tracks.size() - 1, at, at });
        CORE_ASSERT(!mMix.tracks.empty());
    }

    void SoundDraft::removeTrack(int track)
    {
        if (track < 0 || track >= (int)mMix.tracks.size())
        {
            return;
        }
        SoundMix next = mMix;
        const std::string what = "Remove " + next.tracks[(std::size_t)track].name;
        next.tracks.erase(next.tracks.begin() + track);
        change(std::move(next), what);
        choose({ track, track, mChosen.from, mChosen.from });
        CORE_ASSERT(mChosen.first >= 0);
    }

    void SoundDraft::setTrack(int track, const SoundMix::Track& settings, const std::string& what, unsigned int gesture)
    {
        if (!CORE_ASSERT(track >= 0 && track < (int)mMix.tracks.size()))
        {
            return;
        }
        SoundMix next = mMix;
        SoundMix::Track& each = next.tracks[(std::size_t)track];
        std::vector<SoundMix::Clip> clips = std::move(each.clips);
        each = settings;
        each.clips = std::move(clips);
        each.gain = std::clamp(each.gain, 0.0f, 100.0f);
        each.side = std::clamp(each.side, -1.0f, 1.0f);
        CORE_ASSERT(std::isfinite(each.gain) && std::isfinite(each.side));
        change(std::move(next), what, gesture);
    }

    void SoundDraft::setAlone(int track, bool isAlone)
    {
        if (CORE_ASSERT(track >= 0 && track < (int)mMix.tracks.size()))
        {
            mMix.tracks[(std::size_t)track].isAlone = isAlone;
            mVersion++;
        }
    }

    bool SoundDraft::isClip(int track, std::size_t clip) const
    {
        return track >= 0 && track < (int)mMix.tracks.size() && clip < mMix.tracks[(std::size_t)track].clips.size();
    }

    std::size_t SoundDraft::moveClip(int track, std::size_t clip, int to, std::size_t at, unsigned int gesture)
    {
        if (!CORE_ASSERT(isClip(track, clip)) || !CORE_ASSERT(to >= 0 && to < (int)mMix.tracks.size()))
        {
            return clip;
        }
        SoundMix next = mMix;
        std::vector<SoundMix::Clip>& from = next.tracks[(std::size_t)track].clips;
        SoundMix::Clip moved = from[clip];
        from.erase(from.begin() + (std::ptrdiff_t)clip);
        SoundMix::Track& other = next.tracks[(std::size_t)to];
        std::vector<std::size_t> places = { at, 0 }; // Where it's wanted, or up against another
        for (const SoundMix::Clip& each : other.clips)
        {
            places.push_back(each.getEnd());
            each.at >= moved.count ? places.push_back(each.at - moved.count) : void();
        }
        std::size_t nearest = other.getEnd();
        const auto measureTo = [at](std::size_t place) { return place > at ? place - at : at - place; };
        for (const std::size_t place : places)
        {
            nearest = SoundMix::isFree(other, place, place + moved.count) && measureTo(place) < measureTo(nearest) ? place : nearest;
        }
        moved.at = nearest;
        CORE_ASSERT(SoundMix::isFree(other, moved.at, moved.getEnd()));
        const auto it = std::find_if(other.clips.begin(), other.clips.end(), [&moved](const SoundMix::Clip& each) { return each.at > moved.at; });
        const std::size_t index = (std::size_t)(it - other.clips.begin());
        other.clips.insert(it, std::move(moved));
        change(std::move(next), "Move", gesture);
        return index;
    }

    void SoundDraft::fadeClip(int track, std::size_t clip, std::size_t in, std::size_t out, unsigned int gesture)
    {
        if (!CORE_ASSERT(isClip(track, clip)))
        {
            return;
        }
        SoundMix next = mMix;
        SoundMix::Clip& each = next.tracks[(std::size_t)track].clips[clip];
        const bool isIn = in != each.fadeIn;
        each.fadeIn = std::min(in, each.count - (isIn ? std::min(each.fadeOut, each.count) : 0));
        each.fadeOut = std::min(out, each.count - each.fadeIn);
        CORE_ASSERT(each.fadeIn + each.fadeOut <= each.count);
        change(std::move(next), "Fade", gesture);
    }

    void SoundDraft::trimClip(int track, std::size_t clip, std::size_t from, std::size_t to, unsigned int gesture)
    {
        if (!CORE_ASSERT(isClip(track, clip)))
        {
            return;
        }
        SoundMix next = mMix;
        std::vector<SoundMix::Clip>& clips = next.tracks[(std::size_t)track].clips;
        SoundMix::Clip& each = clips[clip];
        constexpr std::size_t LEAST = 32;
        const std::size_t first = std::max(each.at - std::min(each.at, each.from), clip > 0 ? clips[clip - 1].getEnd() : 0); // As far as its recording goes, or another is in the way
        const std::size_t last = std::min(each.at + each.pSamples->countFrames() - each.from, clip + 1 < clips.size() ? clips[clip + 1].at : std::numeric_limits<std::size_t>::max());
        const std::size_t end = each.getEnd();
        const std::size_t start = std::clamp(from, first, end - std::min(LEAST, each.count));
        const std::size_t stop = std::clamp(to, std::min(start + LEAST, last), last);
        each.from = each.from + start - each.at;
        each.at = start;
        each.count = stop - start;
        each.fadeIn = std::min(each.fadeIn, each.count);
        each.fadeOut = std::min(each.fadeOut, each.count - each.fadeIn);
        CORE_ASSERT(each.count > 0 && each.from + each.count <= each.pSamples->countFrames());
        change(std::move(next), "Trim", gesture);
    }
}
