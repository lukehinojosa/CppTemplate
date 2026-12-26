#include "StageGame.h"

#include <utility>

#include <core/Assert.h>
#include <engine/SceneManager.h>
#include <objects/WorldScene.h>

namespace editor
{
    namespace
    {
        engine::GameConfig setApart(engine::GameConfig config)
        {
            config.globalScene.clear();
            config.keepsSettings = false;
            config.vr = false; // The editor says whether it is
            return config;
        }
    }

    StageGame::StageGame(engine::GameConfig config, const std::string& scene) : engine::Game(setApart(std::move(config))), mScene(scene)
    {
        CORE_ASSERT(!mScene.empty());
    }

    void StageGame::onInit()
    {
        getScenes().add<objects::WorldScene>("stage", mScene);
        getScenes().switchTo("stage");
        CORE_ASSERT(getConfig().globalScene.empty());
    }
}
