#pragma once

#include "ComputeShader.h"

namespace engine
{
    // What foam looks like, as a picture that repeats: lace where there's little of it, and single bubbles. A compute shader draws
    // it once.
    class FoamPicture
    {
    public:
        // The first time before anything is drawn. False where there are no compute shaders.
        [[nodiscard]] bool prepare();
        [[nodiscard]] bool isReady() const { return mPicture.isLoaded(); }
        const TextureHandle& getHandle() const { return mPicture.getHandle(); }

    private:
        static constexpr int SIDE = 1024; // Pixels each way

        ComputePicture mPicture;
        bool mHasFailed = false;
    };
}
