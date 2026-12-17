#pragma once

#include <array>
#include <cstdint>
#include <string_view>

#include <engine/Math.h>

#include "Creature.h"
#include "Mover.h"

namespace creatures
{
    struct MindSettings
    {
        float speed = 1.0f; // That it usually goes about at, in metres a second
        float curiosity = 1.0f; // How often it stops to look into something
        float liveliness = 1.0f; // How long it goes before it wants a rest
        float roam = 12.0f; // How far from its home it goes, in metres
        bool isWandering = true; // Finds itself somewhere to go when it isn't told
    };

    // Decides what a creature does next, and has it look before it goes: it picks somewhere to go and steers round what's in
    // the way, slows down for what's close, stops to think when it has to turn back, looks at things it passes, and rests.
    // Acts such as "sniff" and "sit" are only done by creatures whose Moves have them.
    class Mind
    {
    public:
        enum class Mood
        {
            GOING,
            THINKING, // Standing still for a moment, looking at the ways it could go
            LOOKING, // About, for longer
            ACTING, // Sniffing, sitting and so on
        };

        Mind() = default;
        // Those with different seeds do different things
        Mind(const MindSettings& chosen, engine::Vector3 home, std::uint32_t seed);

        // Call before Mover::update(), and give it what this returns: which way and how fast it wants to go. Push is for
        // keeping it away from others, and is 0 when there's nobody near.
        [[nodiscard]] engine::Vector3 update(Creature& creature, const Mover& mover, engine::Vector3 up, const FindGround& findGround, float dt, engine::Vector3 push = {});

        // Drops what it's doing and goes there
        void goTo(engine::Vector3 place);
        // Something caught its eye. It looks, and may go and see what it is.
        void notice(engine::Vector3 place);
        // Stops where it is to do that once it's standing
        void wantTo(std::string_view act);

        Mood getMood() const { return mMood; }
        engine::Vector3 getGoal() const { return mGoal; }
        [[nodiscard]] bool isSent() const { return mIsSent; }

        MindSettings settings;

    private:
        static constexpr int WAYS = 11;

        // What it knows of its body and where that is, worked out again each time
        struct Body
        {
            Frame place;
            engine::Vector3 up = { 0.0f, 1.0f, 0.0f };
            float height = 1.0f;
            float beat = 0.3f;
            float length = 1.0f; // From its middle to its nose
            float width = 0.2f;
        };

        float pick(float least, float most);
        void feelWays(const FindGround& findGround, engine::Vector3 towards);
        float findRoom(const FindGround& findGround, engine::Vector3 way, float far) const;
        engine::Vector3 chooseWay(engine::Vector3 towards) const;
        void pickGoal(const FindGround& findGround);
        void think(float seconds);
        void chooseNext(Creature& creature, const FindGround& findGround);
        void arrive(const FindGround& findGround);
        engine::Vector3 go(const Mover& mover, const FindGround& findGround, engine::Vector3 push, float dt);
        void stand(Creature& creature, const FindGround& findGround, float dt);
        void look(Creature& creature, float dt);
        void glance(float least, float most);

        Body mBody;
        Mood mMood = Mood::THINKING;
        std::uint32_t mRandom = 1;
        engine::Vector3 mHome{};
        engine::Vector3 mGoal{};
        engine::Vector3 mWay{}; // Where it has decided to head, which it looks along first
        engine::Vector3 mHeading{}; // Where it's heading, a moment behind that
        std::array<float, WAYS> mRoom{}; // How far it could go each way, from 0 to 1
        int mFelt = 0;
        float mSeconds = 1.0f; // Left of this mood
        float mSinceGoal = 0.0f;
        float mNearest = 1.0e9f; // It has been to its goal
        float mStuck = 0.0f;
        float mPace = 1.0f; // Of its usual speed, which keeps changing a little
        float mPaceWanted = 1.0f;
        float mUntilPace = 0.0f;
        float mTired = 0.0f; // From 0 to 1
        engine::Vector3 mEye{}; // What it's looking at
        float mUntilGlance = 1.0f;
        float mGlance = 0.0f; // Seconds left of looking at that rather than where it's going
        std::string_view mAct; // That it's about to do, or doing
        bool mHasStarted = false;
        bool mIsSent = false;
        bool mIsCurious = false; // Going to see what something is
        bool mHasGoal = false;
    };
}
