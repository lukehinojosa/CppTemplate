#include "engine/GraphicsBuffer.h"

#include <raylib.h>

#include "core/Assert.h"
#include "engine/Draw2D.h"

namespace engine
{
    GraphicsBuffer::GraphicsBuffer(const std::string& filename) : mTexture(filename)
    {
        CORE_ASSERT(!filename.empty());
    }

    GraphicsBuffer::GraphicsBuffer(const Image& image) : mTexture(image)
    {
    }

    GraphicsBuffer::GraphicsBuffer(int width, int height, Color fill) : mIsTarget(true)
    {
        mTarget = LoadRenderTexture(width, height);
        BeginTextureMode(mTarget);
        ClearBackground(fill);
        EndTextureMode();
    }

    GraphicsBuffer::~GraphicsBuffer()
    {
        if (mIsTarget && IsWindowReady())
        {
            UnloadRenderTexture(mTarget);
        }
    }

    void GraphicsBuffer::beginDrawingInto()
    {
        if (!CORE_ASSERT(mIsTarget))
        {
            return;
        }
        if (mIsTarget)
        {
            BeginTextureMode(mTarget);
        }
    }

    void GraphicsBuffer::endDrawingInto()
    {
        if (!CORE_ASSERT(mIsTarget))
        {
            return;
        }
        if (mIsTarget)
        {
            EndTextureMode();
        }
    }

    void GraphicsBuffer::draw(Vector2 position, Color tint) const
    {
        if (!CORE_ASSERT(isValid()))
        {
            return;
        }
        const TextureHandle& texture = getTexture();
        if (mIsTarget)
        {
            // Render textures are stored upside down, so flip the source rectangle
            const Vector2 size = { (float)texture.width, (float)texture.height };
            drawTexture(texture, { 0.0f, 0.0f, size.x, -size.y }, { position.x, position.y, size.x, size.y }, tint);
        }
        else
        {
            drawTexture(texture, position, tint);
        }
    }
}
