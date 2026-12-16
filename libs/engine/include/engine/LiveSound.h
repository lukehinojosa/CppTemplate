#pragma once

#include <functional>

namespace engine
{
    // A sound made up as it plays, for noises that follow what's happening, such as an engine or the wind. The function
    // runs on the audio thread, so anything it shares with the game must be atomic, and it must never wait.
    class LiveSound
    {
    public:
        using Fill = std::function<void(float* pOut, unsigned int frames)>;

        static constexpr int MAX_PLAYING = 9; // At once, over the whole program. AudioManager uses one for placed sounds.

        LiveSound() = default;
        ~LiveSound();

        LiveSound(const LiveSound&) = delete;
        LiveSound& operator=(const LiveSound&) = delete;

        // Samples from -1 to 1, with the channels taking turns when there are two. False when there's no audio device or too many are playing. A shorter buffer
        // answers changes sooner but is likelier to crackle.
        [[nodiscard]] bool start(Fill fill, int sampleRate = 44100, int bufferFrames = 2048, int channels = 1);

        // Call before the audio device closes, such as in onShutdown
        void stop();

        void setVolume(float volume);
        [[nodiscard]] bool isPlaying() const { return mSlot >= 0; }

    private:
        int mSlot = -1; // Which of the streams in the .cpp plays it
    };
}
