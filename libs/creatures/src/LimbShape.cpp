#include "creatures/LimbShape.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "core/Assert.h"
#include "creatures/Frame.h"

using engine::Quaternion;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float EASING = 0.012f; // The share of its length over which it comes to full stretch
        constexpr float EASING_POSE = 0.035f; // The same for a pose, which seldom asks for all of it
        constexpr float LEAST_BEND = 0.2f; // Radians; a limb drawn straighter than this couldn't tell which way to bend
        constexpr int HALVINGS = 18;
        constexpr float NEARLY_NOTHING = 1e-6f;
        constexpr std::size_t MOST_LENGTHS = 16; // That can start from a pose
        constexpr float MOST_FOLD = 2.2f; // How much further a pose can be bent than it was
        constexpr float CLOSEST = 0.25f; // Of its length, between the ends of a pose
        constexpr float MOST_LEAN = 2.4f; // Radians
        constexpr float TRUSTED_WAY = 0.75f; // How alike a pose's way and the wanted one have to be, where 1 is the same
        constexpr float LOST_WAY = 0.0f;
        constexpr float TRUSTED_FOLD = 0.4f; // Of its length, between the ends of a pose
        constexpr float LOST_FOLD = 0.2f;
        constexpr float CRAMPED = 1.5f; // How many times too long a pose can be before the limb folds its own way
        constexpr float JAMMED = 2.1f;

        Quaternion turnBy(Vector3 bend)
        {
            const float angle = length(bend);
            return angle > NEARLY_NOTHING ? engine::fromAxisAngle(bend / angle, angle) : engine::identity();
        }

        Vector3 findBendBetween(Vector3 from, Vector3 to)
        {
            CORE_ASSERT(length(from) > 0.5f && length(to) > 0.5f);
            const Vector3 axis = cross(from, to);
            const float angle = std::atan2(length(axis), dot(from, to));
            return length(axis) > NEARLY_NOTHING ? normalize(axis) * angle : Vector3{};
        }

        // Swings round the body's up first, and only then up or down, so the knees stay on top
        Quaternion swivel(Vector3 rest, Vector3 wanted, Vector3 up)
        {
            CORE_ASSERT(std::isfinite(dot(wanted, wanted)));
            const Vector3 restFlat = rest - up * dot(rest, up);
            const Vector3 wantedFlat = wanted - up * dot(wanted, up);
            if (length(restFlat) < 0.05f || length(wantedFlat) < 0.05f)
            {
                return engine::fromTo(rest, wanted);
            }
            const float angle = std::atan2(dot(cross(restFlat, wantedFlat), up), dot(restFlat, wantedFlat));
            const Quaternion round = engine::fromAxisAngle(up, angle);
            return engine::fromTo(rotate(rest, round), wanted) * round;
        }
    }

    LimbShape::LimbShape(std::span<const Vector3> joints, HipKind hip, float mostBend) : mHip(hip)
    {
        if (!CORE_ASSERT(joints.size() >= 2) || !CORE_ASSERT(mostBend > 0.0f))
        {
            return;
        }
        std::vector<Vector3> ways;
        ways.reserve(joints.size());
        for (std::size_t i = 1; i < joints.size(); i++)
        {
            mLengths.push_back(distance(joints[i - 1], joints[i]));
            mLength += mLengths.back();
            ways.push_back(normalize(joints[i] - joints[i - 1]));
            mRestWays.push_back(ways.back());
        }
        mFirst = ways.front();
        Quaternion turn = engine::identity();
        mUndoRest.push_back(turn);
        float most = 0.0f;
        for (std::size_t i = 1; i < ways.size(); i++)
        {
            // Counted from the length before it, so that bending one takes the rest along
            Vector3 bend = findBendBetween(mFirst, rotate(ways[i], inverse(turn)));
            mBends.push_back(bend);
            most = std::max(most, length(bend));
            turn = normalize(turn * turnBy(bend));
            mUndoRest.push_back(inverse(turn));
        }
        if (!mBends.empty() && most < LEAST_BEND)
        {
            // Knees go forward
            const Vector3 aside = std::abs(mFirst.x) < 0.9f ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 0.0f, 1.0f };
            mBends[mBends.size() / 2] = normalize(aside - mFirst * dot(aside, mFirst)) * LEAST_BEND;
            most = LEAST_BEND;
        }
        mRestWay = normalize(joints.back() - joints.front());
        mMostBend = most > 0.0f ? std::max(engine::toRadians(mostBend) / most, 1.0f) : 1.0f;
        mLeastReach = length(findEnd(mMostBend));
        CORE_ASSERT(mLengths.size() == mUndoRest.size());
    }

    Vector3 LimbShape::findEndOf(std::span<const Quaternion> turns) const
    {
        Vector3 end{};
        CORE_ASSERT(turns.size() == mLengths.size());
        for (std::size_t i = 0; i < mLengths.size(); i++)
        {
            end += rotate(mRestWays[i], turns[i]) * mLengths[i];
        }
        return end;
    }

    void LimbShape::steady(Vector3 hip, Quaternion frame, Vector3 place, std::span<Quaternion> turns) const
    {
        if (!CORE_ASSERT(turns.size() == mLengths.size() && mLengths.size() <= MOST_LENGTHS))
        {
            return;
        }
        const Vector3 end = findEndOf(turns);
        const Vector3 way = place - hip;
        const float agreed = length(end) > NEARLY_NOTHING && length(way) > NEARLY_NOTHING ? dot(normalize(end), normalize(way)) : -1.0f;
        const float apart = std::clamp((TRUSTED_WAY - agreed) / (TRUSTED_WAY - LOST_WAY), 0.0f, 1.0f);
        const float folded = std::clamp((TRUSTED_FOLD - length(end) / mLength) / (TRUSTED_FOLD - LOST_FOLD), 0.0f, 1.0f);
        const float over = length(end) / std::max(length(way), mLength * CLOSEST);
        const float cramped = std::clamp((over - CRAMPED) / (JAMMED - CRAMPED), 0.0f, 1.0f);
        const float share = std::max({ ease(apart), ease(folded), ease(cramped) });
        if (share <= 0.0f)
        {
            return;
        }
        std::array<Vector3, MOST_LENGTHS + 1> joints{};
        std::array<Quaternion, MOST_LENGTHS> own{};
        (void)solve(hip, frame, place, std::span(joints).first(getJointCount()), std::span(own).first(mLengths.size()));
        for (std::size_t i = 0; i < mLengths.size(); i++)
        {
            turns[i] = slerp(turns[i], own[i], share);
        }
        CORE_ASSERT(share <= 1.0f);
    }

    bool LimbShape::fit(Vector3 hip, Vector3 place, std::span<Vector3> joints, std::span<Quaternion> turns) const
    {
        if (!CORE_ASSERT(joints.size() == getJointCount()) || !CORE_ASSERT(turns.size() == mLengths.size() && mLengths.size() <= MOST_LENGTHS))
        {
            return false;
        }
        const Vector3 end = findEndOf(turns);
        const Vector3 along = length(end) > NEARLY_NOTHING ? normalize(end) : rotate(mRestWay, turns[0]);
        // How far each length leans away from the straight line between its ends, which is what gets scaled
        std::array<Vector3, MOST_LENGTHS> aside{};
        std::array<float, MOST_LENGTHS> angles{};
        for (std::size_t i = 0; i < mLengths.size(); i++)
        {
            const Vector3 way = rotate(mRestWays[i], turns[i]);
            const Vector3 out = way - along * dot(way, along);
            angles[i] = std::atan2(length(out), dot(way, along));
            aside[i] = length(out) > NEARLY_NOTHING ? normalize(out) : Vector3{};
        }
        // Folding up is for the long ones, and a short one such as a paw's mostly stays as it was
        const float usual = mLength / (float)mLengths.size();
        const auto lean = [this, &aside, &angles, along, usual](std::size_t i, float share)
        {
            const float part = share > 1.0f ? 1.0f + (share - 1.0f) * std::min(mLengths[i] / usual, 1.0f) : share;
            const float angle = std::min(angles[i] * part, MOST_LEAN);
            return along * std::cos(angle) + aside[i] * std::sin(angle);
        };
        const float wanted = distance(place, hip);
        // Folded right up, its tip could be any way from the hip, so it stops short of that
        const float tucked = mLength * CLOSEST;
        const float eased = wanted < tucked * 2.0f ? tucked + wanted * wanted / (tucked * 4.0f) : wanted;
        const float reach = engine::easeReach(eased, mLength, EASING_POSE);
        float straight = 0.0f;
        float bent = MOST_FOLD;
        for (int step = 0; step < HALVINGS; step++)
        {
            const float middle = (straight + bent) / 2.0f;
            Vector3 tip{};
            for (std::size_t i = 0; i < mLengths.size(); i++)
            {
                tip += lean(i, middle) * mLengths[i];
            }
            const bool isTooLong = length(tip) > reach;
            straight = isTooLong ? middle : straight;
            bent = isTooLong ? bent : middle;
        }
        const float share = (straight + bent) / 2.0f;
        Vector3 tip{};
        for (std::size_t i = 0; i < mLengths.size(); i++)
        {
            tip += lean(i, share) * mLengths[i];
        }
        const Quaternion swing = wanted > NEARLY_NOTHING && length(tip) > NEARLY_NOTHING ? engine::fromTo(tip, place - hip) : engine::identity();
        joints[0] = hip;
        for (std::size_t i = 0; i < mLengths.size(); i++)
        {
            const Vector3 way = rotate(lean(i, share), swing);
            turns[i] = engine::normalize(engine::fromTo(rotate(mRestWays[i], turns[i]), way) * turns[i]);
            joints[i + 1] = joints[i] + way * mLengths[i];
        }
        return wanted <= getEasyReach() && share < MOST_FOLD * 0.99f;
    }

    float LimbShape::getEasyReach() const
    {
        return mLength * (1.0f - EASING);
    }

    Vector3 LimbShape::findEnd(float bend) const
    {
        CORE_ASSERT(!mLengths.empty());
        CORE_ASSERT(mBends.size() + 1 == mLengths.size());
        Vector3 end = mFirst * mLengths.front();
        Quaternion turn = engine::identity();
        for (std::size_t i = 0; i < mBends.size(); i++)
        {
            turn = turn * turnBy(mBends[i] * bend);
            end += rotate(mFirst, turn) * mLengths[i + 1];
        }
        return end;
    }

    float LimbShape::findBend(float reach) const
    {
        CORE_ASSERT(reach >= 0.0f);
        float straight = 0.0f;
        float bent = mMostBend;
        for (int i = 0; i < HALVINGS && !mBends.empty(); i++)
        {
            const float middle = (straight + bent) / 2.0f;
            const bool isTooLong = length(findEnd(middle)) > reach;
            straight = isTooLong ? middle : straight;
            bent = isTooLong ? bent : middle;
        }
        CORE_ASSERT(straight <= bent);
        return (straight + bent) / 2.0f;
    }

    bool LimbShape::solve(Vector3 hip, Quaternion frame, Vector3 place, std::span<Vector3> joints, std::span<Quaternion> turns) const
    {
        if (!CORE_ASSERT(joints.size() == getJointCount()) || !CORE_ASSERT(turns.size() == mLengths.size()))
        {
            return false;
        }
        const Vector3 way = place - hip;
        const float wanted = length(way);
        const Vector3 restNow = rotate(mRestWay, frame);
        const Vector3 aim = wanted > NEARLY_NOTHING ? way / wanted : restNow;
        const float reach = engine::easeReach(wanted, mLength, EASING);
        const float bend = findBend(reach);
        const Vector3 end = findEnd(bend);
        const Quaternion swing = mHip == HipKind::UPRIGHT ? swivel(restNow, aim, rotate({ 0.0f, 1.0f, 0.0f }, frame)) : engine::fromTo(restNow, aim);
        Quaternion turn = swing * frame;
        if (length(end) > NEARLY_NOTHING)
        {
            turn = turn * engine::fromTo(end, mRestWay);
        }
        joints[0] = hip;
        for (std::size_t i = 0; i < mLengths.size(); i++)
        {
            turn = i == 0 ? turn : turn * turnBy(mBends[i - 1] * bend);
            turns[i] = normalize(turn * mUndoRest[i]);
            joints[i + 1] = joints[i] + rotate(mFirst, turn) * mLengths[i];
        }
        return wanted <= getEasyReach() && wanted >= mLeastReach;
    }
}
