#include <core/Assert.h>

#include "renderer/Video.h"

namespace renderer
{
    VideoLayout getVideoLayout(int width, int height)
    {
        constexpr int BLOCK = 16; // Video is made of squares this large
        CORE_ASSERT(width > 0 && width % 2 == 0);
        CORE_ASSERT(height > 0 && height % 2 == 0);
        return { (width + BLOCK - 1) / BLOCK * BLOCK, (height + BLOCK - 1) / BLOCK * BLOCK };
    }
}
