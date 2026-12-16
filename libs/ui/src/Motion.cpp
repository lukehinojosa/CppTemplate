#include "ui/Motion.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        constexpr float ROUND = 2.0f * std::numbers::pi_v<float>;

        float bounce(float amount)
        {
            constexpr float PARTS = 2.75f;
            constexpr float HEIGHT = PARTS * PARTS;
            CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
            float from = 2.625f / PARTS;
            float floor = 0.984375f;
            if (amount < 1.0f / PARTS)
            {
                from = 0.0f;
                floor = 0.0f;
            }
            else if (amount < 2.0f / PARTS)
            {
                from = 1.5f / PARTS;
                floor = 0.75f;
            }
            else if (amount < 2.5f / PARTS)
            {
                from = 2.25f / PARTS;
                floor = 0.9375f;
            }
            return HEIGHT * (amount - from) * (amount - from) + floor;
        }
    }

    float ease(Ease kind, float amount)
    {
        const float t = std::clamp(amount, 0.0f, 1.0f);
        const float left = 1.0f - t;
        CORE_ASSERT(std::isfinite(amount));
        switch (kind)
        {
        case Ease::LINEAR:
            return t;
        case Ease::IN:
            return t * t * t;
        case Ease::OUT:
            return 1.0f - left * left * left;
        case Ease::IN_OUT:
            return t * t * (3.0f - 2.0f * t);
        case Ease::BACK:
            return 1.0f - left * left * (2.4f * left - 1.4f);
        case Ease::BOUNCE:
            return bounce(t);
        case Ease::SPRING:
            return t >= 1.0f ? 1.0f : 1.0f - std::exp(-6.0f * t) * std::cos(2.5f * ROUND * t);
        }
        CORE_ASSERT(kind <= Ease::SPRING);
        return t;
    }

    Pose combine(const Pose& first, const Pose& second)
    {
        return { first.shift + second.shift, first.scale * second.scale, first.turn + second.turn, first.opacity * second.opacity };
    }

    Pose getEntrancePose(const Move& move, float presence)
    {
        CORE_ASSERT(presence >= 0.0f && presence <= 1.0f);
        CORE_ASSERT(std::isfinite(move.distance));
        if (move.kind == Entrance::NONE || presence >= 1.0f)
        {
            return {};
        }
        const float arrived = ease(move.ease, presence);
        const float away = (1.0f - arrived) * move.distance;
        Pose pose;
        pose.opacity = std::clamp(presence * 2.0f, 0.0f, 1.0f);
        switch (move.kind)
        {
        case Entrance::RISE:
            pose.shift.y = away;
            break;
        case Entrance::DROP:
            pose.shift.y = -away;
            break;
        case Entrance::FROM_LEFT:
            pose.shift.x = -away;
            break;
        case Entrance::FROM_RIGHT:
            pose.shift.x = away;
            break;
        case Entrance::POP:
            pose.scale = 0.7f + 0.3f * arrived;
            break;
        case Entrance::SPIN:
            pose.scale = std::max(arrived, 0.01f);
            pose.turn = -180.0f * (1.0f - arrived);
            break;
        case Entrance::NONE:
        case Entrance::FADE:
            pose.opacity = std::clamp(arrived, 0.0f, 1.0f);
            break;
        }
        return pose;
    }

    Pose getIdlePose(const IdleMotion& idle, float time)
    {
        CORE_ASSERT(std::isfinite(time));
        if (idle.kind == Idle::NONE || !CORE_ASSERT(idle.seconds > 0.0f))
        {
            return {};
        }
        const float turns = time / idle.seconds;
        const float wave = std::sin(turns * ROUND);
        Pose pose;
        switch (idle.kind)
        {
        case Idle::PULSE:
            pose.scale = 1.0f + 0.03f * idle.amount * wave;
            break;
        case Idle::BOB:
            pose.shift.y = 4.0f * idle.amount * wave;
            break;
        case Idle::SWAY:
            pose.turn = 3.0f * idle.amount * wave;
            break;
        case Idle::SPIN:
            pose.turn = 360.0f * (turns - std::floor(turns)) * (idle.amount < 0.0f ? -1.0f : 1.0f);
            break;
        case Idle::BLINK:
            pose.opacity = 1.0f - std::clamp(0.7f * idle.amount, 0.0f, 1.0f) * (0.5f - 0.5f * std::cos(turns * ROUND));
            break;
        case Idle::NONE:
        case Idle::SHEEN:
            break;
        }
        return pose;
    }

    float getSheenPlace(const IdleMotion& idle, float time)
    {
        if (idle.kind != Idle::SHEEN || !CORE_ASSERT(idle.seconds > 0.0f))
        {
            return -1.0f;
        }
        constexpr float PASS_SECONDS = 0.8f;
        const float since = time - std::floor(time / idle.seconds) * idle.seconds;
        CORE_ASSERT(since >= 0.0f);
        const float place = since / std::min(PASS_SECONDS, idle.seconds);
        return place <= 1.0f ? ease(Ease::IN_OUT, place) : -1.0f;
    }

    Pose getEffectPose(Effect effect, float time)
    {
        CORE_ASSERT(time >= 0.0f);
        if (effect == Effect::NONE || time >= EFFECT_SECONDS)
        {
            return {};
        }
        const float left = 1.0f - time / EFFECT_SECONDS;
        CORE_ASSERT(left > 0.0f && left <= 1.0f);
        Pose pose;
        if (effect == Effect::BUMP)
        {
            pose.scale = 1.0f + 0.18f * left * left;
        }
        else if (effect == Effect::SHAKE)
        {
            pose.shift.x = 7.0f * left * std::sin(time * 55.0f);
        }
        else if (effect == Effect::HOP)
        {
            pose.shift.y = -10.0f * std::sin(left * ROUND / 2.0f);
        }
        return pose;
    }

    float getFollowAmount(float speed, float dt)
    {
        CORE_ASSERT(speed >= 0.0f && dt >= 0.0f);
        return 1.0f - std::exp(-speed * dt);
    }
}
