#include "objects/Walker.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Tools.h>

#include "objects/Camera.h"
#include "objects/Character.h"
#include "objects/Cue.h"
#include "objects/Model.h"
#include "objects/People.h"
#include "objects/Sprite.h"
#include "objects/Usable.h"
#include "objects/UsualEvents.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float PI = std::numbers::pi_v<float>;
        constexpr float STANDS_BELOW = 0.2f; // Metres a second
        constexpr float TURN_RATE = 12.0f;
        constexpr float STRIDES = 1.2f; // In each metre
        constexpr float STROKES = 0.8f;
        constexpr float WADES_FROM = 0.17f; // Of their height, about half way to their knees
        constexpr float STEP_AIR = 0.12f; // Seconds in the air that are only from walking down a step

        // Whether the player can press something beside it
        [[nodiscard]] bool hasUsable(const GameObject& object)
        {
            const auto isIt = [](const std::unique_ptr<Component>& pComponent)
            {
                const Usable* pUsable = pComponent->getUsable();
                return pUsable != nullptr && pUsable->starts == Usable::Starts::USED;
            };
            CORE_ASSERT(object.getComponents().size() < 1000);
            return std::any_of(object.getComponents().begin(), object.getComponents().end(), isIt);
        }

        float findShare(float rate, float dt)
        {
            CORE_ASSERT(rate > 0.0f && dt >= 0.0f);
            return 1.0f - std::exp(-rate * dt);
        }
    }

    void Walker::visit(Properties& values)
    {
        values("walkSpeed", walkSpeed, { .unit = "m/s", .least = 0.0, .most = 100.0 });
        values("runSpeed", runSpeed, { .help = "While Shift is held, or the stick is pushed in", .unit = "m/s", .least = 0.0, .most = 100.0 });
        values("view", view, { .help = "What the scene's camera does: nothing, goes where they go, looks from behind them, or sees through their eyes", .choices = { "stays", "along", "behind", "eyes" } });
        values("distance", distance, { .help = "How far behind the camera is for someone 1.8 m tall. It's closer to smaller ones.", .unit = "m", .least = 0.5, .most = 100.0, .isUsed = view == View::BEHIND });
        values("listens", isListening, { .help = "To the keyboard, gamepads and fingers. Off, only events move them." });
        values("rocks", rocks, { .help = "Rocks and stretches in place of moves that aren't there" });
        values("deepest", deepest, { .help = "Once they've fallen this far they're back where they started. 0 never does that.", .unit = "m", .least = 0.0, .most = 100000.0 });
    }

    void Walker::connect(Events& events)
    {
        events.tells<Began>("When what they do changes");
        events.tells<Reached>("On landing, and at each footstep when their looks have no marks");
        events.can("jump", [this]() { jump(); });
        events.can<Vector2>("walk", [this](const Vector2& way) { walk(way); }, { .help = "Which way, up to 1 across and 1 back, or 0,0 to stand" });
        events.can<bool>("run", [this](const bool& isRunning) { run(isRunning); }, { .help = "Rather than walk" });
        events.can<float>("dive", [this](const float& up) { dive(up); }, { .help = "While they swim: down with -1, up with 1, or 0 to stay as deep as they are" });
        events.can<std::string>("perform", [this](const std::string& move) { perform(move); }, { .help = "One of their other moves, such as a wave", .suggest = [this]() { return listMoves(); } });
    }

    void Walker::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mFollow, mWay, mPlayerWay, mIsRunning, mPlayerRuns, mWantsJump, mHasJumped, mStepped, mFirst, mOffset, mLevel, mHead, mIsLed, mUp, mPlayerUp);
        snapshot(mDoing, mTold, mPerformed, mPlayed, mHeading, mIsLeft, mFacing, mStride, mStretch);
        snapshot(mJumpedFrom, mJumped, mHighest, mAirTime, mFall, mRoomMove, mHeadInSpace, mHasTurned);
        CORE_ASSERT(std::isfinite(mFacing));
    }

    Walker::Look Walker::findLook() const
    {
        Look look;
        look.pModel = getObject().getInside<Model>();
        look.pSprite = look.pModel == nullptr ? getObject().getInside<Sprite>() : nullptr;
        CORE_ASSERT(look.pModel == nullptr || look.pSprite == nullptr);
        return look;
    }

    Character* Walker::findCharacter() const
    {
        return getObject().get<Character>();
    }

    std::vector<std::string> Walker::listMoves() const
    {
        if (!hasObject())
        {
            return {};
        }
        const Look look = findLook();
        CORE_ASSERT(look.pModel == nullptr || look.pSprite == nullptr);
        return look.pModel != nullptr ? look.pModel->listMoves() : look.pSprite != nullptr ? look.pSprite->listMoves() : std::vector<std::string>();
    }

    void Walker::onStart()
    {
        if (findCharacter() == nullptr)
        {
            engine::logWarning("%s has a Walker and nothing to walk with, so it's been given a Character", getObject().getPath().c_str());
            getObject().add<Character>();
        }
        const Look look = findLook();
        mUsual = look.pModel != nullptr ? look.pModel->move : look.pSprite != nullptr ? look.pSprite->move : std::string();
        mUsualSpeed = look.pModel != nullptr ? look.pModel->moveSpeed : look.pSprite != nullptr ? look.pSprite->moveSpeed : 1.0f;
        mIsLeft = look.pSprite != nullptr && look.pSprite->isFlipped;
        mFirst = getObject().getWorldPosition();
        mScale = getObject().getScale();
        const Camera* pCamera = getWorld().findComponent<Camera>();
        mOffset = pCamera != nullptr ? pCamera->getObject().getWorldPosition() - mFirst : Vector3{};
        mLevel = mFirst.y;
        mFront = look.pModel != nullptr ? 1.0f : -1.0f;
        const Vector3 front = getObject().getForward() * -mFront;
        mFacing = std::atan2(front.x, front.z);
        mFollow.yaw = std::atan2(-front.x, -front.z);
        mFollow.pitch = 0.2f;
        mFollow.reset();
        const std::vector<GameObject*> all = getWorld().list();
        mIsLed = !isListening && std::any_of(all.begin(), all.end(), [](const GameObject* pObject) { return isPlayer(*pObject); });
        const auto isUsed = [](const GameObject* pObject) { return hasUsable(*pObject); };
        mUseButton = mUseButton < 0 && std::any_of(all.begin(), all.end(), isUsed) ? mTouch.addButton({ .label = "Use", .place = { 0.0f, 1.0f } }) : mUseButton;
        mDiveButton = mDiveButton < 0 && getWorld().findComponent<Water>() != nullptr ? mTouch.addButton({ .label = "Dive", .place = { 1.0f, 0.0f } }) : mDiveButton;
        CORE_ASSERT(findCharacter() != nullptr);
        CORE_ASSERT(std::isfinite(mFacing + mOffset.x + mOffset.y + mOffset.z));
    }

    void Walker::perform(const std::string& move)
    {
        mPerformed = move;
        mPlayed.clear(); // So that it starts again when it's the same one
        mTold.clear();
        CORE_ASSERT(mPlayed.empty());
    }

    void Walker::onFixedUpdate(float dt)
    {
        Character* pCharacter = findCharacter();
        CORE_ASSERT(dt > 0.0f);
        if (!CORE_ASSERT(pCharacter != nullptr))
        {
            return;
        }
        measureJump(*pCharacter);
        mAirTime = pCharacter->isOnGround() || pCharacter->isSwimming() ? 0.0f : mAirTime + dt;
        if (deepest > 0.0f && pCharacter->seenFrom != SeenFrom::ABOVE && !pCharacter->isSwimming() && getObject().getWorldPosition().y < mFirst.y - deepest)
        {
            startOver();
            return;
        }
        if (mWantsJump)
        {
            constexpr float DOWN = 0.5f;
            const bool isDrop = pCharacter->seenFrom != SeenFrom::ABOVE && (mWay + mPlayerWay).y > DOWN && pCharacter->dropDown();
            mHasJumped = pCharacter->isOnGround() && !isDrop;
            isDrop ? void() : pCharacter->jump();
            mWantsJump = false;
        }
        const bool isFast = mIsRunning || mPlayerRuns;
        pCharacter->walk((findWay(mWay + mPlayerWay) + mHead) * (isFast ? runSpeed : walkSpeed));
        pCharacter->swim(findUp(*pCharacter) * (isFast ? runSpeed : walkSpeed));
        pCharacter->shift(mRoomMove);
        mRoomMove = {};
    }

    void Walker::startOver()
    {
        Character* pCharacter = findCharacter();
        getObject().setWorldPosition(mFirst);
        pCharacter != nullptr ? pCharacter->launch(-pCharacter->getVelocity()) : void();
        mFollow.reset();
        mAirTime = 0.0f;
        mHighest = 0.0f;
        mIsReturned = true;
        CORE_ASSERT(std::isfinite(mFirst.x + mFirst.y + mFirst.z));
    }

    void Walker::measureJump(const Character& character)
    {
        constexpr float LEAST = 0.1f; // Metres, or it was only a step
        const Vector3 feet = getObject().getWorldPosition();
        CORE_ASSERT(std::isfinite(feet.y));
        if (!character.isOnGround())
        {
            mHighest = character.isSwimming() ? 0.0f : std::max(mHighest, feet.y - mJumpedFrom.y);
            mFall = character.isSwimming() ? 0.0f : std::max(-character.getVelocity().y, 0.0f);
            return;
        }
        if (mAirTime > STEP_AIR)
        {
            tell(Reached{ .mark = "land", .move = mDoing });
        }
        mHasJumped = false;
        if (mHighest > LEAST)
        {
            const Vector3 across = feet - mJumpedFrom;
            mJumped = { length(Vector2{ across.x, across.z }), mHighest };
        }
        mStretch = mFall > 2.0f ? -std::min(mFall * 0.03f, 0.25f) : mStretch;
        mJumpedFrom = feet;
        mHighest = 0.0f;
        mFall = 0.0f;
    }

    Vector3 Walker::findWay(Vector2 way) const
    {
        const Character* pCharacter = findCharacter();
        const float size = length(way);
        const Vector2 wanted = size > 1.0f ? way / size : way;
        CORE_ASSERT(std::isfinite(size));
        CORE_ASSERT(pCharacter != nullptr);
        if (pCharacter->seenFrom != SeenFrom::ANYWHERE)
        {
            return { wanted.x, pCharacter->seenFrom == SeenFrom::ABOVE ? -wanted.y : 0.0f, 0.0f };
        }
        const Camera* pCamera = getWorld().findComponent<Camera>();
        engine::FollowCamera seen = mFollow;
        if (view != View::BEHIND && view != View::EYES && !isInHeadset() && pCamera != nullptr)
        {
            const Vector3 ahead = pCamera->getObject().getForward();
            seen.yaw = std::atan2(-ahead.x, -ahead.z);
        }
        return seen.getWalk(wanted);
    }

    void Walker::onUpdate(float dt)
    {
        const Character* pCharacter = findCharacter();
        CORE_ASSERT(dt >= 0.0f);
        if (!CORE_ASSERT(pCharacter != nullptr))
        {
            return;
        }
        if (isListening)
        {
            readControls(dt);
        }
        else
        {
            mPlayerWay = {};
            mPlayerRuns = false;
            mPlayerUp = 0.0f;
        }
        decide(*pCharacter);
        step(*pCharacter, dt);
        show(*pCharacter, dt);
        if (isListening || !mIsLed)
        {
            moveCamera(dt);
        }
    }

    bool Walker::isFlying(const Character& character) const
    {
        CORE_ASSERT(mAirTime >= 0.0f);
        return !character.isOnGround() && !character.isSwimming() && (mHasJumped || mAirTime > STEP_AIR);
    }

    bool Walker::isWading(const Character& character)
    {
        CORE_ASSERT(character.getHeight() > 0.0f);
        return character.isOnGround() && character.getWaterOverFeet() > character.getHeight() * WADES_FROM;
    }

    float Walker::findSpeed(const Character& character)
    {
        const Vector3 velocity = character.getVelocity();
        const float speed = length(character.seenFrom == SeenFrom::ABOVE || character.isUnder() ? velocity : Vector3{ velocity.x, 0.0f, velocity.z });
        CORE_ASSERT(std::isfinite(speed));
        return speed;
    }

    void Walker::decide(const Character& character)
    {
        const Look look = findLook();
        const float speed = findSpeed(character);
        const bool isUp = isFlying(character);
        const bool isFast = speed > (walkSpeed + runSpeed) * 0.5f;
        const bool isOver = !mPlayed.empty() && ((look.pModel != nullptr && look.pModel->isFinished()) || (look.pSprite != nullptr && look.pSprite->isFinished()));
        if (!mPerformed.empty() && (isUp || speed > STANDS_BELOW || (isOver && mPlayed == mPerformed)))
        {
            mPerformed.clear();
        }
        const std::string walks = isWading(character) ? "wade" : isFast ? "run" : "walk";
        const std::string stays = character.isUnder() && character.isSwimming() ? "dive" : character.isSwimming() ? "swim" : speed <= STANDS_BELOW ? "idle" : walks;
        mDoing = !mPerformed.empty() ? mPerformed : isUp ? (character.getVelocity().y > 0.0f ? "jump" : "fall") : stays;
        if (mDoing != mTold)
        {
            mTold = mDoing;
            tell(Began{ .move = mDoing });
        }
        CORE_ASSERT(!mDoing.empty());
    }

    void Walker::step(const Character& character, float dt)
    {
        const Look look = findLook();
        const float speed = findSpeed(character);
        const bool isWalking = !isFlying(character) && speed > STANDS_BELOW;
        const bool isSeen = (look.pModel != nullptr && look.pModel->isOn()) || (look.pSprite != nullptr && look.pSprite->isOn());
        const std::vector<std::string> marks = !isSeen ? std::vector<std::string>() : look.pModel != nullptr ? look.pModel->listMarks(mPlayed) : look.pSprite->listMarks(mPlayed);
        const bool isMarked = std::any_of(marks.begin(), marks.end(), [](const std::string& mark) { return isSameName(mark, "footstep") || isSameName(mark, "stroke"); });
        CORE_ASSERT(dt >= 0.0f);
        if (!isWalking || isMarked)
        {
            mStepped = 0.5f; // So that the first one comes soon after they set off
            return;
        }
        mStepped += speed * (character.isSwimming() ? STROKES : STRIDES) * dt;
        if (mStepped >= 1.0f)
        {
            mStepped = std::fmod(mStepped, 1.0f);
            tell(Reached{ .mark = character.isSwimming() ? "stroke" : "footstep", .move = mDoing });
        }
        CORE_ASSERT(mStepped < 1.0f);
    }

    void Walker::show(const Character& character, float dt)
    {
        const Look look = findLook();
        const bool isSeen = view != View::EYES && !isInHeadset();
        CORE_ASSERT(dt >= 0.0f);
        if (isSeen == mIsHidden) // Whatever was put there to be off stays so
        {
            mIsHidden = !isSeen;
            look.pModel != nullptr ? look.pModel->setOn(isSeen) : void();
            look.pSprite != nullptr ? look.pSprite->setOn(isSeen) : void();
        }
        if (!isSeen)
        {
            return;
        }
        turn(character.getVelocity(), dt);
        animate(character, dt);
    }

    void Walker::turn(Vector3 way, float dt)
    {
        const SeenFrom seenFrom = findCharacter()->seenFrom;
        const Vector2 flat = seenFrom == SeenFrom::ANYWHERE ? Vector2{ way.x, way.z } : Vector2{ way.x, seenFrom == SeenFrom::ABOVE ? -way.y : 0.0f };
        const bool isGoing = length(flat) > STANDS_BELOW;
        CORE_ASSERT(std::isfinite(flat.x + flat.y));
        if (findLook().pSprite != nullptr)
        {
            const Camera* pCamera = getWorld().findComponent<Camera>();
            const Vector3 right = seenFrom == SeenFrom::ANYWHERE && pCamera != nullptr ? rotate({ 1.0f, 0.0f, 0.0f }, pCamera->getObject().getWorldTurn()) : Vector3{ 1.0f, 0.0f, 0.0f };
            const float across = dot(way, right);
            const bool isUpright = seenFrom == SeenFrom::ABOVE && std::abs(way.y) > std::abs(across);
            mIsLeft = isGoing && std::abs(across) > STANDS_BELOW ? across < 0.0f : mIsLeft;
            const Heading sideways = mIsLeft ? Heading::LEFT : Heading::RIGHT;
            mHeading = !isGoing && mHeading != Heading::ANY ? mHeading : isUpright ? (way.y > 0.0f ? Heading::UP : Heading::DOWN) : sideways;
            return;
        }
        if (isGoing)
        {
            const float turned = std::remainder(std::atan2(flat.x, flat.y) - mFacing, 2.0f * PI);
            mFacing += turned * findShare(TURN_RATE, dt);
        }
        const engine::Quaternion facing = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mFacing + (mFront > 0.0f ? 0.0f : PI));
        const engine::Quaternion lying = engine::fromAxisAngle({ 1.0f, 0.0f, 0.0f }, PI * 0.5f); // Seen from above, the picture is the ground
        getObject().setTurn(seenFrom == SeenFrom::ABOVE ? lying * facing : facing);
    }

    void Walker::animate(const Character& character, float dt)
    {
        const Look look = findLook();
        const float speed = findSpeed(character);
        CORE_ASSERT(dt >= 0.0f);
        const std::vector<std::string> moves = listMoves();
        MoveChoice choice = mPerformed.empty() ? chooseMove(moves, mDoing, mHeading) : MoveChoice{ .name = mPerformed, .isOwn = true, .isFlipped = mIsLeft };
        choice.isFlipped = choice.name.empty() ? mIsLeft : choice.isFlipped;
        const std::string name = choice.name.empty() ? mUsual : choice.name;
        const float own = mDoing == "run" && choice.isOwn ? runSpeed : walkSpeed;
        const bool isPaced = (mDoing == "run" || mDoing == "walk" || mDoing == "wade" || mDoing == "swim" || mDoing == "dive") && own > 0.0f;
        const float pace = mUsualSpeed * (isPaced ? std::clamp(speed / own, 0.3f, 2.5f) : 1.0f);
        if (look.pModel != nullptr)
        {
            look.pModel->moveSpeed = pace;
            name != mPlayed ? look.pModel->play(name, mPerformed.empty()) : void();
        }
        if (look.pSprite != nullptr)
        {
            look.pSprite->isFlipped = choice.isFlipped && !(mHeading == Heading::UP || mHeading == Heading::DOWN);
            look.pSprite->moveSpeed = pace;
            name != mPlayed ? look.pSprite->play(name, mPerformed.empty()) : void();
        }
        mPlayed = name;
        rock(choice.name.empty() && rocks ? speed : 0.0f, isFlying(character) && choice.name.empty() && rocks, dt);
    }

    void Walker::rock(float speed, bool isUp, float dt)
    {
        constexpr float ROCK = 0.06f;
        constexpr float REACH = 0.12f; // In the air
        CORE_ASSERT(speed >= 0.0f && dt >= 0.0f);
        mStride = std::fmod(mStride + speed * STRIDES * dt, 1.0f);
        mStretch = engine::lerp(mStretch, isUp ? REACH : 0.0f, findShare(TURN_RATE, dt));
        const bool isStill = speed <= STANDS_BELOW || isUp;
        const float wave = isStill || !rocks ? 0.0f : std::sin(mStride * 2.0f * PI) * ROCK;
        const float tall = 1.0f + (rocks ? mStretch : 0.0f) + wave;
        CORE_ASSERT(tall > 0.0f);
        const float wide = 1.0f / std::sqrt(tall);
        getObject().setScale({ mScale.x * wide, mScale.y * tall, mScale.z * wide });
    }

    void Walker::onDraw2D()
    {
        if (isListening)
        {
            mTouch.draw();
        }
    }
}
