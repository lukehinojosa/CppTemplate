#pragma once

#include <deque>

#include <engine/PaintedGround.h>

namespace objects
{
    // How ground was at each moment that it changed while playing, for rewinding. Only what changed is kept each time.
    class GroundMoments
    {
    public:
        // How it is now. It may only differ from the last time within that area. False when it's kept already.
        [[nodiscard]] bool keep(const engine::PaintedGround& painted, int version, const engine::GroundArea& changed);
        // Goes back, or on again, to how it was then. Null when that isn't kept, or it's how it is already.
        const engine::PaintedGround* goTo(int version);
        void clear();

    private:
        static constexpr std::size_t MOST_SPOTS = 4000000; // Of all that's kept, which is some 50 MB

        // One step back, or on when it's after where it is now
        void swap(std::size_t which);
        void forget();

        engine::PaintedGround mNow{ engine::PaintedGround::LEAST_ACROSS };
        std::deque<int> mVersions;
        std::deque<engine::PaintedGround::Patch> mBetween; // Each of those and the next
        std::size_t mAt = 0; // Which of the versions it's at now
        std::size_t mSpots = 0;
    };
}
