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
        mEye = place;
        mGlance = 0.6f;
        mMood = Mood::GOING;
        CORE_ASSERT(mMood == Mood::GOING);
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
        const Vector3 towards = left / far;
        if (mSinceGoal == 0.0f && mHeading.x == 0.0f && mHeading.z == 0.0f && mHeading.y == 0.0f)
        {
            mHeading = mBody.place.getForward();
        }
        feelWays(findGround, towards);
        const Vector3 chosen = chooseWay(towards) + push * 1.5f;
        mWay = length(chosen) > 0.05f ? normalize(flatten(chosen, mBody.up) + towards * 1e-3f) : towards;
        const Vector3 blended = flatten(engine::lerp(mHeading, mWay, catchUp(1.1f / mBody.beat, dt)), mBody.up);
        mHeading = length(blended) > 0.05f ? normalize(blended) : turnRound(mWay, mBody.up, 90.0f);
        // Slower into what's close, round corners and as it gets there
        const float reach = mBody.length + mBody.height + settings.speed * LOOK_AHEAD * mPace;
        const float room = findRoom(findGround, mBody.place.getForward(), reach);
        const float care = std::clamp((room * reach - mBody.length) / std::max(reach - mBody.length, 0.01f), 0.3f, 1.0f);
        const float arriving = std::clamp((far - near) / (settings.speed * 0.8f + 0.01f) + 0.35f, 0.0f, 1.0f);
        const float turning = std::clamp(dot(mBody.place.getForward(), mWay) * 0.5f + 0.6f, 0.45f, 1.0f);
        CORE_ASSERT(std::isfinite(care) && std::isfinite(arriving));
        return mHeading * (settings.speed * mPace * care * arriving * turning);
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
        Vector3 wanted{};
        if (mMood == Mood::GOING && settings.speed > 0.01f)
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
