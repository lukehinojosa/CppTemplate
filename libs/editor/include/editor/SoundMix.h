#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <core/Result.h>
#include <synth/Change.h>

namespace editor
{
    // A sound that's worked on: tracks that are heard together, each with pieces of recordings on it. Places and lengths are
    // counted in frames, of which there are `rate` in a second.
    struct SoundMix
    {
        // Never changed once it's there, so that all that's cut from it and all that can be undone share it
        class Samples
        {
        public:
            explicit Samples(synth::Sides sides);

            struct Reach
            {
                float low = 0.0f;
                float high = 0.0f;
            };

            const synth::Sides& getSides() const { return mSides; }
            std::size_t countFrames() const { return mSides.front().size(); }
            // How far it goes either way between two places, to draw it with
            Reach findReach(std::size_t from, std::size_t to) const;

        private:
            static constexpr std::size_t GROUP = 256; // Frames that were looked at together, up front

            synth::Sides mSides;
            std::vector<Reach> mGroups;
        };

        // Part of a recording, somewhere on a track
        struct Clip
        {
            std::shared_ptr<const Samples> pSamples{};
            std::size_t from = 0; // Of its recording
            std::size_t count = 0;
            std::size_t at = 0; // Where it is
            std::size_t fadeIn = 0;
            std::size_t fadeOut = 0;

            std::size_t getEnd() const { return at + count; }
            // How loud it is, so many frames from its start
            float getLevel(std::size_t place) const;
        };

        struct Track
        {
            std::string name{};
            float gain = 1.0f;
            float side = 0.0f; // From -1, only on the left, to 1
            bool isMuted = false;
            bool isAlone = false; // While it's worked on, no others are heard
            std::vector<Clip> clips{}; // In order, and never over each other

            std::size_t getStart() const { return clips.empty() ? 0 : clips.front().at; }
            std::size_t getEnd() const { return clips.empty() ? 0 : clips.back().getEnd(); }
            int countSides() const;
        };

        enum class Hearing
        {
            ALL, // As a game hears it
            ALONE // Only the tracks that are, when any is
        };

        std::size_t countFrames() const;
        int countSides() const;
        float getSeconds() const { return (float)countFrames() / (float)rate; }
        // All of it together. What's too loud is rounded off rather than cut.
        synth::Sides render(Hearing hearing) const;

        // What's on a track between two places, with silence where there's nothing
        static synth::Sides take(const Track& track, std::size_t from, std::size_t to);
        // Cuts pieces there, and leaves the hole
        static void clear(Track& track, std::size_t from, std::size_t to);
        static void split(Track& track, std::size_t at);
        // Whatever starts from there on, later or earlier. There has to be room.
        static void shift(Track& track, std::size_t from, std::ptrdiff_t by);
        // Where nothing is
        static void put(Track& track, std::size_t at, synth::Sides sides);
        [[nodiscard]] static bool isFree(const Track& track, std::size_t from, std::size_t to);

        // Whether nothing would be missed if it were a plain sound file
        [[nodiscard]] bool isPlain() const;

        // As loud as games play it. A .wav keeps its tracks in a part of the file that other programs skip.
        static core::Result<SoundMix> load(const std::string& path);
        [[nodiscard]] core::Result<bool> save(const std::string& path) const;
        // Whether it can be saved as it's called, rather than only read
        [[nodiscard]] static bool canSave(std::string_view path) { return path.ends_with(".wav"); }

        static constexpr int USUAL_RATE = 48000;

        int rate = USUAL_RATE;
        float gain = 1.0f; // Of all of it
        std::vector<Track> tracks{};
    };
}
