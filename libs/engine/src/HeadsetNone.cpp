#include "HeadsetDevice.h"

namespace engine
{
    bool hasHeadsetDevice()
    {
        return false;
    }

    std::unique_ptr<HeadsetDevice> makeHeadsetDevice()
    {
        return nullptr;
    }

    void prepareForHeadset()
    {
    }
}
