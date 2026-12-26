#include "objects/StandIn.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Conversions.h>
#include <engine/Headset.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/Touch.h>

#include "objects/Camera.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        // Around it and everything inside it. False when there's nothing to see.
        [[nodiscard]] bool findBoxAround(GameObject& object, engine::Box& box)
        {
            bool isFound = false;
            for (const GameObject* pObject : World::list(object))
            {
                engine::Box part;
                if (!pObject->isActive() || !pObject->findBox(part))
                {
                    continue;
                }
                for (int i = 0; i < 8; i++)
                {
                    const Vector3 own = { (i & 1) != 0 ? part.highest.x : part.lowest.x, (i & 2) != 0 ? part.highest.y : part.lowest.y, (i & 4) != 0 ? part.highest.z : part.lowest.z };
                    const Vector3 corner = engine::transform(own, pObject->getPlace());
                    box = isFound ? box : engine::Box{ corner, corner };
                    box.lowest = { std::min(box.lowest.x, corner.x), std::min(box.lowest.y, corner.y), std::min(box.lowest.z, corner.z) };
                    box.highest = { std::max(box.highest.x, corner.x), std::max(box.highest.y, corner.y), std::max(box.highest.z, corner.z) };
                    isFound = true;
                }
            }
            CORE_ASSERT(!isFound || box.lowest.x <= box.highest.x);
            return isFound;
        }
    }

    void StandIn::visit(Properties& values)
    {
        values("for", role, { .help = "What takes its place on a stage: the player, anything else, or what's held in a hand. Or it's only how this looks until there's art of it.", .choices = { "player", "thing", "hand", "looks" } });
    }

    void InHand::visit(Properties& values)
    {
        values("side", side, { .choices = { "left", "right" } });
    }

    void InHand::onStart()
    {
        mPosition = getObject().getPosition();
        mTurn = getObject().getTurn();
        CORE_ASSERT(std::isfinite(mPosition.x + mPosition.y + mPosition.z));
    }

    void InHand::onUpdate(float /*dt*/)
    {
        const engine::Headset* pHeadset = getWorld().getServices().pHeadset;
        const bool isWorn = pHeadset != nullptr && pHeadset->isShown();
        if (isWorn)
        {
            const engine::Pose grip = pHeadset->getHand(side == Side::LEFT ? engine::Hand::LEFT : engine::Hand::RIGHT).grip;
            CORE_ASSERT(std::isfinite(grip.position.x + grip.position.y + grip.position.z));
            getObject().setWorldPlace(grip.position, grip.orientation);
        }
        else if (mWasHeld)
        {
            getObject().setPosition(mPosition);
            getObject().setTurn(mTurn);
        }
        mWasHeld = isWorn;
    }

    void LookRound::visit(Properties& values)
    {
        values("around", around, { .help = "What it goes round, with all that's inside it" });
        values("speed", speed, { .help = "How fast it goes round by itself", .unit = "degrees/s", .least = -360.0, .most = 360.0 });
        values("room", room, { .help = "Around it, where 1 has it right up to the edges", .least = 0.2, .most = 20.0 });
    }

    void LookRound::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mYaw, mPitch, mZoom, mSinceUsed);
        CORE_ASSERT(std::isfinite(mYaw + mPitch));
    }

    void LookRound::readControls(float dt)
    {
        constexpr float DRAG_TURN = 0.008f; // Radians a pixel
        constexpr float STICK_TURN = 2.0f;
        constexpr float DEADZONE = 0.2f;
        constexpr float ZOOM = 0.9f; // For each notch of the wheel
        const engine::InputSystem* pInput = getWorld().getServices().pInput;
        CORE_ASSERT(dt >= 0.0f);
        mSinceUsed += dt;
        if (pInput == nullptr)
        {
            return;
        }
        const int pad = pInput->getFirstGamepad();
        Vector2 dragged = engine::touch().drag() * DRAG_TURN;
        dragged += engine::isMouseDown(engine::MouseButton::LEFT) ? engine::getMouseMovement() * DRAG_TURN : Vector2{};
        dragged += pad >= 0 ? pInput->getStick(pad, engine::Stick::RIGHT, DEADZONE) * (STICK_TURN * dt) : Vector2{};
        mSinceUsed = length(dragged) > 0.0f ? 0.0f : mSinceUsed;
        mYaw = std::remainder(mYaw - dragged.x, engine::toRadians(360.0f));
        mPitch = std::clamp(mPitch + dragged.y, -1.4f, 1.4f);
        mZoom = std::clamp(mZoom * std::pow(ZOOM, engine::getMouseWheel()), 0.1f, 10.0f);
        CORE_ASSERT(std::isfinite(mYaw + mPitch));
    }

    void LookRound::onUpdate(float dt)
    {
        constexpr float WAITS = 2.0f; // Seconds after someone dragged
        const Camera* pCamera = getObject().get<Camera>();
        GameObject* pAround = around.get(getWorld());
        engine::Box box;
        readControls(dt);
        if (pCamera == nullptr || pAround == nullptr || !findBoxAround(*pAround, box))
        {
            return;
        }
        mYaw += mSinceUsed > WAITS ? engine::toRadians(speed) * dt : 0.0f;
        const Vector3 middle = (box.lowest + box.highest) * 0.5f;
        const float radius = std::max(length(box.highest - box.lowest) * 0.5f, 0.05f);
        engine::Camera3D camera{};
        pCamera->aim(camera);
        const float half = engine::toRadians(pCamera->fieldOfView > 0.0f ? pCamera->fieldOfView : 45.0f) * 0.5f;
        const Vector3 out = { std::sin(mYaw) * std::cos(mPitch), std::sin(mPitch), std::cos(mYaw) * std::cos(mPitch) };
        camera.position = middle + out * (radius * room * mZoom / std::sin(half));
        camera.target = middle;
        camera.up = { 0.0f, 1.0f, 0.0f };
        CORE_ASSERT(radius > 0.0f);
        CORE_ASSERT(distance(camera.position, camera.target) > 0.0f);
        pCamera->follow(camera);
    }
}
