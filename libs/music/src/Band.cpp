#include "Band.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace music
{
    namespace
    {
        constexpr int CLICKER = -1; // Instead of an instrument
        const Patch CLICKED{ .kind = Patch::Kind::RECORDING, .gain = 0.55f, .attack = 0.0005f, .release = 0.05f };

        Recording makeClick(float hertz)
        {
            Recording click{ .samples = std::vector<float>((std::size_t)RATE / 20), .home = -1 };
            for (std::size_t i = 0; i < click.samples.size(); i++)
            {
                const float t = (float)i / (float)RATE;
                click.samples[i] = std::sin(2.0f * std::numbers::pi_v<float> * hertz * t) * std::exp(-t / 0.008f);
            }
            CORE_ASSERT(hertz > 0.0f);
            CORE_ASSERT(!click.samples.empty());
            return click;
        }

        const Recording* findRecording(const Score::Track& track, int key)
        {
            if (track.recordings == nullptr || track.recordings->empty())
            {
                return nullptr;
            }
            const auto it = std::min_element(track.recordings->begin(), track.recordings->end(), [key](const Recording& a, const Recording& b) { return std::abs(a.home - key) < std::abs(b.home - key); });
            CORE_ASSERT(key >= 0);
            CORE_ASSERT(it != track.recordings->end());
            return &*it;
        }
    }

    Player::Band::Band() : mVoices(VOICES), mClicks{ makeClick(1760.0f), makeClick(1174.0f) }
    {
    }

    void Player::Band::setScore(const Score& score)
    {
        CORE_ASSERT(score.ticksPerSample > 0.0);
        for (Voice& voice : mVoices)
        {
            const VoiceStart& start = voice.getStart();
            const bool isKept = start.instrument == CLICKER || (start.instrument < (int)score.tracks.size() && (start.pOwner == nullptr || score.tracks[(std::size_t)start.instrument].recordings.get() == start.pOwner));
            voice.isOn() && !isKept ? voice.stopNow() : void();
        }
        mpScore = &score;
        mWanted = mWanted < (int)score.parts.size() ? mWanted : -1;
        if (place.isPlaying)
        {
            mTick = mTick < score.getEnd() ? mTick : 0.0;
            mNext = (std::size_t)(std::lower_bound(score.events.begin(), score.events.end(), mTick, [](const Score::Event& event, double tick) { return event.tick < tick; }) - score.events.begin());
            findRange();
        }
        CORE_ASSERT(mNext <= score.events.size());
    }

    void Player::Band::findRange()
    {
        const int bar = mpScore->meter.getBar();
        mPart = -1;
        mRangeEnd = mpScore->getEnd();
        CORE_ASSERT(bar > 0);
        for (std::size_t i = 0; i < mpScore->parts.size(); i++)
        {
            const Part& part = mpScore->parts[i];
            if (mTick < part.getEnd() * bar && mTick >= part.bar * bar)
            {
                mPart = (int)i;
                mRangeEnd = part.getEnd() * bar;
                return;
            }
            mRangeEnd = part.bar * bar > mTick ? std::min(mRangeEnd, part.bar * bar) : mRangeEnd;
        }
        CORE_ASSERT(mRangeEnd >= 0);
    }

    void Player::Band::enter(int tick)
    {
        CORE_ASSERT(mpScore != nullptr);
        mTick = tick;
        mBeat = (std::int64_t)std::ceil((double)tick / BEAT);
        mNext = (std::size_t)(std::lower_bound(mpScore->events.begin(), mpScore->events.end(), tick, [](const Score::Event& event, int at) { return event.tick < at; }) - mpScore->events.begin());
        findRange();
        CORE_ASSERT(mNext <= mpScore->events.size());
    }

    void Player::Band::startAt(int bar, int countIn)
    {
        if (mpScore == nullptr || !CORE_ASSERT(bar >= 0) || !CORE_ASSERT(countIn >= 0))
        {
            return;
        }
        const int first = bar < mpScore->bars ? bar : 0;
        enter(first * mpScore->meter.getBar());
        mTick -= (double)countIn * mpScore->meter.getBar();
        mBeat -= (std::int64_t)countIn * mpScore->meter.beats;
        mWanted = -1;
        place.isPlaying = true;
        mIsFresh = true;
    }

    void Player::Band::obey(const Order& order)
    {
        CORE_ASSERT(order.loud >= 0.0f);
        switch (order.kind)
        {
        case Order::Kind::PLAY:
            std::for_each(mVoices.begin(), mVoices.end(), [](Voice& voice) { voice.isOn() ? voice.stopSoon() : void(); });
            startAt(order.first, order.second);
            break;
        case Order::Kind::STOP:
            place.isPlaying = false;
            std::for_each(mVoices.begin(), mVoices.end(), [](Voice& voice) { voice.letGo(); });
            break;
        case Order::Kind::GO:
            mWanted = mpScore != nullptr && order.first >= 0 && order.first < (int)mpScore->parts.size() ? order.first : -1;
            mWhen = (When)order.second;
            break;
        case Order::Kind::PRESS:
            startNote({ .key = order.second, .loud = order.loud, .instrument = order.first }, true);
            break;
        case Order::Kind::LET_GO:
            letGo(order.first, order.second);
            break;
        case Order::Kind::LET_GO_ALL:
            std::for_each(mVoices.begin(), mVoices.end(), [](Voice& voice) { voice.getStart().life < 0 ? voice.letGo() : void(); });
            break;
        }
        CORE_ASSERT(mWanted < 0 || mpScore != nullptr);
    }

    void Player::Band::letGo(int instrument, int key)
    {
        CORE_ASSERT(key >= 0);
        CORE_ASSERT(instrument >= 0);
        for (Voice& voice : mVoices)
        {
            const VoiceStart& start = voice.getStart();
            voice.isOn() && start.instrument == instrument && start.key == key && start.life < 0 ? voice.letGo() : void();
        }
    }

    Voice& Player::Band::findVoice()
    {
        Voice* pBest = &mVoices.front();
        for (Voice& voice : mVoices)
        {
            if (!voice.isOn())
            {
                return voice;
            }
            const bool isBetter = voice.isLetGo() != pBest->isLetGo() ? voice.isLetGo() : voice.getAge() > pBest->getAge();
            pBest = isBetter ? &voice : pBest;
        }
        CORE_ASSERT(pBest != nullptr);
        CORE_ASSERT(pBest->isOn());
        return *pBest;
    }

    void Player::Band::startNote(const Score::Event& event, bool isByHand)
    {
        if (mpScore == nullptr || event.instrument < 0 || event.instrument >= (int)mpScore->tracks.size() || !CORE_ASSERT(event.key >= 0 && event.key < 128))
        {
            return;
        }
        const Score::Track& track = mpScore->tracks[(std::size_t)event.instrument];
        const Recording* pRecording = findRecording(track, event.key);
        for (Voice& voice : mVoices)
        {
            const VoiceStart& other = voice.getStart();
            const bool isSame = voice.isOn() && other.instrument == event.instrument;
            const bool isChoked = isSame && pRecording != nullptr && pRecording->choke > 0 && other.pRecording != nullptr && other.pRecording->choke == pRecording->choke;
            isChoked || (isSame && other.key == event.key && !track.isDrums) ? voice.stopSoon() : void();
        }
        const int life = isByHand ? -1 : std::max((int)((double)event.length / mpScore->ticksPerSample), 1);
        findVoice().start({ .pPatch = track.pPatch, .pRecording = pRecording, .pOwner = track.recordings.get(), .instrument = event.instrument, .key = event.key, .loud = event.loud, .bright = track.bright, .soft = track.soft, .ring = track.ring, .isHeld = !track.isDrums, .life = life });
        CORE_ASSERT(track.pPatch != nullptr);
    }

    void Player::Band::click(bool isBar)
    {
        const Recording& sound = mClicks[isBar ? 0 : 1];
        CORE_ASSERT(!sound.samples.empty());
        CORE_ASSERT(mpScore != nullptr);
        findVoice().start({ .pPatch = &CLICKED, .pRecording = &sound, .instrument = CLICKER, .loud = isBar ? 1.0f : 0.75f, .isHeld = false });
    }

    int Player::Band::findChange() const
    {
        const bool isInside = mWanted >= 0 && mWhen != When::END;
        const int unit = mWhen == When::BEAT ? BEAT : mpScore->meter.getBar();
        const int next = ((int)std::floor(mTick / unit) + 1) * unit;
        CORE_ASSERT(unit > 0);
        CORE_ASSERT(mRangeEnd >= 0);
        return isInside ? std::min(next, mRangeEnd) : mRangeEnd;
    }

    void Player::Band::moveOn(const Wishes& wishes)
    {
        const int bar = mpScore->meter.getBar();
        const Part* pPart = mPart >= 0 && mPart < (int)mpScore->parts.size() ? &mpScore->parts[(std::size_t)mPart] : nullptr;
        CORE_ASSERT(bar > 0);
        if (mWanted >= 0)
        {
            const Part& wanted = mpScore->parts[(std::size_t)mWanted];
            mWanted = -1;
            std::for_each(mVoices.begin(), mVoices.end(), [](Voice& voice) { voice.getStart().life >= 0 ? voice.letGo() : void(); });
            enter(wanted.bar * bar);
            return;
        }
        if (pPart != nullptr && pPart->next == Next::ROUND && wishes.isRound)
        {
            enter(pPart->bar * bar);
            return;
        }
        if (pPart != nullptr && pPart->next == Next::ON && !pPart->to.empty())
        {
            const auto it = std::find_if(mpScore->parts.begin(), mpScore->parts.end(), [pPart](const Part& each) { return each.name == pPart->to; });
            it != mpScore->parts.end() ? enter(it->bar * bar) : enter(mRangeEnd);
            return;
        }
        const bool isOver = mRangeEnd >= mpScore->getEnd();
        if ((pPart != nullptr && pPart->next == Next::STOP) || (isOver && !wishes.isRound))
        {
            place.isPlaying = false;
            return;
        }
        enter(isOver ? 0 : mRangeEnd);
        CORE_ASSERT(mRangeEnd > (int)mTick);
    }

    void Player::Band::playDue()
    {
        CORE_ASSERT(mpScore != nullptr);
        CORE_ASSERT(mNext <= mpScore->events.size());
        // Bounded: each pass goes on to the next note
        while (mNext < mpScore->events.size() && mpScore->events[mNext].tick <= mTick + 0.0001)
        {
            startNote(mpScore->events[mNext], false);
            mNext++;
        }
    }

    void Player::Band::countBeats(const Wishes& wishes)
    {
        CORE_ASSERT(mpScore->meter.beats > 0);
        // Bounded: each pass goes on to the next beat
        while ((double)mBeat * BEAT <= mTick + 0.0001)
        {
            const bool isBar = ((mBeat % mpScore->meter.beats) + mpScore->meter.beats) % mpScore->meter.beats == 0;
            place.beats += mTick < -0.0001 ? 0 : 1;
            place.isBar = isBar;
            wishes.hasClick || mBeat < 0 ? click(isBar) : void();
            mBeat++;
        }
        CORE_ASSERT((double)mBeat * BEAT > mTick);
    }

    std::size_t Player::Band::make(std::span<float> left, std::span<float> right, const Wishes& wishes)
    {
        CORE_ASSERT(left.size() == right.size());
        std::size_t count = std::min(left.size(), Voice::MOST);
        if (place.isPlaying && mpScore != nullptr)
        {
            mTick >= mRangeEnd - 0.0001 ? moveOn(wishes) : void();
        }
        if (place.isPlaying && mpScore != nullptr)
        {
            playDue();
            countBeats(wishes);
            double until = std::min((double)findChange(), (double)mBeat * BEAT);
            until = mNext < mpScore->events.size() ? std::min(until, (double)mpScore->events[mNext].tick) : until;
            const double left_ = std::ceil((until - mTick) / mpScore->ticksPerSample);
            const std::size_t most = (std::size_t)std::max(left_, 1.0);
            count = std::min(count, most);
            const double next = mTick + (double)count * mpScore->ticksPerSample;
            const bool isChange = count == most && mWanted >= 0 && next >= findChange();
            mRangeEnd = isChange ? findChange() : mRangeEnd;
            mTick = isChange ? (double)mRangeEnd : next;
        }
        mix(left.first(count), right.first(count), wishes);
        place.tick = mTick;
        place.part = place.isPlaying ? mPart : -1;
        CORE_ASSERT(count > 0);
        return count;
    }

    void Player::Band::mix(std::span<float> left, std::span<float> right, const Wishes& wishes)
    {
        constexpr float FADE_BELOW = 0.12f;
        std::array<float, Voice::MOST> sent{};
        const float step = 1.0f - std::exp(-(float)left.size() / (0.35f * (float)RATE));
        const std::size_t tracks = mpScore != nullptr ? std::min(mpScore->tracks.size(), MOST_TRACKS) : 0;
        for (std::size_t i = 0; i < tracks; i++)
        {
            const float from = mpScore->tracks[i].from;
            const float wanted = from <= 0.0f ? 1.0f : std::clamp((wishes.intensity - from) / FADE_BELOW + 1.0f, 0.0f, 1.0f);
            mHeard[i] = mIsFresh || !place.isPlaying ? wanted : mHeard[i] + (wanted - mHeard[i]) * step;
        }
        mIsFresh = false;
        for (Voice& voice : mVoices)
        {
            const int which = voice.getStart().instrument;
            if (!voice.isOn() || (which != CLICKER && which >= (int)tracks))
            {
                continue;
            }
            std::array<float, Voice::MOST> first{};
            std::array<float, Voice::MOST> second{};
            voice.make(std::span<float>(first.data(), left.size()), std::span<float>(second.data(), left.size()));
            const Score::Track clicker{ .left = 0.5f, .right = 0.5f };
            const Score::Track& track = which == CLICKER ? clicker : mpScore->tracks[(std::size_t)which];
            // One played by hand is always heard
            const float heard = which == CLICKER || voice.getStart().life < 0 ? 1.0f : mHeard[(std::size_t)which];
            for (std::size_t i = 0; i < left.size(); i++)
            {
                left[i] += first[i] * track.left * heard;
                right[i] += second[i] * track.right * heard;
                sent[i] += (first[i] * track.left + second[i] * track.right) * heard * track.room;
            }
        }
        mRoom.make(std::span<const float>(sent.data(), left.size()), left, right);
        CORE_ASSERT(std::isfinite(left[0]));
        CORE_ASSERT(std::isfinite(right[0]));
    }
}
