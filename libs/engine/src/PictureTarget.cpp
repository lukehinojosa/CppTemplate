#include "PictureTarget.h"

#include <cstddef>
#include <cstdint>
#include <vector>

#include <rlgl.h>

#include "Halves.h"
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

    RenderTexture2D makeDepthTarget(int width, int height)
    {
        if (!CORE_ASSERT(width > 0) || !CORE_ASSERT(height > 0))
        {
            return {};
        }
        RenderTexture2D target{};
        target.id = rlLoadFramebuffer();
        target.depth = { rlLoadTextureDepth(width, height, false), width, height, 1, 0 };
        target.texture.width = width;
        target.texture.height = height;
        rlTextureParameters(target.depth.id, RL_TEXTURE_MIN_FILTER, RL_TEXTURE_FILTER_NEAREST);
        rlTextureParameters(target.depth.id, RL_TEXTURE_MAG_FILTER, RL_TEXTURE_FILTER_NEAREST);
        rlTextureParameters(target.depth.id, RL_TEXTURE_WRAP_S, RL_TEXTURE_WRAP_CLAMP);
        rlTextureParameters(target.depth.id, RL_TEXTURE_WRAP_T, RL_TEXTURE_WRAP_CLAMP);
        rlFramebufferAttach(target.id, target.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
        if (!rlFramebufferComplete(target.id))
        {
            freeDepthTarget(target);
        }
        return target;
    }

    void freeDepthTarget(RenderTexture2D& target)
    {
        CORE_ASSERT(IsWindowReady());
        if (target.id != 0)
        {
            rlUnloadFramebuffer(target.id);
            rlUnloadTexture(target.depth.id);
        }
        target = {};
        CORE_ASSERT(target.id == 0);
    }

    Texture2D makeLightPicture(std::span<const Vector3> pixels, int width, int height)
    {
        constexpr std::size_t PARTS = 4;
        constexpr std::uint16_t ONE = 0x3C00;
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(pixels.size() == (std::size_t)width * (std::size_t)height))
        {
            return {};
        }
        std::vector<std::uint16_t> halves;
        halves.reserve(pixels.size() * PARTS);
        for (const Vector3 light : pixels)
        {
            halves.insert(halves.end(), { toHalf(light.x), toHalf(light.y), toHalf(light.z), ONE });
        }
        const int format = PIXELFORMAT_UNCOMPRESSED_R16G16B16A16;
        const Texture2D picture = { rlLoadTexture(halves.data(), width, height, format, 1), width, height, 1, format };
        if (picture.id != 0)
        {
            SetTextureFilter(picture, TEXTURE_FILTER_BILINEAR);
            SetTextureWrap(picture, TEXTURE_WRAP_CLAMP);
        }
        return picture;
    }

    void fillWithPicture(const Texture2D& picture, Rectangle part, Vector2 size)
    {
        CORE_ASSERT(picture.id != 0);
        CORE_ASSERT(part.width > 0.0f && part.height > 0.0f);
        part.height = -part.height; // raylib's way of turning it the right way up
        DrawTexturePro(picture, part, { 0.0f, 0.0f, size.x, size.y }, {}, 0.0f, WHITE);
    }
}
