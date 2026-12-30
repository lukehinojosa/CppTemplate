#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include <engine/Color.h>
#include <engine/HostedGame.h>

namespace editor
{
    // The game's picture as it was in some frame, in ordinary memory
    struct TakenPicture
    {
        std::vector<engine::Color> pixels;
        int width = 0;
        int height = 0;
        bool isUpright = false; // Or with its rows from the bottom up
        std::uint32_t mark = 0; // Whatever it was asked for with
    };

    // Takes pictures of the game while it plays, for sending them somewhere. They come a frame or two later, so that nothing
    // has to wait for the graphics card, as long as that can be done here.
    class PictureTaker
    {
    public:
        ~PictureTaker();

        // The game's newest one. False while enough are still on their way, or there's nothing to see.
        [[nodiscard]] bool ask(const engine::HostedGame& game, std::uint32_t mark);
        // The oldest that's there, in place of what was in it. False when there's none yet.
        [[nodiscard]] bool take(TakenPicture& picture);
        // How many were asked for and not taken yet
        [[nodiscard]] std::uint32_t countWaiting() const;
        // Before the window closes, or the game's code goes
        void letGo();

    private:
        struct Reading
        {
            unsigned int reader = 0;
            std::size_t size = 0;
            TakenPicture picture; // Without its pixels until it's there
            std::uint64_t order = 0;
            bool isBusy = false;
            bool isThere = false; // Had to be waited for, so it's there already
        };

        [[nodiscard]] bool start(Reading& reading, const engine::HostedGame& game);

        std::array<Reading, 3> mReadings;
        std::uint64_t mAsked = 0;
    };
}
