#pragma once

#include "OpenXrBinding.h"

namespace engine::openxr
{
    // What the system needs of OpenXR, whatever a game draws with. Windows and Android have a file each for it. False when
    // OpenXR's loader can't be started.
    [[nodiscard]] bool prepareSystem(InstanceNeeds& needs);
}
