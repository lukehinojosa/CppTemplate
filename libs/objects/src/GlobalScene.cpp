#include "objects/GlobalScene.h"

#include <utility>

#include <core/Assert.h>
#include <engine/Loader.h>
#include <engine/SceneManager.h>
#include <engine/Tools.h>

namespace objects
{
    GlobalScene::GlobalScene(std::string file, const core::Config& settings) : mFile(std::move(file)), mSettings(settings)
    {
        CORE_ASSERT(!mFile.empty());
    }

    void GlobalScene::bring(engine::SceneManager& scenes, const std::string& file, const core::Config& settings)
    {
        if (!file.empty() && scenes.getGlobal() == nullptr)
        {
            scenes.setGlobal(std::make_unique<GlobalScene>(file, settings));
            CORE_ASSERT(scenes.getGlobal() != nullptr);
        }
    }

    void GlobalScene::onPrepare(engine::Loader& loader)
    {
        if (mSettings.isLoaded())
        {
            mpSounds = std::make_unique<engine::SoundBank>(getAudio());
            mpSounds->readSettings(mSettings);
            mpSounds->load(mSettings, "assets", loader);
        }
        // Effects are somewhere, so they belong to the scenes that are
        mWorld.setServices({ .pAudio = &getAudio(), .pInput = &getInput(), .pHeadset = &getHeadset(), .pScenes = &getScenes(), .pCamera = &getCamera(), .pGizmos = &getGizmos(), .pEffects = nullptr, .pSounds = mpSounds.get(), .pSaved = &getSavedValues(), .pBindings = &getBindings() });
        const core::Result<bool> result = mWorld.loadFile(mFile);
        if (!result.isOk())
        {
            engine::logWarning("OBJECTS: couldn't open %s, as %s", mFile.c_str(), result.getError().c_str());
        }
        for (const GameObject* pObject : mWorld.list())
        {
            for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
            {
                if (pComponent->isSolid())
                {
                    engine::logWarning("OBJECTS: %s in the Global scene has a %s, which nothing in other scenes can touch", pObject->getName().c_str(), pComponent->getType().c_str());
                }
            }
        }
        mWorld.prepare(loader);
        CORE_ASSERT(!mWorld.isPlaying());
    }

    void GlobalScene::onUnload()
    {
        mWorld.unload();
        CORE_ASSERT(mWorld.getCount() == 0);
    }

    void GlobalScene::onEnter()
    {
        mWorld.start();
        CORE_ASSERT(mWorld.isPlaying());
    }

    void GlobalScene::onExit()
    {
        mWorld.stop();
        CORE_ASSERT(!mWorld.isPlaying());
    }

    void GlobalScene::onFixedUpdate(double dt)
    {
        CORE_ASSERT(dt > 0.0);
        mWorld.fixedUpdate((float)dt);
    }

    void GlobalScene::onUpdate(double frameDt, double alpha)
    {
        CORE_ASSERT(frameDt >= 0.0);
        mWorld.update((float)frameDt, (float)alpha);
        if (mpSounds != nullptr)
        {
            mpSounds->update((float)frameDt);
        }
    }

    void GlobalScene::onDraw2D()
    {
        mWorld.draw2D();
    }
}
