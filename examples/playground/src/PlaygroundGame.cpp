#include "PlaygroundGame.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <engine/Conversions.h>
#include <engine/Tools.h>

#include "Sounds.h"
#include "core/Assert.h"

using engine::LevelObject;
using engine::toCyclone;
using engine::toEngine;
using engine::Vector3;

namespace
{
    constexpr float BALL_RADIUS = 0.16f;
    constexpr float BALL_SPEED = 16.0f;
    constexpr cyclone::real BALL_MASS = 3;
    constexpr float BLAST_REACH = 4.5f;
    constexpr float BLAST_SPEED = 11.0f;
    constexpr float KNOCK_SPEED = 2.0f; // Anything slower makes no sound
    constexpr float KNOCK_GAP = 0.07f;
    constexpr float FUSE_SPEED = 4.0f; // A bomb hit harder than this goes off
    constexpr float FELL_OUT = -15.0f;
    constexpr Vector3 FLAMES = { 0.0f, 0.4f, 0.0f }; // Above the middle of a fire
    constexpr float BESIDE = 0.25f;

    constexpr float ease(float t) { return t * t * (3.0f - 2.0f * t); }
}

PlaygroundGame::PlaygroundGame(const engine::GameConfig& config, const core::Config& settings) : engine::Game(config), mSettings(settings)
{
    mJumpButton = mTouchControls.addButton({ .label = "Jump", .size = 1.3f });
    mThrowButton = mTouchControls.addButton({ .label = "Throw", .place = { 1.4f, 0.0f }, .color = engine::ORANGE });
    mGizmoButton = mTouchControls.addButton({ .label = "Gizmos", .corner = engine::TouchControls::Corner::TOP_RIGHT, .size = 0.8f });
    CORE_ASSERT(mJumpButton != mThrowButton);
    CORE_ASSERT(mThrowButton != mGizmoButton);
}

void PlaygroundGame::onInit()
{
    if (!mLighting.init(getQuality().shadowMapSize) || !mSky.init())
    {
        engine::logWarning("Couldn't set up the lighting, so the scene will look plain");
    }
    mLighting.shadowExtent = 26.0f;
    mLighting.shadowSharpness = 0.0f;
    mSky.ground = { 118, 138, 98, 255 };
    getAudio().getField().setTracing(engine::EchoTracing::GRAPHICS_CARD); // The processor does it where it can't
    CORE_ASSERT(mLighting.shadowExtent > 0.0f);

    addSounds(getAudio());
    mSounds.load(mSettings, "assets");
    mEffects.load(mSettings);
    mEffects.setFloor(
        [this](Vector3 place)
        {
            const cyclone::WorldHit hit = mWorld.castRay(toCyclone(place + Vector3{ 0.0f, 0.2f, 0.0f }), cyclone::Vector3(0, -1, 0), 30, mPlayer.getOthers());
            return hit.isHit() ? (float)hit.point.y : -1.0e9f;
        });
    mPlayer.load();
    mBallMesh = engine::Mesh::makeSphere(BALL_RADIUS, 12, 16);
    bindControls();
    addHud();
    startLevel();
    CORE_ASSERT(mBallMesh.isLoaded());
}

void PlaygroundGame::onShutdown()
{
    leaveLevel();
    mLevel.unload();
    mEffects.unload();
    mSky.unload();
    mLighting.unload();
}

void PlaygroundGame::bindControls()
{
    using engine::Key;
    using engine::PadButton;
    mBindings.bind("jump", { Key::SPACE }, { PadButton::FACE_DOWN });
    mBindings.bind("throw", { Key::F }, { PadButton::RIGHT_BUMPER });
    mBindings.bind("run", { Key::LEFT_SHIFT }, { PadButton::LEFT_STICK });
    mBindings.bind("wave", { Key::E }, { PadButton::LEFT_BUMPER });
    mBindings.bind("crouch", { Key::C }, { PadButton::FACE_RIGHT });
    mBindings.bind("view", { Key::V }, { PadButton::FACE_LEFT });
    mBindings.bind("gizmos", { Key::G }, { PadButton::FACE_UP });
    mBindings.bind("again", { Key::R }, { PadButton::BACK });
    CORE_ASSERT(!mBindings.getKeys("jump").empty());
    CORE_ASSERT(!mBindings.getPadButtons("again").empty());
}

void PlaygroundGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    const ui::Id tag = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mHud.setAnchor(tag, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    const ui::Id row = mHud.addRow(tag);
    mHud.addText(row, "Coins");
    mHud.addSpace(row, 40.0f, 1.0f);
    mCoinText = mHud.addText(row, "0", "heading");
    mCoinBar = mHud.addBar(tag, 0.0f);
    mHelp = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "panel");
    mHud.addText(mHelp, "Click to look around, WASD to walk, Space to jump, Shift to run, C to crouch, E to wave, F to throw, V for the view, G for gizmos",
                 "hint");
    mHud.setAnchor(mHelp, ui::Anchor::BOTTOM_LEFT, { 20.0f, 20.0f });
    mHud.setUsesKeys(false);
    CORE_ASSERT(mCoinText != ui::ROOT);
    CORE_ASSERT(mCoinBar != ui::ROOT);
}

void PlaygroundGame::leaveLevel()
{
    for (const engine::SoundHandle fire : mFires)
    {
        getAudio().getField().stop(fire);
    }
    for (const Mover& mover : mMovers)
    {
        getAudio().getField().stop(mover.sound);
    }
    mFires.clear();
    mFlickers.clear();
    mMovers.clear();
    mCoins.clear();
    mBombs.clear();
    mLit.clear();
    mEffects.clear();
    mPlayer.removeFrom(mWorld);
    mLevel.leave(getAudio().getField().getSpace());
    mLevel.removeFrom(mWorld);
    for (Ball& ball : mBalls)
    {
        mWorld.removeCollider(ball.collider);
        std::erase(mWorld.bodies, &ball.body);
        ball.isInPlay = false;
    }
    mWorld.clearCoherence();
    CORE_ASSERT(mWorld.colliders.empty());
    CORE_ASSERT(mWorld.bodies.empty());
}

void PlaygroundGame::startLevel()
{
    leaveLevel();
    if (!mLevel.load("assets/playground.glb"))
    {
        engine::logWarning("Couldn't load the level");
        return;
    }
    mLevel.addTo(mWorld);
    mLighting.blockers.clear();
    mLevel.addTo(mLighting.blockers);
    mLevel.addTo(getAudio().getField().getSpace());
    mPlayer.addTo(mWorld);
    startBalls();
    mLevel.setUpLights(mLighting);
    const LevelObject* pStart = mLevel.find("start");
    CORE_ASSERT(pStart != nullptr);
    mPlayer.start(pStart != nullptr ? pStart->getPosition() : Vector3{ 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, -1.0f });
    startMovers();
    for (const LevelObject* pFire : mLevel.findKind("fire"))
    {
        mEffects.start("fire", pFire->getPosition());
        mEffects.start("smoke", pFire->getPosition() + Vector3{ 0.0f, 0.7f, 0.0f });
        mFires.push_back(mSounds.startAt("fire", pFire->getPosition() + FLAMES));
    }
    for (const engine::Light& light : mLevel.getLights())
    {
        const std::span<const LevelObject> objects = mLevel.getObjects();
        mFlickers.push_back(std::any_of(objects.begin(), objects.end(),
                                        [&light](const LevelObject& object)
                                        { return object.getFlag("flickers", false) && distance(object.getStart(), light.position) < 0.01f; }));
    }
    mCoins = mLevel.findKind("coin");
    mBombs = mLevel.findKind("bomb");
    mLit.reserve(mBombs.size());
    mCoinsInAll = (int)mCoins.size();
    CORE_ASSERT(mFlickers.size() == mLevel.getLights().size());
    mCoinsFound = 0;
}

void PlaygroundGame::startMovers()
{
    for (LevelObject& object : mLevel.getObjects())
    {
        if (object.pBody == nullptr || object.pBody->hasFiniteMass())
        {
            continue;
        }
        Mover mover;
        CORE_ASSERT(object.getFlag("moves", false));
        mover.pObject = &object;
        mover.travel = object.getVector("to", {});
        mover.seconds = std::max(object.getNumber("seconds", 2.0f), 0.1f);
        mover.wait = std::max(object.getNumber("wait", 0.0f), 0.0f);
        mover.isWanted = object.kind != "door";
        if (object.has("sound"))
        {
            mover.sound = mSounds.startAt(object.getText("sound", ""), object.getPosition());
        }
        mMovers.push_back(mover);
    }
    CORE_ASSERT(!mMovers.empty());
}

void PlaygroundGame::startBalls()
{
    for (Ball& ball : mBalls)
    {
        ball.collider.radius = (cyclone::real)BALL_RADIUS;
        ball.collider.pBody = &ball.body;
        ball.body.setMass(BALL_MASS);
        const cyclone::real inertia = (cyclone::real)0.4 * BALL_MASS * ball.collider.radius * ball.collider.radius;
        cyclone::Matrix3 tensor;
        tensor.setDiagonal(inertia, inertia, inertia);
        ball.body.setInertiaTensor(tensor);
        ball.body.setAngularDamping((cyclone::real)0.6);
        CORE_ASSERT(!ball.isInPlay);
    }
    mNextBall = 0;
    CORE_ASSERT(mBalls.front().body.hasFiniteMass());
}

void PlaygroundGame::throwBall()
{
    // The oldest is thrown again once they've all been
    Ball& ball = mBalls[mNextBall];
    mNextBall = (mNextBall + 1) % mBalls.size();
    Vector3 from = mPlayer.getMiddle() + Vector3{ 0.0f, 0.45f, 0.0f };
    Vector3 way = normalize(mPlayer.getForward() + Vector3{ 0.0f, 0.22f, 0.0f });
    if (getHeadset().isShown())
    {
        const engine::Pose aim = getHeadset().getHand(engine::Hand::RIGHT).aim;
        from = aim.position;
        way = rotate({ 0.0f, 0.0f, -1.0f }, aim.orientation);
        getHeadset().rumble(engine::Hand::RIGHT, 0.5f, 0.05f);
    }
    CORE_ASSERT(length(way) > 0.5f);
    const Vector3 start = from + way * 0.6f;
    ball.body.setPosition(toCyclone(start));
    ball.body.setLinearVelocity(toCyclone(way * BALL_SPEED));
    ball.body.setAngularVelocity(cyclone::Vector3(0, 0, 0));
    ball.body.setAwake();
    ball.last = start;
    ball.next = start;
    if (!ball.isInPlay)
    {
        mWorld.bodies.push_back(&ball.body);
        mWorld.colliders.push_back(&ball.collider);
        ball.isInPlay = true;
    }
    mSounds.playAt("throw", start);
    CORE_ASSERT(mNextBall < mBalls.size());
}

void PlaygroundGame::moveMovers(float dt)
{
    CORE_ASSERT(dt > 0.0f);
    for (Mover& mover : mMovers)
    {
        LevelObject& object = *mover.pObject;
        const engine::Quaternion turn = engine::Level::getStartTurn(object);
        if (object.kind == "spinner")
        {
            mover.time = std::fmod(mover.time + dt / mover.seconds, 1.0f);
            const engine::Quaternion spin = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mover.time * 2.0f * std::numbers::pi_v<float>);
            mLevel.carry(object, object.getStart(), turn * spin, dt);
            continue;
        }
        float share = 0.0f;
        if (object.kind == "door")
        {
            mover.time = std::clamp(mover.time + (mover.isWanted ? dt : -dt) / mover.seconds, 0.0f, 1.0f);
            share = ease(mover.time);
        }
        else
        {
            // There, a wait, back again and another wait
            const float leg = mover.seconds + mover.wait;
            mover.time = std::fmod(mover.time + dt, leg * 2.0f);
            const float there = std::min(std::fmod(mover.time, leg) / mover.seconds, 1.0f);
            share = ease(mover.time < leg ? there : 1.0f - there);
        }
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        mLevel.carry(object, object.getStart() + mover.travel * share, turn, dt);
    }
}

void PlaygroundGame::onFixedUpdate(double dt)
{
    CORE_ASSERT(dt > 0.0);
    if (mMovers.empty())
    {
        return;
    }
    moveMovers((float)dt);
    mPlayer.step(mWorld, (float)dt);
    mWorld.runPhysics((cyclone::real)dt);
    mLevel.afterStep();
    for (Ball& ball : mBalls)
    {
        ball.last = ball.next;
        ball.next = toEngine(ball.body.getPosition());
    }
    mSinceKnock += (float)dt;
    meetTriggers();
    hearKnocks();
    lightFuses();
    if (mPlayer.hasLanded())
    {
        mSounds.playAt("land", mPlayer.getFeet());
        mEffects.play("dust", mPlayer.getFeet(), { 0.0f, 1.0f, 0.0f }, std::clamp(mPlayer.getFallSpeed() / 8.0f, 0.5f, 1.5f));
    }
    CORE_ASSERT(mWorld.bodies.size() <= mWorld.colliders.size());
}

void PlaygroundGame::meetTriggers()
{
    for (const cyclone::TriggerTouch& touch : mWorld.getEntered())
    {
        enterTrigger(touch);
    }
    // Open for as long as anything's there, whoever came first
    for (Mover& mover : mMovers)
    {
        CORE_ASSERT(mover.pObject != nullptr);
        if (mover.pObject->kind != "door")
        {
            continue;
        }
        const bool wasWanted = mover.isWanted;
        const std::span<const cyclone::TriggerTouch> inside = mWorld.getInside();
        mover.isWanted = std::any_of(inside.begin(), inside.end(),
                                     [this, &mover](const cyclone::TriggerTouch& touch)
                                     {
                                         const LevelObject* pArea = mLevel.findOwner(*touch.pTrigger);
                                         return pArea != nullptr && pArea->getText("opens", "") == mover.pObject->name &&
                                                touch.pOther->pBody != mover.pObject->pBody.get();
                                     });
        if (mover.isWanted != wasWanted)
        {
            mSounds.playAt("door", findNearSide(mover.pObject->getPosition() + Vector3{ 0.0f, 1.2f, 0.0f }));
        }
        CORE_ASSERT(mover.time >= 0.0f && mover.time <= 1.0f);
    }
}

void PlaygroundGame::enterTrigger(const cyclone::TriggerTouch& touch)
{
    if (!CORE_ASSERT(touch.pTrigger != nullptr && touch.pOther != nullptr))
    {
        return;
    }
    LevelObject* pArea = mLevel.findOwner(*touch.pTrigger);
    const bool isPlayer = touch.pOther->pBody == &mPlayer.getCharacter().getBody();
    if (pArea == nullptr)
    {
        return;
    }
    if (pArea->kind == "coin" && isPlayer && std::erase(mCoins, pArea) > 0)
    {
        pArea->isHidden = true;
        mCoinsFound++;
        mEffects.play("pickup", pArea->getPosition());
        mSounds.playAt("coin", pArea->getPosition());
    }
    else if (pArea->kind == "jump_pad")
    {
        const float up = pArea->getNumber("up", 10.0f);
        if (isPlayer)
        {
            mPlayer.launch({ 0.0f, up, 0.0f });
        }
        else if (touch.pOther->pBody != nullptr && touch.pOther->pBody->hasFiniteMass())
        {
            touch.pOther->pBody->setLinearVelocity(touch.pOther->pBody->getLinearVelocity() + cyclone::Vector3(0, (cyclone::real)up, 0));
        }
        mSounds.playAt("spring", pArea->getPosition());
        mEffects.play("ring", pArea->getPosition());
    }
    CORE_ASSERT(mCoinsFound <= mCoinsInAll);
}

void PlaygroundGame::hearKnocks()
{
    for (unsigned i = 0; i < mWorld.getContactCount(); i++)
    {
        const cyclone::Contact& contact = mWorld.getContacts()[i];
        const float speed = (float)contact.speed;
        if (speed < KNOCK_SPEED)
        {
            continue;
        }
        const Vector3 place = toEngine(contact.point);
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        for (LevelObject* pBomb : mBombs)
        {
            const bool isHit = contact.body[0] == pBomb->pBody.get() || contact.body[1] == pBomb->pBody.get();
            if (isHit && speed > FUSE_SPEED && std::find(mLit.begin(), mLit.end(), pBomb) == mLit.end())
            {
                mLit.push_back(pBomb);
            }
        }
        if (mSinceKnock > KNOCK_GAP)
        {
            mSinceKnock = 0.0f;
            mSounds.playAt("knock", findNearSide(place));
            if (speed > KNOCK_SPEED * 3.0f)
            {
                mEffects.play("sparks", place, toEngine(contact.normal), 0.7f);
            }
        }
    }
    CORE_ASSERT(mLit.size() <= mBombs.size());
}

void PlaygroundGame::lightFuses()
{
    // One a step, so a row of them goes off one after another
    if (mLit.empty())
    {
        return;
    }
    LevelObject* pBomb = mLit.front();
    CORE_ASSERT(pBomb != nullptr && !pBomb->isHidden);
    mLit.erase(mLit.begin());
    std::erase(mBombs, pBomb);
    CORE_ASSERT(pBomb->pBody != nullptr && pBomb->pCollider != nullptr);
    const Vector3 place = toEngine(pBomb->pBody->getPosition());
    mWorld.removeCollider(*pBomb->pCollider);
    std::erase(mWorld.bodies, pBomb->pBody.get());
    pBomb->isHidden = true;
    explode(place);
}

void PlaygroundGame::explode(Vector3 place)
{
    CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
    mEffects.play("explosion", place);
    mSounds.playAt("boom", place);
    std::array<cyclone::Collider*, 64> found{};
    const int count = mWorld.findInSphere(toCyclone(place), (cyclone::real)BLAST_REACH, found);
    CORE_ASSERT(count >= 0 && (std::size_t)count <= found.size());
    for (int i = 0; i < count; i++)
    {
        cyclone::RigidBody* pBody = found[(std::size_t)i]->pBody;
        if (pBody == nullptr || !pBody->hasFiniteMass())
        {
            continue;
        }
        const Vector3 away = toEngine(pBody->getPosition()) - place + Vector3{ 0.0f, 0.6f, 0.0f };
        const float share = std::clamp(1.2f - length(away) / BLAST_REACH, 0.1f, 1.0f);
        pBody->setLinearVelocity(pBody->getLinearVelocity() + toCyclone(normalize(away) * (BLAST_SPEED * share)));
        pBody->setAngularVelocity(pBody->getAngularVelocity() + toCyclone(cross(away, { 1.0f, 0.0f, 0.5f }) * (4.0f * share)));
        for (LevelObject* pBomb : mBombs)
        {
            if (pBomb->pBody.get() == pBody && std::find(mLit.begin(), mLit.end(), pBomb) == mLit.end())
            {
                mLit.push_back(pBomb);
            }
        }
    }
    const Vector3 toPlayer = mPlayer.getMiddle() - place;
    const float near = std::clamp(1.0f - length(toPlayer) / (BLAST_REACH * 1.3f), 0.0f, 1.0f);
    if (near > 0.0f)
    {
        mPlayer.launch(normalize(toPlayer + Vector3{ 0.0f, 0.8f, 0.0f }) * (BLAST_SPEED * near));
    }
    mPlayer.shake(std::clamp(1.2f - length(toPlayer) / 25.0f, 0.0f, 1.0f));
}

void PlaygroundGame::onUpdate(double frameDt, double alpha)
{
    CORE_ASSERT(frameDt >= 0.0);
    const float dt = (float)frameDt;
    mTime += dt;
    mPlayer.want(readControls(dt));
    useButtons();
    mLevel.update((float)alpha);
    mPlayer.update(getCamera(), getHeadset(), mWorld, dt, (float)alpha);
    mAlpha = (float)alpha;
    if (mPlayer.takeFootstep())
    {
        mSounds.playAt("step", mPlayer.getFeet());
    }
    if (mPlayer.getFeet().y < FELL_OUT)
    {
        startLevel();
    }
    spinCoins();
    mEffects.update(dt);
    mSounds.update(dt);
    updateSounds();
    updateHud(dt);
    showGizmos();
    CORE_ASSERT(mLighting.lights.size() == mLevel.getLights().size());
}

void PlaygroundGame::spinCoins()
{
    const engine::Quaternion turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, mTime * 2.5f);
    for (LevelObject* pCoin : mCoins)
    {
        CORE_ASSERT(pCoin != nullptr);
        const Vector3 bob = { 0.0f, std::sin(mTime * 2.0f + pCoin->getStart().x) * 0.06f, 0.0f };
        pCoin->setPlace(engine::makeRotation(turn) * engine::makeTranslation(pCoin->getStart() + bob));
    }
}

Vector3 PlaygroundGame::findNearSide(Vector3 place)
{
    const Vector3 ears = getHeadset().isShown() ? getHeadset().getHead().position : getCamera().position;
    const Vector3 way = ears - place;
    CORE_ASSERT(std::isfinite(way.x + way.y + way.z));
    return length(way) > BESIDE ? place + normalize(way) * BESIDE : place;
}

void PlaygroundGame::updateSounds()
{
    engine::SoundField& field = getAudio().getField();
    CORE_ASSERT(mFlickers.size() == mLevel.getLights().size());
    for (const Mover& mover : mMovers)
    {
        field.move(mover.sound, findNearSide(mover.pObject->getPosition() + Vector3{ 0.0f, mover.pObject->box.highest.y + 0.2f, 0.0f }));
        const bool isMoving = std::fmod(mover.time, mover.seconds + mover.wait) < mover.seconds;
        field.setVolume(mover.sound, isMoving ? 1.0f : 0.0f);
    }
    // Fires flicker, each in its own time
    for (std::size_t i = 0; i < mLighting.lights.size() && i < mLevel.getLights().size(); i++)
    {
        const engine::Light& light = mLevel.getLights()[i];
        const float t = mTime * 9.0f + (float)i * 5.0f;
        mLighting.lights[i].intensity = light.intensity * (mFlickers[i] ? 0.88f + 0.08f * std::sin(t) + 0.06f * std::sin(t * 2.7f) : 1.0f);
        CORE_ASSERT(mLighting.lights[i].intensity >= 0.0f);
    }
}
