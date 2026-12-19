#pragma once

#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    // Finds the corners and gaps that light from all around hardly reaches, for Lighting. Also called ambient occlusion.
    // It looks at how far away everything solid is, at half the view's size each way.
    class Nooks
    {
    public:
        float radius = 1.2f; // How far apart things can be and still darken each other, in metres
        float furthest = 80.0f; // Beyond this there's none, as it would be too small to see

        void unload();
        // Between these, draw everything solid. False when the graphics card can't, or there's no view.
        [[nodiscard]] bool begin(const View& view);
        void end();

        // Whether they were found for this view, rather than for another player's
        [[nodiscard]] bool areFor(const View& view) const;
        void upload(Shader& shader, const View& view) const;
        void bind(int slot) const;
        // How far off everything solid is, as the graphics card stores it, at half the view's size
        const TextureHandle& getDistances() const { return mDepth.depth; }
        // When nothing was found this frame, or it's not wanted any more
        void forget() { mIsReady = false; }

    private:
        [[nodiscard]] bool fit(int width, int height);
        void freeTargets();
        void blur(const TargetHandle& from, const TargetHandle& to, Vector2 step);

        Shader mFind;
        Shader mBlur;
        TargetHandle mDepth{};
        TargetHandle mFound{};
        TargetHandle mSmooth{};
        View mView;
        bool mIsReady = false;
        bool mHasFailed = false;
    };
}
