#pragma once

#include <memory>
#include <string>

#include "DrawTarget.h"
#include "FrameCosts.h"
#include "GameHost.h"
#include "Texture.h"
#include "TextureHandle.h"

namespace objects
{
    class World;
}

namespace engine
{
    // Where in the window a hosted game is shown, in pixels from its top left, and whether what the player does is for it
    struct GameArea
    {
        int x = 0;
        int y = 0;
        int width = 1280; // Of the game's picture, which can be shown smaller or larger than it is
        int height = 720;
        float scale = 1.0f; // The picture's pixels for each of the window's
        bool hasKeys = false;
        bool hasMouse = false;
    };

    enum class GameFlow
    {
        RUN,
        HOLD, // Drawn again just as it is
        STEP // One fixed step
    };

    class SavedValues;

    // Runs a game inside a HostWindow, drawing it into a picture. To the game that picture is the whole window. It never
    // starts VR, and what the player chose about the window doesn't count.
    class HostedGame
    {
    public:
        HostedGame();
        ~HostedGame();
        HostedGame(const HostedGame&) = delete;
        HostedGame& operator=(const HostedGame&) = delete;

        // False when there's no room for its picture, or this build draws in a way that can't be hosted
        [[nodiscard]] bool start(const GameMaker& makeGame, const GameArea& area);
        void stop();
        [[nodiscard]] bool isStarted() const { return mpGame != nullptr; }
        // Whether the game itself has asked to close
        [[nodiscard]] bool hasQuit() const;

        // Once a frame, between those of the window
        void frame(const GameArea& area, GameFlow flow);
        void setMuted(bool isMuted) { mIsMuted = isMuted; }

        // As it was drawn last, with its rows from the bottom up. Kept after the game has stopped.
        const TextureHandle& getPicture() const { return mPicture; }
        // The same in ordinary memory, the right way up, for saving. Empty when there's no picture.
        Image readPicture() const;
        // Lets go of that picture. Before the window closes.
        void unload();

        // Works out where each frame's time goes, which takes a little of it
        void setMeasuring(bool isMeasuring);
        [[nodiscard]] bool isMeasuring() const { return mIsMeasuring; }
        const FrameCosts& getCosts() const { return mCosts; }

        // How long the processor took over the last frame
        double getSeconds() const { return mSeconds; }
        const std::string& getTitle() const;
        // Empty when it isn't using scenes
        std::string getSceneName() const;
        // The objects of the scene it's in, or null when that isn't made of any
        objects::World* getWorld() const;
        // Those that are there in every scene, or null
        objects::World* getGlobalWorld() const;
        // Or null while nothing's started
        SavedValues* getSavedValues() const;

    private:
        [[nodiscard]] bool enter(const GameArea& area, double frameSeconds);
        void leave();
        void fillOpacity();
        void silence(bool isSilent);
        void run(GameFlow flow, double seconds);

        std::unique_ptr<Game> mpGame;
        SceneTarget mTarget;
        TextureHandle mPicture{};
        FrameCosts mCosts;
        bool mIsMeasuring = false;
        double mSeconds = 0.0;
        bool mIsMuted = false;
        bool mIsSilent = false;
    };
}
