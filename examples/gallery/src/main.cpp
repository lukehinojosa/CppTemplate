#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "GalleryGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Gallery";
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    settings.vrFrameRate = 72.0f; // There's little that moves here, so being sharp matters more
    const core::Config config = engine::loadStartSettings("gallery.yaml", settings);
    engine::runGame<GalleryGame>(settings, config);
    return 0;
}
