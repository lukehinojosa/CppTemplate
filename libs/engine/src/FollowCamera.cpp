#include "engine/FollowCamera.h"

#include <algorithm>
#include <cmath>

#include <cyclone/cyclone.h>

#include "core/Assert.h"
#include "engine/Conversions.h"

namespace engine
{
    namespace
    {
        // Wanders smoothly between -1 and 1, differently for each seed
        float wander(float time, float seed)
        {
            return (std::sin(time + seed * 12.9f) + std::sin(time * 1.7f + seed * 7.3f) * 0.6f) / 1.6f;
        }

        // How much of the way to go this frame, to get most of the way in this many seconds
        float findShare(float dt, float seconds)
        {
            return seconds > 0.0f ? 1.0f - std::exp(-dt / seconds) : 1.0f;
        }

        // How far a ball gets before something stops it
        float findRoom(Vector3 from, Vector3 offset, float radius, const cyclone::World& world, const cyclone::QueryFilter& filter)
        {
            const float wanted = length(offset);
            if (wanted <= 0.0f)
            {
                return 0.0f;
            }
            CORE_ASSERT(radius >= 0.0f);
            const cyclone::WorldHit hit = world.castSphere(toCyclone(from), toCyclone(offset), (cyclone::real)radius, (cyclone::real)wanted, filter);
            CORE_ASSERT(!hit.isHit() || hit.distance >= 0);
            return hit.isHit() ? (float)hit.distance : wanted;
        }
    }

    CameraShake CameraShake::inPixels(float reach)
    {
        CameraShake shake;
        shake.reach = reach;
        shake.turn = 0.0f;
        shake.speed = 28.0f;
        return shake;
    }

    void CameraShake::add(float strength)
    {
        if (CORE_ASSERT(strength >= 0.0f))
        {
            mStrength = std::min(mStrength + strength, 1.0f);
        }
    }

    void CameraShake::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(calmsIn > 0.0f);
        mTime += dt * speed;
        mStrength = std::max(mStrength - dt / calmsIn, 0.0f);
    }

    void CameraShake::apply(Camera3D& camera) const
    {
        if (mStrength <= 0.0f)
        {
            return;
        }
        const float amount = mStrength * mStrength; // So small knocks stay small
        const Vector3 forward = normalize(camera.target - camera.position);
        const Vector3 right = normalize(cross(forward, camera.up));
        const Vector3 up = cross(right, forward);
        CORE_ASSERT(length(right) > 0.5f);
        const Vector3 offset = right * (wander(mTime, 1.0f) * reach * amount) + up * (wander(mTime, 2.0f) * reach * amount);
        const float sway = toRadians(turn) * amount;
        const float away = engine::distance(camera.position, camera.target);
        camera.position += offset;
        camera.target += offset + (right * wander(mTime, 3.0f) + up * wander(mTime, 4.0f)) * (std::tan(sway) * away);
        camera.up = rotate(camera.up, fromAxisAngle(forward, wander(mTime, 5.0f) * sway));
    }

    void CameraShake::apply(Camera2D& camera) const
    {
        const float amount = mStrength * mStrength;
        CORE_ASSERT(amount <= 1.0f);
        camera.target += Vector2{ wander(mTime, 1.0f), wander(mTime, 2.0f) } * (reach * amount);
        camera.rotation += wander(mTime, 3.0f) * turn * amount;
    }

    void FollowCamera::look(Vector2 turn)
    {
        CORE_ASSERT(std::isfinite(turn.x) && std::isfinite(turn.y));
        CORE_ASSERT(lowest <= highest);
        yaw = std::remainder(yaw - turn.x, 2.0f * std::numbers::pi_v<float>);
        pitch = std::clamp(pitch + turn.y, lowest, highest);
    }

    Vector3 FollowCamera::getForward() const
    {
        return { -std::sin(yaw) * std::cos(pitch), -std::sin(pitch), -std::cos(yaw) * std::cos(pitch) };
    }

    Vector3 FollowCamera::getWalk(Vector2 stick) const
    {
        const float size = length(stick);
        const Vector2 way = size > 1.0f ? stick / size : stick;
        const Vector3 forward = { -std::sin(yaw), 0.0f, -std::cos(yaw) };
        const Vector3 right = { -forward.z, 0.0f, forward.x };
        return right * way.x - forward * way.y;
    }

    void FollowCamera::update(Camera3D& camera, Vector3 focus, float dt, const cyclone::World& world, const cyclone::QueryFilter& filter)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(distance >= 0.0f))
        {
            return;
        }
        // Only up and down is smoothed, as sideways they'd seem to slide about in the picture
        const float height = mHasFocus ? lerp(mFocus.y, focus.y, findShare(dt, smoothing)) : focus.y;
        mFocus = { focus.x, height, focus.z };
        const Vector3 forward = getForward();
        const Vector3 right = { std::cos(yaw), 0.0f, -std::sin(yaw) };
        const bool isFirstPerson = distance <= 0.0f;
        const float aside = isFirstPerson ? 0.0f : findRoom(mFocus, right * shoulder, radius, world, filter);
        const Vector3 pivot = mFocus + right * (shoulder < 0.0f ? -aside : aside);
        const float room = findRoom(pivot, forward * -distance, radius, world, filter);
        // In at once, so it's never inside a wall, and out again slowly
        mRoom = room < mRoom || !mHasFocus ? room : lerp(mRoom, room, findShare(dt, comesBackIn));
        mHasFocus = true;
        camera.position = pivot - forward * mRoom;
        camera.target = camera.position + forward * std::max(mRoom, 1.0f);
        camera.up = { 0.0f, 1.0f, 0.0f };
    }
}
