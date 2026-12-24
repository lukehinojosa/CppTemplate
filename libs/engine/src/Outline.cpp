#include "engine/Outline.h"

#include "shaders/outline.frag.h"
#include "shaders/picture.vert.h"

#include <raylib.h>
#include <rlgl.h>

#include <core/Assert.h>

#include "PictureTarget.h"

namespace engine
{
    bool Outline::begin(const View& view)
    {
        if (!CORE_ASSERT(view.target.id != 0) || !CORE_ASSERT(view.area.width >= 1.0f && view.area.height >= 1.0f))
        {
            return false;
        }
        const int width = (int)view.area.width;
        const int height = (int)view.area.height;
        if (mDepth.id == 0 || mDepth.texture.width != width || mDepth.texture.height != height)
        {
            freeDepthTarget(mDepth);
            mDepth = makeDepthTarget(width, height);
        }
        if (!mShader.isLoaded())
        {
            mShader = Shader(shaders::PICTURE_VERT, shaders::OUTLINE_FRAG);
        }
        mView = view;
        mView.target = mDepth;
        return mDepth.id != 0 && mShader.isLoaded();
    }

    void Outline::finish(const View& view, Color color, float width)
    {
        CORE_ASSERT(mDepth.id != 0);
        CORE_ASSERT(width > 0.0f);
        const Vector2 size = { view.area.width, view.area.height };
        mShader.set("texel", Vector2{ 1.0f / size.x, 1.0f / size.y });
        mShader.set("width", width);
        mShader.set("color", Vector4{ (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f, (float)color.a / 255.0f });
        BeginTextureMode(view.target);
        beginShader(mShader);
        fillWithPicture(mDepth.depth, { 0.0f, 0.0f, size.x, size.y }, size);
        endShader();
        EndTextureMode();
    }

    void Outline::unload()
    {
        CORE_ASSERT(IsWindowReady());
        freeDepthTarget(mDepth);
        mShader = {};
        CORE_ASSERT(mDepth.id == 0);
    }
}
