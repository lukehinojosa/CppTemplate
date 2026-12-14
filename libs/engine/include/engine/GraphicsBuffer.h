#pragma once

#include <string>

#include <core/Trackable.h>

#include "Color.h"
#include "Math.h"
#include "Texture.h"
#include "TextureHandle.h"

namespace engine
{
    // An image on the GPU: loaded from a file or an Image, or a blank target you can draw into
    class GraphicsBuffer : public core::Trackable
    {
    public:
        explicit GraphicsBuffer(const std::string& filename);
        explicit GraphicsBuffer(const Image& image);
        GraphicsBuffer(int width, int height, Color fill = BLANK); // Drawable target
        ~GraphicsBuffer();

        GraphicsBuffer(const GraphicsBuffer&) = delete;
        GraphicsBuffer& operator=(const GraphicsBuffer&) = delete;

        [[nodiscard]] bool isValid() const { return getTexture().id != 0; }
        int getWidth() const { return getTexture().width; }
        int getHeight() const { return getTexture().height; }
        const TextureHandle& getTexture() const { return mIsTarget ? mTarget.texture : mTexture.getHandle(); }

        // Draw calls between these land in this buffer instead of the screen (targets only)
        void beginDrawingInto();
        void endDrawingInto();

        void draw(Vector2 position, Color tint = WHITE) const;

    private:
        Texture mTexture;
        TargetHandle mTarget{};
        bool mIsTarget = false;
    };
}
