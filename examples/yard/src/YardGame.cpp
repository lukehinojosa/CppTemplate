#include "YardGame.h"

#include <core/Assert.h>
#include <engine/SceneManager.h>
#include <objects/WorldScene.h>

void YardGame::onInit()
{
    CORE_ASSERT(getScenes().add<objects::WorldScene>("yard", "assets/yard.scene") != nullptr);
    getScenes().switchTo("yard");
}
