#include "SurfaceParts.h"

#include <algorithm>
#include <iterator>

#include <core/Assert.h>

namespace editor
{
    using engine::SurfaceView;

    const std::array<SurfacePart, SURFACE_PARTS>& getSurfaceParts()
    {
        static constexpr std::array<SurfacePart, SURFACE_PARTS> PARTS = { {
            { "light", "Lit, as Usual", "As the game lights it", SurfaceView::LIT },
            { "normals", "Normals", "Red faces +X, green faces up, blue faces +Z", SurfaceView::NORMALS },
            { "colors", "Colors", "With no light or shadows on them", SurfaceView::COLORS },
            { "roughness", "Roughness", "Black is a mirror, white is chalk", SurfaceView::ROUGHNESS },
            { "metalness", "Metalness", "White is metal", SurfaceView::METALNESS },
            { "sun_shadows", "Sun's Shadow Pages", "A shade for each page. Grey is in its own shade, or has none.", SurfaceView::SUN_SHADOWS },
            { "lamp_shadows", "Lamps' Shadow Pages", "Of the brightest lamp there. Grey has none.", SurfaceView::LAMP_SHADOWS },
            { "patches", "Light Patches", "Bounced light is kept in these. Grey has none, as does everything without ray tracing.", SurfaceView::PATCHES },
            { "bounced_light", "Bounced Light", "What patches know of it, as if everything were white", SurfaceView::BOUNCED_LIGHT },
        } };
        return PARTS;
    }

    const SurfacePart& describe(SurfaceView view)
    {
        const std::array<SurfacePart, SURFACE_PARTS>& parts = getSurfaceParts();
        const auto it = std::find_if(parts.begin(), parts.end(), [view](const SurfacePart& part) { return part.view == view; });
        CORE_ASSERT(it != parts.end());
        CORE_ASSERT(parts.front().view == SurfaceView::LIT);
        return it != parts.end() ? *it : parts.front();
    }

    std::vector<std::string> nameSurfaceParts()
    {
        std::vector<std::string> names;
        const std::array<SurfacePart, SURFACE_PARTS>& parts = getSurfaceParts();
        std::transform(parts.begin(), parts.end(), std::back_inserter(names), [](const SurfacePart& part) { return part.pName; });
        CORE_ASSERT(names.size() == parts.size());
        CORE_ASSERT(!names.front().empty());
        return names;
    }

    SurfaceView findSurfaceView(const std::string& name)
    {
        const std::array<SurfacePart, SURFACE_PARTS>& parts = getSurfaceParts();
        const auto it = std::find_if(parts.begin(), parts.end(), [&name](const SurfacePart& part) { return name == part.pName; });
        CORE_ASSERT(it != parts.end() || name.empty());
        return it != parts.end() ? it->view : SurfaceView::LIT;
    }
}
