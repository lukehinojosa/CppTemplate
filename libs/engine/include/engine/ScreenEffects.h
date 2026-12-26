#pragma once

#include <array>
#include <cstddef>

#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class Nooks;
    class Sky;

    // Smears what the camera moves or turns past, as a film camera does. It's for one view over the whole window, and only
    // knows how the camera moves: what moves by itself is smeared as if it stood still.
    struct MotionBlur
    {
        float amount = 0.0f; // From 0 for none to 1 for everything that passes in a 24th of a second, as long as a film camera can
        float nearest = 30.0f; // Metres. Nothing closer is smeared, as that tends to go along with the camera.
        // For how far off things are, from Lighting::getNooks() and the sky. Without these, only turning smears.
        const Nooks* pSolids = nullptr;
        const Sky* pSky = nullptr;
    };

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
        bool isExact = false; // Shows colours just as they're drawn, as 2D games want, where bright ones are otherwise eased towards white
        MotionBlur blur = {};
    };

    // Draws the scene onto the window with a look. Game has one.
    class ScreenEffects
    {
    public:
        void unload();
        // Takes part of a picture from its bottom left. False when the graphics card can't, and nothing is drawn.
        // The view is for motion blur. It goes over the window, or over the target if there is one.
        [[nodiscard]] bool show(const TextureHandle& scene, Vector2 part, const ScreenLook& look, const View* pView = nullptr, const TargetHandle* pTarget = nullptr);

        // See GameConfig::originReach; Game does this
        void moveOrigin(Vector3 by) { mEyeBefore -= by; }

    private:
        static constexpr std::size_t MOST_LEVELS = 6;

        [[nodiscard]] bool load();
        [[nodiscard]] bool fit(int width, int height);
        void unloadLevels();
        void followCamera(const ScreenLook& look, const View* pView);
        void makeBloom(const TextureHandle& scene, Vector2 part);

        Shader mDown;
        Shader mUp;
        Shader mScreen;
        std::array<TargetHandle, MOST_LEVELS> mLevels{}; // Each half the size of the one before
        std::size_t mLevelCount = 0;
        float mSeed = 0.0f;
        // Where the camera was in the last frame, for motion blur
        Matrix mBefore{};
        Vector3 mEyeBefore{};
        bool mHasBefore = false;
        bool mHasFailed = false;
    };
}
