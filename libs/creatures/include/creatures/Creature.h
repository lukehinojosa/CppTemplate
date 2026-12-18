#pragma once

#include <span>
#include <string_view>
#include <vector>

#include <engine/Feet.h>
#include <engine/Math.h>
#include <engine/Skeleton.h>

#include "Design.h"
#include "Frame.h"
#include "LimbShape.h"
#include "Moves.h"
#include "Performance.h"
#include "Solid.h"
#include "Steps.h"

namespace creatures
{
    // What a creature's body is doing this frame. Mover works this out, or the game does.
    struct Motion
    {
        Frame place; // On the ground under the point its design has at 0, with up away from the ground
        bool isInAir = false;
        float secondsLeft = 1.0e9f; // Until it lands
        float crouch = 0.0f; // 1 is ready to jump, and below 0 it's stretching up
        float duck = 0.0f; // How much lower than usual it has to go to fit, in metres
        float untilLeap = -1.0f; // Seconds until it jumps, or below 0 when it isn't going to
        float pushing = 0.2f; // The last of those, when it's on its way up, in seconds
        bool isRunning = false; // Into a jump, without slowing down for it
        engine::Vector3 launch{}; // How fast it will leave the ground, in the world
        engine::Vector3 wanted{}; // Which way and how fast it's trying to go, so that it only digs its feet in to stop
        engine::Vector3 skid{}; // How fast its feet slide over the ground, in the world. 0 while they hold.
    };

    // How much trouble to go to
    enum class Care
    {
        FULL,
        SOME, // For a creature some way off: it looks for the ground less often
        LITTLE // For one far away: it takes the ground to be flat
    };

    struct Footfall
    {
        int limb = 0;
        engine::Vector3 place{};
        engine::Vector3 normal = { 0.0f, 1.0f, 0.0f };
        float strength = 1.0f; // Harder at speed and after a jump
    };

    // Moves a design about with no animations: it steps where there's ground, keeps its balance, and carries its spine, head
    // and tail along. Say where the body is every frame, and it does the rest. Frames allocate nothing, and creatures don't
    // share anything, so many can be updated at once.
    class Creature
    {
    public:
        // Longer than this in one go and it has been put somewhere else, so it doesn't run there
        static constexpr float FARTHEST_FRAME = 3.0f; // Times as high as its hips

        explicit Creature(const Design& design, float gravity = 9.81f);

        void update(const Motion& motion, const FindGround& findGround, float dt);
        void setCare(Care care) { mCare = care; }
        Care getCare() const { return mCare; }
        // Standing where it is next time, without walking there
        void reset() { mIsPlaced = false; }

        // Whole-body movements for this kind of animal, which it goes by from then on. They have to outlive this.
        void setMoves(const Moves& moves);
        [[nodiscard]] bool hasMoves() const { return mpMoves != nullptr; }
        // Acts something out, such as "sit" or "sniff", once it has come to a stop and for as long as it's standing. False when
        // there's no such movement.
        [[nodiscard]] bool act(std::string_view name, bool isMirrored = false);
        // Gets up again from something it would keep doing, such as sitting
        void stopActing();
        // Or is about to
        [[nodiscard]] bool isActing() const { return mPerformance.isActing() || mNext >= 0; }

        // Limbs have jobs of their own. A leg with one stops walking, and the others make up for it. Places are in the world.
        // Those on both sides have the same name, so say which: 1 for left and -1 for right. -1 when there's none.
        int findLimb(std::string_view name, int side = 1) const;
        int getLimbCount() const { return (int)mLimbs.size(); }
        // Keeps the tip there, such as a hold when climbing or something to grab
        void reach(int limb, engine::Vector3 place);
        // Keeps the tip where it is on the body, counted from its place at rest, such as to carry something
        void carry(int limb, engine::Vector3 offset);
        // The limb that can best hit a place: one that's near and on that side of the body. -1 when none can strike.
        int findStriker(engine::Vector3 place) const;
        // Draws back, hits a place and comes back to what it was doing
        void strike(int limb, engine::Vector3 place);
        // Whether it hit this frame
        [[nodiscard]] bool hasStruck(int limb) const;
        [[nodiscard]] bool isBusy(int limb) const;
        // Whether what it was given is out of reach, or too close to bend to
        [[nodiscard]] bool isStretched(int limb) const;
        // How badly a leg is hurt, from 0 to 1. It limps on it, and a useless one is held up off the ground. Crowds slow down for
        // it; without one, go by getLameness().
        void setHurt(int limb, float hurt);
        float getHurt(int limb) const;
        // How much of its legs' strength it's missing, from 0 to 1
        float getLameness() const;
        // Back to walking, or hanging
        void release(int limb);
        // How far it could reach from where it hangs now
        float getReach(int limb) const;
        engine::Vector3 getTip(int limb) const;

        void lookAt(engine::Vector3 place);
        void lookAhead() { mIsLooking = false; }

        // Feet that came down this frame, for sounds and dust
        std::span<const Footfall> getFootfalls() const { return mFootfalls; }

        // The pose, for an Animator or a Skin. The skeleton's bones are the lengths of the spine from the tail end, and then
        // each limb's in turn, with a foot at the end if it has one.
        const engine::Skeleton& getSkeleton() const { return mSkeleton; }
        std::span<const engine::BonePlace> getPlaces() const { return mPlaces; }
        // Shows it in another pose until its next update, such as one from physics
        std::span<engine::BonePlace> changePlaces() { return mPlaces; }
        // Where it's drawn while something else moves it. Its next update starts it standing, as after reset().
        void setPlace(const Frame& place);
        // What those are counted from
        engine::Matrix getTransform() const;
        const Frame& getPlace() const { return mPlace; }
        engine::Vector3 getVelocity() const { return mVelocity; }
        // How fast the feet that are down slide over the ground, for dust and scraping
        engine::Vector3 getSkid() const { return mSkid; }

        const Design& getDesign() const { return mDesign; }
        const Steps& getSteps() const { return mSteps; }
        float getHipHeight() const { return mHeight; }
        float getBeat() const { return mBeat; } // Seconds that suit its size, about a third of a step
        int getFirstBone(int limb) const;

        struct Foot
        {
            int limb = 0;
            int step = 0; // Its number in getSteps()
            engine::Vector3 rest{}; // On the ground, in the design
            float ankle = 0.0f; // Above the ground
            Frame place; // Where the sole is
            Glide slip; // What's left of a landing that wasn't quite where it was expected
            float heel = 0.0f; // Radians it's tipped onto its toes
            bool isUp = false;
            bool isFlying = false; // Off the ground along with everything else
            bool hasGround = true;

            // Between two footholds
            Frame from;
            Frame to;
            engine::Vector3 aim{}; // Where it would have gone if all ground were good
            float lift = 0.0f;
            float delay = 0.0f; // Going up before going over
            float heelFrom = 0.0f;
            float sinceLook = 0.0f;
            bool isSpared = false; // Held up, as it's too badly hurt to walk on
            bool isJoining = false; // Going into a step that the others are half way through
            Glide joining; // What's left between it and an act it's joining
            Feeler feeler;
            Glide dodge; // Over or round what's in the way
            engine::Vector3 wanted{}; // Where an act had it last frame
            engine::Vector3 before{}; // Where the paw was last time
            bool isActing = false; // Going where an act puts it
            bool isLate = false; // Too far behind to wait for the act
            float ground = 0.0f; // How far the ground there is from level with the body's
            float share = 1.0f; // How much of the way out an act has it there's ground for
        };
        std::span<const Foot> getFeet() const { return mFeet; }

    private:
        enum class Job
        {
            NONE,
            REACH,
            CARRY,
            STRIKE
        };

        struct Limb
        {
            LimbDesign design;
            LimbShape shape; // Without the head, for a neck
            int foot = -1;
            int firstJoint = 0;
            int firstBone = 0;
            Job job = Job::NONE;
            Job jobAfter = Job::NONE; // Once it has struck
            engine::Vector3 place{}; // In the world, or on the body for carrying
            engine::Vector3 target{}; // Of a strike
            engine::Vector3 from{};
            engine::Vector3 tip{}; // Where the tip is going, smoothly
            float seconds = 0.0f;
            float strength = 0.0f; // Of its job
            float lift = 0.0f; // Of a neck or tail, to stay out of a wall
            engine::Vector3 knee{}; // Which way it was bent, as seen from the body
            Glide swivel; // Of the knees round the line from hip to foot, for the same
            Glide dodge; // Of a head, in the world
            Glide snoutDodge; // And of its nose
            bool hasStruck = false; // In this piece of the frame
            bool hasStruckInFrame = false;
            bool isStretched = false; // Too far, or too close, to get right there
        };

        void advance(const Motion& motion, float dt);

        // Setting up
        void addLimbs();
        void addBones();
        void addFeet();
        std::vector<Steps::Leg> pairLegs() const;
        void measureStep();
        void calm();
        void placeAtRest();

        // Where the body is going
        void measure(const Motion& motion, float dt);
        void follow(float moved);
        engine::Vector3 toBase(int spinePoint, engine::Vector3 rest) const;
        engine::Vector3 getSpeedAt(int spinePoint, engine::Vector3 place) const;

        // Feet
        void updateFeet(const Motion& motion, float dt);
        void stepFoot(Foot& foot, float dt);
        // Into the middle of a step from wherever it is, and however fast it's going
        // Holds up legs that are no use, and lets them down once they've healed
        void spareLegs();
        void joinStep(Foot& foot, const Steps::Leg& leg, float left, float dt);
        void standFoot(Foot& foot, float part, float dt);
        // Over the ground without lifting it
        void slideFoot(Foot& foot, engine::Vector3 way);
        // How fast its legs are going, whatever the body does
        engine::Vector3 getStriding() const { return mStriding; }
        void flyFoot(Foot& foot, const Motion& motion, float dt);
        engine::Vector3 findHip(const Limb& limb, float dt) const;
        engine::Vector3 findLanding(Foot& foot, const Motion& motion, float dt);
        void touchDown(Foot& foot);
        void plant(Foot& foot, float strength);
        static constexpr float COMFORTABLE = 0.3f; // Hip heights from its place under the body that a foot is left at
        static constexpr float BUNCHED = 0.24f; // The same towards the middle of it
        static constexpr float READY = 0.2f; // Hip heights a paw may be from where it stands, before an act
        void shuffle();
        // Picks where a foot will come down, in so many seconds
        void aim(Foot& foot, float seconds, float groundSeconds, engine::Vector3 shift = {});
        Frame predict(const Foot& foot, float ahead) const;
        float findFastestLeg() const;
        engine::RayHit castRay(engine::Vector3 from, engine::Vector3 to) const;
        engine::Vector3 keepClear(const Foot& foot, engine::Vector3 spot, float radius) const;
        [[nodiscard]] bool findFooting(const Foot& foot, engine::Vector3 home, engine::Vector3 spot, engine::RayHit& hit) const;
        [[nodiscard]] bool probe(engine::Vector3 spot, engine::Vector3 up, const Foot& foot, engine::RayHit& hit) const;
        [[nodiscard]] bool isStandable(const engine::RayHit& hit, engine::Vector3 up) const;
        engine::Vector3 keepApart(const Foot& foot, engine::Vector3 spot, float seconds) const;
        float findLift(Foot& foot) const;
        // Not up against a wall, nor over an edge
        void clearToes(const Foot& foot, engine::RayHit& hit) const;
        // Not round the far side of a corner
        void shortenReach(const Foot& foot, engine::RayHit& hit) const;
        engine::Vector3 getHome(const Foot& foot) const;
        // Where that is at rest, or where an act has it by now, as seen from the body
        engine::Vector3 findRest(const Foot& foot) const;
        engine::Vector3 getSpread(const Foot& foot) const;
        // The shift and turn that get its body nicely over the feet it's standing on
        engine::Vector3 findStance() const;
        // As much of that as there's room for
        engine::Vector3 fitStance(engine::Vector3 stance) const;
        void settle(const Motion& motion, float dt);

        // Following its Moves
        void perform(const Motion& motion, float dt);
        void startAct(int move, bool isMirrored);
        void startNext(float dt);
        void performJump(const Motion& motion);
        void performBite(float dt);
        // Leans back against its own speed, with its legs out ahead of it
        void brace(const Motion& motion);
        [[nodiscard]] bool isBracing() const { return mPerformance.isActing(mSkidding); }
        void aimBite(Limb& limb);
        // Out of a running jump and into the next stride
        void runOn();
        engine::Vector3 findMouth(const Limb& limb) const;
        engine::Vector3 findPush() const;
        engine::Vector3 findActGoal(Foot& foot, const PawPlace& paw, const Motion& motion, bool isDown, float dt);
        void actFoot(Foot& foot, const Motion& motion, float dt);
        // What's under a paw in an act, or under as far out as there's something to put it on
        [[nodiscard]] bool findActGround(Foot& foot, engine::Vector3& spot, engine::RayHit& hit, float dt) const;
        // Whether it's doing something where it stands, such as stretching
        [[nodiscard]] bool isOnTheSpot() const;
        // Further out over legs that can't quite get to where they stand
        void reachOut(float dt);
        float findGroundAhead(const Foot& foot, const Motion& motion, engine::Vector3 below) const;
        void leaveAct(Foot& foot);
        void landAct(Foot& foot);
        engine::Vector3 findActPlace(const Foot& foot, const PawPlace& paw) const;
        float getAlong(const Foot& foot, float part) const;
        float getArch(const Foot& foot, float part) const;
        void poseSpine(const Frame& body);
        void steadyKnee(Limb& limb, float dt);
        void poseLeg(Limb& limb, engine::Vector3 tip);
        void poseNeck(Limb& limb, float dt);
        // Out of the way of what's there
        void dodgeLeg(Limb& limb, float dt);
        void dodgeHead(Limb& limb, float dt);
        void feelAround();
        void clearBelly(float dt);
        void clearPaw(Foot& foot, float dt);
        void clearSides(const Foot& foot, engine::RayHit& hit) const;
        engine::Vector3 keepOut(Feeler& feeler, engine::Vector3 core, engine::Vector3 middle, float radius) const;

        // Body
        struct Sway
        {
            float rise = 0.0f;
            float aside = 0.0f;
            float pitch = 0.0f;
            float flex = 0.0f;
        };
        struct SpineState
        {
            Frame base; // On the ground, before any movement of its own
            Frame now; // Of the spine itself
            engine::Vector3 rest{};
            float along = 0.0f; // From 0 at the tail end to 1
            float yaw = 0.0f;
            float pitch = 0.0f;
            float rise = 0.0f; // Of the ground there
        };
        void updateBody(const Motion& motion, float dt);
        void feelGround(float dt);
        void feelBalance(float dt);
        void bounce(const Motion& motion, float dt);
        void pushOff(const Motion& motion);
        float findRise(const SpineState& point) const;
        Sway findSway() const;
        Frame findBody(const Sway& sway) const;
        void twist(float dt);
        void bendSpine(const Sway& sway);
        void placeSpine(const Frame& body, const Sway& sway);
        void turnSpine();
        void clearEnds(float dt);
        void liftEnds();
        // How far something has to be lifted to stay out of what's there, in radians
        float findClearance(engine::Vector3 from, engine::Vector3 way, float thickness) const;
        void keepInReach(float dt);
        engine::Vector3 findAnkle(const Foot& foot) const;

        // Limbs
        void updateLimbs(float dt);
        void start(int limb, Job job);
        void bendTo(Limb& limb, engine::Vector3 tip);
        Frame getHold(const Limb& limb) const;
        engine::Vector3 findTip(const Limb& limb) const;
        void placeLeg(Limb& limb, Foot& foot, float dt);
        void placeArm(Limb& limb);
        void turnHead(engine::Vector3 head, engine::Quaternion ahead, float dt);
        void placeNeck(Limb& limb, float dt);
        void swingChain(Limb& limb, float dt);
        void doJob(Limb& limb, float dt);
        engine::Vector3 getIdleTip(const Limb& limb) const;
        void writePlaces();

        [[nodiscard]] bool isLimb(int limb) const { return limb >= 0 && limb < (int)mLimbs.size(); }

        Design mDesign;
        float mGravity = 9.81f;
        float mHeight = 1.0f; // Of the hips
        float mBeat = 0.3f;
        Care mCare = Care::FULL;
        engine::Skeleton mSkeleton;
        Steps mSteps;
        std::vector<Limb> mLimbs;
        std::vector<Foot> mFeet;
        std::vector<Footfall> mFootfalls;
        const FindGround* mpGround = nullptr; // Only during an update

        Frame mAsked; // Where it was told to be
        Frame mPlace; // And where it is, over its feet
        Glide mReaching; // How far its body goes after a paw that's a long way off, in the world
        float mFitting = 0.0f; // From 0 to 1, how closely it lies along the ground under its paws
        Glide mStance; // Between those two, seen from the first. The y is how far it's turned, in radians.
        engine::Vector3 mVelocity{};
        engine::Vector3 mSkid{};
        engine::Vector3 mStriding{};
        engine::Vector3 mSpin{};
        engine::Vector3 mPush{}; // Smoothed acceleration, seen from the body
        bool mIsPlaced = false;
        bool mIsFlying = false;
        float mFall = 0.0f; // Speed just before landing
        float mSeconds = 0.0f;

        // For long bodies, where the head has been
        struct Trail
        {
            static constexpr int POINTS = 128;
            static constexpr float SPARE = 1.4f; // How much longer than the body it is, for walking backwards

            engine::Vector3 place{};
            engine::Vector3 up = { 0.0f, 1.0f, 0.0f };
        };
        Frame findOnTrail(float behind) const;
        void startTrail();
        engine::Vector3 findTrailPoint(float behind, engine::Vector3& up) const;
        std::vector<Trail> mTrail; // Going round in a ring
        std::size_t mNewest = 0;
        std::size_t mTrailCount = 0;
        float mSpacing = 0.1f;

        std::vector<SpineState> mSpine;
        Whiskers mWhiskers;
        std::vector<Feeler> mFeelers; // One for each joint, and then for each point of the spine
        Feeler mNose;
        bool mIsNear = false; // Something to stay out of
        int mNext = -1; // An act that waits for it to stand still
        bool mIsNextMirrored = false;
        float mWaited = 0.0f;
        float mLastPiece = 1.0f / 60.0f; // Seconds that the last one took
        Glide mBelly; // How much higher it has to go to clear what's under it
        float mDuck = 0.0f;
        float mNod = 0.0f; // How far it's lifting itself off a sore leg, from 0 to 1
        float mNodTip = 0.0f; // The same, with which end it's at
        engine::Vector3 mSnout{}; // Where its nose is at rest
        float mSnoutRadius = 0.0f; // 0 without one
        std::vector<engine::Quaternion> mSpineTurns; // Of each length

        engine::Vector3 mMiddle{}; // Of the hips, at rest
        float mHalfWidth = 0.0f; // Between the feet
        float mLongestStep = 1.0f;
        float mBodyLength = 1.0f;
        float mRise = 0.0f;
        float mSlopeForward = 0.0f;
        float mSlopeAside = 0.0f;
        float mSupport = 0.0f; // Which side is carrying it, from -1 to 1
        engine::Vector3 mShift{}; // Over the legs that are left
        engine::Quaternion mLean = { 0.0f, 0.0f, 0.0f, 1.0f };
        float mBounce = 0.0f;
        float mBounceSpeed = 0.0f;
        Glide mDrop;
        float mHeldDrop = 0.0f; // What that's heading for
        float mPitch = 0.0f;
        float mTurning = 0.0f;
        float mTwistBack = 0.0f;
        float mTwistFront = 0.0f;
        float mLiftBack = 0.0f; // Of the body's ends, to stay out of a wall
        float mLiftFront = 0.0f;

        bool mIsLooking = false;
        engine::Vector3 mLookAt{};
        Glide mLooking; // The same as a bend
        engine::Quaternion mLook = { 0.0f, 0.0f, 0.0f, 1.0f };
        float mHeadBob = 0.0f;

        const Moves* mpMoves = nullptr;
        Performance mPerformance;
        int mJump = -1; // Which of its moves these are
        int mRunningJump = -1;
        int mJumping = -1; // The one it's doing, or did last
        int mBite = -1;
        int mSkidding = -1;
        float mWindUp = 0.0f; // How long it gets ready for a jump, in seconds
        float mFlight = 0.0f; // How long it's in the air
        float mPushing = 0.0f; // How far through the push it is
        float mPushSeconds = 0.0f;
        engine::Vector3 mLaunch{}; // Seen from the body
        int mStriker = -1;
        engine::Quaternion mBiteTurn = engine::identity(); // Of its neck, seen from the body
        engine::Vector3 mWarp{}; // How much further it goes to hit what it aims at, seen from the body

        std::vector<engine::Vector3> mJoints; // Every limb's, in the world
        std::vector<engine::Vector3> mSpeeds; // Of those that swing
        std::vector<engine::Quaternion> mTurns; // Of every bone since rest, in the world
        std::vector<engine::BonePlace> mPlaces;
    };
}
