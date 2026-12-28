#pragma once

#include <array>

#include "SceneShader.h"

namespace engine
{
    // A picture that a SceneShader paints, going by what it kept of each pixel the last time, such as ripples or a pattern
    // that grows
    class ComputedPicture
    {
    public:
        static constexpr int MOST_SIZE = 4096; // Pixels each way
        static constexpr float STEP = 1.0f / 60.0f; // Seconds, always the same so that waves and the like behave

        void clear();
        // Goes on for as long as that takes, but never more than a few steps at a time. The first one starts it.
        void update(ComputeShader& shader, int width, int height, const SceneStep& step);
        [[nodiscard]] bool isEmpty() const { return mSteps == 0; }
        // Whether its pixels run into each other from close by
        void setSmooth(bool isSmooth) { mShown.setSmooth(isSmooth); }

        // For a Material or anything else, once it isn't empty
        const TextureHandle& getHandle() const { return mShown.getHandle(); }

    private:
        [[nodiscard]] bool fit(int width, int height);
        void work(ComputeShader& shader);

        std::array<ComputePicture, 2> mKept; // As it is, and as it was
        ComputePicture mShown;
        float mTime = 0.0f;
        float mOwed = 0.0f; // Seconds
        int mSteps = 0;
    };
}
