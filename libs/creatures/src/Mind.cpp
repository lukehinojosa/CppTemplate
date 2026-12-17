#include "creatures/Mind.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr std::array<float, 11> ANGLES = { 0.0f, 20.0f, -20.0f, 42.0f, -42.0f, 68.0f, -68.0f, 100.0f, -100.0f, 145.0f, -145.0f };
        constexpr int FELT_EACH_TIME = 4;
        constexpr float LOOK_AHEAD = 0.9f; // Seconds of walking it keeps clear in front
        constexpr float CHEST = 0.6f; // Of its hip height
        constexpr float ABOUT_TURN = -0.35f; // How far round its goal is before it stops to think, as a cosine
        constexpr float GIVES_UP = 5.0f; // Seconds without getting nearer
        constexpr float TIRING = 1.0f / 55.0f; // Each second of walking
        constexpr float RESTING = 1.0f / 12.0f;
        constexpr float FLAT_OUT = 2.4f; // For its size
        constexpr float GENTLE = 0.34f; // How hard it means to slow down, as a share of its weight
        constexpr float WITHIN = 0.58f; // And of what the ground can hold
        constexpr float SLIDING = 0.55f; // What it counts on when it lets its feet slip
        constexpr float FORESIGHT = 9.0f; // Hip heights that it likes to be able to pull up in
        constexpr float FORESIGHT_HURRIED = 20.0f;
        constexpr int DROP_LOOKS = 6;
        constexpr float A_DROP = 1.3f; // Hip heights down that it would rather not go
        constexpr int EDGE_LOOKS = 4; // Closer and closer, to find just where it starts
        constexpr float EDGE_ROOM = 0.5f; // Hip heights that it stays back from one
        constexpr float EDGE_CARE = 0.8f; // The share of its best braking that it counts on there
        constexpr float ERRAND_LASTS = 0.4f; // Seconds
        constexpr float HALTING = 2.0f; // Seconds that it takes whatever it takes for
        constexpr float FAR_ENOUGH = 16.0f; // Hip heights
        constexpr float TOO_NEAR = 10.0f; // That something it ran from has to come back to
        constexpr float HEADWAY = 0.45f; // Beats behind what it follows
        constexpr float CLOSING = 2.0f; // Beats ahead that it looks at where something will be

        Vector3 turnRound(Vector3 way, Vector3 up, float degrees)
        {
            CORE_ASSERT(length(up) > 0.5f);
            return rotate(way, engine::fromAxisAngle(up, engine::toRadians(degrees)));
        }
    }

    Mind::Mind(const MindSettings& chosen, Vector3 home, std::uint32_t seed) : settings(chosen), mRandom(seed * 2654435761u + 12345u), mHome(home), mGoal(home)
    {
        CORE_ASSERT(chosen.roam > 0.0f);
        CORE_ASSERT(std::isfinite(dot(home, home)));
        mRoom.fill(1.0f);
        mSeconds = pick(0.2f, 1.5f);
    }

    float Mind::pick(float least, float most)
    {
        CORE_ASSERT(least <= most);
        mRandom = mRandom == 0 ? 1 : mRandom;
        mRandom ^= mRandom << 13;
        mRandom ^= mRandom >> 17;
        mRandom ^= mRandom << 5;
        const float share = (float)(mRandom % 10007u) / 10006.0f;
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        return least + (most - least) * share;
    }

    void Mind::goTo(Vector3 place)
    {
        CORE_ASSERT(std::isfinite(dot(place, place)));
        mGoal = place;
        mIsSent = true;
        mHasGoal = true;
        mIsCurious = false;
        mSinceGoal = 0.0f;
        mNearest = 1.0e9f;
        mStuck = 0.0f;
        mErrandLeft = 0.0f;
        mEye = place;
        mGlance = 0.6f;
        mMood = Mood::GOING;
        CORE_ASSERT(mMood == Mood::GOING);
    }

    void Mind::halt()
    {
        mHasGoal = false;
        mIsSent = false;
        mIsCurious = false;
        mMood = Mood::LOOKING;
        mSeconds = pick(2.0f, 4.0f);
        mErrand = Errand::NONE;
        mErrandLeft = HALTING;
        mDaring = 1.0f;
        CORE_ASSERT(mSeconds > 0.0f);
    }

    void Mind::startErrand(Errand errand, Vector3 place, Vector3 velocity)
    {
        CORE_ASSERT(std::isfinite(dot(place, place)) && std::isfinite(dot(velocity, velocity)));
        CORE_ASSERT(errand != Errand::NONE);
        if (mErrand == Errand::NONE)
        {
            mHasGoal = false;
            mIsSent = false;
            mIsCurious = false;
            mHeading = {};
            mAct = {};
        }
        mErrand = errand;
        mErrandLeft = ERRAND_LASTS;
        mOther = place;
        mOtherSpeed = velocity;
    }

    void Mind::follow(Vector3 place, Vector3 velocity)
    {
        startErrand(Errand::FOLLOWING, place, velocity);
    }

    void Mind::chase(Vector3 place, Vector3 velocity)
    {
        startErrand(Errand::CHASING, place, velocity);
    }

    void Mind::flee(Vector3 place)
    {
        startErrand(Errand::FLEEING, place, {});
    }

    void Mind::notice(Vector3 place)
    {
        CORE_ASSERT(std::isfinite(dot(place, place)));
        mEye = place;
        mGlance = pick(0.8f, 2.0f);
        if (!mIsSent && mMood != Mood::ACTING && settings.isWandering && pick(0.0f, 1.0f) < 0.4f * settings.curiosity)
        {
            mGoal = place;
            mHasGoal = true;
            mIsCurious = true;
            mSinceGoal = 0.0f;
            mNearest = 1.0e9f;
        }
        CORE_ASSERT(mGlance > 0.0f);
    }

    void Mind::wantTo(std::string_view act)
    {
        CORE_ASSERT(!act.empty());
        mMood = Mood::ACTING;
        mAct = act;
        mHasStarted = false;
        mSeconds = act == "sit" ? pick(4.0f, 9.0f) : 8.0f;
        CORE_ASSERT(mSeconds > 0.0f);
    }

    void Mind::think(float seconds)
    {
        CORE_ASSERT(seconds > 0.0f);
        mMood = Mood::THINKING;
        mSeconds = seconds;
        mUntilGlance = 0.0f;
        CORE_ASSERT(mMood == Mood::THINKING);
    }

    float Mind::findRoom(const FindGround& findGround, Vector3 way, float far) const
    {
        const Vector3 chest = mBody.place.position + mBody.up * (mBody.height * CHEST);
        const Vector3 aside = cross(mBody.up, way) * mBody.width;
        float room = far;
        CORE_ASSERT(far > 0.0f);
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.05f);
        for (const float side : { -1.0f, 1.0f })
        {
            const Vector3 from = chest + aside * side;
            const engine::RayHit hit = findGround(from, from + way * far);
            const bool isWall = hit.isHit && dot(hit.normal, mBody.up) < 0.6f;
            room = isWall ? std::min(room, hit.distance) : room;
        }
        // Nor over an edge
        const Vector3 spot = chest + way * std::min(room, mBody.length + mBody.height);
        const engine::RayHit floor = findGround(spot, spot - mBody.up * (mBody.height * 1.6f));
        return floor.isHit ? room / far : std::min(room / far, 0.15f);
    }

    void Mind::feelWays(const FindGround& findGround, Vector3 towards)
    {
        const float far = mBody.length + mBody.height + settings.speed * LOOK_AHEAD * mPace;
        CORE_ASSERT(far > 0.0f);
        for (int i = 0; i < FELT_EACH_TIME; i++)
        {
            const std::size_t which = (std::size_t)(mFelt % WAYS);
            mRoom[which] = findRoom(findGround, turnRound(towards, mBody.up, ANGLES[which]), far);
            mFelt++;
        }
        CORE_ASSERT(mFelt > 0);
        mFelt %= WAYS * 1000;
    }

    Vector3 Mind::chooseWay(Vector3 towards) const
    {
        float best = -1.0e9f;
        Vector3 chosen = towards;
        CORE_ASSERT(length(towards) > 0.5f);
        for (std::size_t i = 0; i < ANGLES.size(); i++)
        {
            const Vector3 way = turnRound(towards, mBody.up, ANGLES[i]);
            const float room = mRoom[i];
            // Keeping on the way it's going is worth something, so it doesn't dither
            const float score = dot(way, towards) + 2.2f * std::min(room * 1.3f, 1.0f) + 0.45f * dot(way, mWay);
            chosen = score > best ? way : chosen;
            best = std::max(best, score);
        }
        CORE_ASSERT(std::isfinite(best));
        return chosen;
    }

    void Mind::pickGoal(const FindGround& findGround)
    {
        const Vector3 here = mBody.place.position;
        mGoal = mHome;
        mHasGoal = true;
        mIsCurious = false;
        mSinceGoal = 0.0f;
        mNearest = 1.0e9f;
        CORE_ASSERT(settings.roam > 0.0f);
        for (int i = 0; i < 6; i++)
        {
            // More often on ahead than back where it came from
            const float angle = pick(-1.0f, 1.0f) * (60.0f + 25.0f * (float)i);
            const float far = pick(std::min(4.0f * mBody.height, settings.roam * 0.4f), settings.roam);
            const Vector3 spot = here + turnRound(mBody.place.getForward(), mBody.up, angle) * far;
            const engine::RayHit floor = findGround(spot + mBody.up * (mBody.height * 6.0f), spot - mBody.up * (mBody.height * 12.0f));
            if (floor.isHit && distance(floor.point, mHome) < settings.roam)
            {
                mGoal = floor.point;
                break;
            }
        }
        // Now and then it's in a hurry
        mPaceWanted = pick(0.0f, 1.0f) < 0.2f ? 1.5f : pick(0.85f, 1.15f);
        CORE_ASSERT(std::isfinite(dot(mGoal, mGoal)));
    }

    void Mind::arrive(const FindGround& findGround)
    {
        const float choice = pick(0.0f, 1.0f) / std::max(settings.curiosity, 0.01f);
        mIsSent = false;
        mHasGoal = false;
        CORE_ASSERT(std::isfinite(choice));
        CORE_ASSERT(mTired >= 0.0f);
        if (mIsCurious)
        {
            mIsCurious = false;
            wantTo("sniff");
        }
        else if (mTired > 0.75f)
        {
            wantTo("sit");
        }
        else if (choice < 0.28f)
        {
            wantTo("sniff");
        }
        else if (choice < 0.5f || !settings.isWandering)
        {
            mMood = Mood::LOOKING;
            mSeconds = pick(1.5f, 4.0f);
            mUntilGlance = 0.0f;
        }
        else
        {
            pickGoal(findGround); // Straight on to the next
        }
    }

    float Mind::findBraking(const engine::RayHit& ground, Vector3 way) const
    {
        // What it takes the ground to be like, which is dry and flat unless it knows better
        const float grip = engine::lerp(1.0f, std::max(ground.grip, 0.0f), std::clamp(settings.sense, 0.0f, 1.0f));
        const float downhill = std::max(dot(ground.normal, way), 0.0f) * std::max(1.0f - grip, 0.0f);
        const float careful = std::min(GENTLE, grip * WITHIN);
        CORE_ASSERT(ground.isHit);
        CORE_ASSERT(std::isfinite(downhill));
        return std::max(engine::lerp(careful, std::max(grip * SLIDING, careful), mDaring) - downhill, 0.02f) * mBody.getGravity();
    }

    float Mind::findSafeSpeed(const FindGround& findGround, Vector3 way) const
    {
        const Vector3 chest = mBody.place.position + mBody.up * (mBody.height * CHEST);
        const engine::RayHit here = findGround(chest, chest - mBody.up * (mBody.height * A_DROP * 2.0f));
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.05f);
        CORE_ASSERT(mBody.height > 0.0f);
        if (!here.isHit)
        {
            return 1.0e9f; // In the air
        }
        float slowing = findBraking(here, way);
        // In a hurry it outruns what it can see, though never by much
        const float seen = mBody.height * engine::lerp(FORESIGHT, FORESIGHT_HURRIED, mDaring);
        const float now = length(mVelocity);
        const float needed = std::min(now * now / (2.0f * slowing * EDGE_CARE) + mBody.length + mBody.height * 2.0f, seen) * std::clamp(settings.sense, 0.0f, 1.0f);
        Vector3 spot = chest;
        for (int i = 1; i <= DROP_LOOKS && needed > 0.0f; i++)
        {
            spot += way * (needed / (float)DROP_LOOKS);
            const engine::RayHit floor = findFloor(findGround, spot);
            if (!floor.isHit)
            {
                const float step = needed / (float)DROP_LOOKS;
                const float edge = step * (float)(i - 1) + findEdge(findGround, spot - way * step, way * step);
                const float room = std::max(edge - mBody.length - mBody.height * EDGE_ROOM, 0.0f);
                return std::sqrt(2.0f * slowing * EDGE_CARE * room) + mBody.getUnit() * 0.02f;
            }
            slowing = std::min(slowing, findBraking(floor, way));
            spot = floor.point + mBody.up * (mBody.height * CHEST);
        }
        CORE_ASSERT(slowing > 0.0f);
        return std::sqrt(2.0f * slowing * seen);
    }

    engine::RayHit Mind::findFloor(const FindGround& findGround, Vector3 chest) const
    {
        CORE_ASSERT(std::isfinite(dot(chest, chest)));
        CORE_ASSERT(mBody.height > 0.0f);
        return findGround(chest + mBody.up * mBody.height, chest - mBody.up * (mBody.height * (A_DROP + CHEST)));
    }

    float Mind::findEdge(const FindGround& findGround, Vector3 from, Vector3 way) const
    {
        float good = 0.0f;
        float bad = 1.0f;
        for (int i = 0; i < EDGE_LOOKS; i++)
        {
            const float middle = (good + bad) / 2.0f;
            const bool hasFloor = findFloor(findGround, from + way * middle).isHit;
            good = hasFloor ? middle : good;
            bad = hasFloor ? bad : middle;
        }
        CORE_ASSERT(good < bad);
        CORE_ASSERT(std::isfinite(length(way)));
        return good * length(way);
    }

    Vector3 Mind::steer(const FindGround& findGround, Vector3 towards, float speed, Vector3 push, float dt)
    {
        CORE_ASSERT(std::abs(length(towards) - 1.0f) < 0.05f);
        CORE_ASSERT(speed >= 0.0f);
        if (length(mHeading) < 0.5f)
        {
            mHeading = mBody.place.getForward();
        }
        feelWays(findGround, towards);
        const Vector3 chosen = chooseWay(towards) + push * 1.5f;
        mWay = length(chosen) > 0.05f ? normalize(flatten(chosen, mBody.up) + towards * 1e-3f) : towards;
        const float quick = engine::lerp(1.1f, 6.0f, mDaring);
        const Vector3 blended = flatten(engine::lerp(mHeading, mWay, catchUp(quick / mBody.beat, dt)), mBody.up);
        mHeading = length(blended) > 0.05f ? normalize(blended) : turnRound(mWay, mBody.up, 90.0f);
        // Slower into what's close and round corners
        const float reach = mBody.length + mBody.height + settings.speed * LOOK_AHEAD * mPace;
        const float room = findRoom(findGround, mBody.place.getForward(), reach);
        const float care = std::clamp((room * reach - mBody.length) / std::max(reach - mBody.length, 0.01f), 0.3f, 1.0f);
        const float turning = std::clamp(dot(mBody.place.getForward(), mWay) * 0.5f + 0.6f, engine::lerp(0.45f, 1.0f, mDaring), 1.0f);
        // Down at once, and up again once it's sure
        const Vector3 going = flatten(mVelocity, mBody.up);
        const bool isGoing = length(going) > mBody.getUnit() * 0.2f;
        const float safe = std::min(findSafeSpeed(findGround, mHeading), isGoing ? findSafeSpeed(findGround, normalize(going)) : 1.0e9f);
        mSafe = safe < mSafe ? safe : engine::lerp(std::min(mSafe, settings.speed + FLAT_OUT * mBody.getUnit()), safe, catchUp(0.5f / mBody.beat, dt));
        CORE_ASSERT(std::isfinite(care) && std::isfinite(turning));
        return mHeading * std::min(speed * care * turning, mSafe);
    }

    Vector3 Mind::runErrand(const FindGround& findGround, Vector3 push, float dt)
    {
        const bool isFleeing = mErrand == Errand::FLEEING;
        const float flatOut = settings.fastest > 0.0f ? settings.fastest : std::max(FLAT_OUT * mBody.getUnit(), settings.speed);
        const Vector3 here = mBody.place.position;
        const Vector3 apart = flatten(mOther - here, mBody.up);
        const Vector3 going = flatten(mOtherSpeed, mBody.up);
        // To where it's going to be, unless it's nearly there
        const float ahead = mErrand == Errand::CHASING ? std::min(length(apart) / flatOut, CLOSING * mBody.beat) : 0.0f;
        const Vector3 left = apart + going * ahead;
        const float far = length(left);
        const float headway = length(going) * HEADWAY * mBody.beat;
        const float near = mBody.length + (mErrand == Errand::FOLLOWING ? mBody.height * 1.3f + headway : mBody.height * 0.5f);
        CORE_ASSERT(mErrand != Errand::NONE);
        CORE_ASSERT(flatOut > 0.0f);
        const bool isRunning = mMood == Mood::GOING;
        const bool isThere = isFleeing ? far > mBody.height * (isRunning ? FAR_ENOUGH : TOO_NEAR) : far < near && length(going) < mBody.getUnit() * 0.15f;
        mEye = mOther + mBody.up * (mBody.height * 0.5f);
        mGlance = isFleeing && !isThere ? 0.0f : 0.5f;
        const Vector3 towards = far > 0.01f ? left * ((isFleeing ? -1.0f : 1.0f) / far) : mBody.place.getForward();
        const float closing = dot(mVelocity, towards);
        const float gap = std::max(far - near, 0.0f);
        if (mErrand == Errand::FOLLOWING)
        {
            // Easily, until what it's following pulls up and it can't
            const float over = std::max(closing - std::max(dot(going, towards), 0.0f), 0.0f);
            const float needed = over * over / (2.0f * std::max(gap, mBody.height * 0.3f));
            mDaring = std::clamp((needed / std::max(mSlowing, 0.01f) - 1.0f) * 1.5f, mDaring * std::exp(-dt / mBody.beat), 1.0f);
        }
        else
        {
            mDaring = isThere ? 0.0f : 1.0f;
        }
        mMood = isThere ? Mood::LOOKING : Mood::GOING;
        if (isThere)
        {
            mHeading = {};
            return push * settings.speed;
        }
        const float matched = std::max(dot(going, towards), 0.0f) + std::sqrt(2.0f * mSlowing * gap);
        const float speed = mErrand == Errand::FOLLOWING ? std::min(matched, flatOut) : flatOut;
        return steer(findGround, towards, speed, push, dt);
    }

    Vector3 Mind::go(const Mover& mover, const FindGround& findGround, Vector3 push, float dt)
    {
        const Vector3 here = mBody.place.position;
        const Vector3 left = flatten(mGoal - here, mBody.up);
        const float far = length(left);
        const float near = mBody.length + (mIsCurious ? 0.4f : 0.8f) * mBody.height;
        CORE_ASSERT(dt > 0.0f);
        mSinceGoal = far < mNearest - mBody.height * 0.2f ? 0.0f : mSinceGoal + dt;
        mNearest = std::min(mNearest, mSinceGoal == 0.0f ? far : mNearest);
        mStuck = mover.isBlocked() ? mStuck + dt : std::max(mStuck - dt, 0.0f);
        if (far < near)
        {
            arrive(findGround);
            return {};
        }
        if (mStuck > 0.5f || mSinceGoal > GIVES_UP)
        {
            // Not that way, then
            mStuck = 0.0f;
            mHasGoal = false;
            mIsSent = false;
            think(pick(0.5f, 1.3f));
            return {};
        }
        // So that it's down to a slow walk as it gets there
        const float arriving = std::sqrt(2.0f * mSlowing * (far - near)) + mBody.getUnit() * 0.15f;
        CORE_ASSERT(std::isfinite(arriving));
        return steer(findGround, left / far, std::min(settings.speed * mPace, arriving), push, dt);
    }

    void Mind::chooseNext(Creature& creature, const FindGround& findGround)
    {
        const bool wasSitting = mAct == "sit" && mMood == Mood::ACTING;
        mAct = {};
        CORE_ASSERT(creature.getHipHeight() > 0.0f);
        if (wasSitting && pick(0.0f, 1.0f) < 0.75f)
        {
            wantTo(pick(0.0f, 1.0f) < 0.5f ? "stretch" : "shake");
            return;
        }
        if (mMood == Mood::LOOKING && mTired > 0.5f && pick(0.0f, 1.0f) < 0.5f)
        {
            wantTo("sit");
            return;
        }
        if (!settings.isWandering && !mHasGoal)
        {
            mMood = Mood::LOOKING;
            mSeconds = pick(2.0f, 6.0f);
            return;
        }
        if (!mHasGoal)
        {
            pickGoal(findGround);
        }
        // A look the way it's about to go, and longer when that's behind it
        const Vector3 way = flatten(mGoal - mBody.place.position, mBody.up);
        const bool isBehind = length(way) > 0.01f && dot(normalize(way), mBody.place.getForward()) < ABOUT_TURN;
        const bool hasThought = mMood == Mood::THINKING;
        mEye = mGoal + mBody.up * (mBody.height * 0.5f);
        mGlance = pick(0.5f, 0.9f);
        mHeading = mBody.place.getForward();
        if (isBehind && !hasThought)
        {
            think(pick(0.4f, 1.0f));
            return;
        }
        mMood = Mood::GOING;
        CORE_ASSERT(mHasGoal);
    }

    void Mind::stand(Creature& creature, const FindGround& findGround, float dt)
    {
        CORE_ASSERT(mMood != Mood::GOING);
        CORE_ASSERT(dt > 0.0f);
        const bool isStill = !creature.getSteps().isMoving();
        if (mMood == Mood::ACTING && !mHasStarted)
        {
            mSeconds -= dt * 0.5f;
            mHasStarted = isStill && creature.act(mAct, pick(0.0f, 1.0f) < 0.5f);
            if ((isStill && !mHasStarted) || mSeconds <= 0.0f)
            {
                mMood = Mood::LOOKING; // It doesn't know how
                mSeconds = pick(1.0f, 3.0f);
            }
            return;
        }
        mSeconds -= dt;
        if (mMood == Mood::ACTING)
        {
            if (mSeconds <= 0.0f)
            {
                creature.stopActing();
            }
            if (!creature.isActing())
            {
                chooseNext(creature, findGround);
            }
            return;
        }
        if (mSeconds <= 0.0f)
        {
            chooseNext(creature, findGround);
        }
    }

    void Mind::glance(float least, float most)
    {
        // Mostly to one side or the other, at about its own height
        const float angle = pick(15.0f, 75.0f) * (pick(0.0f, 1.0f) < 0.5f ? -1.0f : 1.0f);
        const float far = pick(3.0f, 9.0f) * mBody.height;
        CORE_ASSERT(least <= most);
        mEye = mBody.place.position + turnRound(mBody.place.getForward(), mBody.up, angle) * far + mBody.up * (mBody.height * pick(0.3f, 1.8f));
        mGlance = pick(least, most);
        CORE_ASSERT(std::isfinite(dot(mEye, mEye)));
    }

    void Mind::look(Creature& creature, float dt)
    {
        const bool isGoing = mMood == Mood::GOING;
        mGlance -= dt;
        mUntilGlance -= dt;
        CORE_ASSERT(std::isfinite(mGlance));
        if (mMood == Mood::ACTING && mAct != "sit")
        {
            creature.lookAhead();
            return;
        }
        if (mUntilGlance <= 0.0f && mGlance <= 0.0f)
        {
            glance(isGoing ? 0.5f : 0.7f, isGoing ? 1.1f : 2.4f);
            mUntilGlance = isGoing ? pick(2.5f, 7.0f) / std::max(settings.curiosity, 0.1f) : mGlance + pick(0.0f, 0.6f);
        }
        if (mGlance > 0.0f)
        {
            creature.lookAt(mEye);
        }
        else if (isGoing && dot(mWay, mBody.place.getForward()) < 0.985f && length(mWay) > 0.5f)
        {
            // Its head goes round before its body does
            creature.lookAt(mBody.place.position + mWay * (mBody.height * 6.0f) + mBody.up * (mBody.height * 0.9f));
        }
        else
        {
            creature.lookAhead();
        }
        CORE_ASSERT(creature.getHipHeight() > 0.0f);
    }

    void Mind::calmDown()
    {
        const bool wasBusy = mErrand != Errand::NONE;
        mErrand = Errand::NONE;
        mDaring = 0.0f;
        if (wasBusy)
        {
            mMood = Mood::LOOKING;
            mSeconds = pick(1.0f, 2.5f);
            mHeading = {};
        }
        CORE_ASSERT(mSeconds >= 0.0f || !wasBusy);
    }

    Vector3 Mind::update(Creature& creature, const Mover& mover, Vector3 up, const FindGround& findGround, float dt, Vector3 push)
    {
        if (!CORE_ASSERT(findGround != nullptr) || !CORE_ASSERT(length(up) > 0.5f) || dt <= 0.0f)
        {
            return {};
        }
        const Design& design = creature.getDesign();
        mBody.place = mover.getPlace();
        mBody.up = up;
        mBody.height = creature.getHipHeight();
        mBody.beat = creature.getBeat();
        mBody.length = design.spine.back().place.z + mBody.height * 0.4f;
        mBody.width = mBody.height * 0.22f;
        mUntilPace -= dt;
        if (mUntilPace <= 0.0f)
        {
            mUntilPace = pick(1.5f, 4.0f);
            mPaceWanted = mPaceWanted > 1.3f ? mPaceWanted : pick(0.82f, 1.15f);
        }
        mPace = engine::lerp(mPace, mPaceWanted, catchUp(1.2f, dt));
        const bool isWalking = creature.getSteps().isMoving();
        mTired = std::clamp(mTired + dt * (isWalking ? TIRING * mPace / std::max(settings.liveliness, 0.1f) : -RESTING), 0.0f, 1.0f);
        mVelocity = mover.getVelocity();
        const Vector3 chest = mBody.place.position + up * (mBody.height * CHEST);
        const engine::RayHit ground = findGround(chest, chest - up * (mBody.height * A_DROP * 2.0f));
        mSlowing = ground.isHit ? findBraking(ground, length(mVelocity) > 0.01f ? normalize(mVelocity) : mBody.place.getForward()) : mSlowing;
        mErrandLeft = std::max(mErrandLeft - dt, 0.0f);
        Vector3 wanted{};
        if (mErrandLeft <= 0.0f)
        {
            calmDown();
        }
        if (mErrand != Errand::NONE)
        {
            wanted = runErrand(findGround, push, dt);
        }
        else if (mMood == Mood::GOING && settings.speed > 0.01f)
        {
            wanted = go(mover, findGround, push, dt);
        }
        else if (mMood != Mood::GOING)
        {
            stand(creature, findGround, dt);
            wanted = push * (length(push) > 0.3f ? settings.speed * 0.5f : 0.0f); // Makes way
        }
        look(creature, dt);
        return wanted;
    }
}
