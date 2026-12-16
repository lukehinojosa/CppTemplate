#pragma once

#include "OpenXrBinding.h"

namespace engine::openxr
{
    // What every Android game needs of OpenXR, whatever it draws with. False when its loader can't be started.
    [[nodiscard]] bool prepareAndroid(InstanceNeeds& needs);
}
