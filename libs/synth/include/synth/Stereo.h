#pragma once

#include <cstdint>
#include <vector>

#include "Sound.h"

namespace synth
{
    constexpr float LOOP_OVERLAP = 3.0f; // Seconds of a loop's end that finishWide folds over its start

    // A sound with a left and a right of its own. A plain Sound turns into one that's the same on both sides.
    struct Stereo
    {
        Stereo() = default;
        explicit Stereo(float seconds) : left(seconds), right(seconds) {}
        Stereo(const Sound& both) : left(both), right(both) {}

        // Pan is from -1 on the left to 1 on the right
        Stereo& add(const Sound& other, float at = 0.0f, float level = 1.0f, float pan = 0.0f);
        Stereo& add(const Stereo& other, float at = 0.0f, float level = 1.0f);
        Stereo& shape(const Curve& level);
        Stereo& gain(float level);
        Stereo& fit(float seconds);
        Stereo& lowpass(float cutoff);
        Stereo& highpass(float cutoff);

        float seconds() const { return left.seconds() > right.seconds() ? left.seconds() : right.seconds(); }
        [[nodiscard]] bool isSameBothSides() const;

        Sound left;
        Sound right;
    };

    struct Room
    {
        float seconds = 1.2f; // How long it echoes for
        float size = 0.5f; // From 0 for a pipe to 1 for a great hall
        float bright = 5000.0f; // Hertz its walls soak up above
        float wet = 0.3f; // How loud the echo is beside the sound itself
    };

    Stereo inRoom(const Stereo& dry, const Room& room);

    // Spreads a sound out to both sides without moving it off centre
    Stereo widen(const Sound& sound, float width);

    enum class Ending
    {
        FADE,
        LOOP // The end is folded over the start, so it can go round for ever
    };

    // A sound ready to save, with its samples taking turns from the left when there are two channels
    struct Finished
    {
        std::vector<float> samples;
        int channels = 1;
    };

    // Brings it to a loudness at its loudest moment and keeps all of its detail
    Finished finishWide(Stereo sound, float loudness, Ending ending);

    // How loud that is, over both sides
    float loudnessOf(const Stereo& sound);
}
