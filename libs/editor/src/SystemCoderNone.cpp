#include "SystemVideo.h"

namespace editor
{
    bool hasSystemCoder()
    {
        return false;
    }

    std::unique_ptr<SystemCoder> makeSystemCoder(const engine::graphics::VideoShape&, SystemVideo::Maker)
    {
        return nullptr;
    }
}
