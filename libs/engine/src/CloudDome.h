#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "CloudPuffs.h"
#include "engine/Clouds.h"
#include "engine/Math.h"

namespace engine
{
    // Shares out drawing CloudPuffs for every way at once over many frames, as the six faces of a cube. The faces keep still
    // however the view turns, so what's drawn never shimmers.
    class CloudDome
    {
    public:
        static constexpr int FACES = 6;
        static constexpr int FACES_ACROSS = 3; // In one picture, the same as in cloud_faces.hlsli
        static constexpr int FACES_DOWN = 2;
        static constexpr int SIZE = 640; // Of each, in pixels

        static constexpr float LEAST_ROOM = (float)(SIZE * SIZE);

        // From places round the eye to what's drawn of a face
        static Matrix getToClip(int face);
        // Where it is in the picture, in pixels
        static Rectangle getPart(int face);

        struct Work
        {
            std::size_t layer = 0;
            std::span<const CloudPuffs::Puff> puffs; // The furthest first, after whatever came before
        };

        // The noise is cloudNoise's picture
        void setNoise(std::span<const std::uint8_t> picture);
        void restart();
        // Starts all of them again from a place, in so many of the lowest layers. The lowest are drawn first when they're
        // furthest.
        void start(const Clouds& clouds, std::size_t layers, Vector3 eye, Vector3 sun, bool isLowestFirst);
        [[nodiscard]] bool isStarted() const { return mIsStarted; }
        // Does a small step of finding what's on the next face, while the last one is still being drawn. Returns false when
        // there's none left to do until then.
        [[nodiscard]] bool find();
        // Goes on to the next face if it's been found and the last one is drawn, and says whether it did
        [[nodiscard]] bool open();
        // Whether a face is being drawn
        [[nodiscard]] bool isOpen() const { return mIsOpen; }
        [[nodiscard]] bool isAllTaken() const { return mNext == mLayers; }
        // The next cards on it. The room is how many pixels can still be drawn, and what these take comes off it.
        // With LEAST_ROOM there's always some for one.
        Work take(float& room);
        // Once all are taken. It says whether that was the last face, and then they have to be started again.
        [[nodiscard]] bool close();

        int getFace() const { return mFace; }
        std::size_t getLayers() const { return mLayers; }
        float getReach() const { return mPuffs[0].getReach(); }

    private:
        static constexpr std::size_t PARTS = 10; // Steps for each level
        std::size_t getSteps() const { return mLayers * CloudPuffs::LEVELS * PARTS; }
        [[nodiscard]] bool isFound() const { return mStep == getSteps(); }

        std::array<CloudPuffs, Clouds::MOST_LAYERS> mPuffs;
        std::array<std::span<const CloudPuffs::Puff>, Clouds::MOST_LAYERS> mFound{};
        int mFace = 0;
        int mFinding = 0; // Which face that's for
        std::size_t mFresh = 0; // How many steps of bringing places up to date are done
        std::size_t mStep = 0; // And of looking through them for that face
        std::size_t mLayers = 0;
        std::size_t mNext = 0; // Which layer is being drawn, counted from the first that is
        std::size_t mDrawn = 0; // Of its cards
        bool mIsLowestFirst = false;
        bool mIsStarted = false;
        bool mIsOpen = false;
    };
}
