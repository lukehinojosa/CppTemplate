#include "PlayScene.h"

#include <algorithm>
#include <cmath>

#include <engine/Draw2D.h>
#include <engine/InputSystem.h>
#include <engine/Loader.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>
#include <engine/Transform.h>

#include "MenuScenes.h"
#include "core/Assert.h"

using engine::Color;
using engine::Vector2;

namespace
{
    constexpr float HURT_PAUSE = 0.8f; // Seconds before starting again
    constexpr float SHADE_SECONDS = 0.3f; // The screen darkens for, at the end of that
    constexpr float SAVED_SECONDS = 1.8f;
    constexpr float STICK_START = 0.25f;
    constexpr float STICK_DOWN = 0.7f;
    constexpr Color DUST = { 226, 218, 200, 255 };
    constexpr Color NIGHT = { 24, 20, 37, 255 };
}

PlayScene::PlayScene(Session& session, int level) : mSession(session), mLevel(level), mStage(LEVELS[(std::size_t)level]), mHud(session.theme)
{
    mJumpButton = mTouchControls.addButton({ .label = "A", .size = 1.5f });
    mPauseButton = mTouchControls.addButton({ .label = "II", .corner = engine::TouchControls::Corner::TOP_RIGHT, .size = 0.8f });
    CORE_ASSERT(level >= 0 && level < (int)LEVELS.size());
    CORE_ASSERT(mJumpButton != mPauseButton);
}

void PlayScene::onPrepare(engine::Loader& loader)
{
    mStage.prepare(loader);
    mHero.prepare(loader);
}

void PlayScene::onLoad()
{
    mScreen.load();
    mView.size = { (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT };
    addHud();
}

void PlayScene::onUnload()
{
    mScreen.unload();
}

void PlayScene::addHud()
{
    const ui::Id tag = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "hud");
    mHud.setAnchor(tag, ui::Anchor::TOP_LEFT, { 20.0f, 20.0f });
    const ui::Id row = mHud.addRow(tag);
    mHud.addText(row, "@hud.gems");
    mHud.addSpace(row, 30.0f, 1.0f);
    mGems = mHud.addText(row, "0", "heading");
    mGemBar = mHud.addBar(tag, 0.0f);

    mSaved = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "hud");
    mHud.setAnchor(mSaved, ui::Anchor::TOP, { 0.0f, 20.0f });
    mHud.addText(mSaved, "@hud.saved");
    mHud.setVisible(mSaved, false);

    mSign = mHud.addBox(ui::ROOT, ui::Flow::COLUMN, "sign");
    mHud.setAnchor(mSign, ui::Anchor::BOTTOM, { 0.0f, 26.0f });
    mSignText = mHud.addText(mSign, "", "sign_words");
    mHud.setVisible(mSign, false);
    mHud.setUsesKeys(false);
    CORE_ASSERT(mGems != ui::ROOT);
    CORE_ASSERT(mSignText != ui::ROOT);
}

void PlayScene::onEnter()
{
    CORE_ASSERT(mSession.progress.level == mLevel);
    mStage.restart(mSession.progress.getCurrent());
    mView.bounds = mStage.getMap().getArea();
    mIsFinished = false;
    mSavedSeconds = 0.0f;
    startFromLantern();
    mSession.sounds.playMusic("tune");
    mHud.show();
    if (mLevel + 1 < (int)LEVELS.size())
    {
        getScenes().prepare(LEVELS[(std::size_t)mLevel + 1]); // So there's no wait when they get there
    }
}

void PlayScene::startFromLantern()
{
    mHero.start(mStage.getStart(mSession.progress.getCurrent()));
    mView.reset();
    mView.update(mHero.getFeet() - Vector2{ 0.0f, 20.0f }, 0.0f);
    mHurtSeconds = 0.0f;
    CORE_ASSERT(!mHero.isHurt());
}

void PlayScene::readControls()
{
    const engine::Bindings& bindings = mSession.bindings;
    const engine::InputSystem& input = getInput();
    mTouchControls.update();
    Vector2 stick = mTouchControls.getStick();
    const int pad = input.getFirstGamepad();
    if (pad >= 0)
    {
        stick = stick + input.getStick(pad, engine::Stick::LEFT, STICK_START);
    }
    const float keys = (bindings.isDown(input, "right") ? 1.0f : 0.0f) - (bindings.isDown(input, "left") ? 1.0f : 0.0f);
    mWishes.across = std::clamp(keys + (std::abs(stick.x) > STICK_START ? stick.x : 0.0f), -1.0f, 1.0f);
    mWishes.isGoingDown = bindings.isDown(input, "down") || stick.y > STICK_DOWN;
    mWishes.isJumping = bindings.isDown(input, "jump") || mTouchControls.isDown(mJumpButton);
    // Kept until the next step, as not every frame has one
    mWishes.hasJumped = mWishes.hasJumped || bindings.isPressed(input, "jump") || mTouchControls.isPressed(mJumpButton);
    CORE_ASSERT(std::abs(mWishes.across) <= 1.0f);
}

void PlayScene::onFixedUpdate(double dt)
{
    if (mIsFinished)
    {
        return;
    }
    LevelProgress& progress = mSession.progress.getCurrent();
    reactTo(mHero.step(mStage.getMap(), mWishes, (float)dt));
    mWishes.hasJumped = false;
    reactTo(mStage.step(mHero, progress, (float)dt));
    if (mHero.isHurt())
    {
        mHurtSeconds += (float)dt;
        if (mHurtSeconds > HURT_PAUSE)
        {
            startFromLantern();
        }
    }
    CORE_ASSERT(dt > 0.0);
    CORE_ASSERT(mHurtSeconds <= HURT_PAUSE);
}

void PlayScene::reactTo(const HeroNews& news)
{
    if (news.hasJumped)
    {
        mSession.sounds.play("jump");
        mStage.addPuff(mHero.getFeet(), 4, DUST);
    }
    if (news.hasLanded)
    {
        mSession.sounds.play("land");
        mStage.addPuff(mHero.getFeet(), 5, DUST);
    }
}

void PlayScene::reactTo(const Stage::News& news)
{
    CORE_ASSERT(!mIsFinished);
    if (news.gems > 0)
    {
        mSession.sounds.play("gem");
        mHud.play(mGems, ui::Effect::BUMP);
    }
    if (news.hasStomped || news.hasSprung)
    {
        mSession.sounds.play(news.hasStomped ? "stomp" : "spring");
    }
    if (news.hasLitLantern)
    {
        mSession.sounds.play("lantern");
        save();
    }
    if (news.isHurt)
    {
        mSession.sounds.play("hurt");
        mView.shake.add(0.6f);
        mSession.progress.falls++;
    }
    if (news.hasReachedDoor)
    {
        finish();
    }
    CORE_ASSERT(news.gems >= 0);
}

void PlayScene::save()
{
    mSession.save();
    mSavedSeconds = SAVED_SECONDS;
}

void PlayScene::finish()
{
    CORE_ASSERT(!mIsFinished);
    mIsFinished = true;
    mSession.sounds.play("door");
    LevelProgress& progress = mSession.progress.getCurrent();
    const std::string gems = engine::format("%d / %d", progress.countGems(), mStage.getGemCount());
    progress.isFinished = true;
    progress.lantern = -1; // It's played from the start next time
    const bool isLast = mLevel + 1 == (int)LEVELS.size();
    mSession.progress.level = isLast ? 0 : mLevel + 1;
    mSession.save();
    push("done", DoneScene::Report{ gems, isLast });
    CORE_ASSERT(mSession.progress.level < (int)LEVELS.size());
}

void PlayScene::updateHud(float dt)
{
    const int found = mSession.progress.levels[(std::size_t)mLevel].countGems();
    CORE_ASSERT(found <= mStage.getGemCount());
    mHud.setText(mGems, engine::format("%d / %d", found, mStage.getGemCount()).c_str());
    mHud.setValue(mGemBar, (float)found / (float)std::max(mStage.getGemCount(), 1));
    const std::string* pSign = mHero.isHurt() ? nullptr : mStage.findSign(mHero.getFeet());
    if (pSign != nullptr)
    {
        mHud.setText(mSignText, pSign->c_str());
    }
    mHud.setVisible(mSign, pSign != nullptr);
    mSavedSeconds = std::max(mSavedSeconds - dt, 0.0f);
    mHud.setVisible(mSaved, mSavedSeconds > 0.0f);
    mHud.update(getInput(), dt);
    CORE_ASSERT(dt >= 0.0f);
}

void PlayScene::onUpdate(double frameDt, double alpha)
{
    CORE_ASSERT(frameDt >= 0.0);
    mAlpha = mIsFinished ? 1.0f : (float)alpha;
    mSession.seconds += frameDt;
    readControls();
    if (mStage.reloadIfEdited(mSession.progress.levels[(std::size_t)mLevel]))
    {
        mView.bounds = mStage.getMap().getArea();
    }
    mStage.update(frameDt);
    if (mHero.update(frameDt))
    {
        mSession.sounds.play("step");
    }
    if (!mHero.isHurt())
    {
        mView.update(mHero.getShown(mAlpha) - Vector2{ 0.0f, 20.0f }, (float)frameDt);
    }
    else
    {
        mView.shake.update((float)frameDt);
    }
    updateHud((float)frameDt);
    if (!mIsFinished && (mSession.bindings.isPressed(getInput(), "pause") || mTouchControls.isPressed(mPauseButton)))
    {
        push("pause");
    }
    CORE_ASSERT(mAlpha >= 0.0f && mAlpha <= 1.0f);
}

void PlayScene::onRenderOffscreen()
{
    mScreen.begin();
    engine::clearTo(mStage.getMap().getBackground());
    const engine::Rectangle seen = mView.getSeen();
    engine::beginCamera2D(mView.getView());
    mStage.draw(seen);
    if (!mIsFinished)
    {
        mHero.draw(mAlpha);
    }
    mStage.drawFront(seen);
    engine::endCamera2D();
    if (mHurtSeconds > HURT_PAUSE - SHADE_SECONDS)
    {
        const float share = std::clamp((mHurtSeconds - HURT_PAUSE + SHADE_SECONDS) / SHADE_SECONDS, 0.0f, 1.0f);
        engine::drawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, fade(NIGHT, share));
    }
    mScreen.end();
    CORE_ASSERT(seen.width > 0.0f && seen.height > 0.0f);
}

void PlayScene::onDraw2D()
{
    mScreen.present();
    mHud.draw();
    mTouchControls.draw();
}
