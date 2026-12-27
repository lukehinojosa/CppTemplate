#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include <core/Result.h>

#include "Song.h"

namespace music
{
    // A song from another program
    struct MidiSong
    {
        Song song{};
        std::vector<std::string> notes{}; // What couldn't be kept, for someone to read
    };

    core::Result<MidiSong> readMidi(std::span<const std::uint8_t> bytes);
    std::vector<std::uint8_t> writeMidi(const Song& song);

    // A key of an instrument that's plugged in
    struct MidiPress
    {
        bool isDown = false;
        int channel = 0; // From 0, where 9 is for drums
        int key = 60;
        float loud = 0.8f;
        double ago = 0.0; // Seconds
    };

    // Makes sense of what such an instrument sends, byte by byte
    class MidiListener
    {
    public:
        std::optional<MidiPress> hear(std::uint8_t byte);

    private:
        std::uint8_t mStatus = 0; // Which stays until another is sent
        std::array<std::uint8_t, 2> mValues{};
        std::size_t mCount = 0;
    };

    // Every MIDI instrument that's plugged in
    class MidiInput
    {
    public:
        MidiInput();
        ~MidiInput();
        MidiInput(const MidiInput&) = delete;
        MidiInput& operator=(const MidiInput&) = delete;

        // Finds those plugged in since, or taken out. It takes a moment, so once a second or so is enough.
        void look();
        const std::vector<std::string>& getNames() const { return mNames; }
        // What was pressed since the last time, the earliest first
        void read(std::vector<MidiPress>& presses);

    private:
        struct Devices; // Of the platform

        std::unique_ptr<Devices> mpDevices;
        std::vector<std::string> mNames;
    };
}
