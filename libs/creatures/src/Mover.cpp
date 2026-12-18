#include "creatures/Mover.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

using engine::RayHit;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float LONGEST_PIECE = 1.0f / 30.0f; // Seconds; longer frames are worked through in pieces
        constexpr float PI = std::numbers::pi_v<float>;
        constexpr float TURNING = 1.2f; // Radians in each beat that suits its size
        constexpr float SHARPEST = 0.45f; // The most it's pulled aside in a turn, as a share of its weight
        constexpr float STARTING = 0.8f; // How hard it speeds up, as a share of its weight
        constexpr float SLOWING = 0.45f; // The same for slowing down a little
        constexpr float STOPPING = 0.4f; // And how much harder for each bit of speed it has to lose
        constexpr float CAREFUL = 0.42f; // How hard it slows down when there's no hurry, as a share of its weight
        constexpr float WITHIN = 0.7f; // The share of what the ground holds that it uses then, for slowing and for turning
        constexpr float DARING_TURN = 1.5f; // How much quicker it whips round when it doesn't mind slipping
        constexpr float CATCHING_UP = 5.0f; // In each beat that suits its size
        constexpr float SCRABBLING = 0.5f; // How fast its legs keep going through a turn like that, for its size
        constexpr float OVER_THE_EDGE = 0.35f; // How fast it has to be sliding to go over, for its size
        constexpr float SLIDING = 0.62f; // The share of its grip that's left once its feet slip
        constexpr float LOOSE = 2.5f; // How much quicker legs change speed when nothing holds them
        constexpr float MOST_SPIN = 0.9f; // How much faster than it's going they run on the spot, for its size
        constexpr float CROUCHING = 1.3f; // Beats
        constexpr float PUSHING = 0.86f;
        constexpr float CROUCHING_RUNNING = 0.86f;
        constexpr float PUSHING_RUNNING = 0.69f;
        constexpr float RUNNING = 0.75f; // For the size of its legs, and from where it jumps without slowing down
        constexpr float RUNNING_FLIGHT = 2.1f; // Beats in the air
        constexpr float STANDING_LEAP = 2.6f; // Hip heights
        constexpr float LEAST_LEAP = 1.0f;
        constexpr float EDGE = 0.3f; // Hip heights before an edge that it takes off
        constexpr float HEIGHT_CATCH_UP = 14.0f; // Each second, of what's left
        constexpr float STEP_UP = 0.5f; // Of the hip height
        constexpr float STEP_DOWN = 0.75f;
        constexpr int LEAP_LOOKS = 10;
        constexpr float ROOMY = 1.15f; // How much fatter than it looks it takes itself to be
        constexpr float MOST_DUCK = 0.42f; // Of the hip height
        constexpr float DUCKING = 25.0f; // Each second, of what's left
        constexpr float RISING_AGAIN = 5.0f;
        constexpr int FITS = 6;
        constexpr float MOST_SHOVE = 1.2f; // Hip heights a beat
        constexpr float CATCHING_ITSELF = 0.9f; // How quickly a stumble ends, each beat
        constexpr float LEG_ROOM = 0.5f; // How far up its legs
    }

    Mover::Mover(const Design& design, const MoverSettings& chosen, float gravity)
        : settings(chosen), mGravity(gravity), mHeight(design.getHipHeight()), mBeat(std::sqrt(design.getHipHeight() / gravity)),
          mSteepest(design.style.steepest), mIsClinging(design.style.isClinging), mIsSideways(design.style.isSideways),
          mIsLong(design.style.isLong)
    {
        CORE_ASSERT(gravity > 0.0f);
        CORE_ASSERT(mHeight > 0.0f);
        for (const SpinePoint& point : design.spine)
        {
            mFront = &point == &design.spine.front() ? point.place.z : std::max(mFront, point.place.z);
            mBack = &point == &design.spine.front() ? -point.place.z : std::max(mBack, -point.place.z);
        }
        mNimbleness = std::min(mHeight * 3.0f / std::max(mFront + mBack, mHeight), 1.0f);
        for (const LimbDesign& limb : design.limbs)
        {
            const bool isHead = limb.kind == LimbKind::NECK && !mIsClinging;
            mFront = isHead ? std::max(mFront, limb.joints.back().z + limb.radii.back()) : mFront; // Those that climb duck
            const bool isLeading = limb.kind == LimbKind::LEG && mIsSideways;
            mFront = isLeading ? std::max(mFront, std::abs(limb.joints.back().x) * 1.15f) : mFront;
        }
        mFront = std::max(mFront, mHeight * 0.3f);
        mBack = std::max(mIsLong ? mHeight : mBack, mHeight * 0.3f);
        if (!mIsClinging && !mIsLong)
        {
            addBalls(design);
        }
    }

    void Mover::addBalls(const Design& design)
    {
        CORE_ASSERT(design.spine.size() >= 2);
        mCore = design.spine[design.spine.size() / 2].place;
        for (const SpinePoint& point : design.spine)
        {
            mBalls.push_back({ point.place, point.radius, {} });
        }
        for (const LimbDesign& limb : design.limbs)
        {
            for (std::size_t i = 1; i < limb.joints.size() && limb.kind == LimbKind::NECK; i++)
            {
                mBalls.push_back({ limb.joints[i], limb.radii[i], {} });
            }
            if (limb.kind == LimbKind::LEG)
            {
                // Where its legs are too high up to step over something
                const Vector3 hip = limb.joints.front();
                const Vector3 foot = limb.joints.back();
                mBalls.push_back({ engine::lerp(foot, hip, LEG_ROOM), mHeight * 0.07f, {} });
                mBalls.push_back({ mirror(mBalls.back().place), mBalls.back().radius, {} });
                // And where it sticks out furthest, such as a shoulder or an elbow
                std::size_t widest = 1;
                for (std::size_t i = 1; i + 1 < limb.joints.size(); i++)
                {
                    widest = std::abs(limb.joints[i].x) + limb.radii[i] > std::abs(limb.joints[widest].x) + limb.radii[widest] ? i : widest;
                }
                mBalls.push_back({ limb.joints[widest], limb.radii[widest], {} });
                mBalls.push_back({ mirror(mBalls.back().place), mBalls.back().radius, {} });
            }
            const bool isTail = limb.kind == LimbKind::TAIL;
            if (isTail)
            {
                mBalls.push_back({ limb.joints.front(), limb.radii.front(), {} });
            }
        }
        const Detail* pNose = findSnout(design);
        if (pNose != nullptr)
        {
            mBalls.push_back({ pNose->place, std::min({ pNose->size.x, pNose->size.y, pNose->size.z }) / 2.0f, {} });
        }
        for (Ball& ball : mBalls)
        {
            ball.radius = std::max(ball.radius, mHeight * 0.02f) * ROOMY;
            mReach = &ball == mBalls.data() ? 0.0f : mReach;
            mReach = std::max(mReach, distance(ball.place, mCore) + ball.radius);
        }
        CORE_ASSERT(mReach > 0.0f);
    }

    bool Mover::findDeepest(const FindGround& findGround, float duck, Touch& touch, Vector3& lever)
    {
        const Frame& now = mMotion.place;
        const Vector3 core = now.toWorld(mCore - Vector3{ 0.0f, duck, 0.0f });
        touch = {};
        CORE_ASSERT(!mBalls.empty());
        CORE_ASSERT(duck >= 0.0f);
        for (Ball& ball : mBalls)
        {
            const Vector3 middle = now.toWorld(ball.place - Vector3{ 0.0f, duck, 0.0f });
            Touch one;
            if (!ball.feeler.findTouch(findGround, core, middle, ball.radius, one) || one.depth <= touch.depth)
            {
                continue;
            }
            bool isGround = dot(one.normal, mUp) > std::cos(engine::toRadians(mSteepest));
            const Vector3 toFeet = flatten(now.position - middle, mUp);
            if (isGround && mState == State::FALLING && length(toFeet) > mHeight * 0.1f)
            {
                // Its belly came down on an edge that its feet went past, so it slips off on their side
                one.normal = normalize(toFeet);
                isGround = false;
            }
            if (!isGround)
            {
                touch = one;
                lever = middle - now.position;
            }
        }
        return touch.depth > mHeight * 0.002f;
    }

    void Mover::fit(const FindGround& findGround, float dt)
    {
        Frame& now = mMotion.place;
        const float lowest = mHeight * MOST_DUCK;
        float duck = mDuck;
        CORE_ASSERT(dt > 0.0f);
        if (mBalls.empty())
        {
            return;
        }
        if (!mWhiskers.update(findGround, now.toWorld(mCore), now.getUp(), mReach * 1.6f))
        {
            mDuck = engine::lerp(mDuck, 0.0f, catchUp(RISING_AGAIN, dt));
            mMotion.duck = mDuck;
            return;
        }
        // Up again a little at a time, for as long as there's room
        duck = std::max(duck - mHeight * 1.2f * dt, 0.0f);
        const float gyration = mReach * 0.5f;
        Touch touch;
        Vector3 lever{};
        for (int i = 0; i < FITS && findDeepest(findGround, duck, touch, lever); i++)
        {
            const float under = -dot(touch.normal, mUp);
            if (under > 0.35f && duck < lowest)
            {
                duck = std::min(duck + touch.depth / under, lowest);
                continue;
            }
            const Vector3 flat = flatten(touch.normal, mUp);
            if (length(flat) < 0.2f)
            {
                // Too low to go under at all
                now.position = mState == State::FALLING ? now.position : mBefore.position;
                mIsBlocked = true;
                break;
            }
            const Vector3 out = normalize(flat);
            const float arm = dot(cross(flatten(lever, mUp), out), mUp);
            const float share = touch.depth / length(flat) / (1.0f + arm * arm / (gyration * gyration));
            now.position += out * share;
            now.turn = engine::normalize(engine::fromAxisAngle(mUp, arm * share / (gyration * gyration)) * now.turn);
        }
        mDuck = engine::lerp(mDuck, duck, catchUp(duck > mDuck ? DUCKING : RISING_AGAIN, dt));
        mMotion.duck = mDuck;
        CORE_ASSERT(std::isfinite(dot(now.position, now.position)));
    }

    void Mover::place(const Frame& place)
    {
        mMotion = {};
        mMotion.place = place;
        mUp = place.getUp();
        mVelocity = {};
        mGoing = {};
        mNormal = mUp;
        mIsSkidding = false;
        mShove = {};
        mSpeed = 0.0f;
        mSeconds = 0.0f;
        mProgress = 1.0f;
        mState = State::WALKING;
        CORE_ASSERT(std::isfinite(dot(place.position, place.position)));
        CORE_ASSERT(length(mUp) > 0.5f);
    }

    void Mover::shove(Vector3 speed)
    {
        const float most = MOST_SHOVE * mHeight / mBeat;
        CORE_ASSERT(std::isfinite(dot(speed, speed)));
        CORE_ASSERT(most > 0.0f);
        mShove += flatten(speed, mMotion.place.getUp());
        mShove = length(mShove) > most ? normalize(mShove) * most : mShove;
    }

    void Mover::setLow(float low)
    {
        mLow = CORE_ASSERT(std::isfinite(low) && low >= 0.0f) ? low : 0.0f;
        mMotion.duck = std::max(mDuck, mLow);
    }

    void Mover::update(Vector3 wanted, Vector3 up, const FindGround& findGround, float dt)
    {
        if (!CORE_ASSERT(std::isfinite(dot(wanted, wanted)) && length(up) > 0.5f) || !CORE_ASSERT(findGround != nullptr) || dt <= 0.0f)
        {
            return;
        }
        mUp = up;
        const int pieces = countPieces(dt, LONGEST_PIECE);
        for (int i = 0; i < pieces; i++)
        {
            advance(wanted, findGround, dt / (float)pieces);
        }
    }

    void Mover::advance(Vector3 wanted, const FindGround& findGround, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(std::isfinite(dot(wanted, wanted)));
        mSeconds += dt;
        const Vector3 before = mMotion.place.position;
        mBefore = mMotion.place;
        switch (mState)
        {
            case State::WALKING:
                walk(wanted, findGround, dt);
                break;
            case State::CROUCHING:
                crouch(findGround, dt);
                break;
            case State::LEAPING:
                leap(findGround, dt);
                break;
            case State::FALLING:
                fall(findGround, dt);
                break;
        }
        if (mState != State::FALLING)
        {
            mVelocity = (mMotion.place.position - before) / dt;
        }
        mMotion.duck = std::max(mDuck, mLow);
        mMotion.isInAir = mState == State::LEAPING || mState == State::FALLING;
        mIsSkidding = mIsSkidding && mState == State::WALKING;
        const Vector3 up = mMotion.place.getUp();
        mMotion.wanted = flatten(wanted, up);
        mMotion.skid = mIsSkidding ? flatten(mVelocity, up) - mDrive : Vector3{};
    }

    void Mover::turnTowards(Vector3 way, float dt)
    {
        const Vector3 up = mMotion.place.getUp();
        const Vector3 flat = flatten(way, up);
        if (length(flat) < 1e-4f)
        {
            return;
        }
        Vector3 facing = mMotion.place.getForward();
        Vector3 wanted = normalize(flat);
        if (mIsSideways)
        {
            // Whichever side is nearer goes first
            const Vector3 aside = cross(up, wanted);
            wanted = dot(aside, facing) >= 0.0f ? aside : -aside;
        }
        const float angle = std::atan2(dot(cross(facing, wanted), up), dot(facing, wanted));
        const float daring = std::clamp(settings.daring, 0.0f, 1.0f);
        const float quickest = TURNING * mNimbleness * settings.turning / mBeat;
        const float sharpest = std::min(SHARPEST * mGravity, WITHIN * findHold()) * settings.turning / std::max({ mSpeed, length(mGoing), 0.001f });
        float most = engine::lerp(std::min(quickest, sharpest), quickest * DARING_TURN, daring) * dt;
        if (mIsLong)
        {
            most = std::min(most, mSpeed * dt / (mHeight * 4.0f)); // Too long to turn on the spot
        }
        const float turned = std::clamp(angle * catchUp(4.0f / mBeat, dt), -most, most);
        mMotion.place.turn = engine::normalize(engine::fromAxisAngle(up, turned) * mMotion.place.turn);
        CORE_ASSERT(std::isfinite(turned));
        CORE_ASSERT(std::abs(angle) <= PI + 0.01f);
    }

    float Mover::findHold() const
    {
        const float steady = std::max(dot(mNormal, mMotion.place.getUp()), 0.0f);
        const float downhill = std::sqrt(std::max(1.0f - steady * steady, 0.0f)) * std::max(1.0f - mGrip, 0.0f);
        CORE_ASSERT(std::isfinite(steady));
        CORE_ASSERT(mGrip >= 0.0f);
        return mIsClinging || mIsLong ? mGravity : std::max(settings.grip * mGrip * steady - downhill, 0.03f) * mGravity;
    }

    float Mover::findTrying(float size, float facing) const
    {
        const float aligned = std::max(facing, mIsLong ? 0.5f : 0.0f);
        const float daring = mIsClinging || mIsLong ? 0.0f : std::clamp(settings.daring, 0.0f, 1.0f);
        const float going = length(mGoing);
        CORE_ASSERT(size >= 0.0f);
        CORE_ASSERT(facing >= -1.01f && facing <= 1.01f);
        // Its legs never stop for a turn when it's in a hurry, and dig in the new way as soon as it faces that
        const float digging = size * (0.5f + 0.5f * facing);
        const float least = std::min({ SCRABBLING * mHeight / mBeat, going * 0.6f, size });
        return engine::lerp(size * aligned * aligned, std::max(digging, least), daring);
    }

    void Mover::pace(float speed, float dt)
    {
        const float unit = mHeight / mBeat;
        const float lost = std::max(mSpeed - speed, 0.0f) / unit;
        const float daring = std::clamp(settings.daring, 0.0f, 1.0f);
        const float hard = (speed < mSpeed ? SLOWING + STOPPING * lost : STARTING) * (mIsSkidding ? LOOSE : 1.0f) * mGravity;
        const float careful = std::min((speed < mSpeed ? CAREFUL : STARTING) * mGravity, WITHIN * findHold());
        const float most = engine::lerp(careful, hard, daring) * settings.starting * dt;
        CORE_ASSERT(unit > 0.0f);
        mSpeed += std::clamp((speed - mSpeed) * catchUp(6.0f / mBeat, dt), -most, most);
        mSpeed = mIsSkidding ? std::min(mSpeed, length(mGoing) + MOST_SPIN * unit) : mSpeed;
        if (mIsSkidding && daring < 1.0f)
        {
            // Keeps its legs up with the ground until they hold again
            const float along = std::max(dot(mGoing, mMotion.place.getForward()), 0.0f);
            mSpeed = engine::lerp(mSpeed, along, (1.0f - daring) * catchUp(CATCHING_UP / mBeat, dt));
        }
        CORE_ASSERT(std::isfinite(mSpeed));
    }

    void Mover::holdOn(Vector3 drive, float dt)
    {
        mDrive = drive;
        if (mIsClinging || mIsLong)
        {
            mGoing = drive; // Too many feet, or too good a hold, to slip
            return;
        }
        const Vector3 up = mMotion.place.getUp();
        const Vector3 flat = flatten(mGoing, up);
        mGoing = length(flat) > 1e-5f ? normalize(flat) * length(mGoing) : Vector3{};
        // Good ground holds it on any slope it can stand on, and what's slippery doesn't
        const float steady = std::max(dot(mNormal, up), 0.0f);
        const Vector3 downhill = flatten(mNormal, up) * (steady * std::max(1.0f - mGrip, 0.0f) * mGravity * dt);
        const Vector3 change = drive - mGoing - downhill;
        const float hold = settings.grip * mGrip * steady * mGravity * dt * (mIsSkidding ? SLIDING : 1.0f);
        mIsSkidding = length(change) > hold;
        mGoing = mIsSkidding ? mGoing + downhill + normalize(change) * std::min(hold, length(change)) : drive;
        CORE_ASSERT(hold >= 0.0f);
        CORE_ASSERT(std::isfinite(dot(mGoing, mGoing)));
    }

    void Mover::findFeet()
    {
        mSpeed = mIsSkidding ? length(mGoing) : mSpeed;
        mIsSkidding = false;
        CORE_ASSERT(std::isfinite(mSpeed));
    }

    void Mover::walk(Vector3 wanted, const FindGround& findGround, float dt)
    {
        const Vector3 up = mMotion.place.getUp();
        Vector3 flat = flatten(wanted, up);
        if (mIsClinging && length(flat) < length(wanted) * 0.2f)
        {
            flat = mMotion.place.getForward() * length(wanted); // Right at a wall, it carries on up it
        }
        turnTowards(flat, dt);
        Vector3 heading = mMotion.place.getForward();
        const Vector3 side = mMotion.place.getLeft();
        heading = mIsSideways ? (dot(side, flat) >= 0.0f ? side : -side) : heading;
        const float size = length(flat);
        const float facing = size > 1e-5f ? dot(heading, flat / size) : 0.0f;
        pace(size > 1e-5f ? findTrying(size, facing) : 0.0f, dt);
        holdOn(heading * mSpeed, dt);
        mMotion.crouch = engine::lerp(mMotion.crouch, 0.0f, catchUp(4.0f / mBeat, dt));
        mIsBlocked = false;
        CORE_ASSERT(std::isfinite(mSpeed));
        mShove = flatten(mShove, up) * std::exp(-dt * CATCHING_ITSELF / mBeat);
        mShove = length(mShove) < 0.02f * mHeight / mBeat ? Vector3{} : mShove;
        if (mIsClinging)
        {
            cling((heading * mSpeed + mShove) * dt, findGround, dt);
            return;
        }
        stride((mGoing + mShove) * dt, findGround, dt);
        CORE_ASSERT(std::isfinite(dot(mMotion.place.position, mMotion.place.position)));
    }

    bool Mover::feel(Vector3 spot, const FindGround& findGround, RayHit& hit) const
    {
        const Frame& now = mMotion.place;
        const Vector3 up = now.getUp();
        const Vector3 chest = up * (mHeight * 0.6f);
        hit = findGround(now.position + chest, spot + chest);
        if (hit.isHit)
        {
            return true;
        }
        hit = findGround(spot + chest, spot - up * (mHeight * 1.3f));
        if (!hit.isHit)
        {
            // Over an edge, and back in underneath
            hit = findGround(spot - up * (mHeight * 0.8f), now.position - up * (mHeight * 0.8f));
        }
        CORE_ASSERT(mIsClinging);
        CORE_ASSERT(mHeight > 0.0f);
        return hit.isHit;
    }

    void Mover::cling(Vector3 travel, const FindGround& findGround, float dt)
    {
        Frame& now = mMotion.place;
        const Vector3 up = now.getUp();
        const Vector3 ahead = now.getForward();
        const Vector3 aside = now.getLeft();
        const float reach = std::max(std::min(mFront, mBack), mHeight);
        struct Look
        {
            Vector3 offset;
            float weight;
        };
        const std::array<Look, 5> looks = { { { ahead * reach, 1.0f }, { ahead * -reach, 0.8f }, { aside * reach, 0.5f }, { aside * -reach, 0.5f }, { ahead * (reach * 0.4f), 0.6f } } };
        RayHit hit;
        Vector3 normals{};
        const Vector3 next = now.position + travel;
        const bool hasGround = feel(next, findGround, hit);
        if (hasGround)
        {
            normals = hit.normal;
            // Never a whole step at once, so corners are rounded off
            const Vector3 way = hit.point - next;
            const float off = dot(way, up);
            now.position = next + (way - up * off) + up * (off * catchUp(HEIGHT_CATCH_UP / std::sqrt(mBeat), dt));
        }
        for (const Look& look : looks)
        {
            RayHit other;
            normals += feel(now.position + look.offset, findGround, other) ? other.normal * look.weight : Vector3{};
        }
        if (length(normals) < 0.1f)
        {
            mState = State::FALLING; // Nothing to hold on to
            mSeconds = 0.0f;
            return;
        }
        const Vector3 wanted = normalize(normals);
        const float rate = 3.0f / mBeat * 0.4f + 2.5f * mSpeed / reach;
        const Vector3 turned = normalize(engine::lerp(up, wanted, catchUp(rate, dt)));
        // Round a corner no faster than it can walk round it
        const float angle = std::acos(std::clamp(dot(up, turned), -1.0f, 1.0f));
        const float most = (1.2f * mSpeed / mHeight + 0.5f / mBeat) * dt;
        const engine::Quaternion tip = slerp(engine::identity(), engine::fromTo(up, turned), angle > most ? most / angle : 1.0f);
        now.turn = engine::normalize(tip * now.turn);
        CORE_ASSERT(std::isfinite(dot(now.position, now.position)));
        CORE_ASSERT(length(turned) > 0.5f);
    }

    Vector3 Mover::slide(Vector3 travel, const FindGround& findGround) const
    {
        const Vector3 chest = mUp * (mHeight * 0.7f);
        Vector3 left = travel;
        CORE_ASSERT(!mIsClinging);
        CORE_ASSERT(mFront > 0.0f);
        for (int i = 0; i < 2 && length(left) > 1e-6f; i++)
        {
            const Vector3 way = normalize(left);
            const Vector3 from = mMotion.place.position + chest;
            const RayHit wall = findGround(from, from + way * (mFront + length(left)));
            if (!wall.isHit || dot(wall.normal, mUp) > std::cos(engine::toRadians(mSteepest)))
            {
                return left;
            }
            const Vector3 out = normalize(flatten(wall.normal, mUp));
            left = left - out * dot(left, out);
            left = i == 1 ? Vector3{} : left;
        }
        return left;
    }

    void Mover::stride(Vector3 travel, const FindGround& findGround, float dt)
    {
        Frame& now = mMotion.place;
        const float upright = catchUp(8.0f, dt);
        const Vector3 up = normalize(engine::lerp(now.getUp(), mUp, upright));
        now.turn = engine::normalize(engine::fromTo(now.getUp(), up) * now.turn);
        const Vector3 moved = slide(travel, findGround);
        mIsBlocked = length(moved) < length(travel) * 0.5f;
        mGoing = mIsSkidding ? moved / dt - mShove : mGoing;
        // Along the slope, and what's left of the way to the ground a little at a time
        const float rise = -dot(moved, mNormal) / std::max(dot(mUp, mNormal), 0.3f);
        const Vector3 next = now.position + moved + mUp * rise;
        const RayHit hit = findGround(next + mUp * (mHeight * STEP_UP), next - mUp * (mHeight * STEP_DOWN));
        const bool isGood = hit.isHit && dot(hit.normal, mUp) > std::cos(engine::toRadians(mSteepest));
        CORE_ASSERT(std::isfinite(dot(next, next)));
        if (isGood)
        {
            const float off = dot(hit.point - next, mUp);
            now.position = next + mUp * (off * catchUp(HEIGHT_CATCH_UP, dt));
            mNormal = normalize(engine::lerp(mNormal, hit.normal, catchUp(HEIGHT_CATCH_UP, dt)));
            mGrip = std::max(hit.grip, 0.0f);
            fit(findGround, dt);
            noticeBlock(travel, dt);
            if (isRunning() && settings.leapsGaps && !mIsBlocked && length(travel) > 0.0f)
            {
                (void)foreseeGap(normalize(travel), findGround); // It carries on either way
            }
            return;
        }
        if (!hit.isHit && length(travel) > 0.0f && settings.leapsGaps && leapGap(now.position, normalize(travel), findGround))
        {
            return;
        }
        // Too late to stop, when it's sliding
        const bool isGoingOver = !hit.isHit && mIsSkidding && length(mGoing) > OVER_THE_EDGE * mHeight / mBeat;
        const RayHit here = findGround(now.position + mUp * (mHeight * STEP_UP), now.position - mUp * (mHeight * STEP_DOWN));
        if (here.isHit && !isGoingOver && (settings.stopsAtEdges || hit.isHit))
        {
            mIsBlocked = true;
            mSpeed *= 1.0f - catchUp(20.0f, dt);
            mGoing *= 1.0f - catchUp(20.0f, dt);
            return;
        }
        mVelocity = travel / dt;
        mState = State::FALLING;
        mSeconds = 0.0f;
        CORE_ASSERT(mState != State::WALKING);
    }

    void Mover::noticeBlock(Vector3 travel, float dt)
    {
        // It doesn't keep walking on the spot against something
        const float wanted = length(travel);
        const float got = wanted > 1e-6f ? std::clamp(dot(mMotion.place.position - mBefore.position, travel) / (wanted * wanted), 0.0f, 1.0f) : 1.0f;
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(std::isfinite(got));
        mProgress = engine::lerp(mProgress, mIsBlocked ? 0.0f : got, catchUp(1.5f / mBeat, dt));
        const float kept = engine::lerp(1.0f, 0.3f + 0.7f * got, catchUp(6.0f / mBeat, dt));
        mSpeed *= kept;
        mGoing *= kept;
        mIsBlocked = mIsBlocked || mProgress < 0.45f;
    }

    bool Mover::isRunning() const
    {
        CORE_ASSERT(mBeat > 0.0f);
        CORE_ASSERT(std::isfinite(mSpeed));
        return mSpeed > RUNNING * mHeight / mBeat;
    }

    bool Mover::foreseeGap(Vector3 way, const FindGround& findGround)
    {
        const float runUp = mSpeed * (CROUCHING_RUNNING + PUSHING_RUNNING) * mBeat + mHeight * EDGE;
        const Vector3 start = mMotion.place.position + way * runUp;
        CORE_ASSERT(isRunning());
        CORE_ASSERT(std::isfinite(runUp));
        const bool hasGround = findGround(start + mUp * (mHeight * 1.5f), start - mUp * (mHeight * 1.5f)).isHit;
        return !hasGround && leapGap(start, way, findGround);
    }

    bool Mover::leapGap(Vector3 start, Vector3 way, const FindGround& findGround)
    {
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.01f);
        CORE_ASSERT(settings.longestLeap > 0.0f);
        const float far = settings.longestLeap * mHeight;
        for (int i = 1; i <= LEAP_LOOKS; i++)
        {
            const Vector3 spot = start + way * (far * (float)i / (float)LEAP_LOOKS);
            const RayHit hit = findGround(spot + mUp * mHeight, spot - mUp * (mHeight * 1.5f));
            if (hit.isHit && dot(hit.normal, mUp) > std::cos(engine::toRadians(mSteepest)))
            {
                return jump(findRoom(hit.point, way, far * 0.2f, findGround));
            }
        }
        return false;
    }

    Vector3 Mover::findRoom(Vector3 spot, Vector3 way, float most, const FindGround& findGround) const
    {
        // Far enough on for the back feet, and for its back end to clear what it jumped down from
        const Vector3 hips = spot + mUp * (mHeight * 0.6f);
        const float needed = mBack * ROOMY + mHeight * 0.1f;
        const RayHit behind = findGround(hips, hips - way * needed);
        const bool isWall = behind.isHit && dot(behind.normal, mUp) < 0.5f;
        const Vector3 further = spot + way * (isWall ? needed - behind.distance : std::min(mBack, most));
        const RayHit better = findGround(further + mUp * mHeight, further - mUp * (mHeight * 1.5f));
        CORE_ASSERT(std::abs(length(way) - 1.0f) < 0.01f);
        CORE_ASSERT(mBack > 0.0f);
        return better.isHit ? better.point : spot;
    }

    bool Mover::jump(Vector3 to, Vector3 normal)
    {
        const Frame& now = mMotion.place;
        const Vector3 way = to - now.position;
        if (!CORE_ASSERT(std::isfinite(dot(way, way))) || mState != State::WALKING)
        {
            return false;
        }
        findFeet();
        const Vector3 up = length(normal) > 0.1f ? normalize(normal) : mUp;
        const Vector3 flat = flatten(way, mUp);
        const float far = length(flat);
        const Vector3 heading = length(mVelocity) > 1e-3f ? normalize(flatten(mVelocity, mUp)) : now.getForward();
        Leap leap;
        leap.isRunning = isRunning() && dot(heading, flat) > far * 0.8f;
        leap.crouching = (leap.isRunning ? CROUCHING_RUNNING : CROUCHING) * mBeat;
        leap.pushing = (leap.isRunning ? PUSHING_RUNNING : PUSHING) * mBeat;
        const float seconds = leap.crouching + leap.pushing;
        const float runUp = leap.isRunning ? mSpeed * seconds : 0.0f;
        if (length(way) > settings.longestLeap * mHeight * 1.3f + runUp)
        {
            return false;
        }
        leap.before = mSpeed;
        // Slower only when it would be there before it's ready
        const float most = std::max(far - mHeight * LEAST_LEAP, far * 0.3f) / seconds;
        leap.gathered = leap.isRunning ? std::min(mSpeed, most) : std::min(mSpeed, most * 0.5f);
        leap.to = makeFrame(to, up, length(flatten(flat, up)) > mHeight * 0.1f ? flat : now.getForward());
        leap.up = mUp;
        mLeap = leap;
        aimLeap(leap.gathered * seconds);
        mState = State::CROUCHING;
        mSeconds = 0.0f;
        CORE_ASSERT(mLeap.seconds > 0.0f);
        return true;
    }

    bool Mover::jumpAhead(const FindGround& findGround)
    {
        if (!CORE_ASSERT(findGround != nullptr) || mState != State::WALKING)
        {
            return false;
        }
        findFeet();
        const Frame& now = mMotion.place;
        const Vector3 up = now.getUp();
        const Vector3 left = now.getLeft();
        const Vector3 way = !mIsSideways ? now.getForward() : dot(left, mVelocity) >= 0.0f ? left : -left;
        const float runUp = mSpeed * (isRunning() ? CROUCHING_RUNNING + PUSHING_RUNNING : (CROUCHING + PUSHING) * 0.5f) * mBeat;
        const float far = std::max(isRunning() ? mSpeed * RUNNING_FLIGHT * mBeat : 0.0f, mHeight * std::min(STANDING_LEAP, settings.longestLeap));
        for (const float share : { 1.0f, 0.75f, 0.5f })
        {
            const Vector3 spot = now.position + way * (runUp + far * share);
            const RayHit hit = findGround(spot + up * (mHeight * 1.5f), spot - up * (mHeight * 2.0f));
            if (hit.isHit && (mIsClinging || dot(hit.normal, mUp) > std::cos(engine::toRadians(mSteepest))))
            {
                return jump(hit.point, mIsClinging ? hit.normal : Vector3{});
            }
        }
        CORE_ASSERT(mState == State::WALKING);
        return false;
    }

    void Mover::aimLeap(float runUp)
    {
        const Vector3 way = mLeap.to.position - mMotion.place.position;
        const Vector3 flat = flatten(way, mLeap.up);
        const float rise = dot(way, mLeap.up);
        const float far = std::max(length(flat) - runUp, mHeight * 0.05f);
        const auto findSeconds = [this, rise](float top) { return std::sqrt(2.0f * top / mGravity) + std::sqrt(2.0f * std::max(top - rise, 0.0f) / mGravity); };
        // Over the higher of the two, by more the further it goes. A run takes it there sooner, and so not as high.
        const float above = std::max(rise, 0.0f);
        const float usual = findSeconds(above + std::max(far * 0.16f, mHeight * 0.25f));
        const float quickest = std::min(findSeconds(above + mHeight * 0.25f), usual);
        const float running = mLeap.isRunning && mLeap.gathered > 0.0f ? far / mLeap.gathered : usual;
        mLeap.from = mMotion.place;
        mLeap.seconds = std::clamp(running, quickest, usual * 1.15f);
        mLeap.rise = rise / mLeap.seconds + mGravity * mLeap.seconds / 2.0f;
        mLeap.speed = length(flat) > 1e-4f ? normalize(flat) * (far / mLeap.seconds) : Vector3{};
        CORE_ASSERT(mLeap.seconds > 0.0f);
        CORE_ASSERT(std::isfinite(length(mLeap.speed)));
    }

    void Mover::creep(const FindGround& findGround, float dt)
    {
        Frame& now = mMotion.place;
        const Vector3 up = now.getUp();
        const Vector3 flat = flatten(mLeap.speed, up);
        const Vector3 travel = length(flat) > 1e-4f ? normalize(flat) * (mSpeed * dt) : Vector3{};
        const Vector3 next = now.position + (mIsClinging ? travel : slide(travel, findGround));
        const RayHit hit = findGround(next + up * (mHeight * STEP_UP), next - up * (mHeight * STEP_DOWN));
        CORE_ASSERT(mState == State::CROUCHING);
        CORE_ASSERT(std::isfinite(dot(next, next)));
        if (hit.isHit)
        {
            now.position = next + up * (dot(hit.point - next, up) * catchUp(HEIGHT_CATCH_UP, dt));
            fit(findGround, dt);
        }
    }

    void Mover::crouch(const FindGround& findGround, float dt)
    {
        const float down = mLeap.crouching;
        const float push = mLeap.pushing;
        const float left = down + push - mSeconds;
        CORE_ASSERT(down > 0.0f && push > 0.0f);
        if (left > 0.0f)
        {
            const bool isPushing = mSeconds >= down;
            const float share = isPushing ? (mSeconds - down) / push : mSeconds / down;
            aimLeap(mLeap.gathered * left);
            // It has all the speed it needs by the time it leaves the ground
            mSpeed = isPushing ? engine::lerp(mLeap.gathered, length(mLeap.speed), ease(share)) : engine::lerp(mLeap.before, mLeap.gathered, ease(share));
            mMotion.crouch = isPushing ? 1.0f - ease(share) : ease(share);
            mMotion.untilLeap = left;
            mMotion.pushing = push;
            mMotion.launch = mLeap.speed + mLeap.up * mLeap.rise;
            mMotion.isRunning = mLeap.isRunning;
            turnTowards(mLeap.speed, dt);
            creep(findGround, dt);
            return;
        }
        aimLeap(0.0f); // From where it's got to
        mMotion.untilLeap = -1.0f;
        mMotion.crouch = 0.0f;
        mState = State::LEAPING;
        mSeconds = dt; // Off at once, or it would hang there for a moment
        leap(findGround, dt);
        CORE_ASSERT(mLeap.seconds > 0.0f);
    }

    bool Mover::hitWall(const FindGround& findGround)
    {
        const Frame& now = mMotion.place;
        const Vector3 flat = flatten(mLeap.speed, mUp);
        const Vector3 chest = now.position + now.getUp() * (mHeight * 0.6f);
        CORE_ASSERT(mState == State::LEAPING);
        CORE_ASSERT(mFront > 0.0f);
        if (length(flat) < 1e-4f)
        {
            return false;
        }
        const RayHit wall = findGround(chest, chest + normalize(flat) * mFront);
        const bool isWall = wall.isHit && dot(wall.normal, mUp) < 0.5f;
        if (!isWall || dot(mLeap.to.position - wall.point, wall.normal) > mHeight * -0.1f)
        {
            return false; // Nothing there, or it lands before that or on it
        }
        if (mIsClinging)
        {
            land(makeFrame(wall.point, wall.normal, mUp));
            return true;
        }
        mState = State::FALLING;
        mVelocity = mUp * std::min(dot(mVelocity, mUp), 0.0f);
        return true;
    }

    void Mover::leap(const FindGround& findGround, float dt)
    {
        if (hitWall(findGround))
        {
            return;
        }
        const float time = std::min(mSeconds, mLeap.seconds);
        const float share = time / mLeap.seconds;
        Frame& now = mMotion.place;
        CORE_ASSERT(mLeap.seconds > 0.0f);
        now.position = mLeap.from.position + mLeap.speed * time + mLeap.up * (mLeap.rise * time - mGravity * time * time / 2.0f);
        now.turn = slerp(mLeap.from.turn, mLeap.to.turn, ease(share));
        mMotion.crouch = engine::lerp(mMotion.crouch, 0.0f, catchUp(5.0f / mBeat, dt));
        mMotion.secondsLeft = mLeap.seconds - time;
        mSpeed = length(mLeap.speed);
        if (mSeconds >= mLeap.seconds)
        {
            const float over = std::min(mSeconds - mLeap.seconds, dt);
            land(mLeap.to);
            if (over > 1e-4f && !mIsClinging)
            {
                stride(flatten(mLeap.speed, mUp) * over, findGround, over);
            }
        }
        CORE_ASSERT(std::isfinite(dot(now.position, now.position)));
    }

    void Mover::fall(const FindGround& findGround, float dt)
    {
        Frame& now = mMotion.place;
        mVelocity -= mUp * (mGravity * dt);
        const Vector3 next = now.position + mVelocity * dt;
        const Vector3 chest = mUp * (mHeight * 0.4f);
        const RayHit hit = findGround(now.position + chest, next);
        const Vector3 up = normalize(engine::lerp(now.getUp(), mUp, catchUp(3.0f, dt)) + mUp * 1e-4f);
        now.turn = engine::normalize(engine::fromTo(now.getUp(), up) * now.turn);
        CORE_ASSERT(std::isfinite(dot(next, next)));
        if (hit.isHit)
        {
            land(makeFrame(hit.point, mUp, now.getForward()));
            return;
        }
        now.position = next;
        keepClear(findGround, dt);
        const float speed = -dot(mVelocity, mUp);
        const RayHit below = findGround(now.position, now.position - mUp * (mHeight * 20.0f));
        const float height = below.isHit ? below.distance : 1.0e6f;
        mMotion.secondsLeft = (std::sqrt(std::max(speed * speed + 2.0f * mGravity * height, 0.0f)) - speed) / mGravity;
        CORE_ASSERT(std::isfinite(mMotion.secondsLeft));
    }

    void Mover::keepClear(const FindGround& findGround, float dt)
    {
        CORE_ASSERT(mState == State::FALLING);
        CORE_ASSERT(dt > 0.0f);
        if (mIsClinging || mIsLong)
        {
            return;
        }
        const Vector3 before = mMotion.place.position;
        fit(findGround, dt);
        const Vector3 pushed = flatten(mMotion.place.position - before, mUp);
        if (length(pushed) > 1e-5f)
        {
            const Vector3 out = normalize(pushed);
            mVelocity -= out * std::min(dot(mVelocity, out), 0.0f);
        }
    }

    void Mover::land(const Frame& place)
    {
        CORE_ASSERT(isJumping());
        mSpeed = std::min(length(flatten(mState == State::LEAPING ? mLeap.speed : mVelocity, place.getUp())), mHeight * 3.0f / mBeat);
        mMotion.place.position = place.position;
        mMotion.place.turn = place.turn;
        mGoing = flatten(mState == State::LEAPING ? mLeap.speed : mVelocity, place.getUp());
        mGoing = length(mGoing) > 1e-5f ? normalize(mGoing) * mSpeed : Vector3{};
        mMotion.secondsLeft = 1.0e9f;
        mState = State::WALKING;
        mSeconds = 0.0f;
        CORE_ASSERT(!isJumping());
    }
}
