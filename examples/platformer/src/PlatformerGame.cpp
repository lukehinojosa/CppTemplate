#include "PlatformerGame.h"

#include <utility>

#include <engine/SceneManager.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <ui/LoadingScreen.h>

#include "MenuScenes.h"
#include "PlayScene.h"
#include "core/Assert.h"

using engine::Key;
using engine::PadButton;

PlatformerGame::PlatformerGame(engine::GameConfig config) : engine::Game(std::move(config)), mSession(getAudio())
{
}

void PlatformerGame::onInit()
{
    engine::Bindings& bindings = mSession.bindings;
    bindings.bind("left", { Key::LEFT, Key::A }, { PadButton::DPAD_LEFT });
    bindings.bind("right", { Key::RIGHT, Key::D }, { PadButton::DPAD_RIGHT });
    bindings.bind("down", { Key::DOWN, Key::S }, { PadButton::DPAD_DOWN });
    bindings.bind("jump", { Key::SPACE, Key::UP, Key::W }, { PadButton::FACE_DOWN });
    bindings.bind("pause", { Key::ESCAPE, Key::P }, { PadButton::START });

    if (!mSession.words.open({ "en", "es", "de", "pl" }))
    {
        engine::logWarning("No words, so menus show what each one is called");
    }
    // What the player chose last time, or else what their computer is set to
    if (!mSession.words.choose(engine::loadText("language.txt")))
    {
        mSession.words.chooseSystemLanguage();
    }
    mSession.theme.setTranslations(&mSession.words);
    if (!mSession.theme.open("platformer_theme.yaml"))
    {
        engine::logWarning("No theme file, so menus look as the engine has them");
    }
    mSession.sounds.setSound("gem", { .vary = 0.04f });
    mSession.sounds.setSound("step", { .vary = 0.15f });
    mSession.sounds.setSound("jump", { .vary = 0.05f });
    mSession.sounds.setSound("door", { .duck = 1.6f });
    mSession.sounds.setMusic("tune", { .volume = 0.5f });
    for (const char* pName : { "land", "stomp", "spring", "hurt", "lantern", "select" })
    {
        mSession.sounds.setSound(pName, {});
    }

    engine::SceneManager& scenes = getScenes();
    CORE_ASSERT(scenes.add<ui::LoadingScreen>("loading", mSession.theme, "@menu.loading") != nullptr);
    CORE_ASSERT(scenes.add<TitleScene>("title", mSession) != nullptr);
    CORE_ASSERT(scenes.add<PauseScene>("pause", mSession) != nullptr);
    CORE_ASSERT(scenes.add<DoneScene>("done", mSession) != nullptr);
    for (int i = 0; i < (int)LEVELS.size(); i++)
    {
        CORE_ASSERT(scenes.add<PlayScene>(LEVELS[(std::size_t)i], mSession, i) != nullptr);
    }
    scenes.setLoadingScene("loading");
    scenes.switchTo("title", engine::SceneTransition{ 0.0f, 0.4f });
}

void PlatformerGame::onUpdate(double frameDt, double)
{
    mSession.sounds.update((float)frameDt);
    mSession.theme.reloadIfEdited();
    mSession.words.reloadIfEdited();
}
