#pragma once

#include <array>

#include <engine/Game.h>
#include <engine/Shader.h>
#include <engine/Texture.h>
#include <ui/Canvas.h>

#include "SettingsPage.h"

// One screen with everything the ui library has on it, in any of the four looks it comes with
class MenusGame : public engine::Game
{
public:
    explicit MenusGame(const engine::GameConfig& config) : engine::Game(config), mMenu(mTheme), mNotice(mTheme), mPage(mTheme, getSettings(), mBindings) {}

private:
    void onInit() override;
    void onUpdate(double frameDt, double alpha) override;
    void onDraw2D() override;

    void addControls(ui::Id parent);
    void addPictures(ui::Id parent);
    void addMotion(ui::Id parent);
    void useLook(int look);
    void useControls();

    ui::Theme mTheme;
    engine::Texture mPlate;
    engine::Texture mCoin;
    engine::Shader mEnergy;

    ui::Canvas mMenu;
    ui::Id mLook = ui::ROOT;
    ui::Id mMotion = ui::ROOT;
    ui::Id mHealth = ui::ROOT;
    ui::Id mHurt = ui::ROOT;
    ui::Id mHeal = ui::ROOT;
    ui::Id mUseless = ui::ROOT;
    ui::Id mRow = ui::ROOT;
    ui::Id mOpenPage = ui::ROOT;
    ui::Id mRound = ui::ROOT;
    ui::Id mCard = ui::ROOT;
    ui::Id mSpin = ui::ROOT;
    ui::Id mShow = ui::ROOT;
    ui::Id mEnergyBox = ui::ROOT;
    std::array<ui::Id, 4> mEffects{};
    bool mIsTurned = false;

    // A second one over the first, which comes and goes by itself
    ui::Canvas mNotice;
    ui::Id mNoticeText = ui::ROOT;
    float mNoticeTime = 0.0f;

    engine::Bindings mBindings;
    SettingsPage mPage; // Instead of the rest while it's open
};
