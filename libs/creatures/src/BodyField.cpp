#include "BodyField.h"

#include "DetailBones.h"

#include <algorithm>
#include <numeric>
#include <cmath>

#include "core/Assert.h"
#include "creatures/Frame.h"

using engine::Box;
using engine::Color;
using engine::identity;
using engine::Quaternion;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float FAR = 1.0e6f;
        constexpr float BENDING = 0.25f; // How far into each length the one before it still counts
        constexpr float MELTING = 0.25f; // Lengths of the same tube into each other at a sharp joint, for how thick they are
        constexpr int PIECES = 6; // Straight sticks for each length of a curve
        constexpr float CREASES = 0.04f; // Pieces of a curve into each other, only enough to fill the creases between them
        constexpr int SPREAD_STEPS = 8; // Tries at spreading a limb a little further each time
        constexpr float MOST_SPREAD = 0.8f; // How far a limb may point from straight out of the body when the skin is made
        constexpr float JOINING = 1.3f; // A limb into the body, for how thick its root is

        // Through every place, going smoothly from one to the next
        template<typename T> T curve(const T& before, const T& from, const T& to, const T& after, float share)
        {
            const T first = (to - before) * 0.5f;
            const T second = (after - from) * 0.5f;
            const float squared = share * share;
            const float cubed = squared * share;
            return from * (2.0f * cubed - 3.0f * squared + 1.0f) + first * (cubed - 2.0f * squared + share) + to * (3.0f * squared - 2.0f * cubed) + second * (cubed - squared);
        }

        // Straight out of the body from a limb's root, away from the nearest part of the spine
        Vector3 findOut(const Design& design, Vector3 root)
        {
            Vector3 nearest = design.spine.front().place;
            for (std::size_t i = 0; i + 1 < design.spine.size(); i++)
            {
                const Vector3 from = design.spine[i].place;
                const Vector3 along = design.spine[i + 1].place - from;
                const float share = std::clamp(dot(root - from, along) / std::max(dot(along, along), 1e-8f), 0.0f, 1.0f);
                nearest = length(root - from - along * share) < length(root - nearest) ? from + along * share : nearest;
            }
            CORE_ASSERT(!design.spine.empty());
            return root - nearest;
        }

        // The smaller of the two, made round where they're within reach of each other
        float meld(float a, float b, float reach)
        {
            CORE_ASSERT(reach >= 0.0f);
            if (reach <= 0.0f)
            {
                return std::min(a, b);
            }
            const float share = std::max(reach - std::abs(a - b), 0.0f) / reach;
            return std::min(a, b) - share * share * reach * 0.25f;
        }

        Box makeBox(Vector3 a, Vector3 b, float room)
        {
            CORE_ASSERT(room >= 0.0f);
            const Vector3 lowest = { std::min(a.x, b.x) - room, std::min(a.y, b.y) - room, std::min(a.z, b.z) - room };
            const Vector3 highest = { std::max(a.x, b.x) + room, std::max(a.y, b.y) + room, std::max(a.z, b.z) + room };
            CORE_ASSERT(lowest.x <= highest.x);
            return { lowest, highest };
        }

        Box join(const Box& a, const Box& b)
        {
            const Vector3 lowest = { std::min(a.lowest.x, b.lowest.x), std::min(a.lowest.y, b.lowest.y), std::min(a.lowest.z, b.lowest.z) };
            const Vector3 highest = { std::max(a.highest.x, b.highest.x), std::max(a.highest.y, b.highest.y), std::max(a.highest.z, b.highest.z) };
            CORE_ASSERT(lowest.x <= highest.x);
            return { lowest, highest };
        }

        bool isIn(const Box& box, Vector3 place)
        {
            return place.x >= box.lowest.x && place.x <= box.highest.x && place.y >= box.lowest.y && place.y <= box.highest.y && place.z >= box.lowest.z &&
                   place.z <= box.highest.z;
        }

        // Whether a row along x from one place to another comes within so far of it
        bool crosses(const Box& box, Vector3 from, float to, float room)
        {
            return from.y >= box.lowest.y - room && from.y <= box.highest.y + room && from.z >= box.lowest.z - room && from.z <= box.highest.z + room &&
                   to >= box.lowest.x - room && from.x <= box.highest.x + room;
        }

        Color blend(Color from, Color to, float share)
        {
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            const auto part = [share](unsigned char a, unsigned char b) { return (unsigned char)((float)a + ((float)b - (float)a) * share); };
            return { part(from.r, to.r), part(from.g, to.g), part(from.b, to.b), 255 };
        }

        // Adds a bone's share to the few found so far, keeping the biggest four
        void addShare(BodyField::Pool& pool, std::size_t bone, float share)
        {
            CORE_ASSERT(share >= 0.0f);
            for (std::size_t i = 0; i < pool.count; i++)
            {
                if (pool.bones[i] == bone)
                {
                    pool.shares[i] += share;
                    return;
                }
            }
            if (pool.count < pool.bones.size())
            {
                pool.bones[pool.count] = bone;
                pool.shares[pool.count] = share;
                pool.count++;
            }
        }

        // The four that count most, adding up to 1
        BodyField::Shares takeLargest(BodyField::Pool& pool)
        {
            BodyField::Shares found;
            std::vector<std::size_t> order(pool.count);
            std::iota(order.begin(), order.end(), std::size_t{ 0 });
            std::sort(order.begin(), order.end(), [&pool](std::size_t a, std::size_t b) { return pool.shares[a] > pool.shares[b]; });
            float total = 0.0f;
            for (std::size_t i = 0; i < std::min(order.size(), found.bones.size()); i++)
            {
                found.bones[i] = pool.bones[order[i]];
                found.shares[i] = pool.shares[order[i]];
                total += found.shares[i];
            }
            CORE_ASSERT(total > 0.0f);
            std::for_each(found.shares.begin(), found.shares.end(), [total](float& share) { share /= total; });
            return found;
        }
    }

    BodyField::BodyField(const Design& design, float thinnest) : mThinnest(thinnest)
    {
        CORE_ASSERT(thinnest > 0.0f);
        if (!CORE_ASSERT(design.check().isOk()))
        {
            return;
        }
        std::vector<Vector3> places;
        std::vector<float> radii;
        std::vector<float> flatness;
        for (const SpinePoint& point : design.spine)
        {
            places.push_back(point.place);
            radii.push_back(point.radius);
            flatness.push_back(point.flatness);
        }
        mJoining.push_back(0.0f);
        mRoots.push_back({});
        mRootDepths.push_back(0.0f);
        mTurns.push_back({});
        addTube(places, radii, flatness, 0, 0, true, design.color, design.belly);
        std::size_t next = design.spine.size() - 1;
        for (const LimbDesign& limb : design.getAllLimbs())
        {
            addLimb(design, limb, next);
            next += limb.countBones();
        }
        CORE_ASSERT(mJoining.size() <= MOST_GROUPS);
        addDetails(design);
        finish();
    }

    void BodyField::addTube(const std::vector<Vector3>& places, const std::vector<float>& radii, const std::vector<float>& flatness, int group, std::size_t firstBone,
                            bool isCurved, Color color, Color under)
    {
        const int lengths = (int)places.size() - 1;
        const int pieces = isCurved ? PIECES : 1;
        CORE_ASSERT(lengths > 0);
        CORE_ASSERT(radii.size() == places.size());
        const auto at = [&places, lengths](int i) { return places[(std::size_t)std::clamp(i, 0, lengths)]; };
        const auto radius = [&radii, lengths](int i) { return radii[(std::size_t)std::clamp(i, 0, lengths)]; };
        const auto flat = [&flatness, lengths](int i) { return flatness.empty() ? 1.0f : flatness[(std::size_t)std::clamp(i, 0, lengths)]; };
        for (int i = 0; i < lengths; i++)
        {
            for (int piece = 0; piece < pieces; piece++)
            {
                Stick stick;
                stick.alongFrom = (float)piece / (float)pieces;
                stick.alongTo = (float)(piece + 1) / (float)pieces;
                stick.from = isCurved ? curve(at(i - 1), at(i), at(i + 1), at(i + 2), stick.alongFrom) : at(i);
                stick.to = isCurved ? curve(at(i - 1), at(i), at(i + 1), at(i + 2), stick.alongTo) : at(i + 1);
                stick.fromRadius = std::max(engine::lerp(radius(i), radius(i + 1), stick.alongFrom), mThinnest);
                stick.toRadius = std::max(engine::lerp(radius(i), radius(i + 1), stick.alongTo), mThinnest);
                stick.fromFlatness = engine::lerp(flat(i), flat(i + 1), stick.alongFrom);
                stick.toFlatness = engine::lerp(flat(i), flat(i + 1), stick.alongTo);
                stick.melting = (isCurved ? CREASES : MELTING) * std::min(stick.fromRadius, stick.toRadius);
                stick.group = group;
                stick.firstBone = firstBone;
                stick.length = i;
                stick.lengths = lengths;
                stick.color = color;
                stick.under = under;
                mSticks.push_back(stick);
            }
        }
    }

    void BodyField::addLimb(const Design& design, const LimbDesign& limb, std::size_t firstBone)
    {
        const int group = (int)mJoining.size();
        const bool hasColor = limb.color.a > 0;
        const Color color = hasColor ? limb.color : design.color;
        Turn turn;
        turn.pivot = limb.joints.front();
        turn.back = inverse(findSpread(design, limb));
        turn.firstBone = firstBone;
        turn.bones = limb.countBones();
        turn.parent = (std::size_t)std::clamp(limb.spinePoint, 0, (int)design.spine.size() - 2);
        turn.firstLength = distance(limb.joints[0], limb.joints[1]);
        turn.leaving = std::min(std::max(-measureBody(turn.pivot), 0.0f), 0.8f * turn.firstLength);
        turn.blending = std::max(0.0f, std::min(1.5f * limb.radii.front(), 0.95f * turn.firstLength - turn.leaving));
        mTurns.push_back(turn);
        mJoining.push_back(JOINING * std::max(limb.radii.front(), mThinnest));
        mRoots.push_back(turn.pivot);
        mRootDepths.push_back(std::max(-measureBody(turn.pivot), 0.0f));
        std::vector<Vector3> joints = limb.joints;
        const Quaternion out = inverse(turn.back);
        std::for_each(joints.begin(), joints.end(), [&turn, out](Vector3& joint) { joint = turn.pivot + rotate(joint - turn.pivot, out); });
        const bool isCurved = limb.kind == LimbKind::NECK || limb.kind == LimbKind::TAIL || limb.kind == LimbKind::FEELER;
        addTube(joints, limb.radii, {}, group, firstBone, isCurved, color, hasColor || limb.kind == LimbKind::LEG ? color : design.belly);
        if (limb.kind == LimbKind::LEG && limb.foot.x > 0.0f)
        {
            addFoot(limb, turn, group, color);
        }
        CORE_ASSERT(mTurns.size() == mJoining.size());
    }

    Quaternion BodyField::findSpread(const Design& design, const LimbDesign& limb) const
    {
        const Vector3 root = limb.joints.front();
        const Vector3 out = findOut(design, root);
        const Vector3 way = limb.joints.back() - root;
        if (length(out) < 1e-4f || length(way) < 1e-4f)
        {
            return identity();
        }
        const float angle = std::acos(std::clamp(dot(normalize(out), normalize(way)), -1.0f, 1.0f));
        CORE_ASSERT(std::isfinite(angle));
        if (angle <= MOST_SPREAD || isClear(limb, identity()))
        {
            return identity();
        }
        // Out from the body and a little up, down, forward or back, keeping the smallest turn that clears the rest
        const Vector3 side = normalize(out);
        const Vector3 forward = normalize(design.spine.back().place - design.spine.front().place);
        const Vector3 up = { 0.0f, 1.0f, 0.0f };
        const std::array<Vector3, 7> ways = { side, side + up, side - up, side + forward, side - forward, up, side + up + forward };
        Quaternion best = slerp(identity(), fromTo(normalize(way), side), (angle - MOST_SPREAD) / angle);
        float smallest = FAR;
        for (const Vector3& target : ways)
        {
            const Quaternion full = fromTo(normalize(way), normalize(target));
            for (int step = 1; step <= SPREAD_STEPS; step++)
            {
                const Quaternion turn = slerp(identity(), full, (float)step / (float)SPREAD_STEPS);
                const float turning = 2.0f * std::acos(std::min(std::abs(turn.w), 1.0f));
                if (turning < smallest && isClear(limb, turn))
                {
                    smallest = turning;
                    best = turn;
                    break;
                }
            }
        }
        return best;
    }

    bool BodyField::isClear(const LimbDesign& limb, Quaternion turn) const
    {
        const Vector3 root = limb.joints.front();
        // The first length and the elbow come out of the body, and can't be turned clear of it
        const float rootZone = std::max(std::max(-measureBody(root), 0.0f) + 2.0f * limb.radii.front(), distance(root, limb.joints[1]) + 1.5f * limb.radii[1]);
        CORE_ASSERT(limb.joints.size() == limb.radii.size());
        for (std::size_t i = 1; i < limb.joints.size(); i++)
        {
            for (int piece = 0; piece < 4; piece++)
            {
                const float share = (float)(piece + 1) / 4.0f;
                const Vector3 place = root + rotate(engine::lerp(limb.joints[i - 1], limb.joints[i], share) - root, turn);
                const float radius = std::max(engine::lerp(limb.radii[i - 1], limb.radii[i], share), mThinnest);
                // Clear of the body and of every limb already placed, so the skin never joins two of them
                if (distance(place, root) > rootZone && std::min(measureBody(place), measurePlaced(place)) - radius < 1.5f * mThinnest)
                {
                    return false;
                }
            }
        }
        CORE_ASSERT(mThinnest > 0.0f);
        return true;
    }

    void BodyField::foldBack(Vector3& place, Vector3& normal, const Shares& shares) const
    {
        Vector3 placed{};
        Vector3 turned{};
        for (std::size_t i = 0; i < shares.bones.size(); i++)
        {
            if (shares.shares[i] <= 0.0f)
            {
                continue;
            }
            const std::size_t bone = shares.bones[i];
            const auto it = std::find_if(mTurns.begin() + 1, mTurns.end(), [bone](const Turn& turn) { return bone >= turn.firstBone && bone < turn.firstBone + turn.bones; });
            const Turn turn = it == mTurns.end() ? Turn{} : *it;
            placed = placed + (turn.pivot + rotate(place - turn.pivot, turn.back)) * shares.shares[i];
            turned = turned + rotate(normal, turn.back) * shares.shares[i];
        }
        CORE_ASSERT(!mTurns.empty());
        CORE_ASSERT(length(turned) > 0.0f);
        place = placed;
        normal = normalize(turned);
    }

    void BodyField::addFoot(const LimbDesign& limb, const Turn& turn, int group, Color color)
    {
        const std::size_t bone = turn.firstBone + turn.bones - 1;
        const Vector3 ankle = limb.joints.back();
        const float height = std::max(ankle.y * 1.7f, limb.radii.back() * 2.0f);
        CORE_ASSERT(limb.foot.x > 0.0f && limb.foot.y > 0.0f);
        Lump lump;
        lump.middle = { ankle.x, height * 0.28f, ankle.z + limb.foot.x * 0.22f };
        lump.half = Vector3{ std::max(limb.foot.y, mThinnest * 2.0f), height * 1.2f, limb.foot.x * 1.08f } * 0.5f;
        lump.group = group;
        lump.bone = bone;
        lump.color = color;
        lump.back = turn.back;
        lump.pivot = turn.pivot;
        lump.isFlat = true;
        mLumps.push_back(lump);
        CORE_ASSERT(lump.half.y > 0.0f);
    }

    void BodyField::addDetails(const Design& design)
    {
        // Heads, muzzles and hands are part of the one skin, while a jaw stays apart so it can open
        for (const Detail& detail : design.details)
        {
            if (!isMeltedIn(design, detail) || isOnJaw(design, detail))
            {
                continue;
            }
            for (int side = 0; side < (detail.isMirrored ? 2 : 1); side++)
            {
                const float sign = side == 1 ? -1.0f : 1.0f;
                Lump lump;
                lump.middle = side == 1 ? mirror(detail.place) : detail.place;
                lump.half = Vector3{ std::max(detail.size.x, mThinnest * 2.0f), std::max(detail.size.y, mThinnest * 2.0f), std::max(detail.size.z, mThinnest * 2.0f) } * 0.5f;
                lump.tilt = engine::fromEuler(engine::toRadians(detail.turn.x), engine::toRadians(detail.turn.y) * sign, engine::toRadians(detail.turn.z) * sign);
                lump.bone = findDetailBone(design, detail, side == 1);
                lump.color = detail.color;
                const std::size_t bone = lump.bone;
                const auto it = std::find_if(mTurns.begin() + 1, mTurns.end(), [bone](const Turn& turn) { return bone >= turn.firstBone && bone < turn.firstBone + turn.bones; });
                if (it != mTurns.end())
                {
                    lump.group = (int)(it - mTurns.begin());
                    lump.back = it->back;
                    lump.pivot = it->pivot;
                }
                mLumps.push_back(lump);
            }
        }
        CORE_ASSERT(!mTurns.empty());
    }

    void BodyField::finish()
    {
        const float joining = *std::max_element(mJoining.begin(), mJoining.end());
        const float room = joining + mThinnest * 3.0f;
        CORE_ASSERT(!mSticks.empty());
        for (Stick& stick : mSticks)
        {
            const float thickest = std::max(stick.fromRadius * std::max(stick.fromFlatness, 1.0f), stick.toRadius * std::max(stick.toFlatness, 1.0f));
            stick.box = makeBox(stick.from, stick.to, thickest + room);
        }
        for (Lump& lump : mLumps)
        {
            // Round enough to hold it however it's turned
            const float largest = std::max({ lump.half.x, lump.half.y, lump.half.z });
            const Vector3 middle = lump.pivot + rotate(lump.middle - lump.pivot, inverse(lump.back));
            lump.box = makeBox(middle - Vector3{ largest, largest, largest }, middle + Vector3{ largest, largest, largest }, room);
        }
        mBounds = mSticks.front().box;
        const auto grow = [this](const Box& box) { mBounds = join(mBounds, box); };
        std::for_each(mSticks.begin(), mSticks.end(), [&grow](const Stick& stick) { grow(stick.box); });
        std::for_each(mLumps.begin(), mLumps.end(), [&grow](const Lump& lump) { grow(lump.box); });
        CORE_ASSERT(mBounds.lowest.x < mBounds.highest.x);
        CORE_ASSERT(mSticks.size() < 65536 && mLumps.size() < 65536);
        for (std::size_t i = 0; i < mSticks.size(); i++)
        {
            mAllSticks.push_back((unsigned short)i);
        }
        for (std::size_t i = 0; i < mLumps.size(); i++)
        {
            mAllLumps.push_back((unsigned short)i);
        }
        mNears.resize(mSticks.size());
    }

    BodyField::Near BodyField::measureStick(const Stick& stick, Vector3 place) const
    {
        const Vector3 along = stick.to - stick.from;
        const float lengthSquared = dot(along, along);
        const float share = lengthSquared > 0.0f ? std::clamp(dot(place - stick.from, along) / lengthSquared, 0.0f, 1.0f) : 0.0f;
        const float flatness = engine::lerp(stick.fromFlatness, stick.toFlatness, share);
        CORE_ASSERT(flatness > 0.0f);
        Vector3 off = place - (stick.from + along * share);
        off.y /= flatness;
        Near near;
        const float offLength = length(off);
        near.radius = engine::lerp(stick.fromRadius, stick.toRadius, share);
        near.distance = (offLength - near.radius) * std::min(flatness, 1.0f);
        near.along = engine::lerp(stick.alongFrom, stick.alongTo, share);
        CORE_ASSERT(std::isfinite(near.distance));
        return near;
    }

    float BodyField::measureLump(const Lump& lump, Vector3 here)
    {
        const Vector3 place = lump.pivot + rotate(here - lump.pivot, lump.back);
        const Vector3 off = rotate(place - lump.middle, inverse(lump.tilt));
        const Vector3 squashed = { off.x / lump.half.x, off.y / lump.half.y, off.z / lump.half.z };
        const float smallest = std::min({ lump.half.x, lump.half.y, lump.half.z });
        CORE_ASSERT(smallest > 0.0f);
        // Flat underneath, where it stands
        const float round = (length(squashed) - 1.0f) * smallest;
        return lump.isFlat ? std::max(round, -place.y) : round;
    }

    float BodyField::measurePlaced(Vector3 place) const
    {
        float distance = FAR;
        for (const Stick& stick : mSticks)
        {
            if (stick.group != 0)
            {
                distance = std::min(distance, measureStick(stick, place).distance);
            }
        }
        CORE_ASSERT(!mSticks.empty());
        return distance;
    }

    float BodyField::measureBody(Vector3 place) const
    {
        float distance = FAR;
        for (const Stick& stick : mSticks)
        {
            if (stick.group == 0)
            {
                distance = meld(distance, measureStick(stick, place).distance, stick.melting);
            }
        }
        CORE_ASSERT(!mJoining.empty());
        CORE_ASSERT(distance > -FAR);
        return distance;
    }

    float BodyField::findJoining(std::size_t group, Vector3 place) const
    {
        CORE_ASSERT(group < mJoining.size() && group < mRoots.size());
        const float joining = mJoining[group];
        if (joining <= 0.0f)
        {
            return 0.0f;
        }
        // Full where it comes out of the body, and none a little way along it, so limbs lying against the body don't web to it
        const float near = mRootDepths[group] + 0.25f * joining;
        const float far = near + joining;
        const float off = distance(place, mRoots[group]);
        if (off <= near)
        {
            return joining;
        }
        CORE_ASSERT(far > near);
        const float share = std::min((off - near) / (far - near), 1.0f);
        return joining * (1.0f - share * share * (3.0f - 2.0f * share));
    }

    float BodyField::measureSome(Vector3 place, std::span<const unsigned short> sticks, std::span<const unsigned short> lumps) const
    {
        std::array<float, MOST_GROUPS> groups{};
        const std::size_t count = mJoining.size();
        std::fill(groups.begin(), groups.begin() + (std::ptrdiff_t)count, FAR);
        for (const unsigned short number : sticks)
        {
            const Stick& stick = mSticks[number];
            if (isIn(stick.box, place))
            {
                float& group = groups[(std::size_t)stick.group];
                group = meld(group, measureStick(stick, place).distance, stick.melting);
            }
        }
        for (const unsigned short number : lumps)
        {
            const Lump& lump = mLumps[number];
            if (isIn(lump.box, place))
            {
                float& group = groups[(std::size_t)lump.group];
                group = meld(group, measureLump(lump, place), MELTING * std::min(lump.half.x, lump.half.z));
            }
        }
        // Each limb melts into the body only, and meets other limbs in a crease, so no skin webs between two of them
        float distance = groups[0];
        for (std::size_t i = 1; i < count; i++)
        {
            distance = std::min(distance, meld(groups[0], groups[i], findJoining(i, place)));
        }
        CORE_ASSERT(count >= 1);
        return std::min(distance, FAR);
    }

    float BodyField::measure(Vector3 place) const
    {
        CORE_ASSERT(mAllSticks.size() == mSticks.size());
        CORE_ASSERT(mAllLumps.size() == mLumps.size());
        return measureSome(place, mAllSticks, mAllLumps);
    }

    float BodyField::measure(Vector3 place, const Nearby& nearby) const
    {
        // Further from all of them than they could melt, which is all that matters out there
        if (nearby.sticks.empty() && nearby.lumps.empty())
        {
            return mThinnest * 3.0f;
        }
        CORE_ASSERT(nearby.sticks.size() <= mSticks.size());
        CORE_ASSERT(nearby.lumps.size() <= mLumps.size());
        return measureSome(place, nearby.sticks, nearby.lumps);
    }

    void BodyField::findNearby(Vector3 from, float to, float room, Nearby& nearby) const
    {
        nearby.sticks.clear();
        nearby.lumps.clear();
        CORE_ASSERT(room >= 0.0f);
        for (std::size_t i = 0; i < mSticks.size(); i++)
        {
            if (crosses(mSticks[i].box, from, to, room))
            {
                nearby.sticks.push_back((unsigned short)i);
            }
        }
        for (std::size_t i = 0; i < mLumps.size(); i++)
        {
            if (crosses(mLumps[i].box, from, to, room))
            {
                nearby.lumps.push_back((unsigned short)i);
            }
        }
        CORE_ASSERT(mSticks.size() < 65536);
    }

    Vector3 BodyField::findNormal(Vector3 place, float step, const Nearby& nearby) const
    {
        CORE_ASSERT(step > 0.0f);
        const auto slope = [this, place, step, &nearby](Vector3 way) { return measure(place + way * step, nearby) - measure(place - way * step, nearby); };
        const Vector3 normal = { slope({ 1.0f, 0.0f, 0.0f }), slope({ 0.0f, 1.0f, 0.0f }), slope({ 0.0f, 0.0f, 1.0f }) };
        CORE_ASSERT(std::isfinite(dot(normal, normal)));
        return dot(normal, normal) > 0.0f ? normalize(normal) : Vector3{ 0.0f, 1.0f, 0.0f };
    }

    BodyField::Shares BodyField::findShares(Vector3 place) const
    {
        const Nearest nearest = findNearest(place);
        const std::size_t count = mJoining.size();
        const std::size_t nearestGroup = (std::size_t)(std::min_element(nearest.distances.begin(), nearest.distances.begin() + (std::ptrdiff_t)count) - nearest.distances.begin());
        std::array<float, MOST_GROUPS> groupShares{};
        for (std::size_t group = 0; group < count; group++)
        {
            // Groups only share where they melt into each other, where a limb comes out of the body
            const std::size_t limb = group == 0 ? nearestGroup : group;
            const bool isTwoLimbs = group != 0 && nearestGroup != 0;
            const float reach = (isTwoLimbs ? 0.0f : 0.5f * findJoining(limb, place)) + 0.5f * mThinnest;
            const float share = group == nearestGroup ? 1.0f : std::max(1.0f - (nearest.distances[group] - nearest.distances[nearestGroup]) / reach, 0.0f);
            groupShares[group] = share * share;
        }
        // Every stick near the nearest in its group counts, so the shares change smoothly where the nearest one changes
        Pool pool;
        for (std::size_t i = 0; i < mSticks.size(); i++)
        {
            const std::size_t group = (std::size_t)mSticks[i].group;
            const float band = 0.5f * mNears[i].radius + mThinnest;
            const float near = std::max(1.0f - (mNears[i].distance - nearest.distances[group]) / band, 0.0f);
            if (groupShares[group] > 0.0f && near > 0.0f)
            {
                addAlong(pool, mSticks[i], mNears[i].along, groupShares[group] * near * near);
            }
        }
        for (std::size_t i = 0; i < mLumps.size(); i++)
        {
            const std::size_t group = (std::size_t)mLumps[i].group;
            const float near = std::max(1.0f - (measureLump(mLumps[i], place) - nearest.distances[group]) / (2.0f * mThinnest), 0.0f);
            if (groupShares[group] > 0.0f && near > 0.0f)
            {
                addShare(pool, mLumps[i].bone, groupShares[group] * near * near);
            }
        }
        CORE_ASSERT(pool.count > 0);
        return takeLargest(pool);
    }

    BodyField::Nearest BodyField::findNearest(Vector3 place) const
    {
        Nearest nearest;
        std::fill(nearest.distances.begin(), nearest.distances.end(), FAR);
        CORE_ASSERT(mNears.size() == mSticks.size());
        for (std::size_t i = 0; i < mSticks.size(); i++)
        {
            const std::size_t group = (std::size_t)mSticks[i].group;
            mNears[i] = measureStick(mSticks[i], place);
            nearest.distances[group] = std::min(nearest.distances[group], mNears[i].distance);
        }
        for (const Lump& lump : mLumps)
        {
            const std::size_t group = (std::size_t)lump.group;
            nearest.distances[group] = std::min(nearest.distances[group], measureLump(lump, place));
        }
        CORE_ASSERT(mJoining.size() <= MOST_GROUPS);
        return nearest;
    }

    void BodyField::addAlong(Pool& found, const Stick& stick, float along, float weight) const
    {
        // Half each at a joint, and all its own a little way from it
        int other = stick.length;
        float part = 0.0f;
        std::size_t otherBone = 0;
        bool isParent = false;
        const Turn& turn = mTurns[(std::size_t)stick.group];
        const float off = along * turn.firstLength - turn.leaving;
        if (stick.length == 0 && stick.group > 0 && turn.blending > 0.0f && off < turn.blending)
        {
            // Where a limb comes out of the body it bends with the spine bone it hangs on, as at any joint
            isParent = true;
            otherBone = turn.parent;
            part = 1.0f - ease((std::max(off / turn.blending, -1.0f) + 1.0f) * 0.5f);
        }
        else if (along < BENDING && stick.length > 0)
        {
            other = stick.length - 1;
            part = 0.5f * (1.0f - ease(along / BENDING));
        }
        else if (along > 1.0f - BENDING && stick.length + 1 < stick.lengths)
        {
            other = stick.length + 1;
            part = 0.5f * (1.0f - ease((1.0f - along) / BENDING));
        }
        CORE_ASSERT(weight > 0.0f);
        CORE_ASSERT(stick.length >= 0);
        addShare(found, stick.firstBone + (std::size_t)stick.length, weight * (1.0f - part));
        addShare(found, isParent ? otherBone : stick.firstBone + (std::size_t)other, weight * part);
    }

    Color BodyField::findColor(Vector3 place, Vector3 normal) const
    {
        float nearest = FAR;
        Color color = engine::GRAY;
        Color under = engine::GRAY;
        CORE_ASSERT(!mSticks.empty());
        for (const Stick& stick : mSticks)
        {
            const float distance = measureStick(stick, place).distance;
            if (distance < nearest)
            {
                nearest = distance;
                color = stick.color;
                under = stick.under;
            }
        }
        for (const Lump& lump : mLumps)
        {
            if (measureLump(lump, place) < nearest)
            {
                return lump.color;
            }
        }
        const float lower = std::clamp(0.35f - normal.y * 1.1f, 0.0f, 1.0f);
        CORE_ASSERT(std::isfinite(lower));
        return blend(color, under, ease(lower));
    }
}
