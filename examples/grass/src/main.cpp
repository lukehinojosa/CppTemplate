#include <string>

#include <core/Config.h>
#include <engine/RunGame.h>
#include <engine/StartSettings.h>

#include "GrassGame.h"

int main()
{
    engine::GameConfig settings;
    settings.title = "CppTemplate Grass";
    settings.clearColor = { 10, 12, 24, 255 };
    settings.vrOrigin = engine::HeadsetOrigin::STANDING;
    const core::Config config = engine::loadStartSettings("grass.yaml", settings);
    Start start;
    start.height = config.get("start.height", start.height);
    start.density = config.get("start.density", start.density);
    start.bladeReach = config.get("start.blade_reach", start.bladeReach);
    start.bladeWidth = config.get("start.blade_width", start.bladeWidth);
    start.mostBlades = config.get("start.most_blades", start.mostBlades);
    start.light.hasShine = config.get("start.shine", start.light.hasShine);
    start.light.hasSoftShadows = config.get("start.soft_shadows", start.light.hasSoftShadows);
    start.light.hasNooks = config.get("start.nooks", start.light.hasNooks);
    start.wind = config.get("start.wind", start.wind);
    start.time = config.get("start.time", start.time);
    start.x = config.get("start.x", start.x);
    start.z = config.get("start.z", start.z);
    start.eye = config.get("start.eye", start.eye);
    start.yaw = config.get("start.yaw", start.yaw);
    start.pitch = config.get("start.pitch", start.pitch);
    start.showsPanel = config.get("start.shows_panel", start.showsPanel);
    start.tufts = config.get("start.tufts", start.tufts);
    start.cards = config.get("start.cards", start.cards);
    start.flat = config.get("start.flat", start.flat);
    start.grass = config.get("start.grass", start.grass);
    start.upright = config.get("start.upright", start.upright);
    start.reach = config.get("start.reach", start.reach);
    start.pictures = config.get("start.pictures", start.pictures);
    engine::runGame<GrassGame>(settings, start);
    return 0;
}
