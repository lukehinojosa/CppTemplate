#pragma once

#include <span>
#include <string_view>
#include <vector>

namespace synth
{
    // What each speaker plays, all just as long
    using Sides = std::vector<std::vector<float>>;

    enum class ChangeKind
    {
        LOUDER,
        FADE_IN,
        FADE_OUT,
        PITCH,
        SPEED,
        ECHO,
        ROOM,
        TONE,
        MUFFLE,
        ROUGH,
        EVEN,
        NOISE,
        BACKWARDS,
        LOOP,
        RADIO
    };

    // What becomes of what follows a part that's changed
    enum class ChangeLength
    {
        SAME,
        RINGS, // Goes on after its end, over whatever follows
        OWN // Longer or shorter than it was, so what follows moves
    };

    struct ChangeSetting
    {
        std::string_view name;
        const char* pLabel = "";
        const char* pHelp = "";
        const char* pFormat = nullptr; // For a number, such as "%.2f s". Without one it's on or off.
        float low = 0.0f;
        float high = 1.0f;
        float usual = 0.0f;
    };

    // Something that can be done to a sound or a part of one, such as an echo
    struct Change
    {
        ChangeKind kind = ChangeKind::LOUDER;
        std::string_view name;
        const char* pLabel = "";
        const char* pHelp = "";
        ChangeLength length = ChangeLength::SAME;
        std::span<const ChangeSetting> settings;
    };

    std::span<const Change> listChanges();
    // Null when there's none by that name
    const Change* findChange(std::string_view name);
    std::vector<float> listUsual(const Change& change);

    // With a value for each of its settings, in order. Those outside what's allowed are brought back in.
    Sides applyChange(const Sides& sides, int rate, const Change& change, std::span<const float> values);

    // So many times as fast, and higher or lower with that, as a tape does
    std::vector<float> respeed(const std::vector<float>& samples, double times);
    // So many times as long, at the same pitch
    Sides stretch(const Sides& sides, int rate, double times);
    // Takes away what's also there in the quietest moments, such as hiss and hum. The amount is from 0 to 1.
    Sides removeNoise(const Sides& sides, float amount);

    float findPeak(const Sides& sides);
}
