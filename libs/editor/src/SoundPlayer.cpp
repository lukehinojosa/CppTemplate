#include "SoundPlayer.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    std::unique_ptr<const SoundPlayer::Piece> SoundPlayer::make(const synth::Sides& sides, std::size_t from, std::size_t to, bool isLooping)
    {
        std::unique_ptr<Piece> pPiece = std::make_unique<Piece>();
        const std::size_t count = sides.empty() ? 0 : sides.front().size();
        pPiece->samples.resize(count * 2);
        for (std::size_t i = 0; i < count; i++)
        {
            pPiece->samples[i * 2] = sides.front()[i];
            pPiece->samples[i * 2 + 1] = sides.back()[i];
        }
        pPiece->to = std::min(to, count);
        pPiece->from = std::min(from, pPiece->to);
        pPiece->isLooping = isLooping && pPiece->to > pPiece->from;
        CORE_ASSERT(pPiece->from <= pPiece->to);
        return pPiece;
    }

    bool SoundPlayer::play(const synth::Sides& sides, int rate, std::size_t from, std::size_t to, bool isLooping)
    {
        constexpr int SOON = 1024; // Frames, so that it starts at once
        stop();
        mAudio.setKeepsDevice(true); // The game that plays may be using it
        if (!CORE_ASSERT(rate > 0) || (mHasSpeaker && !mAudio.init()))
        {
            return false;
        }
        mpPiece = make(sides, from, to, isLooping);
        mpHeard.store(mpPiece.get());
        mPlace.store(mpPiece->from);
        mIsOver.store(false);
        CORE_ASSERT(mOld.empty());
        mIsPretending = !mHasSpeaker;
        return mIsPretending || mSound.start([this](float* pOut, unsigned int frames) { fill(pOut, frames); }, rate, SOON, 2);
    }

    void SoundPlayer::change(const synth::Sides& sides, std::size_t from, std::size_t to, bool isLooping)
    {
        if (!isPlaying())
        {
            return;
        }
        std::unique_ptr<const Piece> pNext = make(sides, from, to, isLooping);
        mpHeard.store(pNext.get());
        CORE_ASSERT(to >= from);
        mOld.push_back({ std::exchange(mpPiece, std::move(pNext)), mFills.load() });
        CORE_ASSERT(mpPiece != nullptr);
    }

    void SoundPlayer::stop()
    {
        mSound.stop(); // From here on the audio thread has nothing to do with the rest
        mIsPretending = false;
        mpHeard.store(nullptr);
        mOld.clear();
        mpPiece.reset();
        mLevel.store(0.0f);
        CORE_ASSERT(!isPlaying());
    }

    void SoundPlayer::update()
    {
        const unsigned int fills = mFills.load();
        std::erase_if(mOld, [fills](const Old& old) { return fills - old.fills > 1; }); // One that had begun has ended by then
        CORE_ASSERT(mOld.empty() || isPlaying());
        mIsOver.load() ? stop() : void();
    }

    void SoundPlayer::fill(float* pOut, unsigned int frames)
    {
        const Piece* pPiece = mpHeard.load();
        std::size_t place = mPlace.load();
        std::size_t done = 0;
        float level = mLevel.load();
        if (pPiece != nullptr && place >= pPiece->to && pPiece->isLooping)
        {
            place = pPiece->from;
        }
        // Bounded: each round fills some of what's left, and a loop is never empty
        while (pPiece != nullptr && done < frames && place < pPiece->to)
        {
            const std::size_t count = std::min<std::size_t>(frames - done, pPiece->to - place);
            const float* pFrom = pPiece->samples.data() + place * 2;
            std::copy(pFrom, pFrom + count * 2, pOut + done * 2);
            level = std::accumulate(pFrom, pFrom + count * 2, level, [](float most, float sample) { return std::max(most, std::abs(sample)); });
            done += count;
            place += count;
            place = place >= pPiece->to && pPiece->isLooping ? pPiece->from : place;
        }
        CORE_ASSERT(done <= frames);
        std::fill(pOut + done * 2, pOut + (std::size_t)frames * 2, 0.0f);
        mLevel.store(level);
        mPlace.store(place);
        done == 0 ? mIsOver.store(true) : void(); // Once all of it has gone out
        mFills.fetch_add(1);
    }
}
