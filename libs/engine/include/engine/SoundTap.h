#pragma once

#include <functional>
#include <span>

namespace engine
{
    // Hears everything this program plays, as it goes to the speakers but before their volume, for sending it elsewhere too.
    // There can be one at a time.
    class SoundTap
    {
    public:
        // On the sound's own thread, which mustn't wait. A number for the left and one for the right ear by turns.
        using Hear = std::function<void(std::span<const float>)>;

        SoundTap() = default;
        ~SoundTap();
        SoundTap(const SoundTap&) = delete;
        SoundTap& operator=(const SoundTap&) = delete;

        // False while there's nothing to play sound on, or another one is hearing it
        [[nodiscard]] bool start(Hear hear);
        // It isn't called any more once this returns
        void stop();
        [[nodiscard]] bool isOn() const { return mIsOn; }

        // How many of each there are in a second, which depends on the speakers. Nought while there are none.
        static int findRate();

    private:
        bool mIsOn = false;
    };
}
