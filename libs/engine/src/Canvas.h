#pragma once

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"

namespace engine
{
    // A new picture and what draws into it. Whoever makes one frees both.
    struct Canvas
    {
        Texture2D picture{};
        unsigned int buffer = 0; // 0 if there's no room for it

        explicit Canvas(int size)
        {
            CORE_ASSERT(size > 0);
            const int format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
            picture = { rlLoadTexture(nullptr, size, size, format, 1), size, size, 1, format };
            buffer = rlLoadFramebuffer();
            rlFramebufferAttach(buffer, picture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
            if (!rlFramebufferComplete(buffer))
            {
                rlUnloadFramebuffer(buffer);
                buffer = 0;
            }
        }
    };
}
