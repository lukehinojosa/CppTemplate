#include "editor/SceneCamera.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <objects/Property.h>

namespace editor
{
    using engine::Vector3;

    namespace
    {
        constexpr float GLIDE_SECONDS = 0.28f;
        constexpr float NEAREST = 0.25f; // To the spot, in metres
        constexpr float FURTHEST = 20000.0f;
        constexpr float ZOOM = 0.86f; // How far off it is after each notch, as a share
        constexpr float ZOOM_SECONDS = 0.06f;
        constexpr float START_SECONDS = 0.07f; // To get up to speed
        constexpr float FAST = 4.0f;
        constexpr float LEAST_SPEED = 0.05f;
        constexpr float MOST_SPEED = 2000.0f;

        // The short way round
        float turnBy(float from, float to)
        {
            CORE_ASSERT(std::isfinite(from) && std::isfinite(to));
            return std::remainder(to - from, 360.0f);
        }
    }

    Vector3 SceneCamera::getForward() const
    {
        const float turned = engine::toRadians(mNow.facing.turn);
        const float tilted = engine::toRadians(mNow.facing.tilt);
        return { std::sin(turned) * std::cos(tilted), std::sin(tilted), -std::cos(turned) * std::cos(tilted) };
    }

    engine::Camera3D SceneCamera::get() const
    {
        const float turned = engine::toRadians(mNow.facing.turn);
        const Vector3 forward = getForward();
        const Vector3 right = { std::cos(turned), 0.0f, std::sin(turned) };
        engine::Camera3D camera{};
        camera.position = getPosition();
        camera.target = camera.position + forward;
        camera.up = cross(right, forward); // Worked out from the turn, as looking straight down has no other
        camera.fovy = mIsFlat ? 2.0f * mNow.away * std::tan(engine::toRadians(fieldOfView) * 0.5f) : fieldOfView;
        camera.projection = mIsFlat ? engine::Projection::ORTHOGRAPHIC : engine::Projection::PERSPECTIVE;
        CORE_ASSERT(camera.fovy > 0.0f);
        CORE_ASSERT(std::abs(length(camera.up) - 1.0f) < 0.01f);
        return camera;
    }

    void SceneCamera::settle()
    {
        mGlided = 1.0f;
        CORE_ASSERT(mNow.away > 0.0f);
    }

    void SceneCamera::turn(float right, float up)
    {
        CORE_ASSERT(std::isfinite(right) && std::isfinite(up));
        mNow.facing.turn = std::remainder(mNow.facing.turn + right, 360.0f);
        mNow.facing.tilt = std::clamp(mNow.facing.tilt + up, -90.0f, 90.0f);
    }

    void SceneCamera::look(float right, float up)
    {
        if (mIs2D)
        {
            return;
        }
        settle();
        const Vector3 position = getPosition();
        turn(right, up);
        mNow.spot = position + getForward() * mNow.away;
        CORE_ASSERT(distance(getPosition(), position) < 0.001f * std::max(1.0f, mNow.away + length(position)));
    }

    void SceneCamera::orbit(float right, float up)
    {
        if (mIs2D)
        {
            return;
        }
        settle();
        turn(right, up);
    }

    void SceneCamera::slide(engine::Vector2 by, float height)
    {
        CORE_ASSERT(height > 0.0f);
        settle();
        const engine::Camera3D camera = get();
        const Vector3 forward = getForward();
        const float unit = 2.0f * mNow.away * std::tan(engine::toRadians(fieldOfView) * 0.5f) / height;
        mNow.spot += cross(forward, camera.up) * (-by.x * unit) + camera.up * (by.y * unit);
        CORE_ASSERT(std::isfinite(mNow.spot.x));
    }

    void SceneCamera::zoom(float notches, std::optional<Vector3> to)
    {
        CORE_ASSERT(std::isfinite(notches));
        settle();
        mZoomLeft += notches;
        mZoomTo = mIs2D ? to : std::nullopt;
    }

    void SceneCamera::fly(Vector3 way, bool isFast)
    {
        CORE_ASSERT(std::isfinite(way.x) && std::isfinite(way.y) && std::isfinite(way.z));
        const engine::Camera3D camera = get();
        const Vector3 forward = getForward();
        const Vector3 wanted = cross(forward, camera.up) * way.x + (mIs2D ? camera.up * (way.y + way.z) : camera.up * way.y + forward * way.z);
        mWay = normalize(wanted) * (mSpeed * (isFast ? FAST : 1.0f));
    }

    void SceneCamera::changeSpeed(float notches)
    {
        setSpeed(mSpeed * std::pow(1.2f, notches));
    }

    void SceneCamera::setSpeed(float speed)
    {
        mSpeed = std::clamp(speed, LEAST_SPEED, MOST_SPEED);
        CORE_ASSERT(mSpeed > 0.0f);
    }

    void SceneCamera::glideTo(const State& state)
    {
        CORE_ASSERT(state.away > 0.0f);
        CORE_ASSERT(std::abs(state.facing.tilt) <= 90.0f);
        mFrom = mNow;
        mTo = state;
        mGlided = 0.0f;
        mZoomLeft = 0.0f;
        mVelocity = {};
    }

    void SceneCamera::frame(Vector3 middle, float radius)
    {
        CORE_ASSERT(radius >= 0.0f);
        const float away = std::max(radius, 0.1f) / std::sin(engine::toRadians(fieldOfView) * 0.5f) * 1.15f;
        glideTo({ middle, std::clamp(away, NEAREST, FURTHEST), mNow.facing });
    }

    void SceneCamera::face(Facing facing)
    {
        CORE_ASSERT(std::isfinite(facing.turn));
        mIs2D = mIs2D && facing.turn == 0.0f && facing.tilt == 0.0f;
        glideTo({ mNow.spot, mNow.away, { facing.turn, std::clamp(facing.tilt, -90.0f, 90.0f) } });
    }

    void SceneCamera::place(Vector3 from, Vector3 at)
    {
        const Vector3 way = at - from;
        const float away = length(way);
        if (!CORE_ASSERT(away > 0.0001f))
        {
            return;
        }
        settle();
        mZoomLeft = 0.0f;
        mVelocity = {};
        mNow.spot = at;
        mNow.away = away;
        const float across = std::sqrt(way.x * way.x + way.z * way.z);
        mNow.facing.tilt = engine::toDegrees(std::atan2(way.y, across));
        mNow.facing.turn = across > 0.0001f * away ? engine::toDegrees(std::atan2(way.x, -way.z)) : mNow.facing.turn;
        mIs2D = mIs2D && std::abs(mNow.facing.turn) < 0.01f && std::abs(mNow.facing.tilt) < 0.01f;
    }

    void SceneCamera::setFlat(bool isFlat)
    {
        mIsFlat = isFlat;
        mIs2D = mIs2D && isFlat;
    }

    void SceneCamera::set2D(bool is2D)
    {
        if (is2D == mIs2D)
        {
            return;
        }
        if (is2D)
        {
            mFacingBefore = mGlided < 1.0f ? mTo.facing : mNow.facing;
            mWasFlat = mIsFlat;
        }
        mIsFlat = is2D || mWasFlat;
        mIs2D = is2D;
        face(is2D ? Facing{ 0.0f, 0.0f } : mFacingBefore);
        CORE_ASSERT(mIs2D == is2D);
        CORE_ASSERT(mIsFlat || !mIs2D);
    }

    void SceneCamera::show2D(Vector3 middle, float height)
    {
        CORE_ASSERT(height > 0.0f);
        set2D(true);
        settle();
        const float away = height * 0.5f / std::tan(engine::toRadians(fieldOfView) * 0.5f);
        mNow = { middle, std::clamp(away, NEAREST, FURTHEST), {} };
        mNow.facing = { 0.0f, 0.0f };
        CORE_ASSERT(mIs2D);
    }

    bool SceneCamera::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(mNow.away > 0.0f);
        bool isMoving = false;
        if (mGlided < 1.0f)
        {
            mGlided = std::min(1.0f, mGlided + dt / GLIDE_SECONDS);
            const float part = mGlided * mGlided * (3.0f - 2.0f * mGlided);
            mNow.spot = lerp(mFrom.spot, mTo.spot, part);
            mNow.away = std::exp(engine::lerp(std::log(mFrom.away), std::log(mTo.away), part));
            mNow.facing.turn = std::remainder(mFrom.facing.turn + turnBy(mFrom.facing.turn, mTo.facing.turn) * part, 360.0f);
            mNow.facing.tilt = engine::lerp(mFrom.facing.tilt, mTo.facing.tilt, part);
            mNow = mGlided >= 1.0f ? mTo : mNow;
            isMoving = true;
        }
        if (mZoomLeft != 0.0f)
        {
            const float step = std::abs(mZoomLeft) < 0.01f ? mZoomLeft : mZoomLeft * (1.0f - std::exp(-dt / ZOOM_SECONDS));
            const float wanted = mNow.away * std::pow(ZOOM, step);
            const float before = mNow.away;
            mNow.away = std::clamp(wanted, NEAREST, FURTHEST);
            if (!mIs2D)
            {
                mNow.spot += getForward() * (step > 0.0f ? mNow.away - wanted : 0.0f); // On past the spot, rather than stopping at it
            }
            else if (mZoomTo.has_value())
            {
                mNow.spot = lerp(*mZoomTo, mNow.spot, mNow.away / before);
            }
            mZoomLeft -= step;
            isMoving = true;
        }
        mVelocity = lerp(mVelocity, mWay, 1.0f - std::exp(-dt / START_SECONDS));
        const bool isStopping = length(mWay) == 0.0f && length(mVelocity) < 0.01f * mSpeed;
        mVelocity = isStopping ? Vector3{} : mVelocity;
        if (length(mVelocity) > 0.0f)
        {
            settle();
            mNow.spot += mVelocity * dt;
            isMoving = true;
        }
        mWay = {};
        return isMoving;
    }

    core::Data SceneCamera::save() const
    {
        core::Data data = core::Data::makeGroup();
        const State& state = mGlided < 1.0f ? mTo : mNow;
        data.set("spot", objects::writeValue(state.spot));
        data.set("away", (double)state.away);
        data.set("turn", (double)state.facing.turn);
        data.set("tilt", (double)state.facing.tilt);
        data.set("speed", (double)mSpeed);
        data.set("flat", mIsFlat);
        data.set("view", (double)fieldOfView);
        data.set("2d", mIs2D);
        CORE_ASSERT(data.getCount() == 8);
        return data;
    }

    void SceneCamera::load(const core::Data& data)
    {
        const State usual;
        State state;
        objects::readValue(data.get("spot"), state.spot);
        state.away = std::clamp((float)data.get("away").getNumber((double)usual.away), NEAREST, FURTHEST);
        state.facing.turn = (float)data.get("turn").getNumber((double)usual.facing.turn);
        state.facing.tilt = std::clamp((float)data.get("tilt").getNumber((double)usual.facing.tilt), -90.0f, 90.0f);
        mNow = state;
        settle();
        mVelocity = {};
        mZoomLeft = 0.0f;
        setSpeed((float)data.get("speed").getNumber(6.0));
        mIs2D = data.get("2d").getFlag();
        mIsFlat = data.get("flat").getFlag() || mIs2D;
        mNow.facing = mIs2D ? Facing{ 0.0f, 0.0f } : mNow.facing;
        mFacingBefore = usual.facing;
        mWasFlat = false;
        fieldOfView = std::clamp((float)data.get("view").getNumber(60.0), 20.0f, 110.0f);
        CORE_ASSERT(mNow.away > 0.0f);
    }
}
