#pragma once

#include <memory>
#include <optional>
#include <string>

#include "DrawTarget.h"
#include "FarInput.h"
#include "FrameCosts.h"
#include "GameHost.h"
#include "GameWatcher.h"
#include "Headset.h"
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
        const FarInput* pFar = nullptr; // What's done elsewhere, if anyone plays from there. It counts beside this computer's own.
    };

    class SavedValues;

    // Runs a game inside a HostWindow, drawing it into a picture. To the game that picture is the whole window, and what
    // the player chose about the window doesn't count. It's in VR only when what hosts it says so.
    class HostedGame
    {
    public:
        HostedGame();
        ~HostedGame();
        HostedGame(const HostedGame&) = delete;
        HostedGame& operator=(const HostedGame&) = delete;

        // False when there's no room for its picture, or this build draws in a way that can't be hosted
        [[nodiscard]] bool start(const GameMaker& makeGame, const GameArea& area);
        // Right after that, to play a scene file rather than what the game starts with. False when its scenes aren't from files.
        [[nodiscard]] bool startWith(const std::string& file);
        void stop();
        [[nodiscard]] bool isStarted() const { return mpGame != nullptr; }
        // Whether the game itself has asked to close
        [[nodiscard]] bool hasQuit() const;

        // Once a frame, between those of the window
        void frame(const GameArea& area, GameFlow flow);
        // For whoever plays from elsewhere, after each frame
        const FarWishes& getFarWishes() const { return mFarWishes; }
        void setMuted(bool isMuted) { mIsMuted = isMuted; }
        // Whether it's heard elsewhere instead, through a SoundTap
        void setHeardElsewhere(bool isElsewhere) { mIsElsewhere = isElsewhere; }
        // How loud it is for whoever hears it there, from 0 to 1. Muting it here doesn't count.
        float getLoudness() const { return mLoudness; }

        // Whether to play in the headset, from the next frame or start on. The picture is then what the eyes see. Without a
        // headset to be found it plays on as before, until this has been turned off and on again.
        void setVr(bool isInVr) { mWantsVr = isInVr; }
        void setShownEyes(ShownEyes shown) { mShownEyes = shown; }
        // Whether a headset has been found, whether the player is seeing the game in it, and whether it says when each
        // frame starts, so that nothing else should wait
        [[nodiscard]] bool hasHeadset() const;
        [[nodiscard]] bool isInHeadset() const;
        [[nodiscard]] bool isPacedByHeadset() const;
        // How many frames a second the headset gets from the game
        float getHeadsetRate() const;
        // Where the player sees from. Only while it's started.
        RunningGame::Eye getEye() const;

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

        // How long the processor took over the last frame, without waiting for the headset
        double getSeconds() const { return mSeconds; }
        const std::string& getTitle() const;
        // For one from a file it's that file's. Empty when it isn't using scenes.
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
        // What's done elsewhere, once it's inside
        void takeFar(const FarInput& far);
        void pointFrom(const FarMouse& mouse);
        void showCursor() const; // Of that mouse, as whoever has it only sees the picture
        void noteWishes(const GameArea& area);
        void fillOpacity();
        void silence(bool isSilent);
        void run(GameFlow flow, double seconds);
        void followVr();
        // Until a headset wants the next frame, if there's one. Gives how long the game has to move on by.
        double waitForHeadset(GameFlow flow, double seconds);

        std::unique_ptr<Game> mpGame;
        SceneTarget mTarget;
        TextureHandle mPicture{};
        FrameCosts mCosts;
        bool mIsMeasuring = false;
        double mSeconds = 0.0;
        std::optional<Vector2> mFarMouse; // In the picture's pixels, while there's one
        FarWishes mFarWishes;
        bool mIsMuted = false;
        bool mIsElsewhere = false;
        float mLoudness = 0.0f;
        bool mIsSilent = false;
        ShownEyes mShownEyes = ShownEyes::LEFT;
        bool mWantsVr = false;
        bool mHadVr = false; // As the game was last told
    };
}
