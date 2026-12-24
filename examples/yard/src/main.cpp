#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/Tools.h>

#include "YardGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Yard";
    core::Config config;
    if (!config.load(core::Config::findFile("yard.yaml")))
    {
        engine::logWarning("No settings file, so everything is at its default");
    }
    const std::string quality = config.get<std::string>("graphics.quality", engine::getName(settings.quality.level));
    settings.quality = engine::makeQuality(engine::findQualityLevel(quality, settings.quality.level));
    settings.vr = config.get("vr.enabled", settings.vr);
    engine::runGame<YardGame>(settings);
    return 0;
}
