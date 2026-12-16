#pragma once

#include <cstdint>

#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    // Draws the way light really travels, by following it back from the eye through every bounce. Each frame adds a little
    // to the picture, so it starts out grainy and is done after a few seconds of nothing moving. For stills, and for seeing
    // how close the quicker ways come. Lighting::renderPaths() does this.
    class Paths
    {
    public:
        static constexpr int MOST_FRAMES = 4096; // More makes no difference that can be seen

        void unload();
        // Starts again when the view is another one, or what's in it is, going by a number that differs when it does.
        // False when there's nothing to add.
        [[nodiscard]] bool begin(const View& view, std::uint64_t scene);
        // Between those, send it the lights and the eye
        [[nodiscard]] Shader& getShader() { return mFollow; }
        void add();
        // Over the view being drawn, leaving the sky where there's nothing else
        void draw(const View& view, float exposure);

        // Frames added up so far
        [[nodiscard]] int getFrames() const { return mFrames; }
        [[nodiscard]] bool areFor(const View& view) const;

    private:
        [[nodiscard]] bool fit(int width, int height);

        Shader mFollow;
        Shader mShow;
        TargetHandle mSum{};
        View mView;
        std::uint64_t mScene = 0;
        int mFrames = 0;
        bool mHasFailed = false;
    };
}
