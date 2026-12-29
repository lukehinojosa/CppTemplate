#pragma once

#include <string>
#include <vector>

#include <engine/Animator.h>
#include <engine/FollowCamera.h>
#include <engine/TouchControls.h>

#include "Component.h"
#include "MoveNames.h"

namespace engine
{
    class Headset;
}

namespace objects
{
    class Character;
    class Model;
    class Sprite;

    // Has the player walk a Character about, with the keyboard, a gamepad, fingers or a headset, whichever way the game is
    // seen. What they look like is a Model or a Sprite beside this or inside its object, whose moves are found by their names:
    // idle, walk, run, jump, fall, wade, swim and dive. Another stands in for each that isn't there.
    class Walker : public Component
    {
    public:
        static constexpr const char* TYPE = "Walker";
        static constexpr const char* HELP = "Walks, runs and jumps, for the player or a Patrol";

        // What the scene's camera does meanwhile
        enum class View
        {
            STAYS,
            ALONG, // Goes where they go, from where it was put
            BEHIND, // The mouse or a stick turns it
            EYES
        };

        Walker();

        float walkSpeed = 3.0f;
        float runSpeed = 6.0f;
        View view = View::ALONG;
        float distance = 4.5f; // Behind them
        bool isListening = true; // To the player
        bool rocks = true; // In place of moves that aren't there
        float deepest = 30.0f;

        // Along the ground, up to 1 in any direction. Back, or down when it's seen from above, is +y. Until it's changed, on top
        // of what the player does.
        void walk(engine::Vector2 way) { mWay = way; }
        void run(bool isRunning) { mIsRunning = isRunning; }
        // The same, along the world rather than as the camera sees it
        void head(engine::Vector3 way) { mHead = way; }
        void jump() { mWantsJump = true; }
        // While they swim: down with less than nought, as far as -1, and up with more. Until it's changed.
        void dive(float up) { mUp = up; }
        // One of its other moves, such as a wave, until it's over or they walk on
        void perform(const std::string& move);
        // Those there are to choose from
        std::vector<std::string> listMoves() const;
        // What's done now, of the usual ones or what perform() was given
        const std::string& getDoing() const { return mDoing; }
        // To where they started, or the last place that was given here
        void startOver();
        void returnTo(engine::Vector3 place) { mFirst = place; }
        [[nodiscard]] bool isUsingTouch() const { return mTouch.isVisible(); }
        // How high the last jump went, and how far across it, in metres
        engine::Vector2 getLastJump() const { return mJumped; }

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onFixedUpdate(float dt) override;
        void onUpdate(float dt) override;
        void onDraw2D() override;

    private:
        struct Look
        {
            Model* pModel = nullptr;
            Sprite* pSprite = nullptr;
        };
        Look findLook() const;
        Character* findCharacter() const;

        // In WalkerControls.cpp
        void readControls(float dt);
        engine::Vector2 readPads(float dt);
        void moveCamera(float dt);
        // Keeps the player's own space around the character, who follows their head about the room
        void moveHeadset(engine::Camera3D& camera, const engine::Headset& headset);
        engine::Vector3 findWay(engine::Vector2 way) const;
        [[nodiscard]] bool isInHeadset() const;
        // Up or down through the water from where they look as they go along, and from what's pressed
        float findUp(const Character& character) const;

        void measureJump(const Character& character);
        // What they do now, telling of it when that's something else
        void decide(const Character& character);
        // Tells of footsteps when their looks don't
        void step(const Character& character, float dt);
        [[nodiscard]] bool isFlying(const Character& character) const;
        [[nodiscard]] static bool isWading(const Character& character);
        static float findSpeed(const Character& character);
        // Faces it where they go, and has it do what goes with that
        void show(const Character& character, float dt);
        void turn(engine::Vector3 way, float dt);
        void animate(const Character& character, float dt);
        // Without a move of its own
        void rock(float speed, bool isUp, float dt);

        engine::TouchControls mTouch;
        int mJumpButton = 0;
        int mUseButton = -1; // Only while there's anything to use
        int mDiveButton = -1; // Or any water
        engine::FollowCamera mFollow;
        engine::Vector2 mWay{};
        engine::Vector2 mPlayerWay{};
        engine::Vector3 mHead{};
        bool mIsLed = false; // Someone else is played, so the camera isn't theirs to move
        bool mIsRunning = false;
        bool mPlayerRuns = false;
        float mUp = 0.0f;
        float mPlayerUp = 0.0f;
        bool mWantsJump = false; // Kept until a step has seen it
        bool mHasJumped = false; // Until they're back on the ground
        float mStepped = 0.0f; // Of the way to the next footstep

        engine::Vector3 mFirst{}; // Where they started, or go back to
        engine::Vector3 mOffset{}; // The camera, from them
        float mLevel = 0.0f; // How high they stand as far as that goes, which a jump doesn't change
        engine::Vector3 mScale = { 1.0f, 1.0f, 1.0f }; // Their object's, before it's stretched
        std::string mUsual; // What it did before
        float mUsualSpeed = 1.0f;
        std::string mDoing = "idle";
        std::string mTold; // Of what they did
        std::string mPerformed;
        std::string mPlayed; // What the look was last told
        Heading mHeading = Heading::ANY;
        bool mIsLeft = false;
        float mFacing = 0.0f; // Radians
        float mFront = -1.0f; // Along z, before it's turned. Models are made facing the other way from objects.
        float mStride = 0.0f;
        float mStretch = 0.0f;

        engine::Vector3 mJumpedFrom{};
        engine::Vector2 mJumped{};
        float mHighest = 0.0f;
        float mAirTime = 0.0f; // Seconds
        float mFall = 0.0f; // How fast they last came down, for the landing

        engine::Vector3 mRoomMove{}; // How far they've walked about their room since the last step
        engine::Vector3 mHeadInSpace{};
        bool mIsHidden = false; // As it's seen through their eyes
        bool mIsReturned = false; // So the camera goes straight there
        bool mWasInHeadset = false;
        bool mHasTurned = false;
    };
}
