#pragma once

#include <array>
#include <cstddef>

#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"

namespace engine
{
    // How the finished 3D scene is shown, like the settings of a camera. Menus and other 2D drawing aren't changed by it.
    // It only counts while Quality::hasScreenEffects is on, and never in a headset.
    struct ScreenLook
    {
        float exposure = 1.0f; // Of everything, where Lighting::exposure is only for lit things
        float bloom = 0.35f; // How much light spills out around things brighter than white, from 0 to 1
        float contrast = 1.0f;
        float saturation = 1.0f; // 0 is black and white
        float warmth = 0.0f; // From -1 for cold to 1 for warm
        float vignette = 0.0f; // How dark the corners get, from 0 to 1
        float sharpening = 0.0f; // From 0 to 1, to go with a lower resolution
        float grain = 0.0f; // Like film, from 0 to 1
    };

    // Draws the scene onto the window with a look. Game has one.
    class ScreenEffects
    {
    public:
        void unload();
        // Takes part of a picture from its bottom left. False when the graphics card can't, and nothing is drawn.
        [[nodiscard]] bool show(const TextureHandle& scene, Vector2 part, const ScreenLook& look);

    private:
        static constexpr std::size_t MOST_LEVELS = 6;

        [[nodiscard]] bool load();
        [[nodiscard]] bool fit(int width, int height);
        void unloadLevels();
        void makeBloom(const TextureHandle& scene, Vector2 part);

        Shader mDown;
        Shader mUp;
        Shader mScreen;
        std::array<TargetHandle, MOST_LEVELS> mLevels{}; // Each half the size of the one before
        std::size_t mLevelCount = 0;
        float mSeed = 0.0f;
        bool mHasFailed = false;
    };
}
