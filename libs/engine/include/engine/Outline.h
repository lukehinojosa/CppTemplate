#pragma once

#include "Color.h"
#include "Lighting.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    // A line around things as they're seen, such as what's chosen in a tool. It shows through whatever is in front of them.
    class Outline
    {
    public:
        // For a view over all of a target that's finished but for this, so not while drawing in 3D. The function draws the
        // things as it would for shadows. The width is in pixels.
        template<class DrawFn>
        void draw(Lighting& lighting, const View& view, Color color, float width, DrawFn drawThings)
        {
            if (begin(view))
            {
                lighting.renderShapes(mView, drawThings);
                finish(view, color, width);
            }
        }
        void unload();

    private:
        [[nodiscard]] bool begin(const View& view);
        void finish(const View& view, Color color, float width);

        Shader mShader;
        TargetHandle mDepth{};
        View mView; // The same one, going there
    };
}
