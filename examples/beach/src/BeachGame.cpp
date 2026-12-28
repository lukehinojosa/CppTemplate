#include "BeachGame.h"

#include <core/Assert.h>
#include <engine/SceneManager.h>
#include <objects/WorldScene.h>

void BeachGame::onInit()
{
    CORE_ASSERT(getScenes().add<objects::WorldScene>("beach", "assets/beach.scene") != nullptr);
    getScenes().switchTo("beach");
}
