#include "Game.h"

#include <utility>

#ifdef TEMPLATE_HAS_CONFIG
#include <core/Config.h>
#endif

#include "scenes/MenuScenes.h"
#include "scenes/PlayScene.h"

Game::Game(engine::GameConfig config) : engine::Game(std::move(config)), mSession(getAudio())
{
}

void Game::onInit()
{
    engine::Bindings& bindings = mSession.bindings;
    bindings.bind("drop", { KEY_SPACE }, { GAMEPAD_BUTTON_RIGHT_FACE_DOWN });
    bindings.bind("reset", { KEY_R }, { GAMEPAD_BUTTON_MIDDLE_LEFT });
    bindings.bind("pause", { KEY_ESCAPE, KEY_P }, { GAMEPAD_BUTTON_MIDDLE_RIGHT });
#ifdef TEMPLATE_HAS_CONFIG
    core::Config settings;
    settings.load(core::Config::findFile("game.yaml", "GAME_CONFIG"));
    bindings.load(settings);

    core::Config sounds;
    sounds.load(core::Config::findFile("sounds.yaml"));
    mSession.sounds.load(sounds);
#endif

    // Data for the whole run goes in by reference here; data for one visit goes with switchTo(), like the tower height
    getScenes().add<TitleScene>("title", mSession);
    getScenes().add<PlayScene>("play", mSession);
    getScenes().add<PauseScene>("pause", mSession);
    getScenes().switchTo("title", engine::SceneTransition{ 0.0f, 0.5f });
}

void Game::onUpdate(double frameDt, double)
{
    mSession.sounds.update((float)frameDt);
}
