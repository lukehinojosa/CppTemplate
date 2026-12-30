#pragma once

#include "ComputeShader.h"
#include "Texture.h"

namespace engine
{
    // What foam looks like, as a picture that repeats: lace where there's little of it, and single bubbles. A compute shader draws
    // it once, or the processor a coarser one where there are none.
    class FoamPicture
    {
    public:
        // The first time before anything is drawn
        [[nodiscard]] bool prepare();
        [[nodiscard]] bool isReady() const { return mPicture.isLoaded() || mPlain.isLoaded(); }
        const TextureHandle& getHandle() const { return mPicture.isLoaded() ? mPicture.getHandle() : mPlain.getHandle(); }

    private:
        static constexpr int SIDE = 1024; // Pixels each way
        static constexpr int PLAIN_SIDE = 512;

        [[nodiscard]] bool preparePlain();

        ComputePicture mPicture;
        Texture mPlain;
        bool mHasFailed = false;
    };
}
