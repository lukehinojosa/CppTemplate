#pragma once

#include <array>
#include <cstddef>

namespace engine
{
    // Times what the graphics card does between begin() and end(). Times arrive a few frames late, so that asking never
    // holds the game up. Only one can run at a time, and some browsers have none.
    class GpuTimer
    {
    public:
        // Needs the window
        void load();
        void unload();
        [[nodiscard]] bool isAvailable() const { return mIsLoaded; }

        void begin();
        void end();

        // Seconds, the next time there is one that hasn't been read
        [[nodiscard]] bool read(double& seconds);

    private:
        static constexpr std::size_t NUM_QUERIES = 6;

        std::array<unsigned int, NUM_QUERIES> mQueries{};
        std::size_t mStarted = 0; // Counts of every one ever made, so those between the two are still to come
        std::size_t mRead = 0;
        bool mIsLoaded = false;
        bool mIsTiming = false;
    };
}
