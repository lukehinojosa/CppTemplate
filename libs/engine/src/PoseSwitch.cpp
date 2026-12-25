#include "engine/PoseSwitch.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "core/Snapshot.h"

namespace engine
{
    namespace
    {
        constexpr float FASTEST = 4.0f; // How far the old one's speed may carry it, as a share of how far apart the two are
        constexpr float FASTEST_BACK = 2.5f; // The same towards the new one, or it would overshoot
        constexpr float A_LITTLE = 0.02f; // So two poses that are nearly the same still can differ in speed

        // As an axis times an angle, the short way round
        Vector3 toSpin(Quaternion turn)
        {
            const float sign = turn.w < 0.0f ? -1.0f : 1.0f;
            const Vector3 axis = Vector3{ turn.x, turn.y, turn.z } * sign;
            const float sine = length(axis);
            CORE_ASSERT(std::isfinite(sine));
            return sine > 1e-7f ? axis / sine * (2.0f * std::atan2(sine, turn.w * sign)) : Vector3{};
        }

        Quaternion toTurn(Vector3 spin)
        {
            const float angle = length(spin);
            CORE_ASSERT(std::isfinite(angle));
            return angle > 1e-7f ? fromAxisAngle(spin / angle, angle) : identity();
        }
    }

    void PoseSwitch::start(std::span<const BonePlace> last, std::span<const BonePlace> before, float secondsBetween, float switchSeconds)
    {
        if (!CORE_ASSERT(last.size() == mOffsets.size() && before.size() == last.size()) || !CORE_ASSERT(switchSeconds > 0.0f))
        {
            return;
        }
        mSeconds = switchSeconds;
        const float perSecond = secondsBetween > 1e-5f ? 1.0f / secondsBetween : 0.0f;
        for (std::size_t i = 0; i < mOffsets.size(); i++)
        {
            BoneOffset& offset = mOffsets[i];
            offset.last = last[i];
            offset.position.speed = (last[i].position - before[i].position) * perSecond;
            offset.turn.speed = toSpin(last[i].turn * inverse(before[i].turn)) * perSecond;
            offset.scale.speed = (last[i].scale - before[i].scale) * perSecond;
        }
    }

    void PoseSwitch::aim(std::span<const BonePlace> first)
    {
        if (!CORE_ASSERT(first.size() == mOffsets.size()))
        {
            return;
        }
        for (std::size_t i = 0; i < mOffsets.size(); i++)
        {
            BoneOffset& offset = mOffsets[i];
            offset.first = first[i];
            offset.position.size = offset.last.position - first[i].position;
            offset.turn.size = toSpin(offset.last.turn * inverse(first[i].turn));
            offset.scale.size = offset.last.scale - first[i].scale;
        }
        CORE_ASSERT(mSeconds > 0.0f);
    }

    void PoseSwitch::aimNext(std::span<const BonePlace> next, float secondsBetween)
    {
        if (!CORE_ASSERT(next.size() == mOffsets.size()) || !CORE_ASSERT(secondsBetween > 0.0f))
        {
            return;
        }
        for (std::size_t i = 0; i < mOffsets.size(); i++)
        {
            BoneOffset& offset = mOffsets[i];
            offset.position.speed -= (next[i].position - offset.first.position) / secondsBetween;
            offset.turn.speed -= toSpin(next[i].turn * inverse(offset.first.turn)) / secondsBetween;
            offset.scale.speed -= (next[i].scale - offset.first.scale) / secondsBetween;
            limit(offset.position);
            limit(offset.turn);
            limit(offset.scale);
        }
    }

    void PoseSwitch::limit(Offset& offset) const
    {
        const float size = length(offset.size);
        const float speed = length(offset.speed) * mSeconds;
        const float most = size * FASTEST + A_LITTLE;
        CORE_ASSERT(std::isfinite(speed));
        CORE_ASSERT(std::isfinite(size));
        offset.speed *= speed > most ? most / speed : 1.0f;
        if (size > 1e-6f)
        {
            const Vector3 way = offset.size / size;
            const float back = -dot(offset.speed, way) * mSeconds;
            offset.speed += way * (std::max(back - size * FASTEST_BACK, 0.0f) / mSeconds);
        }
    }

    Vector3 PoseSwitch::fade(const Offset& offset, float share) const
    {
        const float left = 1.0f - share;
        const Vector3 carried = offset.speed * mSeconds;
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        CORE_ASSERT(mSeconds > 0.0f);
        const Vector3 sum = offset.size + (carried + offset.size * 3.0f) * share + (carried * 3.0f + offset.size * 6.0f) * (share * share);
        return sum * (left * left * left);
    }

    void PoseSwitch::apply(float seconds, std::span<BonePlace> pose) const
    {
        if (!CORE_ASSERT(pose.size() == mOffsets.size()) || !CORE_ASSERT(seconds >= 0.0f) || seconds >= mSeconds)
        {
            return;
        }
        const float share = seconds / mSeconds;
        for (std::size_t i = 0; i < pose.size(); i++)
        {
            const BoneOffset& offset = mOffsets[i];
            pose[i].position += fade(offset.position, share);
            pose[i].turn = normalize(toTurn(fade(offset.turn, share)) * pose[i].turn);
            pose[i].scale += fade(offset.scale, share);
        }
    }

    void PoseSwitch::keep(core::Snapshot& snapshot)
    {
        snapshot(mOffsets, mSeconds);
        CORE_ASSERT(mSeconds >= 0.0f);
    }
}
