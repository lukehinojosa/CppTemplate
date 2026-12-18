#pragma once

#include <array>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <thread>

#include "EchoReader.h"
#include "Picture.h"
#include "Scene.h"

namespace acoustics
{
    using Sources = core::FixedVector<Source, MOST_SOURCES>;

    struct SpaceSettings
    {
        int rays = 192; // For each picture traced here, at least
        int mostRays = 768;
        // The share of a processor core that more rays may take, so a fast one hears more. 0 keeps to the least, as do
        // browsers, which have no thread to spare.
        float busiest = 0.25f;
        int bounces = 10;
        float smoothing = 0.4f; // Seconds; see EchoReader
        float picturesPerSecond = 20.0f;
        float picturesWhenStill = 4.0f; // While nothing moves. They're blended for longer, so they waver no more.
    };

    // Keeps up with what everything sounds like as things move, on a thread of its own where there can be one. In the
    // browser it does a little each frame instead.
    class Space
    {
    public:
        Space() = default;
        ~Space();
        Space(const Space&) = delete;
        Space& operator=(const Space&) = delete;

        SpaceSettings settings;

        // What's in the way. Change it whenever; what's being traced has a copy.
        Scene& getScene() { return mScene; }
        const Scene& getScene() const { return mScene; }
        [[nodiscard]] bool isInUse() const { return !mScene.isEmpty(); }
        void clear();

        // Once a frame, with the sounds that matter most first
        void update(float dt, Vec3 ears, const Sources& sources);
        // Waits for what's being traced, such as in tests
        void finish();

        // Null until a source has been traced
        const Heard* find(unsigned int id) const;
        const Room& getRoom() const { return mRoom; }
        float getMilliseconds() const { return mMilliseconds; } // That the last picture took to trace and read
        // Right now, whoever traces them
        float getPicturesPerSecond() const;
        int countRays() const { return mRays; } // In the last picture traced here
        std::uint32_t countPictures() const { return mPictures; } // Read so far

        // While something else traces pictures, such as the graphics card, this only traces for sounds that are new, so
        // they needn't wait
        void setTracedElsewhere(bool isElsewhere) { mIsElsewhere = isElsewhere; }
        [[nodiscard]] bool isTracedElsewhere() const { return mIsElsewhere; }
        // Takes the picture, leaving an old one for its room. False while it's still busy with another.
        [[nodiscard]] bool give(Picture& picture);
        // From the last update, for whatever does
        Vec3 getEars() const { return mEars; }
        const Sources& getSources() const { return mSources; }

    private:
        struct Job
        {
            Scene scene;
            Picture picture;
            float dt = 0.0f;
            float smoothing = 0.0f;
            float milliseconds = 0.0f;
            bool isTraced = false; // Already
        };

        enum class State
        {
            IDLE,
            WORKING,
            DONE
        };

        void watch(float dt);
        int pickRays() const;
        void start();
        void runWorker();
        void read(const Job& job);
        void collect();
        void traceSome();

        Scene mScene;
        Job mJob; // The worker's while it's working, and so is the reader
        EchoReader mReader;
        std::atomic<State> mState = State::IDLE;
        std::array<Heard, MOST_SOURCES> mHeard{};
        Room mRoom;
        Vec3 mEars{};
        Sources mSources;
        float mMilliseconds = 0.0f;
        float mEachRay = 0.0f; // Milliseconds, or 0 before any
        int mRays = 0;
        float mSinceLast = 0.0f;
        float mStillFor = 0.0f; // Seconds
        Vec3 mStillEars{}; // Where everything was when it last moved
        Sources mStillSources;
        std::uint32_t mChangesSeen = 0;
        std::uint32_t mPictures = 0;
        unsigned int mSeed = 1;
        int mTracedTo = 0; // Without threads
        bool mIsElsewhere = false;

        std::thread mThread;
        std::mutex mMutex;
        std::condition_variable mWake;
        std::atomic<bool> mIsStopping = false;
    };
}
