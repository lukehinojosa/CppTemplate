#include "PlaygroundGame.h"

#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/SceneManager.h>
#include <objects/WorldScene.h>

#include "Sounds.h"

void PlaygroundGame::onInit()
{
    addSounds(getAudio());
    getAudio().getField().setTracing(engine::EchoTracing::GRAPHICS_CARD); // The processor does it where it can't
    CORE_ASSERT(getScenes().add<objects::WorldScene>("playground", "assets/playground.scene", mSettings) != nullptr);
    getScenes().switchTo("playground");
}
