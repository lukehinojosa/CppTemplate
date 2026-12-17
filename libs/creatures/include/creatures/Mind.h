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
        float fastest = 0.0f; // Flat out, when it chases something or runs away. 0 for as fast as suits its size.
        float sense = 1.0f; // How well it judges what the ground can hold and where that ends. At 0 it runs on regardless.
        bool isWandering = true; // Finds itself somewhere to go when it isn't told
    };

    // Decides what a creature does next, and has it look before it goes: it picks somewhere to go and steers round what's in
    // the way, slows down for what's close, stops to think when it has to turn back, looks at things it passes, and rests.
    // When it stops or turns in its own time it slows down for that beforehand, and only slides when something can't wait.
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
        // Pulls up as hard as it can, and looks about before it goes anywhere
        void halt();
        // These three are for something that moves, so call them every frame for as long as it lasts. Following stays a little
        // way off, and pulls up short if what it follows does.
        void follow(engine::Vector3 place, engine::Vector3 velocity);
        // Flat out to where it's going to be, whatever that takes
        void chase(engine::Vector3 place, engine::Vector3 velocity);
        // And away from it, until that's far enough off
        void flee(engine::Vector3 place);
        // Something caught its eye. It looks, and may go and see what it is.
        void notice(engine::Vector3 place);
        // Stops where it is to do that once it's standing
        void wantTo(std::string_view act);

        Mood getMood() const { return mMood; }
        engine::Vector3 getGoal() const { return mGoal; }
        // For MoverSettings::daring, each time after update()
        float getDaring() const { return mDaring; }
        [[nodiscard]] bool isSent() const { return mIsSent; }

        MindSettings settings;

    private:
        static constexpr int WAYS = 11;

        enum class Errand
        {
            NONE,
            FOLLOWING,
            CHASING,
            FLEEING
        };

        // What it knows of its body and where that is, worked out again each time
        struct Body
        {
            Frame place;
            engine::Vector3 up = { 0.0f, 1.0f, 0.0f };
            float height = 1.0f;
            float beat = 0.3f;
            float length = 1.0f; // From its middle to its nose
            float width = 0.2f;

            float getUnit() const { return height / beat; } // The speed that suits its size
            float getGravity() const { return height / (beat * beat); }
        };

        float pick(float least, float most);
        void feelWays(const FindGround& findGround, engine::Vector3 towards);
        float findRoom(const FindGround& findGround, engine::Vector3 way, float far) const;
        engine::Vector3 chooseWay(engine::Vector3 towards) const;
        void pickGoal(const FindGround& findGround);
        void think(float seconds);
        void calmDown();
        void chooseNext(Creature& creature, const FindGround& findGround);
        void arrive(const FindGround& findGround);
        void startErrand(Errand errand, engine::Vector3 place, engine::Vector3 velocity);
        engine::Vector3 runErrand(const FindGround& findGround, engine::Vector3 push, float dt);
        // Round what's in the way, and no faster than it can pull up or turn
        engine::Vector3 steer(const FindGround& findGround, engine::Vector3 towards, float speed, engine::Vector3 push, float dt);
        float findBraking(const engine::RayHit& ground, engine::Vector3 way) const;
        engine::RayHit findFloor(const FindGround& findGround, engine::Vector3 chest) const;
        // How far along that way the ground goes
        float findEdge(const FindGround& findGround, engine::Vector3 from, engine::Vector3 way) const;
        float findSafeSpeed(const FindGround& findGround, engine::Vector3 way) const;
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
        Errand mErrand = Errand::NONE;
        engine::Vector3 mOther{}; // What it follows, chases or runs from
        engine::Vector3 mOtherSpeed{};
        float mErrandLeft = 0.0f; // Seconds that it goes on for without being told again
        float mDaring = 0.0f;
        float mSlowing = 1.0f; // How hard it can slow down here, in metres a second each second
        float mSafe = 1.0e9f; // As fast as it dares go
        engine::Vector3 mVelocity{};
        std::string_view mAct; // That it's about to do, or doing
        bool mHasStarted = false;
        bool mIsSent = false;
        bool mIsCurious = false; // Going to see what something is
        bool mHasGoal = false;
    };
}
