#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "LensBlur.h"
#include "Math.h"
#include "ScreenLook.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    // Draws the scene onto the window with a look. Game has one.
    class ScreenEffects
    {
    public:
        void unload();
        // How long water is seen on the lens, in seconds
        static constexpr float WATER_DRIES = 6.0f;
        // Takes part of a picture from its bottom left. False when the graphics card can't, and nothing is drawn.
        // The view is for whatever goes by how far off things are. It goes over the window, or over the target if there is one.
        [[nodiscard]] bool show(const TextureHandle& scene, Vector2 part, const ScreenLook& look, const View* pView = nullptr, const TargetHandle* pTarget = nullptr);

        // See GameConfig::originReach; Game does this
        void moveOrigin(Vector3 by) { mEyeBefore -= by; }

    private:
        static constexpr std::size_t MOST_LEVELS = 6;

        [[nodiscard]] bool load();
        [[nodiscard]] bool fit(int width, int height);
        void unloadLevels();
        void followCamera(Shader& shader, const ScreenLook& look, const View* pView);
        void makeBloom(const TextureHandle& scene, Vector2 part, const ScreenLook& look);
        void adapt(const TextureHandle& scene, Vector2 part, const ScreenLook& look);
        void setLook(Shader& shader, const ScreenLook& look);
        void setLens(Shader& shader, const ScreenLook& look, Vector2 size);
        // The shaders that go over the finished picture, one after another
        std::vector<Shader*> listShaders(const ScreenLook& look);
        void setMaps(Shader& shader, const ScreenLook& look, const View* pView);
        void drawScreen(const TextureHandle& scene, Vector2 part, const ScreenLook& look, const View* pView, Vector2 size);
        [[nodiscard]] bool fitCopies(int width, int height);
        void runShaders(const std::vector<Shader*>& shaders, const ScreenLook& look, const View* pView, const TargetHandle* pTarget);

        Shader mDown;
        Shader mUp;
        Shader mScreen;
        Shader mLensScreen; // The same with everything that's rarely used, so that others needn't wait for it
        Shader mMeasure;
        Shader mLensWater;
        LensBlur mLensBlur;
        std::array<TargetHandle, 2> mExposures{}; // A single pixel each, now and in the last frame
        std::array<TargetHandle, 2> mCopies{}; // For shaders of the game's own to go from one to the other
        bool mHasExposure = false;
        float mSeconds = 0.0f;
        std::array<TargetHandle, MOST_LEVELS> mLevels{}; // Each half the size of the one before
        std::size_t mLevelCount = 0;
        float mSeed = 0.0f;
        float mSinceWater = -1.0f; // As the last look had it
        float mLensSeed = 0.0f;
        // Where the camera was in the last frame, for motion blur
        Matrix mBefore{};
        Vector3 mEyeBefore{};
        bool mHasBefore = false;
        bool mHasFailed = false;
    };
}
