#pragma once

#include <array>
#include <string>

#include <engine/FollowCamera2D.h>
#include <engine/PixelCanvas.h>
#include <engine/Scene.h>
#include <engine/Tilemap.h>
#include <ui/Canvas.h>

#include "Session.h"

// The first level going by, with the menu and the saves over it
class TitleScene : public engine::Scene
{
public:
    explicit TitleScene(Session& session);

private:
    static constexpr int SLOTS = 3;

    struct SlotButtons
    {
        ui::Id play = ui::ROOT;
        ui::Id erase = ui::ROOT;
        bool isSure = false; // Erasing takes two clicks
    };

    void onPrepare(engine::Loader& loader) override;
    void onLoad() override;
    void onUnload() override;
    void onEnter() override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw2D() override;

    void addMain();
    void addSlots();
    // Reads what's in them again
    void showSlots();
    std::string describe(int slot) const;
    void updateMain();
    void updateSlots();
    void openSlots(bool isOpen);
    void play(int slot);
    void chooseLanguage(int choice);

    Session& mSession;
    engine::Tilemap mMap;
    engine::FollowCamera2D mView;
    engine::PixelCanvas mScreen;
    float mAcross = 0.0f;

    ui::Canvas mMenu;
    ui::Id mMain = ui::ROOT;
    ui::Id mContinue = ui::ROOT;
    ui::Id mPlay = ui::ROOT;
    ui::Id mLanguage = ui::ROOT;
    ui::Id mQuit = ui::ROOT;
    ui::Id mSlotPanel = ui::ROOT;
    ui::Id mBack = ui::ROOT;
    std::array<SlotButtons, SLOTS> mSlots{};
    bool mIsChoosingSlot = false;
};

// Over a paused level
class PauseScene : public engine::Scene
{
public:
    explicit PauseScene(Session& session) : mSession(session), mMenu(session.theme) {}

private:
    [[nodiscard]] bool isOverlay() const override { return true; }
    void onLoad() override;
    void onEnter() override;
    void onUpdate(double frameDt, double alpha) override;
    void onDraw2D() override;

    Session& mSession;
    ui::Canvas mMenu;
    ui::Id mResume = ui::ROOT;
    ui::Id mRestart = ui::ROOT;
    ui::Id mTitle = ui::ROOT;
};

// Over a level that's been finished
class DoneScene : public engine::Scene
{
public:
    // What it's entered with
    struct Report
    {
        std::string gems; // Such as "3 / 10"
        bool isLast = false;
    };

    explicit DoneScene(Session& session) : mSession(session), mMenu(session.theme) {}

private:
    [[nodiscard]] bool isOverlay() const override { return true; }
    void onLoad() override;
    void onEnter() override;
    void onUpdate(double frameDt, double alpha) override;
    void onDraw2D() override;

    Session& mSession;
    ui::Canvas mMenu;
    ui::Id mHeading = ui::ROOT;
    ui::Id mGems = ui::ROOT;
    ui::Id mNext = ui::ROOT;
    ui::Id mTitle = ui::ROOT;
};
