#include "Game.h"

#include <utility>

#include <core/Config.h>
#include <engine/Quality.h>
#include <engine/Storage.h>

#include "scenes/MenuScenes.h"
#include "scenes/PlayScene.h"
#include "core/Assert.h"

Game::Game(engine::GameConfig config) : engine::Game(std::move(config)), mSession(getAudio())
{
}

void Game::onInit()
{
    engine::Bindings& bindings = mSession.bindings;
    bindings.bind("drop", { KEY_SPACE }, { GAMEPAD_BUTTON_RIGHT_FACE_DOWN });
    bindings.bind("reset", { KEY_R }, { GAMEPAD_BUTTON_MIDDLE_LEFT });
    bindings.bind("pause", { KEY_ESCAPE, KEY_P }, { GAMEPAD_BUTTON_MIDDLE_RIGHT });
    core::Config settings;
    if (!settings.load(core::Config::findFile("game.yaml", "GAME_CONFIG")))
    {
        TraceLog(LOG_WARNING, "No game.yaml, so every control is at its default");
    }
    bindings.load(settings);

    // The player's own choice from the title screen, if they've made one, comes before game.yaml's
    const engine::QualityLevel level = engine::findQualityLevel(engine::loadText("quality.txt"), getQuality().level);
    if (level != getQuality().level)
    {
        engine::Quality quality = engine::makeQuality(level);
        quality.autoResolution = getQuality().autoResolution;
        setQuality(quality);
    }

    core::Config sounds;
    if (!sounds.load(core::Config::findFile("sounds.yaml")))
    {
        TraceLog(LOG_WARNING, "No sounds.yaml, so the game is silent");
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
}
