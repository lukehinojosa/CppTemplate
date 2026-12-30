#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

#include <engine/ComputeBuffer.h>
#include <engine/ComputeShader.h>
#include <engine/Graphics.h>
#include <engine/TextureHandle.h>

#include "SystemVideo.h"

namespace editor
{
    // Makes H.264 video of the game's pictures while it plays. The graphics card does nearly all of it where it can, and
    // nothing ever has to wait for it.
    class VideoMaker
    {
    public:
        enum class Way : std::uint8_t
        {
            NONE,
            CARD, // The graphics card, straight from its own memory
            SYSTEM // What Windows has for it, which gets each picture by way of ordinary memory
        };

        struct Piece
        {
            std::vector<std::uint8_t> bytes;
            int width = 0;
            int height = 0;
            std::uint32_t mark = 0; // Whatever it was asked for with
            bool isWhole = false; // Can be shown without those before it
        };

        ~VideoMaker();

        // The one asked for, or the best there is if that can't be had. NONE asks for the best too.
        [[nodiscard]] Way findWay(Way wanted) const;
        // Whether that way works here, as far as is known
        [[nodiscard]] bool canUse(Way way) const;

        // False while enough are on their way, or when it can't be done after all, which findWay() says from then on
        [[nodiscard]] bool ask(const engine::TextureHandle& picture, Way way, std::uint32_t mark, int rate, int bitsPerSecond);
        // The next one in line, or false when it isn't there yet
        [[nodiscard]] bool take(Piece& piece);
        // How many were asked for and not taken yet
        [[nodiscard]] std::uint32_t countWaiting() const { return (std::uint32_t)mMarks.size(); }
        // For someone who missed the ones before
        void askForWhole() { mIsWholeWanted = true; }
        // Before the window closes, or to begin anew
        void letGo();

    private:
        struct Step
        {
            engine::ComputeBuffer planes; // As renderer/Video.h lays them out
            bool isRead = false; // By the system, or on its way there
            bool isWhole = false;
        };

        [[nodiscard]] bool start(const engine::graphics::VideoShape& shape, Way way);
        [[nodiscard]] bool split(const engine::TextureHandle& picture, const engine::ComputeBuffer& planes);
        void handOver();
        void giveUp();

        engine::ComputeShader mSplitter;
        std::array<Step, 3> mSteps;
        std::vector<std::uint8_t> mPlanes; // On their way to the system
        std::unique_ptr<SystemVideo> mpSystem;
        engine::graphics::VideoShape mShape;
        Way mWay = Way::NONE;
        unsigned int mVideo = 0;
        std::vector<std::uint32_t> mMarks; // Of those on their way
        std::uint64_t mAsked = 0;
        std::uint64_t mHanded = 0; // To the system
        int mMistakes = 0; // One after the other
        bool mIsWholeWanted = false;
        std::array<bool, 3> mHasFailed{}; // By way
    };
}
