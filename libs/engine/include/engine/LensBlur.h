#pragma once

#include "Math.h"
#include "ScreenLook.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    // Blurs what's nearer or further than a lens is set to, for ScreenEffects. Also called depth of field.
    class LensBlur
    {
    public:
        void unload();
        // Gives a picture of that part of the scene, or null when the graphics card can't or nothing has to be blurred
        const TextureHandle* blur(const TextureHandle& scene, Vector2 part, const ScreenLook& look, const View& view);

    private:
        [[nodiscard]] bool fit(int width, int height);
        void freeTargets();

        Shader mPrepare;
        Shader mBlur;
        Shader mFinish;
        TargetHandle mPrepared{}; // At half the size
        TargetHandle mBlurred{};
        TargetHandle mFinished{};
        bool mHasFailed = false;
    };
}
