#include "Game.h"

#include <utility>

#include <core/Config.h>
#include <engine/Quality.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "scenes/MenuScenes.h"
#include "scenes/PlayScene.h"
#include "core/Assert.h"

using engine::Key;
using engine::PadButton;

Game::Game(engine::GameConfig config) : engine::Game(std::move(config)), mSession(getAudio())
{
}

void Game::onInit()
{
    engine::Bindings& bindings = mSession.bindings;
    bindings.bind("drop", { Key::SPACE }, { PadButton::FACE_DOWN });
    bindings.bind("reset", { Key::R }, { PadButton::BACK });
    bindings.bind("pause", { Key::ESCAPE, Key::P }, { PadButton::START });
    core::Config settings;
    if (!settings.load(core::Config::findFile("game.yaml", "GAME_CONFIG")))
    {
        engine::logWarning("No game.yaml, so every control is at its default");
    }
    bindings.load(settings);

    if (!mSession.theme.open(settings.get<std::string>("menus.theme", "theme.yaml")))
    {
        engine::logWarning("No theme file, so menus look as the engine has them");
    }

    // The player's own choice from the title screen, if they've made one, comes before game.yaml's
    const engine::QualityLevel level = engine::findQualityLevel(engine::loadText("quality.txt"), getQuality().level);
    if (level != getQuality().level)
    {
        engine::Quality quality = engine::makeQuality(level);
        quality.autoResolution = getQuality().autoResolution;
        quality.foveation = getQuality().foveation;
        quality.sharpening = getQuality().sharpening;
        setQuality(quality);
    }

    core::Config sounds;
    if (!sounds.load(core::Config::findFile("sounds.yaml")))
    {
        engine::logWarning("No sounds.yaml, so the game is silent");
    }
    mSession.sounds.load(sounds);

    // Data for the whole run goes in by reference here; data for one visit goes with switchTo(), like the tower height
    CORE_ASSERT(getScenes().add<TitleScene>("title", mSession) != nullptr);
    CORE_ASSERT(getScenes().add<PlayScene>("play", mSession) != nullptr);
    CORE_ASSERT(getScenes().add<PauseScene>("pause", mSession) != nullptr);
    getScenes().switchTo("title", engine::SceneTransition{ 0.0f, 0.5f });
}

void Game::onUpdate(double frameDt, double)
{
    mSession.sounds.update((float)frameDt);
    mSession.theme.reloadIfEdited((float)frameDt);
}
