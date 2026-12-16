#include "PlayScene.h"

#include <algorithm>

#include <engine/Conversions.h>
#include <engine/Draw3D.h>
#include <engine/Headset.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>
#include <engine/Touch.h>
#include <engine/Transform.h>

#include "core/Assert.h"

using engine::Color;
using engine::Matrix;
using engine::Quaternion;
using engine::randomInt;
using engine::toCyclone;
using engine::toEngine;
using engine::Vector3;

namespace
{
    constexpr cyclone::real LANDING_SPEED = 2; // A change of speed bigger than this in one step makes a sound
    constexpr std::size_t MAX_BOXES = 250;
}

PlayScene::PlayScene(Session& session) : mSession(session), mHud(session.theme)
{
    using Corner = engine::TouchControls::Corner;
    mDropButton = mTouchControls.addButton({ .label = "Drop", .size = 1.3f, .color = engine::ORANGE });
    mResetButton = mTouchControls.addButton({ .label = "Reset", .place = { 1.4f, 0.0f } });
    mPauseButton = mTouchControls.addButton({ .label = "II", .corner = Corner::TOP_RIGHT, .size = 0.8f });
    CORE_ASSERT(mDropButton != mResetButton);
    CORE_ASSERT(mResetButton != mPauseButton);
}

void PlayScene::onLoad()
{
    mBoxes.reserve(MAX_BOXES);
    mWorld.bodies.reserve(MAX_BOXES);
    mWorld.colliders.reserve(MAX_BOXES + 1);
    addHud();
}

void PlayScene::addHud()
{
    const engine::Bindings& bindings = mSession.bindings;
    const ui::Id tag = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "hud");
    mHud.setAnchor(tag, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    const ui::Id row = mHud.addRow(tag);
    mHud.addText(row, "Boxes");
    mHud.addSpace(row, 0.0f, 1.0f);
    mCount = mHud.addText(row, "0", "heading");
    mRoom = mHud.addBar(tag, 0.0f);
    mDetails = mHud.addText(tag, "", "hint");

    const ui::Id buttons = mHud.addRow(ui::ROOT);
    mHud.setAnchor(buttons, ui::Anchor::BOTTOM_RIGHT, { 20.0f, 20.0f });
    mDrop = mHud.addButton(buttons, "Drop box", "primary");
    mReset = mHud.addButton(buttons, "Reset", "hud_button");
    mHelp = mHud.addText(ui::ROOT, engine::format("Right mouse + WASD to fly, %s to pause", bindings.getKeyLabel("pause").c_str()), "hint");
    mHud.setAnchor(mHelp, ui::Anchor::BOTTOM_LEFT, { 24.0f, 24.0f });
    mHud.setUsesKeys(false); // They fly the camera
    mHud.setSound(mDrop, "none"); // Dropping a box makes its own
    mHud.setSounds(&mSession.sounds);
    CORE_ASSERT(mDrop != ui::ROOT);
    CORE_ASSERT(mRoom != ui::ROOT);
}

void PlayScene::nameButtons()
{
    const engine::Bindings& bindings = mSession.bindings;
    CORE_ASSERT(mDrop != ui::ROOT);
    CORE_ASSERT(mReset != ui::ROOT);
    // A headset has no keyboard to mention
    const bool hasKeys = !getHeadset().isShown();
    mHud.setText(mDrop, hasKeys ? engine::format("Drop box (%s)", bindings.getKeyLabel("drop").c_str()).c_str() : "Drop box");
    mHud.setText(mReset, hasKeys ? engine::format("Reset (%s)", bindings.getKeyLabel("reset").c_str()).c_str() : "Reset");
}

void PlayScene::updateHud(float dt)
{
    CORE_ASSERT(mWorld.getAwakeCount() <= mBoxes.size());
    CORE_ASSERT(mSession.gamesStarted > 0);
    mHud.setText(mCount, engine::format("%d", (int)mBoxes.size()).c_str());
    mHud.setValue(mRoom, (float)mBoxes.size() / (float)MAX_BOXES);
    mHud.setText(mDetails, engine::format("%u awake, %u contacts", mWorld.getAwakeCount(), mWorld.getContactCount()).c_str());
    // On a phone the round buttons do this instead
    const bool hasRoom = !mTouchControls.isVisible();
    mHud.setVisible(mDrop, hasRoom);
    mHud.setVisible(mReset, hasRoom);
    mHud.setVisible(mHelp, hasRoom && !getHeadset().isShown());
    mHud.update(getInput(), dt);
}

void PlayScene::onEnter()
{
    // Entered from the title or a restart, so always a fresh scene; returning from pause resumes instead.
    // The title passes the tower's height in.
    mTowerHeight = getParameter(4);
    mSession.gamesStarted++;
    CORE_ASSERT(mTowerHeight >= 1 && mTowerHeight <= 10);
    const float height = (float)mTowerHeight;
    getCamera().position = { 9.0f, 3.0f + height, 9.0f + height };
    getCamera().target = { 0.0f, height / 2.0f, 0.0f };
    nameButtons();
    resetScene();
    CORE_ASSERT(!mBoxes.empty());
}

void PlayScene::resetScene()
{
    if (!CORE_ASSERT(mTowerHeight >= 0 && (std::size_t)mTowerHeight < MAX_BOXES) || !CORE_ASSERT(mBoxes.capacity() >= MAX_BOXES))
    {
        return;
    }

    // Clear the world's pointers before the boxes they point at are destroyed
    mWorld.bodies.clear();
    mWorld.colliders.clear();
    mWorld.clearCoherence();
    mBoxes.clear();
    mWorld.colliders.push_back(&mGround);

    for (int i = 0; i < mTowerHeight; i++)
    {
        addBox({ 0.0f, 0.5f + (float)i, 0.0f }, { 0.5f, 0.5f, 0.5f }, i % 2 == 0 ? engine::SKYBLUE : engine::DARKBLUE);
    }
    // Tilted and off-centre, so it lands on a corner and knocks the tower
    addBox({ 0.4f, (float)mTowerHeight + 5.0f, 0.3f }, { 0.6f, 0.3f, 0.4f }, engine::ORANGE, engine::fromEuler(0.6f, 0.3f, 0.4f));
}

void PlayScene::addBox(Vector3 position, Vector3 halfSize, Color color, Quaternion orientation)
{
    if (!CORE_ASSERT(mBoxes.size() < mBoxes.capacity()) || !CORE_ASSERT(halfSize.x > 0.0f && halfSize.y > 0.0f && halfSize.z > 0.0f))
    {
        return;
    }

    mBoxes.emplace_back();
    Box& box = mBoxes.back();
    const float mass = 8.0f * halfSize.x * halfSize.y * halfSize.z;
    box.body.setMass(mass);
    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(toCyclone(halfSize), mass);
    box.body.setInertiaTensor(inertia); // without one, contacts can't make it spin
    box.body.setPosition(toCyclone(position));
    box.body.setOrientation(toCyclone(orientation));
    box.collider.halfSize = toCyclone(halfSize);
    box.collider.pBody = &box.body;
    box.previousPosition = box.body.getPosition();
    box.previousOrientation = box.body.getOrientation();
    box.color = color;

    mWorld.bodies.push_back(&box.body);
    mWorld.colliders.push_back(&box.collider);
}

void PlayScene::dropBox()
{
    if (mBoxes.size() >= MAX_BOXES)
    {
        return;
    }

    const Vector3 position = { (float)randomInt(-20, 20) / 10.0f, 8.0f, (float)randomInt(-20, 20) / 10.0f };
    const Quaternion tilt = engine::fromEuler((float)randomInt(0, 314) / 100.0f, 0.0f, (float)randomInt(0, 314) / 100.0f);
    addBox(position, { 0.5f, 0.5f, 0.5f }, engine::colorFromHsv((float)randomInt(0, 360), 0.6f, 0.9f), tilt);
    mSession.boxesDropped++;
    mSession.sounds.play("drop");
    CORE_ASSERT(mBoxes.size() <= MAX_BOXES);
    CORE_ASSERT(mSession.boxesDropped > 0);
}

void PlayScene::pause()
{
    mSession.sounds.play("select");
    push("pause");
}

void PlayScene::onFixedUpdate(double dt)
{
    if (!CORE_ASSERT(dt > 0.0) || !CORE_ASSERT(mWorld.bodies.size() == mBoxes.size()))
    {
        return;
    }

    for (Box& box : mBoxes)
    {
        box.previousPosition = box.body.getPosition();
        box.previousOrientation = box.body.getOrientation();
        box.previousVelocity = box.body.getLinearVelocity();
    }
    mWorld.runPhysics((cyclone::real)dt);
    if (std::any_of(mBoxes.begin(), mBoxes.end(),
                    [](const Box& box) { return (box.body.getLinearVelocity() - box.previousVelocity).magnitude() > LANDING_SPEED; }))
    {
        mSession.sounds.play("land");
    }
}

void PlayScene::onUpdate(double frameDt, double alpha)
{
    CORE_ASSERT(alpha >= 0.0 && alpha <= 1.0);
    CORE_ASSERT(frameDt >= 0.0);
    mAlpha = (float)alpha;
    mTouchControls.update();
    if (!engine::touch().isPrimary())
    {
        mTouchControls.hide();
    }
    if (getHeadset().isShown())
    {
        mFlyCamera.updateInHeadset(getCamera(), getHeadset(), (float)frameDt);
    }
    else
    {
        mFlyCamera.update(getCamera(), (float)frameDt, mTouchControls.getStick());
    }

    updateHud((float)frameDt);
    const engine::Bindings& bindings = mSession.bindings;
    if (bindings.isPressed(getInput(), "reset") || mTouchControls.isPressed(mResetButton) || mHud.isClicked(mReset))
    {
        resetScene();
    }
    if (bindings.isPressed(getInput(), "drop") || mTouchControls.isPressed(mDropButton) || mHud.isClicked(mDrop))
    {
        dropBox();
    }
    if (bindings.isPressed(getInput(), "pause") || mTouchControls.isPressed(mPauseButton))
    {
        pause();
    }
}

void PlayScene::onDraw3D()
{
    CORE_ASSERT(mAlpha >= 0.0f && mAlpha <= 1.0f);
    CORE_ASSERT(mBoxes.size() <= MAX_BOXES);
    engine::drawPlane({ 0.0f, 0.0f, 0.0f }, { 30.0f, 30.0f }, Color{ 60, 64, 72, 255 });
    engine::drawGrid(30, 1.0f);

    for (const Box& box : mBoxes)
    {
        // Physics runs at a fixed rate, so draw each box between its last two poses
        const Vector3 position = lerp(toEngine(box.previousPosition), toEngine(box.body.getPosition()), mAlpha);
        const Quaternion orientation = slerp(toEngine(box.previousOrientation), toEngine(box.body.getOrientation()), mAlpha);
        const Matrix pose = engine::makeRotation(orientation) * engine::makeTranslation(position);
        const Vector3 size = toEngine(box.collider.halfSize) * 2.0f;
        const Color color = box.body.isAwake() ? box.color : brighten(box.color, -0.4f);

        engine::pushTransform(pose);
        engine::drawCube({}, size, color);
        engine::drawCubeLines({}, size, engine::BLACK);
        engine::popTransform();
    }
}

void PlayScene::onDraw2D()
{
    mHud.draw();
    // Not under the pause menu, where they don't do anything
    if (getScenes().getCurrent() == this)
    {
        mTouchControls.draw();
    }
}
