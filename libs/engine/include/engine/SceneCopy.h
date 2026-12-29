#pragma once

#include "Graphics.h"
#include "TextureHandle.h"

namespace engine
{
    struct View;

    // What has been drawn of a view so far, as a picture for things drawn after it to look through, such as water. Taking it
    // costs about as much as covering the screen once, and more on phones.
    class SceneCopy
    {
    public:
        SceneCopy() = default;
        ~SceneCopy() { unload(); }
        SceneCopy(const SceneCopy&) = delete;
        SceneCopy& operator=(const SceneCopy&) = delete;

        // While that view is being drawn, which goes on afterwards. False when it can't: for the window itself, and for both of
        // a headset's eyes at once.
        [[nodiscard]] bool take(const View& view);
        // It has the pixels of the view's target from its own corner on, and can be larger
        const TextureHandle& getPicture() const { return mTexture; }
        void unload();

    private:
        [[nodiscard]] bool fit(int width, int height, bool isUnbounded);

        TextureHandle mTexture{};
        unsigned int mFramebuffer = 0;
        bool mIsUnbounded = false;
    };
}
