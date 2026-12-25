#pragma once

#include <array>
#include <string>
#include <vector>

#include <engine/Lighting.h>

namespace editor
{
    // What the Scene window and captures can show of surfaces in place of the light on them
    struct SurfacePart
    {
        const char* pName = nullptr; // For commands
        const char* pLabel = nullptr;
        const char* pHelp = nullptr; // What its colours mean
        engine::SurfaceView view = engine::SurfaceView::LIT;
    };

    constexpr std::size_t SURFACE_PARTS = 7;
    const std::array<SurfacePart, SURFACE_PARTS>& getSurfaceParts();
    const SurfacePart& describe(engine::SurfaceView view);
    std::vector<std::string> nameSurfaceParts();
    // The usual light for any other name
    engine::SurfaceView findSurfaceView(const std::string& name);
}
