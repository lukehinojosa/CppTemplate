#pragma once

#include <openxr/openxr.h>

// How OpenXR is told about the window's graphics. Each system and graphics library has its own way, in its own file.
namespace engine::openxr
{
    // The extension an instance needs for it
    const char* getGraphicsExtension();

    // Makes a session that draws with the window's graphics, which must be current
    [[nodiscard]] XrResult createSession(XrInstance instance, XrSystemId system, XrSession& session);
}
