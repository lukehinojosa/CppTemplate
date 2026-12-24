#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "WindGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Wind";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    const core::Config config = engine::loadStartSettings("wind.yaml", settings);
    Start start;
    start.spot = config.get("start.spot", start.spot);
    start.wind = config.get("start.wind", start.wind);
    start.height = config.get("start.height", start.height);
    start.hasHood = config.get("start.hood", start.hasHood);
    start.showsPanel = config.get("start.shows_panel", start.showsPanel);
    engine::runGame<WindGame>(settings, start);
    return 0;
}
