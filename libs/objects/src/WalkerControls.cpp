#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/Bindings.h>
#include <engine/Camera.h>
#include <engine/Conversions.h>
#include <engine/Headset.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/Touch.h>

#include "objects/Camera.h"
#include "objects/Character.h"
#include "objects/Walker.h"
#include "objects/World.h"

// How a Walker is told what to do, and where it's seen from
namespace objects
{
    using engine::Key;
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float DEADZONE = 0.2f;
        constexpr float MOUSE_TURN = 0.0028f; // Radians a pixel
        constexpr float TOUCH_TURN = 0.006f;
        constexpr float STICK_TURN = 2.8f; // Radians a second
        constexpr float USUAL_HEIGHT = 1.8f;
        constexpr float EYES = 0.92f; // Of how tall they are
        constexpr float FULL_PUSH = 0.95f;
        constexpr Vector3 UP = { 0.0f, 1.0f, 0.0f };

        float readPair(Key more, Key alsoMore, Key less, Key alsoLess)
        {
            CORE_ASSERT(more != less);
            const bool isMore = engine::isKeyDown(more) || engine::isKeyDown(alsoMore);
            const bool isLess = engine::isKeyDown(less) || engine::isKeyDown(alsoLess);
            return (isMore ? 1.0f : 0.0f) - (isLess ? 1.0f : 0.0f);
        }

        // Those the game's settings don't have
        void bindUsual(engine::Bindings& bindings)
        {
            const std::vector<std::string> actions = bindings.getActions();
            const auto isMissing = [&actions](const char* pAction) { return std::find(actions.begin(), actions.end(), pAction) == actions.end(); };
            if (isMissing("jump"))
            {
                bindings.bind("jump", { Key::SPACE }, { engine::PadButton::FACE_DOWN });
            }
            if (isMissing("run"))
            {
                bindings.bind("run", { Key::LEFT_SHIFT }, { engine::PadButton::LEFT_STICK });
            }
            if (isMissing("dive"))
            {
                bindings.bind("dive", { Key::LEFT_CONTROL, Key::C }, { engine::PadButton::FACE_RIGHT });
            }
            CORE_ASSERT(bindings.getActions().size() >= actions.size());
        }
    }

    Walker::Walker()
    {
        mJumpButton = mTouch.addButton({ .label = "Jump", .size = 1.3f });
        CORE_ASSERT(mJumpButton >= 0);
    }

    bool Walker::isInHeadset() const
    {
        const engine::Headset* pHeadset = getWorld().getServices().pHeadset;
        return pHeadset != nullptr && pHeadset->isShown();
    }

    Vector2 Walker::readPads(float dt)
    {
        const engine::InputSystem& input = *getWorld().getServices().pInput;
        const int pad = input.getFirstGamepad();
        CORE_ASSERT(dt >= 0.0f);
        if (pad < 0)
        {
            return {};
        }
        CORE_ASSERT(pad < engine::InputSystem::NUM_PADS);
        if (!isInHeadset())
        {
            mFollow.look(input.getStick(pad, engine::Stick::RIGHT, DEADZONE) * (STICK_TURN * dt));
        }
        return input.getStick(pad, engine::Stick::LEFT, DEADZONE);
    }

    void Walker::readControls(float dt)
    {
        const Services& services = getWorld().getServices();
        if (services.pInput == nullptr || services.pBindings == nullptr)
        {
            return;
        }
        const bool canLook = (view == View::BEHIND || view == View::EYES) && !isInHeadset();
        CORE_ASSERT(dt >= 0.0f);
        if (canLook && engine::isMousePressed(engine::MouseButton::LEFT) && !mTouch.isVisible())
        {
            engine::lockMouse(true);
        }
        if (engine::isMouseLocked() && (!canLook || engine::isKeyPressed(Key::ESCAPE)))
        {
            engine::lockMouse(false);
        }
        engine::Bindings& bindings = *services.pBindings;
        bindUsual(bindings);
        mTouch.update();
        bindings.setHeld("jump", mTouch.isDown(mJumpButton));
        mDiveButton >= 0 ? bindings.setHeld("dive", mTouch.isDown(mDiveButton)) : void();
        mUseButton >= 0 ? bindings.setHeld("use", mTouch.isDown(mUseButton)) : void();
        if (canLook)
        {
            mFollow.look((engine::isMouseLocked() ? engine::getMouseMovement() * MOUSE_TURN : Vector2{}) + engine::touch().drag() * TOUCH_TURN);
        }
        mPlayerWay = Vector2{ readPair(Key::D, Key::RIGHT, Key::A, Key::LEFT), readPair(Key::S, Key::DOWN, Key::W, Key::UP) } + mTouch.getStick() + readPads(dt);
        if (isInHeadset())
        {
            // Towards where they look, rather than where their space faces
            const float turned = engine::getYaw(services.pHeadset->getHead()) - services.pHeadset->getSpace().yaw;
            const Vector2 way = mPlayerWay;
            mPlayerWay = { way.x * std::cos(turned) + way.y * std::sin(turned), way.y * std::cos(turned) - way.x * std::sin(turned) };
        }
        mPlayerRuns = bindings.isDown(*services.pInput, "run") || length(mTouch.getStick()) > FULL_PUSH;
        mWantsJump = mWantsJump || bindings.isPressed(*services.pInput, "jump");
        mPlayerUp = (bindings.isDown(*services.pInput, "jump") ? 1.0f : 0.0f) - (bindings.isDown(*services.pInput, "dive") ? 1.0f : 0.0f);
        CORE_ASSERT(std::isfinite(mPlayerWay.x + mPlayerWay.y));
    }

    float Walker::findUp(const Character& character) const
    {
        const float asked = mUp + mPlayerUp;
        const bool isLooking = view == View::BEHIND || view == View::EYES || isInHeadset();
        CORE_ASSERT(std::isfinite(asked));
        if (!character.isUnder() || !isLooking) // At the top they'd dive each time they look down
        {
            return std::clamp(asked, -1.0f, 1.0f);
        }
        const float ahead = std::clamp(-mPlayerWay.y, -1.0f, 1.0f);
        const float looks = isInHeadset() ? rotate({ 0.0f, 0.0f, -1.0f }, getWorld().getServices().pHeadset->getHead().orientation).y : mFollow.getForward().y;
        CORE_ASSERT(std::abs(looks) < 1.01f);
        return std::clamp(asked + ahead * looks, -1.0f, 1.0f);
    }

    void Walker::moveCamera(float dt)
    {
        constexpr float CATCHES_UP = 10.0f;
        const Services& services = getWorld().getServices();
        const Character& character = *findCharacter();
        Camera* pCamera = getWorld().findComponent<Camera>();
        const Vector3 feet = getObject().getWorldPosition();
        const bool isSnapping = std::exchange(mIsReturned, false);
        CORE_ASSERT(dt >= 0.0f);
        if (pCamera == nullptr || (view == View::STAYS && !isInHeadset()))
        {
            return;
        }
        if (view == View::ALONG && !isInHeadset())
        {
            constexpr float JUMP_ROOM = 2.5f; // Metres that they can go up before the camera does
            GameObject& seen = pCamera->getObject();
            const bool isJumping = character.seenFrom != SeenFrom::ABOVE && !character.isOnGround() && !character.isUnder() && !isSnapping;
            mLevel = isJumping ? std::clamp(mLevel, feet.y - JUMP_ROOM, feet.y) : feet.y;
            const float share = isSnapping ? 1.0f : 1.0f - std::exp(-CATCHES_UP * dt);
            seen.setWorldPosition(lerp(seen.getWorldPosition(), Vector3{ feet.x, mLevel, feet.z } + mOffset, share));
            return;
        }
        engine::Camera3D camera{ feet, feet + mFollow.getForward(), UP, 60.0f, engine::Projection::PERSPECTIVE };
        if (isInHeadset())
        {
            moveHeadset(camera, *services.pHeadset);
        }
        else
        {
            const float size = character.getHeight() / USUAL_HEIGHT;
            mWasInHeadset = false;
            mFollow.distance = view == View::EYES ? 0.0f : distance * size;
            mFollow.shoulder = 0.4f * size;
            // Steps are smoothed, but in the air and in water their eyes would come loose from their head
            mFollow.smoothing = view == View::EYES && !character.isOnGround() ? std::max(mFollow.smoothing - dt * 0.5f, 0.0f) : engine::FollowCamera().smoothing;
            mFollow.update(camera, feet + UP * (character.getHeight() * EYES), dt, getWorld().getPhysics(), { .pIgnore = character.getRigidBody() });
        }
        pCamera->follow(camera);
        CORE_ASSERT(std::isfinite(camera.position.x + camera.position.y + camera.position.z));
    }

    void Walker::moveHeadset(engine::Camera3D& camera, const engine::Headset& headset)
    {
        constexpr float TURN = 30.0f; // Degrees in each step, which is easier on the stomach than turning smoothly
        constexpr float TURN_AT = 0.7f;
        constexpr float TURN_AGAIN_AT = 0.4f;
        CORE_ASSERT(headset.isShown());
        const float stick = headset.getHand(engine::Hand::RIGHT).stick.x;
        mHasTurned = mHasTurned && std::abs(stick) >= TURN_AGAIN_AT;
        if (std::abs(stick) > TURN_AT && !mHasTurned)
        {
            const float turned = engine::toRadians(stick > 0.0f ? -TURN : TURN);
            mFollow.yaw += turned;
            mHeadInSpace = rotate(mHeadInSpace, engine::fromAxisAngle(UP, turned));
            mHasTurned = true;
        }
        if (!mWasInHeadset)
        {
            mFollow.yaw -= engine::getYaw(headset.getHeadInSpace()); // Wherever they happen to be facing in their room is forward
        }
        const engine::Quaternion yaw = engine::fromAxisAngle(UP, mFollow.yaw);
        const Vector3 whole = rotate(headset.getHeadInSpace().position, yaw);
        const Vector3 head = { whole.x, 0.0f, whole.z };
        if (!mWasInHeadset || headset.wasRecentred())
        {
            mHeadInSpace = head;
            mWasInHeadset = true;
        }
        mRoomMove += head - mHeadInSpace;
        mHeadInSpace = head;
        // Where they've yet to be moved to shows at once, so the view never lags behind their head
        camera.position = getObject().getWorldPosition() + mRoomMove - mHeadInSpace;
        camera.target = camera.position + rotate({ 0.0f, 0.0f, -1.0f }, yaw);
        camera.up = UP;
        CORE_ASSERT(std::isfinite(mRoomMove.x + mRoomMove.z));
    }
}
