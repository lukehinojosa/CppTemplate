#pragma once

#include <string>

#include "FrameCosts.h"
#include "GameHost.h"
#include "Math.h"

namespace objects
{
    class World;
}

namespace engine
{
    // What a GameWatcher can see of the game that runs, and have it do
    class RunningGame
    {
    public:
        explicit RunningGame(Game& game) : mGame(game) {}
        ~RunningGame();
        RunningGame(const RunningGame&) = delete;
        RunningGame& operator=(const RunningGame&) = delete;

        const std::string& getTitle() const;
        // Empty when it isn't using scenes
        std::string getSceneName() const;
        // The objects of the scene it's in, or null when that isn't made of any
        objects::World* getWorld() const;
        // Those that are there in every scene, or null
        objects::World* getGlobalWorld() const;

        // Where the player sees from: their head in a headset, or the camera
        struct Eye
        {
            Vector3 position{};
            Vector3 forward{};
            Vector3 up{};
            float fieldOfView = 45.0f;
        };
        Eye getEye() const;
        [[nodiscard]] bool isInHeadset() const;

        // Held, it stays as it is, but it's still drawn, so a player in a headset can look around
        void setHeld(bool isHeld);
        [[nodiscard]] bool isHeld() const { return mIsHeld; }
        // Holds it, and moves it on by so many fixed steps, one a frame
        void step(int count);
        int getStepsDue() const { return mStepsDue; }

        // Works out where each frame's time goes, which takes a little of it
        void setMeasuring(bool isMeasuring);
        const FrameCosts& getCosts() const { return mCosts; }
        // How long the last frame was, from one to the next
        double getFrameSeconds() const { return mFrameSeconds; }

    private:
        friend class Game;

        // For the frame that starts now
        GameFlow takeFlow();
        void beginFrame(double seconds);
        void endFrame();
        void silence(bool isSilent) const;

        Game& mGame;
        FrameCosts mCosts;
        double mFrameSeconds = 0.0;
        int mStepsDue = 0;
        bool mIsHeld = false;
        bool mWantsMeasuring = false; // From the next frame on
        bool mIsMeasuring = false;
    };

    // Looks into a game that runs by itself, between its frames, as the editor does from another computer or program. A game
    // inside the editor has none, nor does one without GameConfig::editorLink.
    class GameWatcher
    {
    public:
        virtual ~GameWatcher() = default;
        // Before each frame
        virtual void onFrame(RunningGame& game) = 0;
        // Before the game closes
        virtual void onEnd() = 0;
    };

    // Set before main() starts, so that no game's own code has to know. One at a time, or null for none.
    void setGameWatcher(GameWatcher* pWatcher);
    GameWatcher* getGameWatcher();
}
