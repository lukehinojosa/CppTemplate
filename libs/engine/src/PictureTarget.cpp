#include "PictureTarget.h"

#include <rlgl.h>

#include "core/Assert.h"

namespace engine
{
    RenderTexture2D makePictureTarget(int width, int height, bool isExact)
    {
        if (!CORE_ASSERT(width > 0) || !CORE_ASSERT(height > 0))
        {
            return {};
        }
        RenderTexture2D target{};
        target.id = rlLoadFramebuffer();
        const int format = isExact ? PIXELFORMAT_UNCOMPRESSED_R32G32B32A32 : PIXELFORMAT_UNCOMPRESSED_R16G16B16A16;
        target.texture = { rlLoadTexture(nullptr, width, height, format, 1), width, height, 1, format };
        SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(target.texture, TEXTURE_WRAP_CLAMP);
        rlFramebufferAttach(target.id, target.texture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
        if (target.texture.id == 0 || !rlFramebufferComplete(target.id))
        {
            freePictureTarget(target);
        }
        return target;
    }

    void freePictureTarget(RenderTexture2D& target)
    {
        CORE_ASSERT(IsWindowReady());
        if (target.id != 0)
        {
            rlUnloadFramebuffer(target.id);
            rlUnloadTexture(target.texture.id);
        }
        target = {};
    }

    void fillWithPicture(const Texture2D& picture, Rectangle part, Vector2 size)
    {
        CORE_ASSERT(picture.id != 0);
        CORE_ASSERT(part.width > 0.0f && part.height > 0.0f);
        part.height = -part.height; // raylib's way of turning it the right way up
        DrawTexturePro(picture, part, { 0.0f, 0.0f, size.x, size.y }, {}, 0.0f, WHITE);
    }
}
