#pragma once

#include <atomic>
#include <cstddef>
#include <memory>
#include <vector>

#include <engine/Audio.h>
#include <engine/LiveSound.h>
#include <synth/Change.h>

namespace editor
{
    // Plays what's worked on, which can change while it's heard
    class SoundPlayer
    {
    public:
        SoundPlayer() = default;
        ~SoundPlayer() { stop(); }
        SoundPlayer(const SoundPlayer&) = delete;
        SoundPlayer& operator=(const SoundPlayer&) = delete;

        // Between two of its frames, once or round and round. False when there's nothing to hear it with.
        [[nodiscard]] bool play(const synth::Sides& sides, int rate, std::size_t from, std::size_t to, bool isLooping);
        // Goes on from the same place with another sound in its place
        void change(const synth::Sides& sides, std::size_t from, std::size_t to, bool isLooping);
        void stop();
        // Each frame, to let go of what's no longer heard
        void update();

        [[nodiscard]] bool isPlaying() const { return mSound.isPlaying() || mIsPretending; }
        // Without a speaker it all goes on the same, for tests that nobody is to hear
        void setSpeaker(bool hasSpeaker) { mHasSpeaker = hasSpeaker; }
        // The frame that's heard about now
        std::size_t getPlace() const { return mPlace.load(); }
        // How loud it was just now, from 0 to 1
        float takeLevel() { return mLevel.exchange(0.0f); }

        // Fills in what's next to be heard, with both sides taking turns. The audio thread does.
        void fill(float* pOut, unsigned int frames);

    private:
        struct Piece
        {
            std::vector<float> samples; // Of both sides, taking turns
            std::size_t from = 0;
            std::size_t to = 0;
            bool isLooping = false;
        };

        static std::unique_ptr<const Piece> make(const synth::Sides& sides, std::size_t from, std::size_t to, bool isLooping);

        struct Old
        {
            std::unique_ptr<const Piece> pPiece;
            unsigned int fills = 0; // How many there had been when it was let go of
        };

        engine::AudioManager mAudio;
        std::unique_ptr<const Piece> mpPiece;
        std::vector<Old> mOld; // The audio thread may still be reading these
        std::atomic<const Piece*> mpHeard{ nullptr };
        std::atomic<std::size_t> mPlace{ 0 };
        std::atomic<unsigned int> mFills{ 0 };
        std::atomic<float> mLevel{ 0.0f };
        std::atomic<bool> mIsOver{ false };
        bool mHasSpeaker = true;
        bool mIsPretending = false;
        engine::LiveSound mSound; // Last, so that it stops before the rest goes
    };
}
