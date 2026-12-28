#pragma once

#include <array>
#include <cstddef>

#include <core/Config.h>
#include <cyclone/cyclone.h>

#include <engine/FollowCamera.h>
#include <engine/Game.h>
#include <engine/Level.h>
#include <engine/Lighting.h>
#include <engine/Sky.h>
#include <engine/TouchControls.h>
#include <ui/Canvas.h>

// A hall with every material and kind of light, and switches to see what each part of the graphics does
class GalleryGame : public engine::Game
{
public:
    GalleryGame(const engine::GameConfig& config, const core::Config& settings);

private:
    // What can be switched off, with the number keys from 1 in this order
    enum class Part : std::size_t
    {
        SUN,
        LAMPS,
        SHADOWS,
        BAKED_LIGHT,
        NOOKS,
        REFLECTIONS,
        EFFECTS,
        RAYS,
        PATHS,
        QUICK_BOUNCES, // Light thrown between things, kept in small patches
        COUNT
    };
    static constexpr std::size_t PARTS = (std::size_t)Part::COUNT;

    void onInit() override;
    void onShutdown() override;
    void onFixedUpdate(double dt) override;
    void onUpdate(double frameDt, double alpha) override;
    void onRenderOffscreen() override;
    void onDraw3D() override;
    void onDraw2D() override;

    [[nodiscard]] bool isOn(Part part) const { return mIsOn[(std::size_t)part]; }
    // Not every computer can follow rays
    [[nodiscard]] static bool canUse(std::size_t part);
    void addHud();
    void readControls(float dt);
    void readSwitches();
    void placeCamera(float dt, float alpha);
    void placeInHeadset(engine::Vector3 feet);
    void setUpGraphics();
    void drawAll(const engine::View& view);
    void drawSolids(const engine::Frustum* pSeen);

    core::Config mSettings;
    engine::Lighting mLighting;
    engine::Sky mSky;
    engine::Level mLevel;
    cyclone::World mWorld;
    cyclone::Character mVisitor;
    engine::FollowCamera mEyes;
    engine::TouchControls mTouchControls;
    engine::ScreenLook mLook;

    engine::Vector2 mWalk{};
    engine::Vector3 mLast{};
    engine::Vector3 mNext{};
    float mSpin = 0.0f;
    bool mNeedsReflections = true;
    bool mIsRunning = false;

    engine::Vector3 mHeadAtStart{}; // In their room, which is where the visitor stands
    bool mIsInHeadset = false;
    bool mHasTurned = false;

    std::array<bool, PARTS> mIsOn{};
    ui::Theme mTheme;
    ui::Canvas mHud{ mTheme };
    std::array<ui::Id, PARTS> mSwitches{};
    ui::Id mPanel = ui::ROOT;
    ui::Id mHint = ui::ROOT;
};
