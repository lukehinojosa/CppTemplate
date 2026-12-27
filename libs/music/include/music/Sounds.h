#pragma once

#include <memory>
#include <span>
#include <string>
#include <vector>

namespace music
{
    constexpr int RATE = 48000; // Samples a second that songs are played at

    // One of the instruments that are built in
    struct SoundKind
    {
        const char* pName = ""; // In files, such as "piano"
        const char* pLabel = "";
        const char* pGroup = ""; // Such as "Strings"
        const char* pHelp = "";
        int low = 36; // Where it sounds at its best
        int high = 84;
        bool isDrums = false; // Whether each key is something else, rather than higher or lower
    };

    std::span<const SoundKind> listSounds();
    // Null for one that isn't built in, such as a sound of the project
    const SoundKind* findSound(const std::string& name);

    // What each key of the drums plays, by the keys that all MIDI instruments use
    struct DrumKind
    {
        int key;
        const char* pName; // Such as "Snare"
        char typed; // The key of a computer that plays it
    };

    std::span<const DrumKind> listDrums();
    const DrumKind* findDrum(int key);

    // One recording that a key plays
    struct Recording
    {
        std::vector<float> samples{}; // One channel, at RATE
        int home = 60; // The key that plays it as it is, or below 0 when all do
        float gain = 1.0f;
        int choke = 0; // Those with the same number, above 0, stop each other, as a hi-hat does
    };

    // Built once and shared by all who play it, by the name in listSounds(). Null when it isn't drums.
    std::shared_ptr<const std::vector<Recording>> getKit(const std::string& name);
}
