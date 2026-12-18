#include "CavesGame.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Draw2D.h>
#include <engine/Input.h>
#include <engine/Keys.h>
#include <engine/Tools.h>
#include <engine/Transform.h>

using engine::Key;
using engine::Vector2;

namespace
{
    constexpr float ZOOM = 2.5f; // When it isn't pixel art
    constexpr float RUN = 1.8f; // Times the speed, with shift held
    constexpr const char* HINT = "A and D to go, W and S to climb, space to jump, L to go limp.\nDrag them about with the mouse; right click knocks them over.";
}

void CavesGame::onInit()
{
    mPack.start(mCave);
    mScreen.load();
    mView.bounds = mCave.getMap().getArea();
    mView.deadZone = { 24.0f, 24.0f };
    addHud();
    CORE_ASSERT(mPack.getCount() > 0);
}

void CavesGame::onShutdown()
{
    mScreen.unload();
}

void CavesGame::addHud()
{
    mTheme.loadFiles();
    mTheme.startFrom(ui::Base::GLASS);
    mHud.setUsesKeys(false); // They drive the animal
    const ui::Id panel = mHud.addPanel();
    mHud.setAnchor(panel, ui::Anchor::TOP_LEFT, { 16.0f, 16.0f });
    mHud.setSize(panel, { 320.0f, 0.0f });
    mHud.setGap(panel, 2.0f);
    mWho = mHud.addPicker(panel, "Drive", mPack.getNames(), 1);
    mSpeed = mHud.addSlider(panel, "Speed", { 0.1f, 1.5f, 0.05f, 2 }, 0.45f);
    mLimp = mHud.addSwitch(panel, "Limp", false);
    mWanders = mHud.addSwitch(panel, "The others go about", true);
    mPixels = mHud.addSwitch(panel, "Pixel art", false);
    mShowsPoints = mHud.addSwitch(panel, "Show points and ways", false);
    const ui::Id row = mHud.addRow(panel);
    mBlob = mHud.addButton(row, "Drop a blob");
    mSplit = mHud.addButton(row, "Split the blobs");
    const ui::Id help = mHud.addPanel();
    mHud.setAnchor(help, ui::Anchor::BOTTOM_LEFT, { 16.0f, 16.0f });
    (void)mHud.addText(help, HINT, "hint"); // Never changes
    CORE_ASSERT(mWho != ui::ROOT);
    CORE_ASSERT(mPack.getCount() == (int)mPack.getNames().size());
}

void CavesGame::useHud()
{
    CORE_ASSERT(mPack.getCount() > 0);
    mDriven = mHud.getChoice(mWho);
    mControls.speed = mHud.getValue(mSpeed);
    mControls.isLimp = mHud.isOn(mLimp);
    if (mHud.isClicked(mBlob))
    {
        mPack.addBlob(mPack.get(mDriven).body.getMiddle() + Vector2{ 0.0f, -60.0f });
    }
    if (mHud.isClicked(mSplit))
    {
        mPack.splitBlobs();
    }
    CORE_ASSERT(mDriven >= 0 && mDriven < mPack.getCount());
}

void CavesGame::readKeys()
{
    CORE_ASSERT(mDriven >= 0 && mDriven < mPack.getCount());
    const bool isLeft = engine::isKeyDown(Key::A) || engine::isKeyDown(Key::LEFT);
    const bool isRight = engine::isKeyDown(Key::D) || engine::isKeyDown(Key::RIGHT);
    const bool isUp = engine::isKeyDown(Key::W) || engine::isKeyDown(Key::UP);
    const bool isDown = engine::isKeyDown(Key::S) || engine::isKeyDown(Key::DOWN);
    mControls.way = { (isRight ? 1.0f : 0.0f) - (isLeft ? 1.0f : 0.0f), (isDown ? 1.0f : 0.0f) - (isUp ? 1.0f : 0.0f) };
    if (engine::isKeyDown(Key::LEFT_SHIFT))
    {
        mControls.speed *= RUN;
    }
    mWantsJump = mWantsJump || engine::isKeyPressed(Key::SPACE);
    if (engine::isKeyPressed(Key::L))
    {
        mHud.setOn(mLimp, !mHud.isOn(mLimp));
    }
    CORE_ASSERT(mControls.speed >= 0.0f);
}

bool CavesGame::isPixelArt() const
{
    return mHud.isOn(mPixels);
}

Vector2 CavesGame::findPointer() const
{
    const Vector2 mouse = engine::getMousePosition();
    return mView.toWorld(isPixelArt() ? mScreen.toCanvas(mouse) : mouse);
}

void CavesGame::usePointer()
{
    CORE_ASSERT(mDriven >= 0 && mDriven < mPack.getCount());
    CORE_ASSERT(mView.zoom > 0.0f);
    if (mHud.isUsingPointer())
    {
        return;
    }
    const Vector2 at = findPointer();
    if (engine::isMousePressed(engine::MouseButton::LEFT))
    {
        mPack.grab(at);
    }
    if (engine::isMouseReleased(engine::MouseButton::LEFT))
    {
        mPack.letGo();
    }
    mPack.drag(at);
    if (engine::isMousePressed(engine::MouseButton::RIGHT))
    {
        mPack.knock(at);
    }
}

void CavesGame::onFixedUpdate(double dt)
{
    CORE_ASSERT(dt > 0.0);
    mControls.isJumping = mWantsJump;
    mWantsJump = false;
    mPack.update(mCave, mDriven, mControls, mHud.isOn(mWanders), (float)dt);
}

void CavesGame::onUpdate(double frameDt, double)
{
    CORE_ASSERT(frameDt >= 0.0);
    const float dt = (float)frameDt;
    mHud.update(getInput(), dt);
    useHud();
    readKeys();
    usePointer();
    const bool isPixels = isPixelArt();
    mView.size = isPixels ? Vector2{ (float)mScreen.getWidth(), (float)mScreen.getHeight() } : Vector2{ (float)engine::getWindowWidth(), (float)engine::getWindowHeight() };
    mView.zoom = isPixels ? 1.0f : ZOOM;
    mView.isOnPixels = isPixels;
    mView.update(mPack.get(mDriven).body.getMiddle(), dt);
    CORE_ASSERT(dt >= 0.0f);
}

void CavesGame::drawWorld() const
{
    CORE_ASSERT(mDriven >= 0 && mDriven < mPack.getCount());
    CORE_ASSERT(mView.zoom > 0.0f);
    engine::beginCamera2D(mView.getView());
    const engine::Rectangle seen = mView.getSeen();
    mCave.draw(seen);
    creatures2d::Look look;
    look.outline = isPixelArt() ? 1.0f : 0.8f;
    look.showPoints = mHud.isOn(mShowsPoints);
    mPack.draw(look, look.showPoints, mDriven);
    engine::endCamera2D();
}

void CavesGame::onRenderOffscreen()
{
    CORE_ASSERT(mDriven >= 0 && mDriven < mPack.getCount());
    CORE_ASSERT(mView.zoom > 0.0f);
    if (!isPixelArt())
    {
        return;
    }
    mScreen.begin();
    engine::clearTo({ 30, 28, 40, 255 });
    drawWorld();
    mScreen.end();
}

void CavesGame::onDraw2D()
{
    CORE_ASSERT(mDriven >= 0 && mDriven < mPack.getCount());
    CORE_ASSERT(mView.zoom > 0.0f);
    if (isPixelArt())
    {
        mScreen.present();
    }
    else
    {
        drawWorld();
    }
    mHud.draw();
}
