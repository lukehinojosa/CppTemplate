#include "RiverGame.h"

#include <core/Assert.h>
#include <engine/SceneManager.h>
#include <objects/WorldScene.h>

void RiverGame::onInit()
{
    CORE_ASSERT(getScenes().add<objects::WorldScene>("river", "assets/river.scene") != nullptr);
    getScenes().switchTo("river");
}
